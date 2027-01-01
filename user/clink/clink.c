// SPDX-License-Identifier: GPL-3.0-or-later
// Relocatable i386 and AMD64 COFF linker, after programs/develop/clink.
#include "coff-tools.h"
extern long process_call(long,long,long,long);
extern long clink_mutate(long,const void *,long,long);
extern long clink_cwd(char *,long);
enum { INPUT=64*1024*1024, OUTPUT=64*1024*1024, MAX_PARTS=262144, MAX_SYMS=1048576 };
static byte *inputs,*result,*weak_state,*regions;
static unsigned machine,in_used,out_used,nparts,nsecs,nsym,nmap,str_start,out_stride=18;
static unsigned *mapping,*buckets,*comdats,*by_name,symbol_mask,part_mask;
static int strict,verbose;
static const byte big_uuid[]={0xc7,0xa1,0xba,0xd1,0xee,0xba,0xa9,0x4b,
                              0xaf,0x20,0xfa,0xf6,0x6a,0xa4,0xdc,0xb8};

// Stable addresses are needed while interning names and assigning sections.
// PROCESS_BLOCK_RESERVE commits zero-filled pages on demand.
static void *workspace(unsigned bytes) {
    long p=process_call(92,bytes?bytes:1,0,0);
    return p>0?(void *)p:0;
}
static unsigned table_mask(unsigned n) {
    unsigned cap=4;
    while(cap<2*n) cap*=2;
    return cap-1;
}
static unsigned name_hash(const char *s,unsigned n) {
    unsigned h=2166136261u;
    while(n--) h=(h^(byte)*s++)*16777619u;
    return h^(h>>16);
}
typedef struct {
    unsigned size,flags,data,rel,rel_count,line,line_count;
    const char *name;
    unsigned name_len;
} Section;
typedef struct {
    const byte *data,*rel,*lines;
    const char *name,*key;
    unsigned name_len,key_len,flags,selection,parent,discarded,stamp;
    unsigned size,index,offset,nrel,line_base,nline,map_base,sym_count,visit;
} Part;
typedef struct {
    const byte *raw,*strings;
    const char *path;
    unsigned count,first,map_base,str_size,stride;
} Module;
static Section *groups,*addrsig;
static Part *parts;
static Module mods[256];

static void put16(byte *p,unsigned x) { p[0]=x; p[1]=x>>8; }
static void put32(byte *p,unsigned x) { put16(p,x); put16(p+2,x>>16); }
static void copy_bytes(byte *to,const byte *from,unsigned n) {
    while(n--) *to++=*from++;
}
static unsigned bounded(const char *s,unsigned n) {
    unsigned i=0;
    while(i<n && s[i]) i++;
    return i;
}
static int equal_bytes(const char *p,const char *q,unsigned n) {
    while(n--) if(*p++!=*q++) return 0;
    return 1;
}
static const char *long_name(Module *m,unsigned off,unsigned *len) {
    if(off<4 || off>=m->str_size) return 0;
    const char *p=(const char *)m->strings+off;
    unsigned n=m->str_size-off;
    if(n>4096) n=4096;
    *len=bounded(p,n);
    return *len && *len<n ? p : 0;
}
// Standard COFF stores reserved section numbers in the top two slots.
// Normalize them to the BigObj representation before handling definitions.
static unsigned section_number(const byte *s,unsigned stride) {
    if(stride==20) return u32(s+12);
    unsigned n=u16(s+12);
    return n>=0xfffe?n|0xffff0000u:n;
}
static void set_section(byte *s,unsigned n) {
    if(out_stride==20) put32(s+12,n);
    else put16(s+12,n);
}
// Reject overlapping headers, raw data, relocations, lines and symbol tables.
static int claim(unsigned size,unsigned off,unsigned n) {
    if(!n) return 1;
    if(off>size || n>size-off) return 0;
    while(n) {
        unsigned bits=8-(off&7);
        if(bits>n) bits=n;
        byte mask=((1u<<bits)-1)<<(off&7);
        if(regions[off/8]&mask) return 0;
        regions[off/8]|=mask;
        off+=bits; n-=bits;
    }
    return 1;
}
// Read only the COFF header and symbol/string table bounds. A candidate
// in an unindexed library must not change the machine or output format.
static unsigned module_header(Module *m,const byte *p,unsigned size) {
    if(size<20) return 0;
    int big=!u16(p);
    unsigned cpu=u16(p+(big?6:0)),n,sym,count,header=big?56:20;
    if((cpu!=COFF_AMD64 && cpu!=COFF_I386) || (machine && cpu!=machine)) return 0;
    if(big) {
        if(size<56 || u16(p+2)!=65535 || u16(p+4)!=2 ||
           !equal_bytes((const char *)p+12,(const char *)big_uuid,16) ||
           u32(p+28) || u32(p+32) || u32(p+36) || u32(p+40)) return 0;
        n=u32(p+44); sym=u32(p+48); count=u32(p+52);
    } else {
        if(u16(p+16) || (u16(p+18)&0x2002) || u16(p+2)>0xfeff) return 0;
        n=u16(p+2); sym=u32(p+8); count=u32(p+12);
    }
    m->stride=big?20:18;
    if(!n || n>(size-header)/40) return 0;
    unsigned head=header+40*n;
    if(sym && (sym<head || sym>size-4 || count>(size-sym-4)/m->stride)) return 0;
    if(!sym && count) return 0;
    m->raw=p+sym;
    m->count=count;
    m->strings=m->raw+m->stride*count;
    m->str_size=sym ? u32(m->strings) : 0;
    if(sym && (m->str_size<4 || m->str_size>size-(m->strings-p))) return 0;
    return n;
}
static int read_module(Module *m,const char *path,const byte *p,unsigned size) {
    unsigned n=module_header(m,p,size);
    if(!n || n>MAX_PARTS-nparts || m->count>MAX_SYMS-nmap) return 0;
    int big=m->stride==20;
    unsigned header=big?56:20,head=header+40*n,stamp=u32(p+(big?8:4));
    unsigned sym=m->raw-p,count=m->count;
    m->path=path;
    machine=u16(p+(big?6:0));
    if(big) out_stride=20;
    for(unsigned i=0;i<(size+7)/8;i++) regions[i]=0;
    if(!claim(size,0,head) || !claim(size,sym,m->stride*count+m->str_size)) return 0;
    m->map_base=nmap;
    m->first=nparts;
    nmap+=count;
    for(unsigned i=0;i<n;i++) {
        const byte *h=p+header+40*i;
        unsigned len=bounded((const char *)h,8);
        const char *name=(const char *)h;
        if(!len) return 0;
        if(name[0]=='/') {
            unsigned off=0;
            for(unsigned k=1;k<len;k++) {
                if(name[k]<'0' || name[k]>'9') return 0;
                off=10*off+name[k]-'0';
            }
            name=long_name(m,off,&len);
            if(!name) return 0;
        }
        unsigned flags=u32(h+36),a=(flags>>20)&15;
        unsigned line=u32(h+28),nl=u16(h+34);
        if(a==15 || (nl && (machine!=COFF_AMD64 || !u32(h+16) ||
           (flags&128) || !claim(size,line,6*nl)))) return 0;
        Part *part=parts+nparts++;
        part->name=name;
        part->name_len=len;
        part->flags=flags&~RELOC_OVERFLOW;
        part->stamp=stamp;
        unsigned data=u32(h+20),rel,bytes=u32(h+16),nr;
        if((data || !(flags&128)) && !claim(size,data,bytes)) return 0;
        if(!relocation_table(p,size,h,head,&rel,&nr) || (nr && (flags&128)) ||
           !claim(size,u32(h+24),10*(nr+!!(flags&RELOC_OVERFLOW)))) return 0;
        part->size=bytes;
        part->data=bytes && !(flags&128) ? p+data : 0;
        part->rel=nr ? p+rel : 0;
        part->nrel=nr;
        part->lines=nl?p+line:0;
        part->line_base=line;
        part->nline=nl;
        part->map_base=m->map_base;
        part->sym_count=count;
    }
    return 1;
}

