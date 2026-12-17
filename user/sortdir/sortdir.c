// SPDX-License-Identifier: GPL-3.0-or-later
// Native /LIB/SORT.K64 client. Output uses the original CP866 file names.
#include "coff-tools.h"
extern long native_call(long,long,long,long,long);
extern long read_folder(const char *,void *,unsigned);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
enum { HEADER=32, STRIDE=304, NAME=40 };
typedef int (*SortDir)(byte *,unsigned,unsigned);
static int help(void) {
    print("Usage: sortdir [-r] [-n|-e|-m|-s|-c|-a] DIRECTORY [LIST.TXT]\n"
          "Name, extension, modified, size, created or accessed.\n"
          "Largest/newest first. -r reverses order. Directories always first.\n"
          "Output names use CP866. Omit LIST.TXT to print to the terminal.\n");
    return 1;
}

static int list(const char *src,const char *dest,SortDir sort,int mode) {
    unsigned header[8];
    if(read_folder(src,header,0)<0) { print("Cannot open directory\n"); return 1; }
    unsigned total=header[2];
    long base=OS(13,57,HEADER+(long)total*STRIDE,0,0);
    if(base<=0) { print("Directory too large\n"); return 1; }
    byte *buf=(byte*)base;
    if(read_folder(src,buf,total)<0 || u32(buf+4)!=total || u32(buf+8)!=total) {
        print("Read failed or directory changed\n");
        return 1;
    }
    if(sort(buf+HEADER,total,mode)) { print("Cannot sort records\n"); return 1; }

    // Compact the listing into the same buffer. A name plus slash and LF
    // occupies fewer bytes than its BDFE so unprocessed entries stay intact.
    byte *out=buf;
    for(unsigned i=0;i<total;i++) {
        const byte *entry=buf+HEADER+i*STRIDE;
        int folder=entry[0]&16;
        const byte *name=entry+NAME;
        while(*name) *out++=*name++;
        if(folder) *out++='/';
        *out++='\n';
    }
    long bytes=out-buf;
    if(!dest) {
        while(bytes) {
            long n=console_out((char*)buf,bytes);
            if(n<=0) return 1;
            buf+=n;
            bytes-=n;
        }
        return 0;
    }
    if(OS(11,6,dest,0,0)<0) { print("Cannot create listing\n"); return 1; }
    while(bytes) {
        int n=bytes>32768?32768:bytes;
        if(OS(11,7,buf,n,0)<0) break;
        buf+=n;
        bytes-=n;
    }
    if(bytes || OS(11,8,0,0,0)<0) {
        OS(11,9,0,0,0);
        print("Write failed\n");
        return 1;
    }
    print("Saved "); print(dest); print("\n");
    return 0;
}

int tool_main(const char *raw) {
    int count=split_args(raw),sort=0,reverse=0;
    const char *src=0,*dest=0;
    for(int i=0;i<count;i++) {
        const char *p=paths[i];
        if(same(p,"--help")) { help(); return 0; }
        if(same(p,"-r")) reverse=1;
        else if(same(p,"-n")) sort=0;
        else if(same(p,"-e")) sort=2;
        else if(same(p,"-m")) sort=4;
        else if(same(p,"-s")) sort=6;
        else if(same(p,"-c")) sort=10;
        else if(same(p,"-a")) sort=12;
        else if(*p=='-') return help();
        else if(!src) src=p;
        else if(!dest) dest=p;
        else return help();
    }
    if(!src) return help();
    long handle=OS(10,23,"/LIB/SORT.K64",0,0);
    if(handle<0) { print("Cannot load /LIB/SORT.K64\n"); return 1; }
    long init=OS(10,29,handle,"START",0);
    long fn=OS(10,29,handle,"SortDir",0);
    int status=1;
    if(init<=0 || fn<=0) print("Missing SORT exports\n");
    else {
        ((void(*)(int))init)(1);
        status=list(src,dest,(SortDir)fn,sort+reverse);
    }
    OS(10,25,handle,0,0);
    return status;
}
