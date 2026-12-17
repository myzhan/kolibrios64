// Native command-line client of Libs v2 fs.
#include "coff-tools.h"
#include "fs.h"
extern long native_call(long,long,long,long,long);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
static void number(U64 n) {
    char buf[21];
    int i=20;
    buf[i]=0;
    do { buf[--i]='0'+n%10; n/=10; } while(n);
    print(buf+i);
}
static void report(const char *path,U64 size,Counts c) {
    number(size); print(" bytes  ");
    number(c.files); print(" files  ");
    number(c.directories); print(" dirs  ");
    print(path); print("\n");
}
static int run(long h,const char *path,int all) {
    long load_addr=OS(10,29,h,"library.load",0);
    long get_addr=OS(10,29,h,"library.get",0);
    long close_addr=OS(10,29,h,"library.close_all",0);
    if(load_addr<=0 || get_addr<=0 || close_addr<=0) return 1;
    int (*load_module)(const char*)=(void*)load_addr;
    void *(*get)(const char*)=(void*)get_addr;
    void (*close_all)(void)=(void*)close_addr;
    if(!load_module("fs")) return 1;
    __typeof__(&fs_get_size) size=get("fs.get_size");
    __typeof__(&fs_walk) walk=get("fs.walk");
    Counts counts;
    long bytes=-1;
    if(size && walk) bytes=all?walk(path,&counts,report):size(path,&counts);
    if(bytes>=0) report(path,bytes,counts);
    close_all();
    return bytes<0;
}
int tool_main(const char *args) {
    int n=split_args(args);
    int all=n>0 && same(paths[0],"-a");
    if(n!=1+all || paths[all][0]=='-') {
        print("du [-a] PATH\nShow total file bytes below PATH. -a lists each entry.\n");
        return 1;
    }
    long h=OS(10,23,"/LIB/LIBRARY.K64",0,0);
    if(h<0) { print("Cannot load LIBRARY.K64\n"); return 1; }
    int rc=run(h,paths[all],all);
    OS(10,25,h,0,0);
    if(rc) print("Cannot measure path\n");
    return rc;
}