enum { COMDAT=0x1000, UNIQUE=1, ANY, SAME_SIZE, EXACT, ASSOCIATIVE, LARGEST, NEWEST };
static const char *input_name(Module *m,const byte *s,unsigned *len) {
    if(!u32(s)) return long_name(m,u32(s+4),len);
    *len=bounded((const char *)s,8);
    return (const char *)s;
}
static const char *external_name(const char *s,unsigned *len) {
    if(*len==8 && equal_bytes(s,"_EXPORTS",8)) { (*len)--; return s+1; }
    return s;
}
// Static functions may carry the same function auxiliary as externals.
// Do not mistake its next-symbol index for a section's COMDAT policy.
static int function_symbol(const byte *s,unsigned stride) {
    unsigned kind=s[stride-2];
    return (kind==2 || (kind==3 && machine==COFF_AMD64)) &&
           (u16(s+stride-4)&0x30)==0x20;
}
static int function_mark(const byte *s,unsigned stride) {
    if(machine!=COFF_AMD64 || s[stride-2]!=101 || s[0]!='.' || s[2]!='f' || s[3]) return 0;
    return s[1]=='b' || s[1]=='e' || s[1]=='l'?s[1]:0;
}
// Section-definition auxiliaries specify the policy. The first external
// definition in a non-associative COMDAT supplies its key.
static int collect_keys(Module *m,unsigned n) {
    for(unsigned i=0;i<m->count;) {
        const byte *s=m->raw+m->stride*i;
        unsigned aux=s[m->stride-1],sec=section_number(s,m->stride);
        if(aux>=m->count-i) return 0;
        i+=1+aux;
        if(!sec || sec>n) continue;
        Part *part=parts+m->first+sec-1;
        if(!(part->flags&COMDAT)) continue;
        const byte *a=s+m->stride;
        if(s[m->stride-2]==3 && aux==1 && !function_symbol(s,m->stride) && a[14]) {
            if(part->selection || a[14]>NEWEST) return 0;
            part->selection=a[14];
            if(part->selection==ASSOCIATIVE) {
                unsigned parent=u16(a+12);
                if(m->stride==20) parent|=u16(a+16)<<16;
                if(!parent || parent>n || parent==sec) return 0;
                part->parent=m->first+parent-1;
            }
        } else if(s[m->stride-2]==2 && !part->key) {
            part->key=input_name(m,s,&part->key_len);
            if(!part->key || !part->key_len) return 0;
        }
    }
    return 1;
}
static int same_contents(Part *a,Part *b) {
    if(a->size!=b->size || a->nrel!=b->nrel || !!a->data!=!!b->data) return 0;
    if(a->data && !equal_bytes((const char *)a->data,(const char *)b->data,a->size)) return 0;
    // Relocation symbols are in different input namespaces. Compare their
    // resolved output indices later, after discarded definitions are mapped.
    for(unsigned k=0;k<a->nrel;k++) {
        const byte *x=a->rel+10*k,*y=b->rel+10*k;
        if(u32(x)!=u32(y) || u16(x+8)!=u16(y+8)) return 0;
    }
    return 1;
}
static int select_parts(unsigned count) {
    for(unsigned i=0;i<count;i++) {
        unsigned end=i+1==count ? nparts : mods[i+1].first;
        if(!collect_keys(mods+i,end-mods[i].first)) return 0;
    }
    for(unsigned i=0;i<nparts;i++) {
        Part *p=parts+i;
        if(!(p->flags&COMDAT) || p->selection==ASSOCIATIVE) continue;
        if(!p->selection || !p->key) return 0;
        for(unsigned h=name_hash(p->key,p->key_len);;h++) {
            unsigned *slot=comdats+(h&part_mask);
            if(!*slot) { *slot=i+1; break; }
            Part *q=parts+(*slot-1);
            if(q->key_len!=p->key_len || !equal_bytes(p->key,q->key,p->key_len)) continue;
            if(q->selection!=p->selection || p->selection==UNIQUE) return 0;
            if(p->selection==SAME_SIZE && p->size!=q->size) return 0;
            if(p->selection==EXACT && !same_contents(p,q)) return 0;
            if((p->selection==LARGEST && p->size>q->size) ||
               (p->selection==NEWEST && p->stamp>q->stamp)) {
                q->discarded=i+1;
                *slot=i+1;
            } else p->discarded=*slot;
            break;
        }
    }
    // Walk each association at most twice, including deep BigObj chains.
    for(unsigned i=0;i<nparts;i++) {
        Part *p=parts+i,*root=p;
        while(root->selection==ASSOCIATIVE && !root->visit) {
            root->visit=1;
            root=parts+root->parent;
            if(!(root->flags&COMDAT)) return 0;
        }
        if(root->visit==1) return 0;
        while(p->visit==1) {
            p->discarded=root->discarded;
            p->visit=2;
            p=parts+p->parent;
        }
    }
    return 1;
}
// Preserve each selected COMDAT as a separate section for subsequent links.
static int layout_parts(void) {
    for(unsigned i=0;i<nparts;i++) {
        Part *part=parts+i;
        if(part->discarded) continue;
        unsigned flags=part->flags,a=(flags>>20)&15;
        if(!a) a=5;
        unsigned alignment=1u<<(a-1);
        unsigned j=nsecs;
        if(!(flags&COMDAT)) {
            for(unsigned h=name_hash(part->name,part->name_len);;h++) {
                unsigned *slot=by_name+(h&part_mask);
                if(!*slot) { *slot=nsecs+1; break; }
                Section *old=groups+(*slot-1);
                if(old->name_len==part->name_len &&
                   equal_bytes(old->name,part->name,part->name_len)) { j=*slot-1; break; }
            }
        }
        Section *g=groups+j;
        if(j==nsecs) {
            nsecs++;
            g->name=part->name;
            g->name_len=part->name_len;
            g->flags=flags;
        }
        if((flags^g->flags)&0xe0 || part->nrel>OUTPUT/10-g->rel_count) return 0;
        unsigned old=(g->flags>>20)&15;
        if(!old) old=5;
        g->flags=((g->flags|flags)&~0xf00000u)|((a>old?a:old)<<20);
        part->index=j;
        if(g->name_len==13 && equal_bytes(g->name,".llvm_addrsig",13)) {
            // Merged metadata has no addressable fragments or alignment
            // padding. Its ULEB128 entries are rebuilt after symbol binding.
            if(part->nrel || part->nline || (flags&(128|COMDAT))) return 0;
            addrsig=g;
            g->size+=part->size;
            continue;
        }
        part->offset=(g->size+alignment-1)&~(alignment-1);
        if(part->offset>0x7fffffffu || part->size>0x7fffffffu-part->offset) return 0;
        g->size=part->offset+part->size;
        g->rel_count+=part->nrel;
        // Unlike relocation counts, COFF has no line-count overflow marker.
        if(part->nline>65535-g->line_count) return 0;
        g->line_count+=part->nline;
    }
    return 1;
}
static unsigned reserve_bytes(unsigned n) {
    if(n>OUTPUT-out_used) return 0;
    unsigned pos=out_used;
    out_used+=n;
    return pos;
}
static unsigned add_string(const char *name,unsigned len) {
    unsigned pos=reserve_bytes(len+1);
    if(!pos) return 0;
    copy_bytes(result+pos,(const byte *)name,len);
    result[pos+len]=0;
    return pos-str_start;
}
static byte *symtab;
static const char *sym_name(const byte *s,unsigned *n) {
    if(u32(s)) {
        *n=bounded((const char *)s,8);
        return (const char *)s;
    }
    const char *p=(const char *)result+str_start+u32(s+4);
    *n=length(p);
    return p;
}
static void print_name(const char *s,unsigned len) {
    while(len) {
        long n=console_out(s,len);
        if(n<=0 || n>len) break;
        s+=n; len-=n;
    }
}
static void print_num(unsigned n) {
    char digits[10],*p=digits+10;
    do { *--p='0'+n%10; } while((n/=10));
    print_name(p,digits+10-p);
}

