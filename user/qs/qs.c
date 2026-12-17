// SPDX-License-Identifier: GPL-3.0-or-later
// Native port of programs/develop/libraries/qs/example/example.c.
#include "coff-tools.h"
extern unsigned ticks(void);
extern long native_call(long,long,long,long,long);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
typedef void (*Sort)(void *,int);
enum { NUM=20000 };

static char *number(char *p,unsigned v) {
    if(v>=10) p=number(p,v/10);
    *p++='0'+v%10; *p=0;
    return p;
}

static void sample(const int *a) {
    char line[80],*p=line;
    for(int i=0;i<10;i++) {
        if(i==5) { *p++=' '; *p++='.'; *p++='.'; *p++='.'; }
        char digits[16];
        int len=number(digits,a[i<5?i:NUM-10+i])-digits;
        for(int j=len;j<7;j++) *p++=' ';
        for(int j=0;j<len;j++) *p++=digits[j];
    }
    *p++='\n'; *p=0;
    print(line);
}

static int example(Sort qsi) {
    long base=OS(13,57,NUM*sizeof(int),0,0);
    if(base<=0) { print("Out of memory\n"); return 1; }
    int *a=(int*)base;
    unsigned seed=ticks();
    for(int i=0;i<NUM;i++) {
        seed=1664525*seed+1013904223;
        *(a+i)=(seed>>8)%10000;
    }
    sample(a);
    qsi(a,NUM);
    sample(a);
    for(int i=1;i<NUM;i++)
        if(a[i]<a[i-1]) { print("Sort failed\n"); return 1; }
    print("Sorted 20000 integers\n");
    return 0;
}

static int sort_file(const char *src,const char *dst,Sort sort,int stride) {
    long fd=OS(4,src,0,0,0);
    if(fd<0) { print("Cannot open input\n"); return 1; }
    long size=OS(7,fd,0,2,0);
    if(size<0 || size>64L*1024*1024 || OS(7,fd,0,0,0)) {
        OS(6,fd,0,0,0);
        print("Expected a file of at most 64 MiB\n");
        return 1;
    }
    if(size%stride) {
        OS(6,fd,0,0,0);
        print("Incomplete element\n");
        return 1;
    }
    long base=OS(13,57,size?size:1,0,0);
    if(base<=0) {
        OS(6,fd,0,0,0);
        print("Out of memory\n");
        return 1;
    }
    char *data=(char *)base;
    long used=0;
    while(used<size) {
        long n=OS(5,fd,data+used,size-used,0);
        if(n<=0) break;
        used+=n;
    }
    OS(6,fd,0,0,0);
    if(used!=size) { print("Read failed\n"); return 1; }
    sort(data,size/stride);
    if(OS(11,6,dst,0,0)<0) { print("Cannot create output\n"); return 1; }
    long at=0;
    while(at<size) {
        long n=size-at;
        if(n>32768) n=32768;
        if(OS(11,7,data+at,n,0)<0) break;
        at+=n;
    }
    if(at<size || OS(11,8,0,0,0)<0) {
        OS(11,9,0,0,0);
        print("Write failed\n");
        return 1;
    }
    print("Saved "); print(dst); print("\n");
    return 0;
}
static int help(void) {
    print("qs [TYPE INPUT OUTPUT]   Sort little-endian binary numbers\n"
          "i/s/c: signed 32/16/8-bit   ui/us/uc: unsigned 32/16/8-bit\n"
          "f/d: float/double, NaNs last. No arguments: run the QS example.\n");
    return 1;
}
int tool_main(const char *args) {
    int argc=split_args(args);
    if(argc==1 && same(paths[0],"--help")) { help(); return 0; }
    if(argc && argc!=3) return help();
    const char *type=argc?paths[0]:"i";
    char symbol[5]={'q','s',type[0],type[1],0};
    if(type[1] && (type[0]!='u' || type[2] || type[1]=='f' || type[1]=='d')) return help();
    char kind=type[1]?type[1]:type[0];
    int stride=kind=='i'||kind=='f'?4:kind=='s'?2:kind=='c'?1:kind=='d'?8:0;
    if(!stride) return help();
    long handle=OS(10,23,"/LIB/QS.K64",0,0);
    if(handle<0) { print("Cannot load /LIB/QS.K64\n"); return 1; }
    long fn=OS(10,29,handle,symbol,0);
    int status=1;
    if(fn<=0) print("Cannot resolve sort function\n");
    else if(!argc) status=example((Sort)fn);
    else status=sort_file(paths[1],paths[2],(Sort)fn,stride);
    OS(10,25,handle,0,0);
    return status;
}
