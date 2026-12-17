// Original develop/libraries/network/examples/nslookup.asm console sample.
// Keep the interactive prompt; a hostname argument also permits one query.
#include "coff-tools.h"
#include "network.h"
extern long native_call(long,long,long,long,long);
#define OS(n,a,b,c,d) native_call(n,a,(long)(b),(long)(c),(long)(d))
#define METHODS(X) X(lib_init) X(inet_addr) X(inet_ntoa) X(getaddrinfo) \
    X(getaddrinfo_start) X(getaddrinfo_process) X(getaddrinfo_abort) X(freeaddrinfo)
#define METHOD(fn) __typeof__(&fn) fn;
static struct { METHODS(METHOD) } api;
static int show(const char *host,const char *service,int status,addrinfo *list);
static int query(const char *host,const char *service,int async) {
    addrinfo *list=0;
    addrinfo hints={.ai_flags=AI_CANONNAME};
    int status;
    if(async) {
        gai_request request;
        status=api.getaddrinfo_start(host,service,&hints,&list,&request);
        while(status<0) {
            OS(10,4,1,0,0);
            status=api.getaddrinfo_process(&request,&list);
        }
    } else status=api.getaddrinfo(host,service,&hints,&list);
    return show(host,service,status,list);
}
static int show(const char *host,const char *service,int status,addrinfo *list) {
    if(status || !list) { print("Name resolution failed.\n"); return 1; }
    print("IP address(es): ");
    for(addrinfo *p=list;p;p=p->ai_next) {
        if(p!=list) print(", ");
        print(api.inet_ntoa(p->ai_addr->sin_addr));
        if(service) {
            print(":"); print(service);
            print(p->ai_protocol==IPPROTO_TCP?"/tcp":"/udp");
        }
    }
    print("\n");
    if(list->ai_canonname && !same(list->ai_canonname,host)) {
        print("Canonical name: "); print(list->ai_canonname); print("\n");
    }
    api.freeaddrinfo(list);
    return 0;
}
// Start every lookup before polling. Report in argument order even if
// the DNS server returns a later answer first.
static int parallel(int count,char **names) {
    typedef struct { gai_request request; addrinfo *list; int status; } Job;
    long block=OS(10,48,(unsigned long)count*sizeof(Job),0,0);
    if(block<=0) { print("Cannot allocate query list.\n"); return 1; }
    Job *jobs=(Job*)block;
    int failed=0,pending;
    addrinfo hints={.ai_flags=AI_CANONNAME};
    for(int i=0;i<count;i++)
        jobs[i].status=api.getaddrinfo_start(names[i],0,&hints,&jobs[i].list,&jobs[i].request);
    do {
        pending=0;
        for(int i=0;i<count;i++) {
            if(jobs[i].status!=-1) continue;
            jobs[i].status=api.getaddrinfo_process(&jobs[i].request,&jobs[i].list);
            if(jobs[i].status==-1) pending++;
        }
        if(pending) OS(10,4,1,0,0);
    } while(pending);
    for(int i=0;i<count;i++) {
        print(names[i]); print(": ");
        failed|=show(names[i],0,jobs[i].status,jobs[i].list);
    }
    OS(10,49,block,0,0);
    return failed;
}
static int run(long h,int count) {
#define RESOLVE(fn) api.fn=(void*)OS(10,29,h,#fn,0); if((long)api.fn<=0) return 1;
    METHODS(RESOLVE)
    if(api.lib_init()) return 1;
    if(count) {
        if(count>=2 && same(paths[0],"-p"))
            return parallel(count-1,paths+1);
        int async=count>0 && same(paths[0],"-a");
        if(count<=async || count>async+2 || *paths[async]=='-') {
            print("lookup [-a] HOST [PORT]\nlookup -p HOST ...\nWithout arguments, enter names until a blank line.\n");
            return 1;
        }
        return query(paths[async],count>async+1?paths[async+1]:0,async);
    }
    char name[254];
    for(;;) {
        unsigned n=0;
        print("Host name to resolve: ");
        for(;;) {
            char c;
            if(OS(14,0,&c,1,0)!=1 || c==27) return 0;
            if(c==10) break;
            if(c==8 && n) { n--; print("\b \b"); }
            if(c>=32 && c<127 && n<253) { name[n++]=c; console_out(&c,1); }
        }
        print("\n");
        if(!n) return 0;
        name[n]=0;
        query(name,0,0);
    }
}
int tool_main(const char *args) {
    long h=OS(10,23,"/LIB/NETWORK.K64",0,0);
    if(h<=0) { print("Cannot load NETWORK.K64\n"); return 1; }
    int status=run(h,split_args(args));
    OS(10,25,h,0,0);
    return status;
}