// Allocate definitions before COMMON declarations, aliases and references.
// A winning definition can own an auxiliary record. Decide its index before
// binding the other modules' references so no later records need to move.
enum { DEFINITION, COMMON, WEAK, REFERENCE };
static int add_symbols(Module *m,unsigned section_count,unsigned pass) {
    static char local[4096];
    unsigned stride=m->stride;
    for(unsigned i=0;i<m->count;) {
        const byte *s=m->raw+stride*i,*a=s+stride;
        unsigned aux=s[stride-1],kind=s[stride-2],sec=section_number(s,stride),value=u32(s+8),len;
        if(aux>=m->count-i || (sec>section_count && sec<0xfffffffeu)) return 0;
        int weak=kind==105,external=weak || kind==2;
        int function=function_symbol(s,stride),mark=function_mark(s,stride);
        if(weak) {
            if(aux!=1 || sec || value || u32(a)>=m->count ||
               !u32(a+4) || u32(a+4)>4) return 0;
        } else if(aux && kind!=103) {
            if(aux!=1 || !sec || sec>section_count) return 0;
            if(function) {
                if(u32(a+8) && machine!=COFF_AMD64) return 0;
            } else if(kind!=3 && mark!='b' && mark!='e') return 0;
        }
        int dropped=sec && sec<=section_count && parts[m->first+sec-1].discarded;
        if(dropped && !external) { i+=aux+1; continue; }
        if(dropped) sec=value=0;
        unsigned phase=weak?WEAK:external && !sec?(value?COMMON:REFERENCE):DEFINITION;
        if(pass!=phase) { i+=aux+1; continue; }
        const char *name=input_name(m,s,&len);
        if(!name || !len) return 0;
        name=external_name(name,&len);
        // The original Clink disambiguates private labels as label@object.
        // Retain section symbols, file records and already qualified names.
        if((kind==3 || kind==6) && (!aux || function) && sec && sec<=section_count) {
            unsigned k=0;
            while(k<len && name[k]!='@') k++;
            if(k==len) {
                unsigned suffix=length(m->path);
                if(len+1+suffix>=sizeof local) return 0;
                copy_bytes((byte *)local,(const byte *)name,len);
                local[len++]='@';
                copy_bytes((byte *)local+len,(const byte *)m->path,suffix);
                len+=suffix;
                name=local;
            }
        }
        unsigned idx=nsym;
        if(external) {
            for(unsigned h=name_hash(name,len);;h++) {
                unsigned *slot=buckets+(h&symbol_mask);
                if(!*slot) { *slot=idx+1; break; }
                unsigned n;
                const char *old=sym_name(symtab+out_stride*(*slot-1),&n);
                if(n==len && equal_bytes(name,old,n)) { idx=*slot-1; break; }
            }
        }
        mapping[m->map_base+i]=idx+1;
        i+=aux+1;
        byte *dest=symtab+out_stride*idx;
        if(idx!=nsym) {
            if(weak) continue;
            if(!sec) {
                if(!section_number(dest,out_stride) && value>u32(dest+8)) put32(dest+8,value);
                continue;
            }
            print("clink: duplicate external definition: "); print_name(name,len);
            print(" in "); print(m->path); print("\n");
            return 0;
        }
        if(dropped) aux=0;
        nsym+=1+aux;
        if(len<=8) {
            for(unsigned k=0;k<len;k++) dest[k]=name[k];
        } else {
            unsigned offset=add_string(name,len);
            if(!offset) return 0;
            put32(dest+4,offset);
        }
        put32(dest+8,value);
        set_section(dest,sec);
        put16(dest+out_stride-4,u16(s+stride-4));
        dest[out_stride-2]=kind;
        dest[out_stride-1]=aux;
        byte *d=dest+out_stride;
        if(aux) copy_bytes(d,a,stride*aux);
        if(sec && sec<=section_count) {
            Part *part=parts+m->first+sec-1;
            // PE .lf and .ef hold a count and a size. Only .bf holds
            // an address. All three acquire the merged section number.
            int literal=mark=='l' || mark=='e';
            if(!literal && value>part->size) return 0;
            if(groups+part->index==addrsig && (value || !aux || kind!=3)) return 0;
            set_section(dest,part->index+1);
            if(!literal) put32(dest+8,value+part->offset);
            if(aux && kind==3 && !function) {
                Section *g=groups+part->index;
                put32(d,g->size);
                put16(d+4,g->rel_count>65535 ? 65535 : g->rel_count);
                if(machine==COFF_AMD64) put16(d+6,g->line_count);
                if(!part->selection) put32(d+8,0);
                unsigned parent=part->selection==ASSOCIATIVE ? parts[part->parent].index : part->index;
                put16(d+12,parent+1);
                put16(d+16,(parent+1)>>16);
            }
        }
    }
    return 1;
}

// The original epep reader uses six-byte records. Like BFD cofflink.c,
// use each zero-line marker to locate its function, then rebuild the
// absolute auxiliary pointer. GAS may supply a table-relative pointer.
static int merge_lines(unsigned count) {
    if(machine!=COFF_AMD64) return 1;
    // The region overlap bitmap is no longer needed. One byte per
    // input symbol distinguishes missing markers from symbol index zero.
    for(unsigned i=0;i<nmap;i++) regions[i]=0;
    for(unsigned j=0;j<count;j++) {
        Module *m=mods+j;
        unsigned end=j+1==count?nparts:mods[j+1].first;
        for(unsigned i=m->first;i<end;i++) {
            Part *p=parts+i;
            if(p->discarded || !p->nline) continue;
            Section *g=groups+p->index;
            unsigned first=0,limit=0;
            for(unsigned k=0;k<p->nline;k++) {
                const byte *r=p->lines+6*k;
                unsigned value=u32(r),line=u16(r+4);
                byte *out=result+g->line;
                if(!line) {
                    if(value>=m->count) return 0;
                    unsigned key=m->map_base+value,idx=mapping[key];
                    const byte *s=m->raw+m->stride*value;
                    if(!idx || regions[key] || !function_symbol(s,m->stride) ||
                       section_number(s,m->stride)!=i-m->first+1) return 0;
                    regions[key]=1;
                    put32(out,idx-1);
                    first=u32(s+8);
                    limit=p->size;
                    if(first>=limit) return 0;
                    if(s[m->stride-1]) {
                        const byte *a=s+m->stride;
                        unsigned ptr=u32(a+8),size=u32(a+4);
                        if(ptr && ptr!=p->line_base+6*k && ptr!=6*k) return 0;
                        if(size>limit-first) return 0;
                        if(size) limit=first+size;
                        put32(symtab+out_stride*idx+8,g->line);
                    }
                } else {
                    if(value<first || value>=limit) return 0;
                    put32(out,p->offset+value);
                }
                put16(out+4,line);
                g->line+=6;
            }
        }
    }
    return 1;
}

