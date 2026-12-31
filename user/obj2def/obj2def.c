// SPDX-License-Identifier: GPL-3.0-or-later
// Port of programs/develop/obj2def/main.c. Treat object code as data.
// Resolve the pointers in EXPORTS, never execute the object or flatten
// the object symbol table into a list of public names.
#include "coff-tools.h"

enum { LIMIT=64*1024*1024, EXPLICIT=0x80000000u };
enum { PROGBITS=1, SYMTAB=2, STRTAB=3, RELA=4, NOBITS=8, REL=9, SYMTAB_SHNDX=18 };
enum { LORESERVE=0xff00, ABS=0xfff1, COMMON=0xfff2, XINDEX=0xffff };
typedef struct { long address; uint64_t size; } Loaded;
extern Loaded object_load(const char *);
extern long object_reserve(unsigned);
extern void object_free(long);
extern long lib_open(const char *);
extern long lib_name(long,unsigned,char *);
extern void lib_close(long);

static char *output,destination[4096];
static unsigned used;
static int append(const char *s) {
    while(*s) {
        if(used==LIMIT) return 0;
        output[used++]=*s++;
    }
    return 1;
}
static int matches(const char *s,const char *upper) {
    while(*s && *upper) {
        byte c=(byte)*s++;
        if(c>='a' && c<='z') c-=32;
        if(c!=*upper++) return 0;
    }
    return !*s && !*upper;
}

// Preserve literal names and aliases in table order. KTCC's DEF lexer
// interprets a bare @ as an ordinal, = as an alias, and ; as a comment.
static int emit_name(const char *s,unsigned available) {
    int quote=0;
    unsigned i=0;
    for(;i<available && s[i];i++) {
        byte c=s[i];
        if(c<32 || c==127 || c=='"') return 0;
        if(!(c>='A' && c<='Z') && !(c>='a' && c<='z') && !(c>='0' && c<='9') &&
           c!='_' && c!='.' && c!='$' && c!='?' && c!='-') quote=1;
    }
    if(!i || i==available) return 0;
    if(matches(s,"LIBRARY") || matches(s,"EXPORTS")) quote=1;
    return (!quote || append("\"")) && append(s) && append(quote?"\"\n":"\n");
}
static int header(const char *name) {
    int quote=0;
    if(!*name) return 0;
    for(const char *p=name;*p;p++) {
        if((byte)*p<32 || *p==127 || *p=='"') return 0;
        if(*p==';') quote=1;
    }
    return append("LIBRARY ") && (!quote || append("\"")) && append(name) &&
           append(quote?"\"\n\nEXPORTS\n":"\n\nEXPORTS\n");
}
static int native_exports(const char *path) {
    long handle=lib_open(path);
    if(handle<0) return 0;
    char name[64];
    unsigned start=used;
    long n;
    for(unsigned i=0;;i++) {
        n=lib_name(handle,i,name);
        if(n<0 || (n && !emit_name(name,sizeof name))) break;
    }
    lib_close(handle);
    return n==-3 && used>start; // ENOENT marks the end of ordinals
}

static uint64_t u64(const byte *p) { return u32(p) | (uint64_t)u32(p+4)<<32; }
static const byte *object,*symbols,*section_headers,*section_indices,*rows;
static unsigned file_size,sections,count,width,slots,table_bytes;
static byte *primary;
static unsigned *refs;

static int fits(uint64_t pos,uint64_t n) {
    return pos<=file_size && n<=file_size-pos;
}
static int is_table(const byte *name,unsigned n) {
    if(n && *name=='_') { name++; n--; }
    if(n<7 || (n>7 && name[7])) return 0;
    for(unsigned i=0;i<7;i++) if(name[i]!="EXPORTS"[i]) return 0;
    return 1;
}

