// SPDX-License-Identifier: GPL-3.0-or-later
// Port of programs/develop/obj2def/main.c. Treat object code as data.
// Resolve the pointers in EXPORTS, never execute the object or flatten
// the object symbol table into a list of public names.
#include "coff-tools.h"

enum { LIMIT=64*1024*1024, I386=0x14c, AMD64=0x8664 };
enum { PROGBITS=1, SYMTAB=2, STRTAB=3, RELA=4, NOBITS=8, REL=9 };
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
static const byte *object,*symbols,*section_headers,*rows;
static unsigned file_size,sections,count,width,slots;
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
    slots=(bytes/(2*width))*2;
    if(slots<4) return 0;
    long p=object_reserve(slots*sizeof(unsigned));
    if(p<=0) return 0;
    refs=(unsigned *)p;
    rows=data;
    return 1;
}
static void reference(const byte *r,uint64_t offset,unsigned start,int valid) {
    if(offset<start || offset-start>=slots*width) return;
    unsigned delta=offset-start,k=delta/width;
    if(!valid || delta%width || refs[k]) refs[k]=~0u;
    else refs[k]=(unsigned)(r-object);
}

static const byte *coff_section(const byte *sym) {
    unsigned index=u16(sym+12);
    if(!index || index>sections) return 0;
    const byte *sec=object+20+40*(index-1);
    unsigned offset=u32(sec+20);
    if(offset<20+40*sections || !fits(offset,u32(sec+16))) return 0;
    return sec;
}
static int coff_table(void) {
    if(file_size<20 || u16(object+16)) return 0;
    unsigned machine=u16(object);
    if(machine!=I386 && machine!=AMD64) return 0;
    sections=u16(object+2);
    unsigned start=u32(object+8);
    count=u32(object+12);
    if(start<20+40*sections || count>LIMIT/18 || !fits(start,18*count+4)) return 0;
    symbols=object+start;
    const byte *strings=symbols+18*count,*table=0;
    unsigned bytes=u32(strings);
    if(bytes<4 || !fits(start+18*count,bytes) || (bytes>4 && strings[bytes-1])) return 0;
    for(unsigned i=0;i<count;) {
        const byte *sym=symbols+18*i,*name=sym;
        unsigned n=8,aux=sym[17];
        if(aux>=count-i) return 0;
        primary[i++]=1;
        while(aux--) primary[i++]=0;
        if(!u32(sym)) {
            unsigned off=u32(sym+4);
            if(off<4 || off>=bytes || !strings[off]) return 0;
            name=strings+off;
            n=bytes-off;
        }
        if(u16(sym+12) && is_table(name,n)) {
            if(table) return 0;
            table=sym;
        }
    }
    if(!table) return 0;
    const byte *sec=coff_section(table);
    if(!sec) return 0;
    unsigned pos=u32(table+8),len=u32(sec+16),rel,nr;
    if(pos>=len || !relocation_table(object,file_size,sec,20+40*sections,&rel,&nr)) return 0;
    if(!begin_table(object+u32(sec+20)+pos,len-pos,machine==I386?4:8)) return 0;
    for(unsigned i=0;i<nr;i++) {
        const byte *r=object+rel+i*10;
        unsigned index=u32(r+4);
        // IMAGE_REL_I386_DIR32 or IMAGE_REL_AMD64_ADDR64.
        reference(r,u32(r),pos,index<count && primary[index] && u16(r+8)==(width==4?6:1));
    }
    return 1;
}

