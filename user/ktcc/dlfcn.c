/* Process-owned K64LIB handles. Like libc's other optional units, this
   file is linked only when the application references one of its APIs. */
#include <dlfcn.h>
extern long k64_call(long,long,long,long,long);
typedef struct { long tid,slot; } ThreadIdentity;
extern ThreadIdentity k64_call6(long,long,long,long,long,long,long);
extern int __k64_absolute_path(char *,const char *);
extern char *strdup(const char *);
extern char *strchr(const char *,int);
extern char *strcpy(char *,const char *);
extern void free(void *);

typedef struct {
    char *path;
    long handle;
    unsigned refs;
    int global;
} Module;
static Module modules[8];      /* MM_NATIVE_LIBRARY_SLOTS */
static int used;
static volatile int busy;
static struct { long tid; char *message; } errors[16]; /* PROCESS_THREAD_LIMIT */

static char *error_message(char *msg) {
    ThreadIdentity t=k64_call6(10,33,0,0,0,0,0);
    if((unsigned long)t.slot>=16) return 0;
    char *old=errors[t.slot].tid==t.tid?errors[t.slot].message:0;
    errors[t.slot].tid=t.tid;
    errors[t.slot].message=msg;
    return old;
}
char *dlerror(void) { return error_message(0); }

static void acquire(void) {
    for(;;) {
        int v=1;
        __asm__ volatile("xchgl %0,%1" : "+r"(v), "+m"(busy) : : "memory");
        if(!v) return;
        k64_call(10,4,0,0,0);
    }
}
static void release(void) {
    __asm__ volatile("" : : : "memory");
    busy=0;
}
static int same_path(const char *a,const char *b) {
    while(*a && *b) {
        unsigned x=(unsigned char)*a++,y=(unsigned char)*b++;
        if(x>='a' && x<='z') x-=32;
        if(y>='a' && y<='z') y-=32;
        if(x!=y) return 0;
    }
    return *a==*b;
}

void *dlopen(const char *file,int flags) {
    int binding=flags&(RTLD_LAZY|RTLD_NOW);
    if((flags&~(RTLD_LAZY|RTLD_NOW|RTLD_GLOBAL)) ||
       (binding!=RTLD_LAZY && binding!=RTLD_NOW)) {
        error_message("Invalid loader flags");
        return 0;
    }
    if(!file) return (void *)-1;  /* search the global scope */
    char path[4096];
    if(!*file) { error_message("Empty module name"); return 0; }
    if(!strchr(file,'/')) {
        unsigned n=0;
        strcpy(path,"/LIB/");
        while(file[n] && n<sizeof(path)-6) { path[5+n]=file[n]; n++; }
        if(file[n]) { error_message("Module name too long"); return 0; }
        path[5+n]=0;
    } else if(__k64_absolute_path(path,file)<0) {
        error_message("Invalid module path");
        return 0;
    }
    acquire();
    long handle=0;
    for(int i=0;i<used;i++) {
        Module *m=modules+i;
        if(!same_path(m->path,path)) continue;
        if(m->refs==~0u) error_message("Too many module references");
        else {
            m->refs++;
            m->global|=flags&RTLD_GLOBAL;
            handle=m->handle;
        }
        release();
        return (void *)handle;
    }
    if(used==8) error_message("Module table full");
    else {
        char *copy=strdup(path);
        if(!copy) error_message("Out of memory");
        else {
            handle=k64_call(10,23,(long)path,0,0);
            if(handle<=0) {
                free(copy);
                error_message(handle==-3?"Module not found":"Cannot load module");
                handle=0;
            } else {
                Module *m=modules+used++;
                m->path=copy;
                m->handle=handle;
                m->refs=1;
                m->global=flags&RTLD_GLOBAL;
            }
        }
    }
    release();
    return (void *)handle;
}

void *dlsym(void *handle,const char *name) {
    if(!name || !*name) { error_message("Empty symbol name"); return 0; }
    int scope=!handle || handle==(void *)-1, known=scope;
    acquire();
    long addr=0;
    for(int i=0;i<used;i++) {
        Module *m=modules+i;
        if(scope?!m->global:m->handle!=(long)handle) continue;
        known=1;
        addr=k64_call(10,29,m->handle,(long)name,0);
        if(addr>0) break;
    }
    release();
    if(addr>0) return (void *)addr;
    error_message(known?"Symbol not found":"Invalid module handle");
    return 0;
}

int dlclose(void *handle) {
    if(handle==(void *)-1) return 0;
    acquire();
    for(int i=0;i<used;i++) {
        Module *m=modules+i;
        if(m->handle!=(long)handle) continue;
        if(m->refs==1) {
            if(k64_call(10,25,m->handle,0,0)<0) {
                release();
                error_message("Module close failed");
                return -1;
            }
            free(m->path);
            --used;
            for(;i<used;i++) modules[i]=modules[i+1];
        } else --m->refs;
        release();
        return 0;
    }
    release();
    error_message("Invalid module handle");
    return -1;
}