// One offset per pointer-sized cell. Zero means no relocation. Allocate
// a fresh, zero-filled virtual range for each table, touching only those
// pages that actually contain references. Reject conflicting relocations
// on the rows we read, ignoring unrelated data after the terminator.
static int begin_table(const byte *data,unsigned bytes,unsigned ptr_size) {
    width=ptr_size;
    table_bytes=bytes;
    slots=bytes/width;
    if(slots<3) return 0;
    long p=object_reserve(slots*sizeof(unsigned));
    if(p<=0) return 0;
    refs=(unsigned *)p;
    rows=data;
    return 1;
}
static void reference(unsigned ref,uint64_t offset,unsigned start,int valid) {
    if(offset<start || offset-start>=slots*width) return;
    unsigned delta=offset-start,k=delta/width;
    if(!valid || delta%width || refs[k]) refs[k]=~0u;
    else refs[k]=ref;
}

// Standard COFF uses 18-byte symbols. BigObj widens the section
// number, moving the storage class and auxiliary count two bytes later.
static unsigned coff_stride,coff_head;
static unsigned coff_index(const byte *sym) {
    return coff_stride==20?u32(sym+12):u16(sym+12);
}
static const byte *coff_section(const byte *sym) {
    unsigned index=coff_index(sym);
    if(!index || index>sections) return 0;
    const byte *sec=section_headers+40*(index-1);
    unsigned offset=u32(sec+20);
    if(offset<coff_head || !fits(offset,u32(sec+16))) return 0;
    return sec;
}

// Prevent data, line records, relocations and symbol/string tables from
// aliasing each other. One bit per byte bounds work for overlapping inputs.
static int claim(byte *map,unsigned pos,unsigned n) {
    if(!n) return 1;
    if(!fits(pos,n)) return 0;
    while(n) {
        unsigned bits=8-(pos&7);
        if(bits>n) bits=n;
        byte mask=((1u<<bits)-1)<<(pos&7);
        if(map[pos/8]&mask) return 0;
        map[pos/8]|=mask;
        pos+=bits;
        n-=bits;
    }
    return 1;
}

static int big_layout(byte *map,unsigned start,unsigned span,int i386) {
    if(!claim(map,0,coff_head) || !claim(map,start,span)) return 0;
    for(unsigned i=0;i<sections;i++) {
        const byte *s=section_headers+40*i;
        unsigned flags=u32(s+36),bytes=u32(s+16),raw=u32(s+20),rel,nr;
        if(!raw && bytes && !(flags&128)) return 0;
        if(raw && !claim(map,raw,bytes)) return 0;
        if(!relocation_table(object,file_size,s,coff_head,&rel,&nr)) return 0;
        unsigned marker=!!(flags&RELOC_OVERFLOW);
        if(!claim(map,rel-marker*10,(nr+marker)*10)) return 0;
        for(unsigned j=0;j<nr;j++) {
            const byte *r=object+rel+10*j;
            unsigned index=u32(r+4),type=u16(r+8);
            if(!type) continue; // ABSOLUTE is padding.
            if(!i386 && type==15) { // AMD64 PAIR follows SREL32 and has no symbol.
                if(!j || u16(r-2)!=14) return 0;
                continue;
            }
            unsigned width=i386 ? i386_width(type) :
                           type>16 ? 0 : type==1 ? 8 : type==10 ? 2 : type==12 ? 1 : 4;
            if(!width || (uint64_t)u32(r)+width>bytes) return 0;
            if(i386 && type==20 && index==~0u) continue; // Absolute R_PCRLONG
            if(index>=count || !primary[index]) return 0;
        }
        if(!claim(map,u32(s+28),6*u16(s+34))) return 0;
    }
    return 1;
}

