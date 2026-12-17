// SPDX-License-Identifier: GPL-3.0-or-later
// Native console front end for the original Libs-Dev file API.
#include "libio.h"
#include "coff-tools.h"
extern long native_call(long,long,long,long,long);
#define LINK(sym) long sym##_addr=native_call(10,29,h,(long)#sym,0); \
    if(sym##_addr<=0) return -1; __typeof__(&sym) sym=(void*)sym##_addr
static int usage(void) {
    print("fileio list DIR [MASK]        * ? [a-z] [^abc]\n"
          "fileio size FILE\n"
          "fileio read FILE OFFSET [BYTES]\n"
          "fileio tail FILE BYTES\n"
          "fileio put FILE OFFSET TEXT   write in place, create if absent\n"
          "fileio append FILE TEXT\n"
          "fileio cut FILE SIZE          resize to exact byte length\n");
    return 1;
}
static void number(unsigned long n) {
    char s[21];
    int i=20;
    s[i]=0;
    do { s[--i]='0'+n%10; n/=10; } while(n);
    print(s+i);
}
static int parse(const char *s,long *n) {
    long v=0;
    if(!*s) return 0;
    while(*s) {
        unsigned digit=*s++-'0';
        if(digit>9 || v>(__LONG_MAX__-digit)/10) return 0;
        v=10*v+digit;
    }
    *n=v;
    return 1;
}
static int dump(long (*read_fn)(LibFile*,void*,long),LibFile *f,long count) {
    char buffer[2048];
    while(count) {
        long n=read_fn(f,buffer,count>2048?2048:count);
        if(n<0) return -1;
        if(!n) break;
        for(long pos=0;pos<n;) {
            long r=console_out(buffer+pos,n-pos);
            if(r<=0) return -1;
            pos+=r;
        }
        count-=n;
    }
    print("\n");
    return 0;
}
static int execute(long h,int n) {
    const char *op=paths[0],*path=paths[1];
    if(same(op,"list") && n<=3) {
        LINK(file_find_first);
        LINK(file_find_next);
        LINK(file_find_close);
        FileInfo *d=file_find_first(path,n==3?paths[2]:"*",FA_ANY);
        if(!d) { print("No matching entries\n"); return 1; }
        do {
            print(d->name); print("  ");
            if(d->attributes&FA_FOLDER) print("<DIR>");
            else number(d->size);
            print("\n");
        } while(file_find_next(d));
        return file_find_close(d);
    }
    if(same(op,"size") && n==2) {
        LINK(file_size);
        long size=file_size(path);
        if(size<0) return -1;
        number(size); print(" bytes\n");
        return 0;
    }
    int read=same(op,"read"),tail=same(op,"tail"),cut=same(op,"cut");
    int append=same(op,"append"),put=same(op,"put");
    long offset=0,count=__LONG_MAX__;
    if(n<3 || (!read && !tail && !cut && !append && !put) ||
       (n==4 && !put && !read) || (put && n!=4) ||
       (!append && !parse(paths[2],&offset)) || (read && n==4 && !parse(paths[3],&count))) return usage();
    LINK(file_open);
    LINK(file_close);
    LINK(file_seek);
    LINK(file_tell);
    LINK(file_iseof);
    LINK(file_read);
    LINK(file_write);
    LINK(file_truncate);
    LibFile *f=file_open(path,(read || tail)?IO_READ:cut?IO_WRITE:IO_WRITE|IO_CREATE);
    if(!f) return -1;
    int rc=file_seek(f,offset,tail || append?IO_SEEK_END:IO_SEEK_SET);
    if(!rc) {
        if(cut) rc=file_truncate(f);
        else if(read || tail) rc=dump(file_read,f,count);
        else {
            const char *s=paths[put?3:2];
            long bytes=length(s);
            if(file_write(f,s,bytes)!=bytes) rc=-1;
        }
    }
    if(!rc && !read && !tail) {
        long pos=file_tell(f);
        int eof=file_iseof(f);
        if(pos<0 || eof<0) rc=-1;
        else { print("Position "); number(pos); print(eof?" EOF\n":"\n"); }
    }
    if(file_close(f)) rc=-1;
    return rc;
}
int tool_main(const char *args) {
    int n=split_args(args);
    if(n<2 || n>4) return usage();
    long h=native_call(10,23,(long)"/LIB/LIBIO.K64",0,0);
    if(h<0) { print("Cannot load /LIB/LIBIO.K64\n"); return 1; }
    int rc=execute(h,n);
    native_call(10,25,h,0,0);
    if(rc<0) print("File operation failed\n");
    return rc!=0;
}
