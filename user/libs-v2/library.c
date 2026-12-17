// Native port of libs_v2/library.c by Pavel Yakovlev, 2015.
// The K64LIB03 loader replaces lib_pointer_library and COFF relocation.
// Symbol and handle caches still use the original ARRAY API.
#include "array.h"
extern long native_call(long,long,long,long,long);
extern long export_name(long,dword,char *);
#define PROCESS(op,a,b) native_call(10,op,(long)(a),(long)(b),0)
typedef struct Module {
    struct Module *previous;
    Array *names;
    long handle;
    char path[4096];
    char symbols[256][64];
} Module;
static Module *head;
static Array *libraries;

// A bare name denotes /LIB/<NAME>.K64. Preserve explicit paths on
// case-sensitive volumes.
static int full_path(char *out,const char *s) {
    if(!s || !*s) return 0;
    int bare=*s!='/',suffix=bare;
    unsigned i=0;
    if(bare) for(;i<5;i++) out[i]="/LIB/"[i];
    while(*s) {
        if(i>=4095 || (bare && *s=='/')) return 0;
        if(*s=='.') suffix=0;
        out[i++]=*s++;
    }
    if(suffix) {
        if(i>4091) return 0;
        for(unsigned j=0;j<4;j++) out[i++]=".K64"[j];
    }
    out[i]=0;
    return 1;
}
static void drop(Module *m) {
    if(m->handle>0) PROCESS(25,m->handle,0);
    array_free(&m->names);
    PROCESS(49,m,0);
}
int load_module(const char *name) {
    char path[4096];
    if(!full_path(path,name)) return 0;
    for(unsigned i=0;path[i] && *name!='/';i++)
        if(path[i]>='a' && path[i]<='z') path[i]-=32;
    if(key_string_get(&libraries,path)) return 1;
    long p=PROCESS(48,sizeof(Module),0);
    if(p<=0) return 0;
    Module *m=(Module*)p;
    m->names=0;
    for(unsigned j=0;(m->path[j]=path[j]);j++) {}
    m->handle=PROCESS(23,path,0);
    if(m->handle<=0) goto fail;
    for(unsigned i=0;i<256;i++) {
        long n=export_name(m->handle,i,m->symbols[i]);
        if(n==-3) break;
        if(n<0) goto fail;
        if(!n) continue;
        long address=PROCESS(24,m->handle,i);
        if(address<=0 || !key_string_set(&m->names,m->symbols[i],(void*)address)) goto fail;
    }
    if(!key_string_set(&libraries,m->path,m)) goto fail;
    m->previous=head;
    head=m;
    return 1;
fail:
    drop(m);
    return 0;
}
void *get(const char *name) {
    for(Module *m=head;m;m=m->previous) {
        void *symbol=key_string_get(&m->names,name);
        if(symbol) return symbol;
    }
    return 0;
}
void close_all(void) {
    array_free(&libraries);
    while(head) {
        Module *m=head;
        head=m->previous;
        drop(m);
    }
}