static int coff_table(void) {
    static const byte uuid[]={0xc7,0xa1,0xba,0xd1,0xee,0xba,0xa9,0x4b,
                              0xaf,0x20,0xfa,0xf6,0x6a,0xa4,0xdc,0xb8};
    if(file_size<20) return 0;
    int big=u32(object)==0xffff0000u;
    unsigned machine,header,start;
    if(big) {
        // Version zero uses the same signature for short import records.
        if(file_size<56 || u16(object+4)!=2) return 0;
        for(unsigned i=0;i<sizeof uuid;i++) if(object[12+i]!=uuid[i]) return 0;
        if(u32(object+28) || u32(object+32) || u32(object+36) || u32(object+40)) return 0;
        machine=u16(object+6);
        header=56;
        coff_stride=20;
        sections=u32(object+44);
        start=u32(object+48);
        count=u32(object+52);
    } else {
        machine=u16(object);
        if(u16(object+16)) return 0;
        header=20;
        coff_stride=18;
        sections=u16(object+2);
        start=u32(object+8);
        count=u32(object+12);
    }
    if(machine!=COFF_I386 && machine!=COFF_AMD64) return 0;
    if(!sections || sections>(file_size-header)/40) return 0;
    section_headers=object+header;
    coff_head=header+40*sections;
    if(start<coff_head || count>LIMIT/coff_stride || !fits(start,coff_stride*count+4)) return 0;
    symbols=object+start;
    const byte *strings=symbols+coff_stride*count,*table=0;
    unsigned bytes=u32(strings);
    if(bytes<4 || !fits(start+coff_stride*count,bytes) || (bytes>4 && strings[bytes-1])) return 0;
    for(unsigned i=0;i<count;) {
        const byte *sym=symbols+coff_stride*i,*name=sym;
        unsigned n=8,aux=sym[coff_stride-1],index=coff_index(sym);
        if(aux>=count-i || (big && index>sections && index<0xfffffffeu)) return 0;
        if(big && aux==1 && sym[18]==3 && sym[34]==5) {
            // Associative COMDAT stores the high half after Selection.
            unsigned parent=u16(sym+32)|(u16(sym+36)<<16);
            if(!parent || parent>sections || parent==index) return 0;
        }
        primary[i++]=1;
        while(aux--) primary[i++]=0;
        if(!u32(sym)) {
            unsigned off=u32(sym+4);
            if(off<4 || off>=bytes || !strings[off]) return 0;
            name=strings+off;
            n=bytes-off;
        }
        if(index && is_table(name,n)) {
            if(table) return 0;
            table=sym;
        }
    }
    if(!table) return 0;
    if(big) {
        long p=object_reserve((file_size+7)/8);
        if(p<=0) return 0;
        int ok=big_layout((byte *)p,start,coff_stride*count+bytes,machine==COFF_I386);
        object_free(p);
        if(!ok) return 0;
    }
    const byte *sec=coff_section(table);
    if(!sec) return 0;
    unsigned pos=u32(table+8),len=u32(sec+16),rel,nr;
    if(pos>=len || !relocation_table(object,file_size,sec,coff_head,&rel,&nr)) return 0;
    if(!begin_table(object+u32(sec+20)+pos,len-pos,machine==COFF_I386?4:8)) return 0;
    for(unsigned i=0;i<nr;i++) {
        const byte *r=object+rel+i*10;
        unsigned index=u32(r+4);
        // IMAGE_REL_I386_DIR32 or IMAGE_REL_AMD64_ADDR64.
        reference(r-object,u32(r),pos,index<count && primary[index] && u16(r+8)==(width==4?6:1));
    }
    return 1;
}