static const byte *elf_section(unsigned index) {
    if(!index || index>=sections) return 0;
    return section_headers+index*64;
}
static int elf_table(void) {
    if(file_size<64 || u32(object)!=0x464c457f || u16(object+4)!=0x0102 ||
       object[6]!=1 || u16(object+16)!=1 || u16(object+18)!=62 || u32(object+20)!=1 ||
       u16(object+52)!=64 || u16(object+56) || u16(object+58)!=64) return 0;
    sections=u16(object+60);
    uint64_t off=u64(object+40);
    if(off<64 || !fits(off,64*sections)) return 0;
    section_headers=object+off;
    unsigned symtab=0;
    for(unsigned i=1;i<sections;i++) {
        const byte *s=elf_section(i);
        unsigned type=u32(s+4);
        if(type!=NOBITS && !fits(u64(s+24),u64(s+32))) return 0;
        if(type==SYMTAB) {
            if(symtab || u64(s+56)!=24 || u64(s+32)%24) return 0;
            symtab=i;
        }
    }
    if(!symtab) return 0;
    const byte *syms=elf_section(symtab),*str=elf_section(u32(syms+40));
    if(!str || u32(str+4)!=STRTAB || !u64(str+32)) return 0;
    const byte *strings=object+u64(str+24),*table=0;
    unsigned bytes=u64(str+32);
    if(*strings || strings[bytes-1]) return 0;
    symbols=object+u64(syms+24);
    count=u64(syms+32)/24;
    for(unsigned i=1;i<count;i++) {
        const byte *sym=symbols+24*i;
        unsigned name=u32(sym);
        if(name>=bytes) return 0;
        if(u16(sym+6) && is_table(strings+name,bytes-name)) {
            if(table) return 0;
            table=sym;
        }
    }
    if(!table) return 0;
    unsigned index=u16(table+6);
    const byte *sec=elf_section(index);
    if(!sec || u32(sec+4)!=PROGBITS || u64(table+8)>=u64(sec+32)) return 0;
    unsigned pos=u64(table+8),len=u64(sec+32)-pos;
    if(u64(table+16)>len) return 0;
    if(u64(table+16)) len=u64(table+16);
    if(!begin_table(object+u64(sec+24)+pos,len,8)) return 0;
    for(unsigned i=1;i<sections;i++) {
        const byte *s=elf_section(i);
        if(u32(s+44)!=index) continue;
        if(u32(s+4)==REL) return 0; // x86-64 requires explicit addends
        if(u32(s+4)!=RELA) continue;
        if(u32(s+40)!=symtab || u64(s+56)!=24 || u64(s+32)%24) return 0;
        const byte *records=object+u64(s+24);
        for(unsigned j=0;j<u64(s+32);j+=24) {
            const byte *r=records+j;
            unsigned k=u32(r+12);
            reference(r,u64(r),pos,u32(r+8)==1 && k && k<count); // R_X86_64_64
        }
    }
    return 1;
}

static int export_rows(int elf) {
    for(unsigned i=0;i<slots;i+=2) {
        const byte *row=rows+i*width;
        unsigned ref=refs[i],value=refs[i+1];
        uint64_t ptr=width==4?u32(row):u64(row);
        uint64_t target=width==4?u32(row+4):u64(row+8);
        if(!ref && !value && !ptr && !target) return i!=0;
        if(!ref || ref==~0u || value==~0u) return 0;
        const byte *r=object+ref,*data;
        unsigned limit;
        uint64_t base,add;
        if(elf) {
            const byte *sym=symbols+24*u32(r+12);
            const byte *sec=elf_section(u16(sym+6));
            if(!sec || u32(sec+4)!=PROGBITS) return 0;
            data=object+u64(sec+24);
            limit=u64(sec+32);
            base=u64(sym+8);
            add=u64(r+16);
        } else {
            const byte *sym=symbols+18*u32(r+4),*sec=coff_section(sym);
            if(!sec) return 0;
            data=object+u32(sec+20);
            limit=u32(sec+16);
            base=u32(sym+8);
            add=width==4?(uint64_t)(int64_t)(int32_t)ptr:ptr;
        }
        // An addend can be negative. Check the symbol before arithmetic,
        // then reject wraparound past either end of the defining section.
        if(base>limit || base+add>=limit) return 0;
        unsigned off=base+add;
        const char *name=(const char *)data+off;
        if(!emit_name(name,limit-off)) return 0;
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
          "Generate .def files from COFF, ELF64 and native libraries.\n"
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
