// SPDX-License-Identifier: GPL-3.0-or-later
#include "coff-tools.h"
extern long native_call(long,long,long,long,long);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
typedef long (*Convert)(const char *,byte *,unsigned long,int);
static int help(void) {
    print("Usage: doc2txt [-u] [-r] INPUT.DOC OUTPUT.TXT\n"
          "Word 97/2000 main text to CP866. -u writes UTF-8.\n"
          "-r selects the original flat UTF-16LE layout at 0x600.\n");
    return 1;
}
static int extract(Convert convert,const char *src,const char *dst,int mode) {
    long n=convert(src,0,0,mode);
    if(n<0) { print("Cannot read Word document\n"); return 1; }
    long base=OS(13,57,n?n:1,0,0);
    if(base<=0) { print("Out of memory\n"); return 1; }
    byte *out=(byte*)base;
    if(convert(src,out,n,mode)!=n) { print("Document changed\n"); return 1; }
    if(OS(11,6,dst,0,0)<0) { print("Cannot create output\n"); return 1; }
    while(n) {
        int chunk=n>32768?32768:n;
        if(OS(11,7,out,chunk,0)<0) break;
        out+=chunk; n-=chunk;
    }
    if(n || OS(11,8,0,0,0)<0) {
        OS(11,9,0,0,0);
        print("Write failed\n");
        return 1;
    }
    print("Saved "); print(dst); print("\n");
    return 0;
}
int tool_main(const char *args) {
    int argc=split_args(args),mode=0;
    const char *src=0,*dst=0;
    for(int i=0;i<argc;i++) {
        const char *p=paths[i];
        if(same(p,"-u")) mode|=1;
        else if(same(p,"-r")) mode|=2;
        else if(same(p,"--help")) { help(); return 0; }
        else if(*p=='-') return help();
        else if(!src) src=p;
        else if(!dst) dst=p;
        else return help();
    }
    if(!dst) return help();
    int i=0;
    while(src[i] && dst[i]) {
        int a=src[i],b=dst[i];
        if(a>='A' && a<='Z') a+=32;
        if(b>='A' && b<='Z') b+=32;
        if(a!=b) break;
        i++;
    }
    if(!src[i] && !dst[i]) { print("Choose another output path\n"); return 1; }
    long h=OS(10,23,"/LIB/WWORD.K64",0,0);
    if(h<0) { print("Cannot load /LIB/WWORD.K64\n"); return 1; }
    long fn=OS(10,29,h,"convert_ex",0);
    int status=1;
    if(fn<=0) print("Missing WWORD export\n");
    else status=extract((Convert)fn,src,dst,mode);
    OS(10,25,h,0,0);
    return status;
}