// The two ELF classes differ in both field width and symbol-field order.
// Keep file positions and lengths wide until their complete ranges fit.
static int elf32;
static uint64_t elf_word(const byte *p) { return elf32?u32(p):u64(p); }
static uint64_t elf_offset(const byte *s) { return elf_word(s+(elf32?16:24)); }
static uint64_t elf_size(const byte *s) { return elf_word(s+(elf32?20:32)); }
static unsigned elf_link(const byte *s) { return u32(s+(elf32?24:40)); }
static unsigned elf_info(const byte *s) { return u32(s+(elf32?28:44)); }
static uint64_t elf_stride(const byte *s) { return elf_word(s+(elf32?36:56)); }
static const byte *elf_section(unsigned index) {
    if(!index || index>=sections) return 0;
    return section_headers+index*(elf32?40:64);
}
static const byte *elf_symbol(unsigned index) { return symbols+index*(elf32?16:24); }
static unsigned elf_shndx(const byte *sym) { return u16(sym+(elf32?14:6)); }
static uint64_t elf_value(const byte *sym) { return elf_word(sym+(elf32?4:8)); }
// Only the 16-bit field has reserved values. A word in the parallel
// table is always a real section number, even when it equals SHN_ABS.
static unsigned elf_symbol_section(unsigned i) {
    unsigned k=elf_shndx(elf_symbol(i));
    if(k==XINDEX) return u32(section_indices+4*i);
    return k<LORESERVE?k:0;
}
static int elf_table(void) {
    if(file_size<52 || object[5]!=1 || object[6]!=1 || u16(object+16)!=1 ||
       u32(object+20)!=1) return 0;
    elf32=object[4]==1;
    unsigned head=elf32?52:64,sh=elf32?40:64,symsize=elf32?16:24,alignment=elf32?4:8;
    if((!elf32 && object[4]!=2) || file_size<head || u16(object+18)!=(elf32?3:62) ||
       u16(object+head-12)!=head || u16(object+head-8) || u16(object+head-6)!=sh) return 0;
    sections=u16(object+head-4);
    uint64_t off=elf_word(object+(elf32?32:40));
    if(sections>=LORESERVE || off<head || (off&(alignment-1)) || !fits(off,sh)) return 0;
    section_headers=object+off;
    if(u32(section_headers+4)) return 0;
    uint64_t large_count=elf_size(section_headers);
    if(!sections) {
        if(large_count<LORESERVE || large_count>LIMIT/sh) return 0;
        sections=large_count;
    } else if(large_count) return 0;
    if(sections<2 || !fits(off,sh*sections)) return 0;
    unsigned names=u16(object+head-2),extended_names=elf_link(section_headers);
    if(names==XINDEX) {
        if(extended_names<LORESERVE) return 0;
        names=extended_names;
    } else if(names>=LORESERVE || extended_names) return 0;
    if(names>=sections) return 0;
    const byte *indices=0;
    unsigned symtab=0;
    for(unsigned i=1;i<sections;i++) {
        const byte *s=elf_section(i);
        unsigned type=u32(s+4);
        if(type!=NOBITS && !fits(elf_offset(s),elf_size(s))) return 0;
        if(type==SYMTAB) {
            if(symtab || elf_stride(s)!=symsize || (elf_offset(s)&(alignment-1)) ||
               elf_size(s)%symsize) return 0;
            symtab=i;
        } else if(type==SYMTAB_SHNDX) {
            if(indices || elf_word(s+8) || elf_info(s) || elf_stride(s)!=4 || (elf_offset(s)&3)) return 0;
            indices=s;
        }
    }
    if(names) {
        const byte *s=elf_section(names);
        uint64_t offset=elf_offset(s),size=elf_size(s);
        if(u32(s+4)!=STRTAB || !size || object[offset] || object[offset+size-1]) return 0;
    }
    if(!symtab) return 0;
    const byte *syms=elf_section(symtab),*str=elf_section(elf_link(syms));
    if(!str || u32(str+4)!=STRTAB || !elf_size(str)) return 0;
    const byte *strings=object+elf_offset(str),*table=0;
    unsigned bytes=elf_size(str);
    if(*strings || strings[bytes-1]) return 0;
    symbols=object+elf_offset(syms);
    count=elf_size(syms)/symsize;
    if(!count || elf_info(syms)>count) return 0;
    section_indices=0;
    if(indices) {
        if(elf_link(indices)!=symtab || elf_size(indices)!=4ull*count) return 0;
        section_indices=object+elf_offset(indices);
    }
    unsigned index=0;
    for(unsigned i=0;i<count;i++) {
        const byte *sym=elf_symbol(i);
        unsigned name=u32(sym),k=elf_shndx(sym);
        unsigned extra=section_indices?u32(section_indices+4*i):0;
        if(name>=bytes || (!i && k)) return 0;
        if(k==XINDEX) {
            if(extra<LORESERVE || extra>=sections) return 0;
        } else if(extra || (k!=ABS && k!=COMMON && (k>=LORESERVE || k>=sections))) return 0;
        if(k && is_table(strings+name,bytes-name)) {
            index=elf_symbol_section(i);
            if(table || !index) return 0;
            table=sym;
        }
    }
    if(!table) return 0;
    const byte *sec=elf_section(index);
    if(!sec || u32(sec+4)!=PROGBITS || elf_value(table)>=elf_size(sec)) return 0;
    unsigned pos=elf_value(table),len=elf_size(sec)-pos;
    uint64_t declared=elf_word(table+(elf32?8:16));
    if(declared>len) return 0;
    if(declared) len=declared;
    if(!begin_table(object+elf_offset(sec)+pos,len,alignment)) return 0;
    for(unsigned i=1;i<sections;i++) {
        const byte *s=elf_section(i);
        if(elf_info(s)!=index) continue;
        unsigned type=u32(s+4);
        if(type!=RELA && type!=REL) continue;
        if(type==REL && !elf32) return 0; // x86-64 requires explicit addends
        unsigned stride=elf32?(type==REL?8:12):24;
        if(elf_link(s)!=symtab || elf_stride(s)!=stride || elf_size(s)%stride ||
           elf_offset(s)<head) return 0;
        const byte *records=object+elf_offset(s);
        for(unsigned j=0;j<elf_size(s);j+=stride) {
            const byte *r=records+j;
            unsigned k=elf32?u32(r+4)>>8:u32(r+12);
            unsigned kind=elf32?r[4]:u32(r+8);
            // R_386_32 and R_X86_64_64 both use type 1. File offsets
            // are at most 64 MiB, so bit 31 can tag explicit addends.
            unsigned ref=(unsigned)(r-object)|(type==RELA?EXPLICIT:0);
            reference(ref,elf_word(r),pos,kind==1 && k && k<count);
        }
    }
    return 1;
}