// Resolve auxiliary symbol table indices only after all modules are bound.
static int resolve_aliases(unsigned count) {
    byte *last_bf=0;
    for(unsigned j=0;j<count;j++) {
        Module *m=mods+j;
        for(unsigned i=0;i<m->count;) {
            const byte *s=m->raw+m->stride*i,*a=s+m->stride;
            unsigned src=i,idx=mapping[m->map_base+i],kind=s[m->stride-2],aux=s[m->stride-1];
            i+=1+aux;
            if(!idx || !aux) continue;
            byte *dest=symtab+out_stride*(idx-1),*d=dest+out_stride;
            if(function_mark(s,m->stride)=='b') {
                // Carry the .bf chain across input files. The physical
                // order of retained definitions is stable across links.
                unsigned next=u32(a+12);
                if(next && (next<i || next>=m->count || !mapping[m->map_base+next] ||
                   function_mark(m->raw+m->stride*next,m->stride)!='b')) return 0;
                if(last_bf) put32(last_bf+12,idx-1);
                put32(d+12,0);
                last_bf=d;
                continue;
            }
            if(function_symbol(s,m->stride)) {
                // Function-definition TagIndex and PointerToNextFunction.
                if(dest[out_stride-2]!=kind || !dest[out_stride-1] ||
                   parts[m->first+section_number(s,m->stride)-1].discarded) continue;
                if(u32(a+8) && !regions[m->map_base+src]) return 0;
                for(unsigned off=0;off<=12;off+=12) {
                    unsigned k=u32(a+off);
                    if(!k) continue;
                    if(k>=m->count || !mapping[m->map_base+k]) return 0;
                    if(machine==COFF_AMD64 && regions[m->map_base+src]) {
                        const byte *target=m->raw+m->stride*k;
                        if(off==0) {
                            if(function_mark(target,m->stride)!='b' ||
                               section_number(target,m->stride)!=section_number(s,m->stride)) return 0;
                        } else if(k<i || !function_symbol(target,m->stride)) return 0;
                    }
                    put32(d+off,mapping[m->map_base+k]-1);
                }
                continue;
            }
            if(kind!=105) continue;
            unsigned tag=mapping[m->map_base+u32(a)];
            if(!tag || tag==idx) return 0;
            if(dest[out_stride-2]==105) {
                if(weak_state[idx-1] && (u32(d)!=tag-1 || u32(d+4)!=u32(a+4))) return 0;
                put32(d,tag-1);
                weak_state[idx-1]=1;
            }
        }
    }
    // Detect cycles iteratively, caching undefined endpoints for strict links.
    for(unsigned i=0;i<nsym;i+=1+symtab[out_stride*i+out_stride-1]) {
        unsigned j=i;
        while(weak_state[j]==1) {
            weak_state[j]=2;
            j=u32(symtab+out_stride*(j+1));
        }
        if(weak_state[j]==2) return 0;
        byte *s=symtab+j*out_stride;
        byte state=weak_state[j]==4 || (s[out_stride-2]==2 &&
                   !section_number(s,out_stride) && !u32(s+8)) ? 4:3;
        weak_state[j]=state;
        j=i;
        while(weak_state[j]==2) {
            weak_state[j]=state;
            j=u32(symtab+out_stride*(j+1));
        }
    }
    return 1;
}

// A source index can be zero, but an auxiliary record cannot be a target.
// An output index can grow even when the linker coalesces external names.
static int merge_addrsig(unsigned header) {
    if(!addrsig) return 1;
    unsigned section=addrsig-groups,n=0;
    byte *out=result+addrsig->data;
    for(unsigned i=0;i<nparts;i++) {
        Part *p=parts+i;
        if(p->discarded || p->index!=section) continue;
        for(unsigned k=0;k<p->size;) {
            unsigned index=0,shift=0,b;
            do {
                if(k==p->size || shift>21) return 0;
                b=p->data[k++];
                index|=(b&127)<<shift;
                shift+=7;
            } while(b&128);
            if(index>=p->sym_count || !mapping[p->map_base+index]) return 0;
            index=mapping[p->map_base+index]-1;
            do {
                out[n++]=(index&127)|(index>=128?128:0);
                index>>=7;
            } while(index);
        }
    }
    addrsig->size=n;
    put32(result+header+40*section+16,n);
    for(unsigned i=0;i<nsym;) {
        byte *s=symtab+out_stride*i;
        if(section_number(s,out_stride)==section+1) put32(s+out_stride,n);
        i+=1+s[out_stride-1];
    }
    return 1;
}

