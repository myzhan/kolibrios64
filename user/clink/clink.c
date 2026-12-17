// SPDX-License-Identifier: GPL-3.0-or-later
// Relocatable AMD64 COFF linker, after programs/develop/clink.
#include "coff-tools.h"
enum { INPUT=768*1024, OUTPUT=768*1024, MAX_PARTS=1024, MAX_SECS=256,
       MAX_SYMS=16384, HASH=8192 };
static byte inputs[INPUT],result[OUTPUT];
static unsigned in_used,out_used,nparts,nsecs,nsym,nmap,str_start;
static unsigned mapping[MAX_SYMS],buckets[HASH];
typedef struct {
    unsigned size,flags,data,rel,rel_count;
    const char *name;
    unsigned name_len;
} Section;
typedef struct {
    const byte *data,*rel;
    const char *name,*key;
    unsigned name_len,key_len,flags,selection,parent,discarded,stamp;
    unsigned size,index,offset,nrel,map_base,sym_count;
} Part;
typedef struct {
    const byte *raw,*strings;
    unsigned count,first,map_base,str_size;
} Module;
static Section groups[MAX_SECS];
static Part parts[MAX_PARTS];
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
static int read_module(Module *m,const char *path) {
    byte *p=inputs+in_used;
    long loaded=load_bounded(path,p,INPUT-in_used);
    if(loaded<20) return 0;
    unsigned size=loaded;
    if(u16(p)!=0x8664 || u16(p+16)) return 0;
    in_used+=size;
    unsigned n=u16(p+2),sym=u32(p+8),count=u32(p+12);
    if(!n || n>MAX_PARTS-nparts || 20+40*n>size || count>MAX_SYMS-nmap) return 0;
    if(sym && (sym<20+40*n || sym+18ull*count+4>size)) return 0;
    if(!sym && count) return 0;
    m->raw=p+sym;
    m->count=count;
    m->strings=m->raw+18*count;
    m->str_size=sym ? u32(m->strings) : 0;
    if(sym && (m->str_size<4 || m->str_size>size-(m->strings-p))) return 0;
    m->map_base=nmap;
    m->first=nparts;
    nmap+=count;
    for(unsigned i=0;i<n;i++) {
        const byte *h=p+20+40*i;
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
        if(a==15 || u16(h+34)) return 0;
        Part *part=parts+nparts++;
        part->name=name;
        part->name_len=len;
        part->flags=flags&~RELOC_OVERFLOW;
        part->stamp=u32(p+4);
        unsigned data=u32(h+20),rel,bytes=u32(h+16),nr;
        if(bytes && !(flags&128) && (data<20+40*n || (uint64_t)data+bytes>size)) return 0;
        if(!relocation_table(p,size,h,20+40*n,&rel,&nr) || (nr && (flags&128))) return 0;
        part->size=bytes;
        part->data=bytes && !(flags&128) ? p+data : 0;
        part->rel=nr ? p+rel : 0;
        part->nrel=nr;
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
// Section-definition auxiliaries specify the policy. The first external
// definition in a non-associative COMDAT supplies its key.
static int collect_keys(Module *m,unsigned n) {
    for(unsigned i=0;i<m->count;) {
        const byte *s=m->raw+18*i;
        unsigned aux=s[17],sec=u16(s+12);
        if(aux>=m->count-i) return 0;
        i+=1+aux;
        if(!sec || sec>n) continue;
        Part *part=parts+m->first+sec-1;
        if(!(part->flags&COMDAT)) continue;
        if(s[16]==3 && aux==1 && s[32]) {
            if(part->selection || s[32]>NEWEST) return 0;
            part->selection=s[32];
            if(part->selection==ASSOCIATIVE) {
                unsigned parent=u16(s+30);
                if(!parent || parent>n || parent==sec) return 0;
                part->parent=m->first+parent-1;
            }
        } else if(s[16]==2 && !part->key) {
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
        for(unsigned j=0;j<i;j++) {
            Part *q=parts+j;
            if(q->discarded || q->selection==ASSOCIATIVE || q->key_len!=p->key_len ||
               !equal_bytes(p->key,q->key,p->key_len)) continue;
            if(q->selection!=p->selection || p->selection==UNIQUE) return 0;
            if(p->selection==SAME_SIZE && p->size!=q->size) return 0;
            if(p->selection==EXACT && !same_contents(p,q)) return 0;
            if((p->selection==LARGEST && p->size>q->size) ||
               (p->selection==NEWEST && p->stamp>q->stamp)) q->discarded=i+1;
            else p->discarded=j+1;
            break;
        }
    }
    for(unsigned i=0;i<nparts;i++) {
        Part *p=parts+i,*root=p;
        for(unsigned depth=0;root->selection==ASSOCIATIVE;depth++) {
            if(depth>=nparts) return 0;
            root=parts+root->parent;
            if(!(root->flags&COMDAT)) return 0;
        }
        if(root!=p) p->discarded=root->discarded;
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
        unsigned j=0;
        if(flags&COMDAT) j=nsecs;
        else while(j<nsecs && ((groups[j].flags&COMDAT) ||
                 groups[j].name_len!=part->name_len ||
                 !equal_bytes(groups[j].name,part->name,part->name_len))) j++;
        if(j==MAX_SECS) return 0;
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
        part->offset=(g->size+alignment-1)&~(alignment-1);
        if(part->offset>0x7fffffffu || part->size>0x7fffffffu-part->offset) return 0;
        g->size=part->offset+part->size;
        g->rel_count+=part->nrel;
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
// Allocate definitions before aliases and undefined references. A strong
// definition occupies one record, a weak external needs two. Deciding the
// winner first keeps all subsequent symbol and relocation indices stable.
enum { DEFINITION, WEAK, REFERENCE };
static int add_symbols(Module *m,unsigned section_count,unsigned pass) {
    for(unsigned i=0;i<m->count;) {
        const byte *s=m->raw+18*i;
        unsigned aux=s[17],sec=u16(s+12),value=u32(s+8),len;
        if(aux>=m->count-i || (sec>section_count && sec<0xfffe)) return 0;
        int weak=s[16]==105,external=weak || s[16]==2;
        if(weak) {
            if(aux!=1 || sec || value || u32(s+18)>=m->count ||
               !u32(s+22) || u32(s+22)>3) return 0;
        } else if(aux && s[16]!=103 && !(s[16]==3 && aux==1 && sec && sec<=section_count))
            return 0;
        int dropped=sec && sec<=section_count && parts[m->first+sec-1].discarded;
        if(dropped && !external) { i+=aux+1; continue; }
        if(dropped) sec=value=0;
        unsigned phase=weak ? WEAK : external && !sec && !value ? REFERENCE : DEFINITION;
        if(pass!=phase) { i+=aux+1; continue; }
        const char *name=input_name(m,s,&len);
        if(!name || !len) return 0;
        if(len==8 && equal_bytes(name,"_EXPORTS",8)) { name++; len--; }
        unsigned idx=nsym;
        if(external) {
            unsigned hash=0;
            for(unsigned k=0;k<len;k++) hash=hash*31+(byte)name[k];
            unsigned tries=0;
            for(;;hash++) {
                unsigned *slot=&buckets[hash%HASH];
                if(!*slot) { *slot=idx+1; break; }
                unsigned n;
                const char *old=sym_name(symtab+18*(*slot-1),&n);
                if(n==len && equal_bytes(name,old,n)) { idx=*slot-1; break; }
                if(++tries==HASH) return 0;
            }
        }
        mapping[m->map_base+i]=idx+1;
        i+=aux+1;
        byte *dest=symtab+18*idx;
        if(idx!=nsym) {
            if(weak) continue;
            if(!sec) {
                if(!u16(dest+12) && value>u32(dest+8)) put32(dest+8,value);
                continue;
            }
            if(u16(dest+12)) { print("clink: duplicate external definition\n"); return 0; }
        } else nsym+=1+aux;
        copy_bytes(dest,s,18*(1+aux));
        if(dropped) { put16(dest+12,0); put32(dest+8,0); }
        if(len<=8) {
            for(unsigned k=0;k<8;k++) dest[k]=k<len?name[k]:0;
        } else {
            unsigned offset=add_string(name,len);
            if(!offset) return 0;
            put32(dest+4,offset);
        }
        if(sec && sec<=section_count) {
            Part *part=parts+m->first+sec-1;
            if(value>part->size) return 0;
            put16(dest+12,part->index+1);
            put32(dest+8,value+part->offset);
            if(aux && s[16]==3) {
                Section *g=groups+part->index;
                put32(dest+18,g->size);
                put16(dest+22,g->rel_count>65535 ? 65535 : g->rel_count);
                if(!part->selection) put32(dest+26,0);
                unsigned parent=part->selection==ASSOCIATIVE ? parts[part->parent].index : part->index;
                put16(dest+30,parent+1);
            }
        }
    }
    return 1;
}

// Resolve TagIndex only after all inputs have an output mapping. The
// fallback may appear later in the input, or be defined in another object.
static byte weak_state[MAX_SYMS];
static int resolve_aliases(unsigned count) {
    for(unsigned j=0;j<count;j++) {
        Module *m=mods+j;
        for(unsigned i=0;i<m->count;) {
            const byte *s=m->raw+18*i;
            if(s[16]==105) {
                unsigned idx=mapping[m->map_base+i]-1;
                unsigned tag=mapping[m->map_base+u32(s+18)];
                if(!tag || tag==idx+1) return 0;
                byte *dest=symtab+18*idx;
                if(dest[16]==105) {
                    if(weak_state[idx] && (u32(dest+18)!=tag-1 || u32(dest+22)!=u32(s+22)))
                        return 0;
                    put32(dest+18,tag-1);
                    weak_state[idx]=1;
                }
            }
            i+=1+s[17];
        }
    }
    // Iterative three-colour traversal bounds stack use on long alias chains.
    for(unsigned i=0;i<nsym;i++) {
        unsigned j=i;
        while(weak_state[j]==1) {
            weak_state[j]=2;
            j=u32(symtab+18*j+18);
        }
        if(weak_state[j]==2) return 0;
        j=i;
        while(weak_state[j]==2) {
            weak_state[j]=3;
            j=u32(symtab+18*j+18);
        }
    }
    return 1;
}

static int link_objects(unsigned count) {
    if(!select_parts(count) || !layout_parts()) return 0;
    out_used=20+40*nsecs;
    put16(result,0x8664);
    put16(result+2,nsecs);
    // Retain the latest contributing timestamp for a subsequent NEWEST link.
    for(unsigned i=0;i<nparts;i++)
        if(!parts[i].discarded && parts[i].stamp>u32(result+4)) put32(result+4,parts[i].stamp);
    for(unsigned i=0;i<nsecs;i++) {
        Section *g=groups+i;
        byte *h=result+20+40*i;
        if(g->size && !(g->flags&128)) {
            g->data=reserve_bytes(g->size);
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
    // Reserve the upper bound before symbol resolution. Compact the string
    // table once the number of coalesced external references is known.
    put32(result+8,out_used);
    symtab=result+out_used;
    if(!reserve_bytes(18*nmap)) return 0;
    str_start=reserve_bytes(4);
    if(!str_start) return 0;
    for(unsigned i=0;i<nsecs;i++) {
        Section *g=groups+i;
        byte *h=result+20+40*i;
        if(g->name_len<=8) copy_bytes(h,(const byte *)g->name,g->name_len);
        else {
            unsigned off=add_string(g->name,g->name_len),n=0;
            if(!off) return 0;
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
    if(!resolve_aliases(count)) return 0;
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
        if(part->data) copy_bytes(result+g->data+part->offset,part->data,part->size);
        for(unsigned k=0;k<part->nrel;k++) {
            const byte *r=part->rel+10*k;
            unsigned offset=u32(r),index=u32(r+4),type=u16(r+8);
            unsigned width=type==1 ? 8 : type==10 ? 2 : type==12 ? 1 : 4;
            if(!type || type>12 || offset>part->size || width>part->size-offset ||
               index>=part->sym_count || !mapping[part->map_base+index]) return 0;
            byte *dest=result+g->rel;
            put32(dest,part->offset+offset);
            put32(dest+4,mapping[part->map_base+index]-1);
            put16(dest+8,type);
            g->rel+=10;
        }
    }
    put32(result+12,nsym);
    put32(result+str_start,out_used-str_start);
    if(nsym<nmap) {
        copy_bytes(symtab+18*nsym,result+str_start,out_used-str_start);
        out_used-=18*(nmap-nsym);
    }
    return 1;
}
// FAT paths on the boot volume are case-insensitive and may be root-relative.
static unsigned fold(unsigned c) {
    return c>='A' && c<='Z' ? c+32 : c;
}
static int same_path(const char *a,const char *b) {
    while(*a=='/') a++;
    while(*b=='/') b++;
    while(*a && fold((byte)*a)==fold((byte)*b)) { a++; b++; }
    return !*a && !*b;
}
static int usage(void) {
    print("Usage: clink [-o output.obj] [-v|--verbose] file.obj ...\n"
          "Link AMD64 COFF objects into one relocatable object.\n"
          "Default output: a.out.obj\n");
    return 0;
}
int tool_main(const char *args) {
    int argc=split_args(args),verbose=0;
    unsigned count=0;
    const char *out=0;
    if(argc<0) return 1;
    for(int i=0;i<argc;i++) {
        const char *arg=paths[i];
        if(same(arg,"-h") || same(arg,"-help") || same(arg,"--help")) return usage();
        if(same(arg,"-v") || same(arg,"-verbose") || same(arg,"--verbose")) verbose=1;
        else if(same(arg,"-o")) {
            if(++i==argc || out) return 1;
            out=paths[i];
        } else paths[count++]=paths[i];
    }
    if(!count) return usage();
    if(!out) out="a.out.obj";
    if(count>256) return 1;
    for(unsigned i=0;i<count;i++) {
        if(same_path(out,paths[i]) || !read_module(mods+i,paths[i])) {
            print("clink: invalid input or output conflict: "); print(paths[i]); print("\n");
            return 1;
        }
        if(verbose) { print("Read "); print(paths[i]); print("\n"); }
    }
    if(!link_objects(count)) { print("clink: cannot merge objects\n"); return 1; }
    if(save_output(out,(const char *)result,out_used)<0) { print("clink: write failed\n"); return 1; }
    if(verbose) { print("Wrote "); print(out); print("\n"); }
    return 0;
}