static int export_rows(int elf) {
    // KolibriOS programs/macros.inc emits a single dd 0 followed by
    // the names. Accept this i386 convention only at a known boundary:
    // end of section or start of a name referenced by the table.
    int compact=!elf && width==4;
    const byte *end=rows+table_bytes;
    for(unsigned i=0;i<slots;i+=2) {
        const byte *row=rows+i*width;
        unsigned ref=refs[i];
        uint64_t ptr=width==4?u32(row):u64(row);
        if(compact && !ref && !ptr && row+4==end)
            return i!=0 && (i+1==slots || !refs[i+1]);
        if(i+1==slots) return 0;
        unsigned value=refs[i+1];
        uint64_t target=width==4?u32(row+4):u64(row+8);
        if(!ref && !value && !ptr && !target) return i!=0;
        if(!ref || ref==~0u || value==~0u) return 0;
        const byte *r=object+(ref&~EXPLICIT),*data;
        unsigned limit;
        uint64_t base,add;
        if(elf) {
            unsigned k=elf32?u32(r+4)>>8:u32(r+12);
            const byte *sym=elf_symbol(k);
            const byte *sec=elf_section(elf_symbol_section(k));
            if(!sec || u32(sec+4)!=PROGBITS) return 0;
            data=object+elf_offset(sec);
            limit=elf_size(sec);
            base=elf_value(sym);
            add=(ref&EXPLICIT)?elf_word(r+(elf32?8:16)):ptr;
        } else {
            const byte *sym=symbols+coff_stride*u32(r+4),*sec=coff_section(sym);
            if(!sec) return 0;
            data=object+u32(sec+20);
            limit=u32(sec+16);
            base=u32(sym+8);
            add=ptr;
        }
        if(width==4) add=(uint64_t)(int64_t)(int32_t)add;
        // An addend can be negative. Check the symbol before arithmetic,
        // then reject wraparound past either end of the defining section.
        if(base>limit || base+add>=limit) return 0;
        unsigned off=base+add;
        const char *name=(const char *)data+off;
        if(!emit_name(name,limit-off)) return 0;
        if(compact && data<=rows && data+limit==rows+table_bytes &&
           data+off>rows && data+off<end) end=data+off;
        // Original iconv and kmenu use { "START", 0 } for no initializer.
        if(!value && !target && !(width==4 && i==0 && same(name,"START"))) return 0;
    }
    return 0;
}
static int object_exports(const char *path) {
    Loaded f=object_load(path); // native KPCK support, including legacy COFF
    if(f.address<=0) return 0;
    int ok=0;
    refs=0;
    if(f.size>=4 && f.size<=LIMIT) {
        object=(const byte *)f.address;
        file_size=f.size;
        int elf=u32(object)==0x464c457f;
        ok=(elf?elf_table():coff_table()) && export_rows(elf);
    }
    if(refs) object_free((long)refs);
    object_free(f.address);
    return ok;
}