static int link_objects(unsigned count) {
    symbol_mask=table_mask(nmap);
    part_mask=table_mask(nparts);
    mapping=workspace(4*nmap);
    weak_state=workspace(nmap);
    groups=workspace(nparts*sizeof *groups);
    buckets=workspace(4*(symbol_mask+1));
    comdats=workspace(4*(part_mask+1));
    by_name=workspace(4*(part_mask+1));
    if(!mapping || !weak_state || !groups || !buckets || !comdats || !by_name ||
       !select_parts(count) || !layout_parts()) return 0;
    if(nsecs>0xfeff) out_stride=20;
    int big=out_stride==20,missing=0;
    unsigned header=big?56:20;
    out_used=header+40*nsecs;
    if(big) {
        put16(result+2,65535); put16(result+4,2); put16(result+6,machine);
        copy_bytes(result+12,big_uuid,16);
        put32(result+44,nsecs);
    } else {
        put16(result,machine);
        put16(result+2,nsecs);
    }
    byte *stamp=result+(big?8:4);
    // Retain the latest contributing timestamp for a subsequent NEWEST link.
    for(unsigned i=0;i<nparts;i++)
        if(!parts[i].discarded && parts[i].stamp>u32(stamp)) put32(stamp,parts[i].stamp);
    for(unsigned i=0;i<nsecs;i++) {
        Section *g=groups+i;
        byte *h=result+header+40*i;
        if(g->size && !(g->flags&128)) {
            // At most one entry per input byte and three bytes per
            // output index (MAX_SYMS is 2^20).
            g->data=reserve_bytes(g==addrsig ? 3*g->size : g->size);
            if(!g->data) return 0;
        }
        if(g->rel_count) {
            unsigned overflow=g->rel_count>65535;
            g->rel=reserve_bytes(10*(g->rel_count+overflow));
            if(!g->rel) return 0;
            if(overflow) {
                g->flags|=RELOC_OVERFLOW;
                put32(result+g->rel,g->rel_count+1);
            }
        }
        put32(h+16,g->size);
        put32(h+20,g->data);
        put32(h+24,g->rel);
        put16(h+32,g->rel_count>65535 ? 65535 : g->rel_count);
        if(g->flags&RELOC_OVERFLOW) g->rel+=10;
        put32(h+36,g->flags);
    }
    for(unsigned i=0;i<nsecs;i++) {
        Section *g=groups+i;
        if(!g->line_count) continue;
        g->line=reserve_bytes(6*g->line_count);
        if(!g->line) return 0;
        byte *h=result+header+40*i;
        put32(h+28,g->line);
        put16(h+34,g->line_count);
    }
    // Reserve the upper bound before symbol resolution. Compact the string
    // table once the number of coalesced external references is known.
    put32(result+(big?48:8),out_used);
    symtab=result+out_used;
    if(!reserve_bytes(out_stride*nmap)) return 0;
    str_start=reserve_bytes(4);
    if(!str_start) return 0;
    for(unsigned i=0;i<nsecs;i++) {
        Section *g=groups+i;
        byte *h=result+header+40*i;
        if(g->name_len<=8) copy_bytes(h,(const byte *)g->name,g->name_len);
        else {
            unsigned off=add_string(g->name,g->name_len),n=0;
            if(!off || off>9999999) return 0;
            byte digits[8];
            while(off) { digits[n++]='0'+off%10; off/=10; }
            *h++='/';
            while(n) *h++=digits[--n];
        }
    }
    for(unsigned pass=DEFINITION;pass<=REFERENCE;pass++) {
        for(unsigned i=0;i<count;i++) {
            unsigned end=i+1==count ? nparts : mods[i+1].first;
            if(!add_symbols(mods+i,end-mods[i].first,pass)) return 0;
        }
    }
    if(!merge_lines(count) || !resolve_aliases(count) || !merge_addrsig(header)) return 0;
    unsigned owner=0;
    for(unsigned i=0;i<nparts;i++) {
        Part *part=parts+i;
        if(part->discarded) {
            if(part->selection==EXACT) {
                Part *winner=parts+part->discarded-1;
                for(unsigned k=0;k<part->nrel;k++) {
                    unsigned x=u32(part->rel+10*k+4),y=u32(winner->rel+10*k+4);
                    if(x>=part->sym_count || y>=winner->sym_count || !mapping[part->map_base+x] ||
                       mapping[part->map_base+x]!=mapping[winner->map_base+y]) return 0;
                }
            }
            continue;
        }
        Section *g=groups+part->index;
        if(g==addrsig) continue;
        if(part->data) copy_bytes(result+g->data+part->offset,part->data,part->size);
        for(unsigned k=0;k<part->nrel;k++) {
            const byte *r=part->rel+10*k;
            unsigned offset=u32(r),index=u32(r+4),type=u16(r+8);
            byte *dest=result+g->rel;
            g->rel+=10;
            if(!type || (machine==COFF_AMD64 && type==15)) {
                // ABSOLUTE is padding. PAIR carries a displacement, not a
                // symbol index, and follows SREL32 without rebasing.
                if(type==15 && (!k || u16(r-2)!=14)) return 0;
                copy_bytes(dest,r,10);
                continue;
            }
            unsigned width=machine==COFF_I386 ? i386_width(type) :
                           type>16 ? 0 : type==1 ? 8 : type==10 ? 2 : type==12 ? 1 : 4;
            if(!width || offset>part->size || width>part->size-offset) return 0;
            put32(dest,part->offset+offset);
            put16(dest+8,type);
            // GNU i386 absolute R_PCRLONG references have no symbol.
            if(machine==COFF_I386 && type==20 && index==~0u) {
                put32(dest+4,index);
                continue;
            }
            if(index>=part->sym_count || !mapping[part->map_base+index]) return 0;
            unsigned idx=mapping[part->map_base+index]-1;
            if(strict && weak_state[idx]==4) {
                if(!missing) print("Undefined symbols found, aborting\nUndefined:\n");
                unsigned len;
                const char *name=sym_name(symtab+idx*out_stride,&len);
                while(owner+1<count && mods[owner+1].first<=i) owner++;
                print_name(name,len); print(" referenced by "); print(mods[owner].path); print("\n");
                weak_state[idx]=5;
                missing=1;
            }
            put32(dest+4,idx);
        }
    }
    if(missing) return 0;
    put32(result+(big?52:12),nsym);
    put32(result+str_start,out_used-str_start);
    if(nsym<nmap) {
        copy_bytes(symtab+out_stride*nsym,result+str_start,out_used-str_start);
        out_used-=out_stride*(nmap-nsym);
    }
    if(verbose) {
        print(machine==COFF_I386?"i386 ":"AMD64 ");
        print(big?"BigObj: ":"COFF: "); print_num(nsecs); print(" sections, ");
        print_num(nsym); print(" symbol records, "); print_num(out_used); print(" bytes\n");
    }
    return 1;
}
// FAT paths on the boot volume are case-insensitive and may be root-relative.
static unsigned fold(unsigned c) {
    return c>='A' && c<='Z' ? c+32 : c;
}
static int normalize(const char *path,char *out) {
    static char cwd[4096];
    if(path[0]=='0' && path[1]==':') path+=2;
    unsigned n=0;
    if(*path!='/') {
        if(!*cwd && clink_cwd(cwd,sizeof cwd)<0) return 0;
        n=length(cwd);
        if(n && cwd[n-1]=='/') n--;
        copy_bytes((byte *)out,(const byte *)cwd,n);
    }
    while(*path) {
        if(*path=='/') { path++; continue; }
        const char *p=path;
        while(*path && *path!='/') path++;
        unsigned len=path-p;
        if(len==1 && *p=='.') continue;
        if(len==2 && p[0]=='.' && p[1]=='.') {
            if(!n) return 0;
            while(n && out[--n]!='/') {}
        } else {
            if(n+1+len>=4096) return 0;
            out[n++]='/';
            copy_bytes((byte *)out+n,(const byte *)p,len);
            n+=len;
        }
    }
    for(unsigned i=0;i<n;i++) out[i]=fold((byte)out[i]);
    out[n]=0;
    return n!=0;
}
static int same_path(const char *a,const char *b) {
    static char src[4096],dst[4096];
    return !normalize(a,src) || !normalize(b,dst) || same(src,dst);
}
// Keep snapshots at stable addresses through the final relocation pass.
// A thin archive's size field can predate a rebuild of the object.
static const byte *snapshot(const char *path,unsigned *size) {
    uint64_t info[5];
    if(clink_mutate(34,path,(long)info,sizeof info) || (info[0]&16) ||
       info[4]>INPUT-in_used) return 0;
    *size=info[4];
    byte *p=inputs+in_used;
    if(load_bounded(path,p,*size)!=*size) return 0;
    in_used+=*size;
    return p;
}
static int publish(const char *path) {
    if(clink_mutate(6,path,0,0)) return 0;
    for(unsigned pos=0;pos<out_used;) {
        unsigned n=out_used-pos;
        if(n>16384) n=16384;
        if(clink_mutate(7,result+pos,n,0)) goto failed;
        pos+=n;
    }
    if(!clink_mutate(8,0,0,0)) return 1;
failed:
    clink_mutate(9,0,0,0);
    return 0;
}
// Like ld's normal archive search, consume each library at its position
// on the command line. A new member can refer back to earlier members.
// Keep the list of external names in discovery order and grow it during
// the search. Each lookup uses a separate hash of the current directory.
enum { AR_HEADER=60, AR_MEMBERS=4096, MAX_MODULES=256 };
typedef struct {
    const char *name;
    unsigned len,value;
} Entry;
typedef struct {
    Entry *items;
    unsigned *slots,mask,count;
} Index;
typedef struct Member Member;
typedef struct {
    char path[4096];
    const byte *data;
    unsigned size,parsed;
    Member *proxies;
} ThinFile;
struct Member {
    const char *name;
    const byte *data;
    unsigned len,offset,size,selected;
    ThinFile *file;
    Member *next;
    const char *inner;
    unsigned inner_len,origin;
};
typedef struct {
    const byte *map,*second;
    unsigned count,map_size,second_size,width,bsd;
} Directory;
static Member *members;
static Index symbols,library;
static char (*labels)[4096];
static unsigned module_count,tracked;
static const char *dirs[2048];
static unsigned ndirs;

static int init_archives(void) {
    if(members) return 1;
    members=workspace(AR_MEMBERS*sizeof *members);
    labels=workspace(MAX_MODULES*sizeof *labels);
    symbols.mask=table_mask(MAX_SYMS);
    symbols.items=workspace(MAX_SYMS*sizeof(Entry));
    symbols.slots=workspace(4*(symbols.mask+1));
    library.items=workspace(MAX_SYMS*sizeof(Entry));
    library.slots=workspace(4*(symbols.mask+1));
    return members && labels && symbols.items && symbols.slots && library.items && library.slots;
}
static Entry *lookup(Index *idx,const char *name,unsigned len,int create) {
    name=external_name(name,&len);
    for(unsigned h=name_hash(name,len);;h++) {
        unsigned *slot=idx->slots+(h&idx->mask);
        if(!*slot) {
            if(!create || idx->count==MAX_SYMS) return 0;
            *slot=++idx->count;
            idx->items[*slot-1]=(Entry){name,len,0};
        }
        Entry *e=idx->items+*slot-1;
        if(e->len==len && equal_bytes(e->name,name,len)) return e;
    }
}
// An unused declaration alone must not pull a member into a partial
// link. Only ordinary external references with relocations create work.
// Reuse the per-object region bitmap after the layout has been checked.
static int track_modules(void) {
    while(tracked<module_count) {
        Module *m=mods+tracked++;
        unsigned end=tracked==module_count?nparts:mods[tracked].first;
        for(unsigned i=0;i<m->count;i++) regions[i]=0;
        for(unsigned i=m->first;i<end;i++) {
            const Part *p=parts+i;
            for(unsigned j=0;j<p->nrel;j++) {
                const byte *r=p->rel+10*j;
                unsigned type=u16(r+8),k=u32(r+4);
                if(!type || (machine==COFF_AMD64 && type==15) ||
                   (machine==COFF_I386 && type==20 && k==~0u)) continue;
                if(k>=m->count) return 0;
                regions[k]=1;
            }
        }
        for(unsigned i=0;i<m->count;) {
            const byte *s=m->raw+i*m->stride;
            unsigned aux=s[m->stride-1],len;
            if(aux>=m->count-i) return 0;
            if(s[m->stride-2]==2) {
                unsigned defined=section_number(s,m->stride) || u32(s+8);
                if(defined || regions[i]) {
                    const char *name=input_name(m,s,&len);
                    if(!name || !len) return 0;
                    Entry *e=lookup(&symbols,name,len,1);
                    if(!e) return 0;
                    if(defined) e->value=1;
                }
            }
            i+=1+aux;
        }
    }
    return 1;
}

