// Streaming client for the single-byte conversions in CHARSET.K64.
#include "coff-tools.h"
#include "charset.h"
extern long native_call(long,long,long,long,long);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
typedef __typeof__(&dos2win) Translate;
static char data[4097];

static int convert(long fd,const char *target,Translate translate) {
    // Staged create keeps an existing destination intact, including aliases
    // of the input path. Abort on read or write failure.
    if(OS(11,6,target,1,0)<0) { print("Cannot create output\n"); return 1; }
    const char *error=0;
    for(;;) {
        long size=OS(5,fd,data,sizeof data-1,0);
        if(!size) break;
        if(size<0) { error="Read failed"; break; }
        // The original API operates on NUL-terminated C strings. Translate
        // runs independently, preserving every NUL at its original offset.
        data[size]=0;
        for(long i=0;i<size;) {
            char *s=data+i;
            while(data[i]) i++;
            if(data+i!=s) translate(s,s);
            i++;
        }
        if(OS(11,7,data,size,0)<0) { error="Write failed"; break; }
    }
    if(!error && OS(11,8,0,0,0)<0) error="Cannot create output";
    if(error) {
        OS(11,9,0,0,0);
        print(error); print("\n");
        return 1;
    }
    print("Saved "); print(target); print("\n");
    return 0;
}

int tool_main(const char *args) {
    int count=split_args(args);
    if(count!=3 || !(same(paths[0],"dos2win") || same(paths[0],"win2dos") || same(paths[0],"koi2dos"))) {
        print("charset dos2win|win2dos|koi2dos INPUT OUTPUT\n"
              "DOS = CP866, WIN = CP1251, KOI = KOI8-R. Creates a new file.\n"
              "Original lossy tables. Use iconv for strict conversion.\n");
        return !(count==1 && same(paths[0],"--help"));
    }
    long h=OS(10,23,"/LIB/CHARSET.K64",0,0);
    if(h<=0) { print("Cannot load CHARSET.K64\n"); return 1; }
    long ver=OS(10,29,h,"version",0);
    long fn=OS(10,29,h,paths[0],0);
    int status=1;
    if(ver<=0 || fn<=0 || ((__typeof__(&version))ver)()!=1)
        print("Unsupported CHARSET.K64\n");
    else {
        long fd=OS(4,paths[1],0,0,0);
        if(fd<0) print("Cannot open input\n");
        else {
            status=convert(fd,paths[2],(Translate)fn);
            OS(6,fd,0,0,0);
        }
    }
    OS(10,25,h,0,0);
    return status;
}