static int convert(const char *path,const char *library,int verbose) {
    unsigned n=length(path),dot=n;
    while(dot && path[dot-1]!='.' && path[dot-1]!='/') dot--;
    if(dot<2 || dot+3>=sizeof destination || path[dot-1]!='.' || path[dot-2]=='/') return 0;
    int native=matches(path+dot,"K64");
    if(!native && !matches(path+dot,"OBJ") && !matches(path+dot,"O")) return 0;
    for(unsigned i=0;i<dot;i++) destination[i]=path[i];
    destination[dot]='d'; destination[dot+1]='e'; destination[dot+2]='f'; destination[dot+3]=0;
    used=0;
    if(!header(library?library:path)) return 0;
    if(!(native?native_exports(path):object_exports(path))) return 0;
    if(save_output(destination,output,used)<0) return 0;
    if(verbose) { print("Wrote "); print(destination); print("\n"); }
    return 1;
}
static int usage(int missing) {
    if(missing) print("Error: No input file names supplied\n\n");
    print("Usage: obj2def [option]... file.obj|file.o|file.k64 ...\n"
          "Generate .def files from COFF, ELF32, ELF64 and native libraries.\n"
          "  -h, --help        Show help\n  -v, --verbose     List output paths\n"
          "  --library module  Set the LIBRARY name for runtime imports\n");
    return 0;
}
int tool_main(const char *args) {
    unsigned count=0;
    int verbose=0,error=0,options=1;
    const char *library=0;
    int argc=split_args(args);
    if(argc<0) return 1;
    for(int i=0;i<argc;i++) {
        char *word=paths[i];
        if(options && same(word,"--")) { options=0; continue; }
        if(options && (same(word,"-h") || same(word,"-help") || same(word,"--help"))) return usage(0);
        if(options && (same(word,"-v") || same(word,"-verbose") || same(word,"--verbose"))) verbose=1;
        else if(options && same(word,"--library")) {
            if(library || ++i>=argc || !*paths[i]) {
                print("obj2def: expected one library name\n");
                return 1;
            }
            library=paths[i];
        } else paths[count++]=word;
    }
    if(!count) return usage(1);
    long p=object_reserve(LIMIT+LIMIT/18);
    if(p<=0) { print("obj2def: out of memory\n"); return 1; }
    output=(char *)p;
    primary=(byte *)output+LIMIT;
    for(unsigned i=0;i<count;i++) if(!convert(paths[i],library,verbose)) {
        print("obj2def: conversion failed for "); print(paths[i]); print("\n");
        error=1;
    }
    object_free(p);
    return error;
}