static int decimal(const byte *p,unsigned size,unsigned *number) {
    unsigned i=0,v=0;
    while(i<size && p[i]>='0' && p[i]<='9') {
        if(v>INPUT/10) return 0;
        v=10*v+p[i++]-'0';
    }
    if(!i || v>INPUT) return 0;
    while(i<size) if(p[i++]!=' ') return 0;
    *number=v;
    return 1;
}
static unsigned be32(const byte *p) {
    return (unsigned)p[0]<<24 | p[1]<<16 | p[2]<<8 | p[3];
}
static unsigned directory_word(const byte *p,unsigned width,int little) {
    if(little) return width==8 && u32(p+4)?~0u:u32(p);
    if(width==8 && be32(p)) return ~0u;
    return be32(p+width-4);
}
static unsigned member_number(const Member *list,unsigned pos,unsigned count) {
    unsigned lo=0,hi=count;
    while(lo<hi) {
        unsigned mid=(lo+hi)/2;
        if(list[mid].offset<pos) lo=mid+1;
        else hi=mid;
    }
    return lo<count && list[lo].offset==pos?lo+1:0;
}
static void start_directory(unsigned n) {
    library.mask=table_mask(n);
    library.count=0;
    for(unsigned i=0;i<=library.mask;i++) library.slots[i]=0;
}
static int provide(const char *name,unsigned len,unsigned owner) {
    if(!owner || !name || !len || len>4095) return 0;
    Entry *e=lookup(&library,name,len,1);
    if(!e) return 0;
    if(!e->value) e->value=owner;
    return 1;
}
static int archive_error(const char *reason,const char *path,const Member *m,const Entry *need) {
    print("clink: "); print(reason); print(": "); print(path);
    if(m) {
        print("("); print_name(m->name,m->len);
        if(m->inner) { print("("); print_name(m->inner,m->inner_len); print(")"); }
        else if(m->origin) { print(":"); print_num(m->origin); }
        print(")");
    }
    if(need) { print(" for "); print_name(need->name,need->len); }
    print("\n");
    return 0;
}
// Build a transient directory without importing sections or counting
// dormant members against the link limits. Ignore non-object payloads
// and other architectures, but reject broken matching symbol tables.
static int scan_directory(const char *path,unsigned count,unsigned size) {
    // Each possible provider has at least one 18-byte COFF record.
    start_directory(size/18>MAX_SYMS?MAX_SYMS:size/18);
    for(unsigned j=0;j<count;j++) {
        Member *a=members+j;
        const byte *p=a->data;
        if(a->size<2) continue;
        unsigned cpu=u16(p);
        if(!cpu && a->size>=8 && u16(p+2)==65535 && u16(p+4)==2) cpu=u16(p+6);
        if((cpu!=COFF_AMD64 && (a->file || cpu!=COFF_I386)) || (machine && cpu!=machine)) continue;
        Module m;
        unsigned n=module_header(&m,p,a->size);
        if(!n) return archive_error("invalid archive member",path,a,0);
        for(unsigned i=0;i<m.count;) {
            const byte *s=m.raw+i*m.stride;
            unsigned aux=s[m.stride-1],sec=section_number(s,m.stride);
            if(aux>=m.count-i || (sec>n && sec<0xfffffffeu))
                return archive_error("invalid archive member",path,a,0);
            if(s[m.stride-2]==2 && sec!=0xfffffffeu && (sec || u32(s+8))) {
                unsigned len=0;
                const char *name=input_name(&m,s,&len);
                if(!provide(name,len,j+1)) return archive_error("invalid archive member",path,a,0);
            }
            i+=1+aux;
        }
    }
    return 1;
}
// BSD ranlib records are (string offset, member header offset) pairs in
// the writer's byte order. Each attempt starts with a clean directory.
static int bsd_directory(const byte *p,unsigned size,unsigned w,unsigned count,int little) {
    if(size<2*w) return 0;
    unsigned bytes=directory_word(p,w,little);
    if(bytes>size-2*w || bytes%(2*w) || bytes/(2*w)>MAX_SYMS) return 0;
    unsigned len=directory_word(p+w+bytes,w,little),space=size-2*w-bytes;
    const char *strings=(const char *)p+2*w+bytes;
    if(len>space || space-len>7 || (len && strings[len-1])) return 0;
    for(unsigned i=len;i<space;i++) if(strings[i]) return 0;
    start_directory(bytes/(2*w));
    for(unsigned i=0;i<bytes;i+=2*w) {
        unsigned at=directory_word(p+w+i,w,little);
        unsigned owner=member_number(members,directory_word(p+2*w+i,w,little),count);
        if(at>=len || (at && strings[at-1])) return 0;
        unsigned left=len-at;
        if(!provide(strings+at,bounded(strings+at,left>4096?4096:left),owner)) return 0;
    }
    return 1;
}
static int read_directory(const byte *p,unsigned size,unsigned width,unsigned count,
                          const byte *second,unsigned bytes) {
    if(size<width) return 0;
    unsigned n=directory_word(p,width,0);
    if(n>MAX_SYMS || n>(size-width)/width) return 0;
    start_directory(n);
    unsigned at=width*(n+1);
    for(unsigned i=0;i<n;i++) {
        unsigned owner=member_number(members,directory_word(p+width*(i+1),width,0),count);
        const char *name=(const char *)p+at;
        unsigned len=bounded(name,size-at);
        if(len==size-at || !provide(name,len,owner)) return 0;
        at+=len+1;
    }
    if(at!=size && (at+1!=size || p[at])) return 0;
    if(!second) return 1;
    // Windows .lib files have a second, little-endian linker member.
    // Validate its member offsets and one-based ordinal references too.
    if(bytes<8+4*count+2*n || u32(second)!=count || u32(second+4+4*count)!=n) return 0;
    for(unsigned i=0;i<count;i++)
        if(u32(second+4+4*i)!=members[i].offset) return 0;
    at=8+4*count+2*n;
    for(unsigned i=0;i<n;i++) {
        unsigned ordinal=u16(second+8+4*count+2*i);
        const char *name=(const char *)second+at;
        unsigned len=bounded(name,bytes-at);
        if(!ordinal || ordinal>count || !len || len>4095 || len==bytes-at) return 0;
        Entry *e=lookup(&library,name,len,0);
        if(!e || (library.count==n && e->value!=ordinal)) return 0;
        at+=len+1;
    }
    return at==bytes || (at+1==bytes && !second[at]);
}
static unsigned bsd_width(const char *name,unsigned n) {
    if(n>=7 && equal_bytes(name+n-7," SORTED",7)) n-=7;
    if(n==9 && equal_bytes(name,"__.SYMDEF",9)) return 4;
    if(n==12 && equal_bytes(name,"__.SYMDEF_64",12)) return 8;
    return 0;
}
// Regular members are labels only. GNU thin references may be absolute
// or climb to a sibling directory, subject to the volume root check.
static int member_name(const byte *s,unsigned n,int thin) {
    if(!n || n>255 || s[n-1]=='/') return 0;
    for(unsigned i=thin && s[0]=='/';i<n;) {
        unsigned begin=i;
        while(i<n && s[i]!='/') {
            if(s[i]<32 || s[i]==127 || s[i]=='\\' || s[i]==':') return 0;
            i++;
        }
        if(i==begin || s[i-1]==' ') return 0;
        if(s[i-1]=='.' && !(i<n && (i==begin+1 ||
           (thin && i==begin+2 && s[begin]=='.')))) return 0;
        i++;
    }
    return 1;
}
// Validate the entire // table, including unused entries. GNU records
// end in "/\n", Windows records in NUL. An alignment byte is never a
// valid record, even if the producer counted it in the section size.
static int long_names(const byte *data,unsigned *bytes,byte *end,int thin) {
    unsigned n=*bytes;
    *end='\n';
    for(unsigned i=0;i<n && data[i]!='\n';i++)
        if(!data[i]) { *end=0; break; }
    if(thin && !*end) return 0;
    for(unsigned i=0;i<n;) {
        if(i+1==n && (data[i]==*end || data[i]=='\n')) { *bytes=i; break; }
        unsigned start=i;
        while(i<n && data[i]!=*end) i++;
        if(i==n || i==start || (*end && data[i-1]!='/') ||
           !member_name(data+start,i-start-(*end!=0),thin)) return 0;
        i++;
    }
    return 1;
}
// One pass over the container, without opening external files or
// changing either symbol index. This also locates the true member
// boundaries for /nameOffset:headerOffset in an ordinary archive.
static int parse_archive(const char *path,const byte *file,unsigned size,int thin,
                         Member *list,Directory *dir) {
    const byte *map=0,*second=0,*longs=0;
    byte end=0;
    unsigned count=0,map_size=0,second_size=0,long_size=0,width=4,bsd=0;
    for(unsigned pos=8;pos<size;) {
        const byte *h=file+pos;
        unsigned bytes=0;
        if(size-pos<AR_HEADER || h[58]!=96 || h[59]!='\n') return 0;
        int proxy=thin && h[0]=='/' && h[1]>='0' && h[1]<='9';
        if(proxy) {
            // Only a header is present, with no data or padding.
            unsigned i=48;
            while(i<58 && h[i]>='0' && h[i]<='9') i++;
            if(i==48) return 0;
            while(i<58) if(h[i++]!=' ') return 0;
        } else if(!decimal(h+48,10,&bytes) || bytes+(bytes&1)>size-pos-AR_HEADER) return 0;
        const byte *data=h+AR_HEADER;
        if((bytes&1) && data[bytes]!='\n') return 0;
        unsigned len=16;
        while(len && h[len-1]==' ') len--;
        if(!len) return 0;
        if((len==1 && h[0]=='/') || (len==7 && equal_bytes((const char *)h,"/SYM64/",7))) {
            if(pos==8) {
                map=data; map_size=bytes;
                if(len==7) width=8;
            } else {
                if(thin || !map || bsd || width!=4 || second || longs || count || len!=1) return 0;
                second=data; second_size=bytes;
            }
        } else if(len==2 && h[0]=='/' && h[1]=='/') {
            if(longs || bsd || count) return 0;
            longs=data; long_size=bytes;
            if(!long_names(longs,&long_size,&end,thin))
                return archive_error("invalid archive name table",path,0,0);
        } else {
            if(count==AR_MEMBERS) return 0;
            if(thin && !proxy) return archive_error("invalid thin header",path,0,0);
            const char *name=(const char *)h;
            unsigned extra=0,origin=0;
            if(len>=3 && equal_bytes(name,"#1/",3)) {
                if(longs || (map && !bsd) || !decimal(h+3,len-3,&extra) ||
                   !extra || extra>bytes || extra>272) return 0;
                name=(const char *)data;
                len=extra;
                while(len && !name[len-1]) len--;
            } else if(h[0]=='/') {
                unsigned start,sep=1;
                while(sep<len && h[sep]>='0' && h[sep]<='9') sep++;
                if(sep<len && (!proxy || h[sep]!=':' ||
                   !decimal(h+sep+1,len-sep-1,&origin) || origin<8 || (origin&1)))
                    return archive_error("invalid archive member offset",path,0,0);
                if(!decimal(h+1,sep-1,&start) || start>=long_size ||
                   (start && longs[start-1]!=end))
                    return archive_error("invalid archive name offset",path,0,0);
                name=(const char *)longs+start;
                unsigned left=long_size-start;
                for(len=0;len<left && longs[start+len]!=end;len++) {}
                if(!len || len==left) return archive_error("invalid archive name offset",path,0,0);
                if(end) len--;
            } else if(h[len-1]=='/') len--;
            if(!member_name((const byte *)name,len,thin))
                return archive_error("invalid archive member name",path,0,0);
            unsigned word=h[0]=='/'?0:bsd_width(name,len);
            if(word) {
                if(pos!=8) return 0;
                bsd=1;
                width=word;
                map=data+extra;
                map_size=bytes-extra;
            } else list[count++]=(Member){.name=name,.data=proxy?0:data+extra,
                .len=len,.offset=pos,.size=bytes-extra,.origin=origin};
        }
        pos+=AR_HEADER+bytes+(bytes&1);
    }
    *dir=(Directory){map,second,count,map_size,second_size,width,bsd};
    return 1;
}

