/* KTCC resolver entry points, shared by all translation units. */
#include <clayer/network.h>

static inline void *k64_network_symbol(const char *name)
{
    static ksys_dll_t *volatile cached;
    ksys_dll_t *table=cached;
    if (!table) {
        table=_ksys_dlopen("/LIB/NETWORK.K64");
        if (!table) return NULL;
        ksys_dll_t *old=NULL;
        __asm__ volatile("lock cmpxchgq %2,%1"
                         : "+a"(old), "+m"(cached) : "r"(table) : "memory","cc");
        if (old) { _ksys_dlclose(table); table=old; }
    }
    return _ksys_dlsym(table,name);
}
unsigned inet_addr(const char *name)
{
    typedef unsigned (*fn)(const char *);
    fn call=(fn)k64_network_symbol("inet_addr");
    return call ? call(name) : ~0u;
}
char *inet_ntoa(unsigned address)
{
    typedef char *(*fn)(unsigned);
    fn call=(fn)k64_network_symbol("inet_ntoa");
    return call ? call(address) : NULL;
}
int getaddrinfo(const char *host,const char *service,const addrinfo *h,addrinfo **result)
{
    typedef int (*fn)(const char *,const char *,const addrinfo *,addrinfo **);
    fn call=(fn)k64_network_symbol("getaddrinfo");
    if (result) *result=NULL;
    return call ? call(host,service,h,result) : EAI_FAIL;
}
int getaddrinfo_start(const char *host,const char *service,const addrinfo *h,
                                    addrinfo **result,gai_request *request)
{
    typedef int (*fn)(const char *,const char *,const addrinfo *,addrinfo **,gai_request *);
    fn call=(fn)k64_network_symbol("getaddrinfo_start");
    if (result) *result=NULL;
    return call ? call(host,service,h,result,request) : EAI_FAIL;
}
int getaddrinfo_process(gai_request *request,addrinfo **result)
{
    typedef int (*fn)(gai_request *,addrinfo **);
    fn call=(fn)k64_network_symbol("getaddrinfo_process");
    if (result) *result=NULL;
    return call ? call(request,result) : EAI_FAIL;
}
void getaddrinfo_abort(gai_request *request)
{
    typedef void (*fn)(gai_request *);
    fn call=(fn)k64_network_symbol("getaddrinfo_abort");
    if (call) call(request);
}
void freeaddrinfo(addrinfo *list)
{
    typedef void (*fn)(addrinfo *);
    fn call=(fn)k64_network_symbol("freeaddrinfo");
    if (call) call(list);
}
