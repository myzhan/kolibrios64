// SPDX-License-Identifier: GPL-3.0-or-later
// Streaming client of the native version of develop/libraries/iconv.
#include "coff-tools.h"
extern long native_call(long,long,long,long,long);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
typedef int (*Open)(const char *,const char *);
typedef long (*Convert)(int,const char **,unsigned long *,char **,unsigned long *);
static char input[4096],output[4096];

static int help(void) {
    print("Usage: iconv [-c] [-f FROM] [-t TO] INPUT [-o] OUTPUT\n"
          "UTF-8 (default), UTF-16LE, CP866, CP1251, CP1252, KOI8-RU, KOI8-R,\n"
          "ISO-8859-5, ISO-8859-1. Use -c to drop unrepresentable characters.\n");
    return 1;
}
static int transcode(int fd,const char *dest,Convert convert,int cd,int drop) {
    if(OS(11,6,dest,0,0)<0) {
        print("Cannot create output\n");
        return 1;
    }
    const char *error=0;
    unsigned long carry=0;
    while(!error) {
        long n=OS(5,fd,input+carry,sizeof input-carry,0);
        if(n<0) { error="Read failed"; break; }
        if(!n) {
            if(carry) error="Truncated input";
            break;
        }
        const char *src=input;
        unsigned long left=n+carry;
        carry=0;
        while(left) {
            char *dst=output;
            unsigned long room=sizeof output;
            long result=convert(cd,&src,&left,&dst,&room);
            if(room!=sizeof output && OS(11,7,output,sizeof output-room,0)<0) {
                error="Write failed";
                break;
            }
            if(!result || result==-12) continue;
            // Preserve up to three trailing bytes. Legacy iconv reports
            // an incomplete character as -10 rather than strict -13.
            if((result==-13 || (drop && result==-10)) && left<=3) {
                for(unsigned long i=0;i<left;i++) input[i]=src[i];
                carry=left;
            } else error=result==-11?"Unrepresentable character":"Invalid input";
            break;
        }
    }
    if(!error && OS(11,8,0,0,0)<0) error="Commit failed";
    if(error) {
        OS(11,9,0,0,0);
        print(error); print("\n");
        return 1;
    }
    print("Saved "); print(dest); print("\n");
    return 0;
}

int tool_main(const char *args) {
    int count=split_args(args),drop=0;
    const char *from="UTF-8",*to="UTF-8",*source=0,*dest=0;
    for(int i=0;i<count;i++) {
        const char *s=paths[i];
        if(same(s,"-l") || same(s,"--help")) { help(); return 0; }
        if(same(s,"-c")) { drop=1; continue; }
        if(same(s,"-f") || same(s,"-t") || same(s,"-o")) {
            if(++i==count) return help();
            if(s[1]=='f') from=paths[i];
            else if(s[1]=='t') to=paths[i];
            else if(!dest) dest=paths[i];
            else return help();
        } else if(*s=='-') return help();
        else if(!source) source=s;
        else if(!dest) dest=s;
        else return help();
    }
    if(!source || !dest) return help();
    long handle=OS(10,23,"/LIB/ICONV.K64",0,0);
    if(handle<0) { print("Cannot load /LIB/ICONV.K64\n"); return 1; }
    long open=OS(10,29,handle,"iconv_open",0);
    long convert=OS(10,29,handle,drop?"iconv":"iconv_strict",0);
    int status=1;
    if(open<=0 || convert<=0) print("ICONV exports missing\n");
    else {
        int cd=((Open)open)(to,from);
        if(cd<0) print("Unknown character set\n");
        else {
            long fd=OS(4,source,0,0,0);
            if(fd<0) print("Cannot open input\n");
            else {
                status=transcode(fd,dest,(Convert)convert,cd,drop);
                OS(6,fd,0,0,0);
            }
        }
    }
    OS(10,25,handle,0,0);
    return status;
}