// Resolve and protect every external input, including dormant members.
// Intern paths per archive so repeated proxies share a single snapshot.
static ThinFile *thin_files;
static unsigned thin_slots[2*AR_MEMBERS];
static int bind_thin(const char *path,const char *out,unsigned count) {
    static char base[4096],dest[4096],ref[4096],key[4096];
    if(!normalize(path,base) || !normalize(out,dest)) return 0;
    if(!thin_files) thin_files=workspace(AR_MEMBERS*sizeof *thin_files);
    if(!thin_files) return 0;
    unsigned prefix=length(base),files=0;
    while(prefix && base[prefix-1]!='/') prefix--;
    for(unsigned i=0;i<2*AR_MEMBERS;i++) thin_slots[i]=0;
    for(unsigned i=0;i<count;i++) {
        Member *m=members+i;
        unsigned n=m->name[0]=='/'?0:prefix;
        if(n+m->len>=sizeof ref) return archive_error("thin member path too long",path,m,0);
        copy_bytes((byte *)ref,(const byte *)base,n);
        copy_bytes((byte *)ref+n,(const byte *)m->name,m->len);
        ref[n+m->len]=0;
        if(!normalize(ref,key) || same(key,base))
            return archive_error("invalid thin reference",path,m,0);
        if(same(key,dest)) return archive_error("would overwrite thin member",path,m,0);
        unsigned len=length(key);
        for(unsigned h=name_hash(key,len);;h++) {
            unsigned *slot=thin_slots+(h&(2*AR_MEMBERS-1));
            if(!*slot) {
                ThinFile *f=thin_files+files;
                *slot=++files;
                copy_bytes((byte *)f->path,(const byte *)key,len+1);
                f->data=0;
                f->parsed=0;
                f->proxies=0;
            }
            ThinFile *f=thin_files+*slot-1;
            if(!same(key,f->path)) continue;
            m->file=f;
            if(m->origin) { m->next=f->proxies; f->proxies=m; }
            break;
        }
    }
    return 1;
}

