/* SPDX-License-Identifier: BSD-2-Clause
 * XD Pascal Network unit. Address lists and DNS requests use NETWORK.K64. */
#ifndef XDPK_NETWORK_H
#define XDPK_NETWORK_H

enum {
    xp_sock_stream=1, xp_sock_dgram=2, xp_sock_raw=3,
    xp_ipproto_ip=0, xp_ipproto_icmp=1, xp_ipproto_tcp=6,
    xp_ipproto_udp=17, xp_ipproto_raw=255, xp_ip_ttl=2,
    xp_af_unspec=0, xp_af_local=1, xp_af_inet4=2, xp_af_inet6=10,
    xp_pf_unspec=0, xp_pf_local=1, xp_pf_inet4=2, xp_pf_inet6=10,
    xp_ai_passive=1, xp_ai_canonname=2, xp_ai_numerichost=4,
    xp_ai_numericserv=8, xp_ai_addrconfig=0x400
};

typedef struct { unsigned char v[8]; } xp_sockpadding;
typedef struct { unsigned char v[16]; } xp_reqpadding;
typedef struct {
    unsigned short sin_family,sin_port;
    int sin_addr;
    xp_sockpadding sin_zero;
} xp_tsockaddr,*xp_psockaddr;
typedef struct xp_addrinfo {
    int ai_flags,ai_family,ai_socktype,ai_protocol,ai_addrlen;
    char *ai_canonname;
    xp_psockaddr ai_addr;
    struct xp_addrinfo *ai_next;
} xp_taddrinfo,*xp_paddrinfo;

/* The native resolver owns one UDP endpoint per pending operation.
 * Store its private request inline, valid until process or abort. */
typedef struct {
    unsigned long deadline;
    unsigned server,length;
    int flags,socktype,service;
    unsigned active;
    char name[254];
    unsigned char query[272];
} xp_dns_request;
typedef struct {
    int socketnum;
    unsigned short reqid;
    unsigned char socktype,reserved1;
    int service,flags;
    xp_reqpadding reserved;
    xp_dns_request request;
} xp_treqdata,*xp_preqdata;

static void *xp_net_symbol(const char *name) {
    static long module=-1;
    return xp_export(&module,"/LIB/NETWORK.K64",name);
}
static void xp_network_initialization(void) {
    int (*init)(void)=xp_net_symbol("lib_init");
    if(init) init();
}
static int xp_inet_addr(char *name) {
    int (*fn)(char *)=xp_net_symbol("inet_addr");
    return fn ? fn(name) : -1;
}
static char *xp_inet_ntoa(int address) {
    char *(*fn)(int)=xp_net_symbol("inet_ntoa");
    return fn ? fn(address) : 0;
}
static int xp_getaddrinfo(char *host,char *service,xp_paddrinfo hints,xp_paddrinfo *result) {
    int (*fn)(char *,char *,xp_paddrinfo,xp_paddrinfo *)=xp_net_symbol("getaddrinfo");
    if(result) *result=0;
    return fn ? fn(host,service,hints,result) : 4;
}
static void xp_freeaddrinfo(xp_paddrinfo list) {
    void (*fn)(xp_paddrinfo)=xp_net_symbol("freeaddrinfo");
    if(fn && list) fn(list);
}
static int xp_getaddrinfo_start(char *host,char *service,xp_paddrinfo hints,
                                xp_paddrinfo *result,xp_preqdata data) {
    int (*fn)(char *,char *,xp_paddrinfo,xp_paddrinfo *,xp_dns_request *)=
        xp_net_symbol("getaddrinfo_start");
    if(result) *result=0;
    if(!data) return 12;
    memset(data,0,sizeof *data);
    if(!fn) return 4;
    xp_dns_request *r=&data->request;
    int status=fn(host,service,hints,result,r);
    data->socketnum=r->active;
    data->reqid=(r->query[0]<<8)|r->query[1];
    data->socktype=r->socktype;
    data->service=r->service;
    data->flags=r->flags;
    return status;
}
static int xp_getaddrinfo_process(xp_preqdata data,xp_paddrinfo *result) {
    int (*fn)(xp_dns_request *,xp_paddrinfo *)=xp_net_symbol("getaddrinfo_process");
    if(result) *result=0;
    if(!data) return 12;
    if(!fn) return 4;
    int status=fn(&data->request,result);
    data->socketnum=data->request.active;
    return status;
}
static void xp_getaddrinfo_abort(xp_preqdata data) {
    void (*fn)(xp_dns_request *)=xp_net_symbol("getaddrinfo_abort");
    if(fn && data) {
        fn(&data->request);
        data->socketnum=0;
    }
}

#endif
