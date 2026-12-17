// SPDX-License-Identifier: GPL-3.0-or-later
// Native port of programs/develop/obj2def. No host runtime or 32-bit loader.
#include "coff-tools.h"
enum { MAX_FILE=1024*1024, MAX_EXPORTS=4096 };
static byte object[MAX_FILE], primary[MAX_FILE/18];
static char output[256*1024], destination[4096];
static unsigned used;
extern long lib_open(const char *);
extern long lib_name(long,unsigned,char *);
extern void lib_close(long);

static int append(const char *s) {
    while(*s) {
        if(used==sizeof output) return 0;
        output[used++]=*s++;
    }
    return 1;
}
static int emit_name(const char *s,unsigned available) {
    for(unsigned i=0;i<available;i++) {
        if(!s[i]) return i && append(s) && append("\n");
        if((byte)s[i]<32) return 0;
    }
    return 0;
}
static int native_exports(const char *path) {
    long handle=lib_open(path);
    if(handle<0) return 0;
    char name[64];
    long n;
    for(unsigned i=0;;i++) {
        n=lib_name(handle,i,name);
        if(n<0 || (n && !emit_name(name,sizeof name))) break;
    }
    lib_close(handle);
    return n==-3; // end of ordinals
}

static uint64_t u64(const byte *p) { return u32(p) | (uint64_t)u32(p+4)<<32; }
static const byte *symbols;
static unsigned file_size,sections;
static int fits(unsigned offset,unsigned bytes) {
    return offset<=file_size && bytes<=file_size-offset;
}
static const byte *section_of(const byte *sym) {
    unsigned index=u16(sym+12);
    if(!index || index>sections) return 0;
    const byte *sec=object+20+40*(index-1);
    unsigned offset=u32(sec+20);
    if(offset<20+40*sections || !fits(offset,u32(sec+16))) return 0;
    return sec;
}
static int is_table(const byte *s,unsigned n) {
    if(n && *s=='_') { s++; n--; }
    if(n<7 || (n>7 && s[7])) return 0;
    for(unsigned i=0;i<7;i++) if(s[i]!="EXPORTS"[i]) return 0;
    return 1;
}

// Each pair has a name pointer and a value. A zero qword with an ADDR64
// relocation is a valid reference to the beginning of a section.
static unsigned refs[2*(MAX_EXPORTS+1)];
static int coff_exports(unsigned size) {
    file_size=size;
    if(size<20 || u16(object)!=0x8664 || u16(object+16)) return 0;
    sections=u16(object+2);
    unsigned start=u32(object+8),count=u32(object+12);
    if(start<20+40*sections || count>sizeof primary || !fits(start,18*count+4)) return 0;
    symbols=object+start;
    const byte *strings=symbols+18*count,*table=0;
    unsigned bytes=u32(strings);
    if(bytes<4 || !fits(start+18*count,bytes)) return 0;
    for(unsigned i=0;i<count;) {
        const byte *sym=symbols+18*i,*name=sym;
        unsigned n=8,aux=sym[17];
        if(aux>=count-i) return 0;
        primary[i++]=1;
        while(aux--) primary[i++]=0;
        if(!u32(sym)) {
            unsigned off=u32(sym+4);
            if(off<4 || off>=bytes) return 0;
            name=strings+off;
            n=bytes-off;
            unsigned end=0;
            while(end<n && end<4096 && name[end]) end++;
            if(!end || end==n || end==4096) return 0;
        }
        if(u16(sym+12) && is_table(name,n)) {
            if(table) return 0;
            table=sym;
        }
    }
    if(!table) return 0;
    const byte *sec=section_of(table);
    if(!sec) return 0;
    unsigned pos=u32(table+8),len=u32(sec+16),rel,nr;
    if(pos>=len || !relocation_table(object,size,sec,20+40*sections,&rel,&nr)) return 0;
    unsigned slots=(len-pos)/16;
    if(slots>MAX_EXPORTS+1) slots=MAX_EXPORTS+1;
    for(unsigned i=0;i<2*slots;i++) refs[i]=0;
    for(unsigned i=0;i<nr;i++) {
        const byte *r=object+rel+i*10;
        unsigned delta=u32(r)-pos,index=u32(r+4);
        if(delta>=16*slots) continue;
        unsigned slot=delta/8;
        if(delta%8 || index>=count || !primary[index] || refs[slot] || u16(r+8)!=1)
            refs[slot]=~0u;
        else refs[slot]=index+1;
    }
    for(unsigned i=0;i<slots;i++) {
        const byte *row=object+u32(sec+20)+pos+i*16;
        uint64_t add=u64(row);
        unsigned ref=refs[2*i],value=refs[2*i+1];
        if(!ref && !value && !add && !u64(row+8)) return i!=0;
        if(!ref || ref>count || value>count || (!value && !u64(row+8))) return 0;
        const byte *sym=symbols+18*(ref-1),*names=section_of(sym);
        if(!names) return 0;
        unsigned base=u32(sym+8),limit=u32(names+16);
        if(base>=limit || add>=limit-base) return 0;
        unsigned off=base+(unsigned)add;
        if(!emit_name((const char *)object+u32(names+20)+off,limit-off)) return 0;
    }
    return 0;
}

static int convert(const char *path,int verbose) {
    unsigned n=length(path);
    if(n<5 || n>=sizeof destination || path[n-4]!='.' || path[n-5]=='/') return 0;
    for(unsigned i=0;i<n;i++) destination[i]=path[i];
    destination[n]=0;
    for(unsigned i=n-3;i<n;i++) destination[i]|=32;
    int native=same(destination+n-3,"k64");
    if(!native && !same(destination+n-3,"obj")) return 0;
    destination[n-3]='d'; destination[n-2]='e'; destination[n-1]='f';
    used=0;
    if(!append("LIBRARY ") || !append(path) || !append("\n\nEXPORTS\n")) return 0;
    if(native) {
        if(!native_exports(path)) return 0;
    } else {
        long size=load_bounded(path,object,sizeof object);
        if(size<0 || !coff_exports(size)) return 0;
    }
    if(save_output(destination,output,used)<0) return 0;
    if(verbose) { print("Wrote "); print(destination); print("\n"); }
    return 1;
}
static int usage(void) {
    print("Usage: obj2def [-v|--verbose] file.obj|file.k64 ...\n"
          "Generate .def files for AMD64 COFF objects and native libraries.\n"
          "  -h, --help     Show help\n  -v, --verbose  List output paths\n");
    return 0;
}
int tool_main(const char *args) {
    unsigned count=0;
    int verbose=0,error=0;
    if(!args || !*args) return usage();
    int argc=split_args(args);
    if(argc<0) return 1;
    for(int i=0;i<argc;i++) {
        char *word=paths[i];
        if(same(word,"-h") || same(word,"-help") || same(word,"--help")) return usage();
        if(same(word,"-v") || same(word,"-verbose") || same(word,"--verbose")) verbose=1;
        else paths[count++]=word;
    }
    if(!count) return usage();
    for(unsigned i=0;i<count;i++) if(!convert(paths[i],verbose)) {
        print("obj2def: conversion failed for "); print(paths[i]); print("\n");
        error=1;
    }
    return error;
}