static int load_thin(const char *path,Member *m,const Entry *need) {
    static Member *inner;
    ThinFile *f=m->file;
    if(!f->data) f->data=snapshot(f->path,&f->size);
    if(!f->data) return archive_error("cannot read thin member",path,m,need);
    if(!m->origin) {
        m->data=f->data;
        m->size=f->size;
        if(m->size>=8 && (equal_bytes((const char *)m->data,"!<arch>\n",8) ||
                          equal_bytes((const char *)m->data,"!<thin>\n",8)))
            return archive_error("expected thin object",path,m,need);
        return 1;
    }
    if(!f->parsed) {
        Directory dir;
        if(!inner) inner=workspace(AR_MEMBERS*sizeof *inner);
        if(!inner || f->size<8 || !equal_bytes((const char *)f->data,"!<arch>\n",8) ||
           !parse_archive(f->path,f->data,f->size,0,inner,&dir))
            return archive_error("invalid thin container",path,m,need);
        // Only pointers into the immutable snapshot survive this pass.
        for(Member *p=f->proxies;p;p=p->next) {
            unsigned owner=member_number(inner,p->origin,dir.count);
            if(!owner) continue;
            Member *a=inner+owner-1;
            p->data=a->data; p->size=a->size;
            p->inner=a->name; p->inner_len=a->len;
        }
        f->parsed=1;
    }
    if(!m->data) return archive_error("invalid thin member offset",path,m,need);
    return 1;
}

static int read_archive(const char *path,const byte *file,unsigned size,int thin,const char *out) {
    Directory d;
    if(!init_archives() || !track_modules() ||
       !parse_archive(path,file,size,thin,members,&d)) return 0;
    if(thin && ((machine && machine!=COFF_AMD64) || !bind_thin(path,out,d.count))) return 0;
    if(!d.map) {
        if(thin) {
            unsigned before=in_used;
            for(unsigned i=0;i<d.count;i++) if(!load_thin(path,members+i,0)) return 0;
            // Bound the transient index by actual object bytes, not by
            // the much smaller table of proxy headers.
            size=in_used-before;
        }
        if(!scan_directory(path,d.count,size)) return 0;
    } else if(d.bsd) {
        if(!bsd_directory(d.map,d.map_size,d.width,d.count,1) &&
           !bsd_directory(d.map,d.map_size,d.width,d.count,0))
            return archive_error("invalid archive index",path,0,0);
    } else if(!read_directory(d.map,d.map_size,d.width,d.count,d.second,d.second_size))
        return archive_error("invalid archive index",path,0,0);
    for(unsigned i=0;i<symbols.count;i++) {
        Entry *need=symbols.items+i;
        if(need->value) continue;
        Entry *key=lookup(&library,need->name,need->len,0);
        if(!key) continue;
        Member *m=members+key->value-1;
        unsigned n=length(path);
        if(m->selected) return archive_error("stale archive index",path,m,need);
        if(thin && !load_thin(path,m,need)) return 0;
        if(module_count==MAX_MODULES || n+m->len+3+(m->inner?m->inner_len+2:0)>4096) return 0;
        m->selected=1;
        char *label=labels[module_count];
        copy_bytes((byte *)label,(const byte *)path,n);
        label[n++]='(';
        copy_bytes((byte *)label+n,(const byte *)m->name,m->len);
        n+=m->len;
        if(m->inner) {
            label[n++]='(';
            copy_bytes((byte *)label+n,(const byte *)m->inner,m->inner_len);
            n+=m->inner_len;
            label[n++]=')';
        }
        label[n++]=')';
        label[n]=0;
        if(!read_module(mods+module_count,label,m->data,m->size))
            return archive_error("invalid archive member",path,m,need);
        module_count++;
        if(!track_modules()) return archive_error("invalid archive member",path,m,need);
        if(!need->value) return archive_error("stale archive index",path,m,need);
        if(verbose) { print("Extract "); print(label); print("\n"); }
    }
    return 1;
}

static const char *find_library(const char *arg) {
    static char path[4096];
    int exact=*arg==':';
    if(exact) arg++;
    unsigned len=length(arg);
    if(!len) return 0;
    for(unsigned i=0;i<len;i++) if(arg[i]=='/' || arg[i]=='\\' || arg[i]==':') return 0;
    for(unsigned i=0;i<=ndirs;i++) {
        const char *dir=i==ndirs?"":dirs[i];
        unsigned n=length(dir);
        if(n+len+(exact?2:7)>sizeof path) continue;
        copy_bytes((byte *)path,(const byte *)dir,n);
        if(n && dir[n-1]!='/') path[n++]='/';
        if(!exact) { copy_bytes((byte *)path+n,(const byte *)"lib",3); n+=3; }
        copy_bytes((byte *)path+n,(const byte *)arg,len);
        n+=len;
        if(!exact) { path[n++]='.'; path[n++]='a'; }
        path[n]=0;
        uint64_t info[5];
        if(!clink_mutate(34,path,(long)info,sizeof info) && !(info[0]&16)) return path;
    }
    return 0;
}
static int read_input(const char *path,int archive_only,const char *out) {
    unsigned size;
    const byte *p=snapshot(path,&size);
    if(!p || size<8) return 0;
    if(equal_bytes((const char *)p,"!<arch>\n",8)) return read_archive(path,p,size,0,out);
    if(equal_bytes((const char *)p,"!<thin>\n",8)) return read_archive(path,p,size,1,out);
    if(archive_only || module_count==MAX_MODULES ||
       !read_module(mods+module_count,path,p,size)) return 0;
    module_count++;
    if(verbose) { print("Read "); print(path); print("\n"); }
    return 1;
}

static int usage(void) {
    print("Usage: clink [-o output.obj] [-v|--verbose] [--no-undefined] file.obj ...\n"
          "Link i386 or AMD64 COFF and BigObj inputs for one machine.\n"
          "Search GNU, BSD and Windows archives in command order.\n"
          "GNU thin archives can refer to external AMD64 objects.\n"
          "-L dir  -lname (libname.a)  -l:filename (exact library name)\n"
          "--no-undefined diagnoses unresolved relocations before writing.\n"
          "Default output: a.out.obj\n");
    return 0;
}
int tool_main(const char *args) {
    static byte library_arg[2048];
    int argc=split_args(args),end=0;
    unsigned count=0;
    const char *out=0;
    if(argc<0) return 1;
    for(int i=0;i<argc;i++) {
        const char *arg=paths[i];
        if(end) { paths[count++]=paths[i]; continue; }
        if(same(arg,"--")) { end=1; continue; }
        if(same(arg,"--no-undefined")) { strict=1; continue; }
        if(same(arg,"-h") || same(arg,"-help") || same(arg,"--help")) return usage();
        if(arg[0]=='-' && (arg[1]=='l' || arg[1]=='L')) {
            char *value=paths[i]+2;
            if(!*value) {
                if(++i==argc) return 1;
                value=paths[i];
            }
            if(arg[1]=='L') dirs[ndirs++]=value;
            else { library_arg[count]=1; paths[count++]=value; }
            continue;
        }
        if(same(arg,"-v") || same(arg,"-verbose") || same(arg,"--verbose")) verbose=1;
        else if(same(arg,"-o")) {
            if(++i==argc || out) return 1;
            out=paths[i];
        } else paths[count++]=paths[i];
    }
    if(!count) return usage();
    if(!out) out="a.out.obj";
    inputs=workspace(INPUT);
    result=workspace(OUTPUT);
    regions=workspace(INPUT/8);
    parts=workspace(MAX_PARTS*sizeof *parts);
    if(!inputs || !result || !regions || !parts) { print("clink: out of memory\n"); return 1; }
    for(unsigned i=0;i<count;i++) {
        const char *path=library_arg[i]?find_library(paths[i]):paths[i];
        if(!path || same_path(out,path) || !read_input(path,library_arg[i],out)) {
            print("clink: invalid input or output conflict: "); print(paths[i]); print("\n");
            return 1;
        }
    }
    if(!module_count || !link_objects(module_count)) { print("clink: cannot merge objects\n"); return 1; }
    if(!publish(out)) { print("clink: write failed\n"); return 1; }
    if(verbose) { print("Wrote "); print(out); print("\n"); }
    return 0;
}
