// SPDX-License-Identifier: GPL-3.0-or-later
// Streaming file client for /LIB/BASE64.K64.
#include "coff-tools.h"
extern long native_call(long,long,long,long,long);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
typedef int (*Filter)(const char *,char *,int);
static char input[3072], output[4097], wrapped[5120];
static int wrap,column;

static int help(void) {
    print("Usage: base64 [-d] [-w WIDTH] INPUT [OUTPUT]\n"
          "-d decodes. -w wraps encoded lines at 4..4096 columns (0 disables).\n"
          "Omit OUTPUT to write to the terminal.\n");
    return 1;
}

static int write_filtered(const char *p,int len,int file) {
    if(!len) return 1;
    if(wrap) {
        int n=0;
        for(int i=0;i<len;i++) {
            wrapped[n++]=p[i];
            if(++column==wrap) { wrapped[n++]='\n'; column=0; }
        }
        len=n;
        p=wrapped;
    }
    if(file) return OS(11,7,p,len,0)>=0;
    while(len) {
        long n=console_out(p,len);
        if(n<=0) return 0;
        p+=n;
        len-=n;
    }
    return 1;
}

static int transfer(int fd,const char *dest,Filter filter,int decode) {
    int file=dest!=0;
    if(file && OS(11,6,dest,0,0)<0) {
        print("Cannot create output\n");
        return 1;
    }
    const char *error=0;
    int carry=0,padded=0;
    for(;;) {
        long n=OS(5,fd,input+carry,sizeof input-carry,0);
        if(n<0) { error="Read failed"; break; }
        int count=carry;
        if(!decode) count+=n;
        else {
            // Ignore folded lines without losing partial quartets at reads.
            // Final '=' may only occur in the last quartet of the file.
            for(int i=carry;i<carry+n;i++) {
                unsigned char ch=input[i];
                if(ch==' ' || (ch>=9 && ch<=13)) continue;
                if(padded) { error="Invalid Base64"; break; }
                input[count++]=ch;
            }
            if(error) break;
        }
        int group=decode?4:3;
        int size=n?count-count%group:count;
        int written=filter(input,output,size);
        if(written<0) { error="Invalid Base64"; break; }
        if(decode && size && input[size-1]=='=') {
            if(count!=size) { error="Invalid Base64"; break; }
            padded=1;
        }
        if(!write_filtered(output,written,file)) { error="Write failed"; break; }
        if(!n) break;
        carry=count-size;
        for(int i=0;i<carry;i++) input[i]=input[size+i];
    }
    if(!error && wrap && column) {
        wrap=0;
        if(!write_filtered("\n",1,file)) error="Write failed";
    }
    if(!error && file && OS(11,8,0,0,0)<0) error="Commit failed";
    if(error) {
        if(file) OS(11,9,0,0,0);
        print(error); print("\n");
        return 1;
    }
    if(file) { print("Saved "); print(dest); print("\n"); }
    return 0;
}

int tool_main(const char *args) {
    int count=split_args(args),decode=0;
    const char *source=0,*dest=0;
    for(int i=0;i<count;i++) {
        const char *s=paths[i];
        if(same(s,"--help")) { help(); return 0; }
        if(same(s,"-d") || same(s,"--decode")) decode=1;
        else if(same(s,"-w")) {
            if(++i==count) return help();
            wrap=0;
            for(const char *p=paths[i];*p;p++) {
                if(*p<'0' || *p>'9') return help();
                wrap=wrap*10+*p-'0';
                if(wrap>4096) return help();
            }
            if(wrap && wrap<4) return help();
        } else if(*s=='-') return help();
        else if(!source) source=s;
        else if(!dest) dest=s;
        else return help();
    }
    if(!source || (decode && wrap)) return help();
    long handle=OS(10,23,"/LIB/BASE64.K64",0,0);
    if(handle<0) { print("Cannot load /LIB/BASE64.K64\n"); return 1; }
    long filter=OS(10,29,handle,decode?"base64_decode":"base64_encode",0);
    int status=1;
    if(filter<=0) print("BASE64 export missing\n");
    else {
        long fd=OS(4,source,0,0,0);
        if(fd<0) print("Cannot open input\n");
        else {
            status=transfer(fd,dest,(Filter)filter,decode);
            OS(6,fd,0,0,0);
        }
    }
    OS(10,25,handle,0,0);
    return status;
}
