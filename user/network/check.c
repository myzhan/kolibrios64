// Exercise network.inc's hints, ownership and cancellation without host DNS.
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#define getaddrinfo k64_getaddrinfo
#define freeaddrinfo k64_freeaddrinfo
#define inet_addr k64_inet_addr
#define inet_ntoa k64_inet_ntoa
#include "network.c"

static unsigned long now;
static int live,blocks,budget=-1;
Reply native_call(long n,long op,long a,long b,long c) {
    (void)b; (void)c;
    if(n==10 && op==48) {
        if(!budget) return (Reply){-1,0};
        if(budget>0) budget--;
        blocks++;
        return (Reply){(long)memset(malloc(a),0xab,a),0};
    }
    if(n==10 && op==49) { free((void*)a); blocks--; }
    else if(n==13 && op==164) return (Reply){0,now};
    else if(n==13 && op==25) ((unsigned*)a)[3]=1;
    else if(n==13 && op==187) {
        unsigned slot=(live&1)?2:1;
        if(live&slot) return (Reply){-5,0};
        live|=slot;
        return (Reply){slot,49152+slot};
    } else if(n==13 && op==190) { assert(live&a); live&=~a; }
    else assert(0);
    return (Reply){0,0};
}
long dns_send(const void *data,unsigned n,unsigned server,unsigned handle) {
    assert(live&handle);
    assert(data && n>12 && server==1);
    return n;
}
long dns_receive(void *packet,unsigned server,unsigned handle) {
    assert(live&handle);
    assert(packet && server==1);
    return -12;
}
int main(void) {
    assert(inet_addr("127.1")==0x0100007f);
    assert(inet_addr("0177.0x0.1")==0x0100007f);
    assert(!strcmp(inet_ntoa(inet_addr("0xc0000201")),"192.0.2.1"));
    assert(inet_addr("1.256.2.3")==~0u && inet_addr("4294967296")==~0u);
    assert(inet_addr("10..2")==~0u && inet_addr("09")==~0u);
    addrinfo *list=0,h={.ai_flags=AI_PASSIVE};
    assert(!getaddrinfo(0,"65535",&h,&list));
    assert(list->ai_protocol==6 && list->ai_next->ai_protocol==17);
    assert(list->ai_addr->sin_port==65535 && !list->ai_addr->sin_addr);
    freeaddrinfo(list);
    h.ai_flags=AI_CANONNAME|AI_NUMERICHOST;
    assert(!getaddrinfo("255.255.255.255","53",&h,&list));
    assert(!strcmp(list->ai_canonname,"255.255.255.255"));
    assert(!list->ai_next->ai_canonname && list->ai_addr->sin_port==0x3500);
    addrinfo *tail=list->ai_next;
    list->ai_next=0;
    freeaddrinfo(tail);
    freeaddrinfo(list);
    assert(getaddrinfo("x.test",0,&h,&list)==EAI_NONAME && !list);
    assert(getaddrinfo(0,"53",&h,&list)==EAI_BADFLAGS);
    h.ai_flags=0; h.ai_family=10;
    assert(getaddrinfo("127.1",0,&h,&list)==EAI_FAMILY);
    h.ai_family=0; h.ai_socktype=SOCK_STREAM; h.ai_protocol=IPPROTO_UDP;
    assert(getaddrinfo("127.1",0,&h,&list)==EAI_SOCKTYPE);
    assert(getaddrinfo("127.1","65536",0,&list)==EAI_NONAME);
    assert(!getaddrinfo("127.1",0,0,&list));
    assert(!list->ai_next && !list->ai_canonname && !list->ai_addr->sin_port);
    assert(!memcmp(list->ai_addr->sin_zero,(Byte[8]){0},8));
    freeaddrinfo(list);
    budget=1;
    assert(getaddrinfo("127.1","80",0,&list)==EAI_MEMORY && !blocks && !list);
    gai_request r,second;
    assert(getaddrinfo_start("x.test",0,0,&list,&r)==-1);
    assert(getaddrinfo_start("y.test",0,0,&list,&second)==-1 && live==3);
    assert(r.active!=second.active);
    gai_request third;
    assert(getaddrinfo_start("z.test",0,0,&list,&third)==EAI_AGAIN && live==3);
    assert(getaddrinfo_process(&r,&list)==-1);
    getaddrinfo_abort(&r);
    getaddrinfo_abort(&r);
    assert(live==2 && getaddrinfo_process(&second,&list)==-1);
    getaddrinfo_abort(&second);
    assert(!live && getaddrinfo_start("x.test",0,0,&list,&r)==-1);
    now=500;
    assert(getaddrinfo_process(&r,&list)==EAI_AGAIN && !live);
    Byte packet[512]={0};
    for(unsigned n=0;n<sizeof packet;n++) {
        char out[254];
        decode(packet,n,12,out);
        if(n<256) packet[12]=n;
    }
}
