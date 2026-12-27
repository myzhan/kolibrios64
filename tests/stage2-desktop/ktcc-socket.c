/* Run entirely over loopback and kernel duplex queues. */
#include <clayer/network.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>

static void resolve(void) {
    assert(sizeof(struct sockaddr)==16 && sizeof(optstruct)==13);
    assert(sizeof(addrinfo)==48 && offsetof(addrinfo,ai_addr)==32);
    assert(inet_addr("127.1")==0x0100007f);
    assert(!strcmp(inet_ntoa(0x0100007f),"127.0.0.1"));
    assert(inet_addr("256.0.0.1")==~0u);
    addrinfo *list=0,h={0};
    h.ai_flags=AI_CANONNAME;
    assert(!getaddrinfo("localhost","32001",&h,&list));
    assert(list && list->ai_next && !list->ai_next->ai_next);
    assert(list->ai_socktype==SOCK_STREAM && list->ai_next->ai_protocol==IPPROTO_UDP);
    assert(list->ai_addr->sin_port==htons(32001));
    assert(!strcmp(list->ai_canonname,"localhost"));
    freeaddrinfo(list);
    h.ai_flags=AI_NUMERICHOST;
    assert(getaddrinfo("name.test",0,&h,&list)==EAI_NONAME && !list);
    h.ai_family=AF_INET6;
    assert(getaddrinfo("localhost",0,&h,&list)==EAI_FAMILY);
    gai_request r;
    assert(!getaddrinfo_start("127.1","80",0,&list,&r));
    assert(list && !r.active);
    freeaddrinfo(list);
    getaddrinfo_abort(&r);
    assert(getaddrinfo_process(&r,&list)==EAI_BADHINTS);
    puts("resolver OK");
}
static void pairs(void) {
    int a,b;
    int guard[3]={1,2,3};
    int *slot=guard+1;
    __asm__ volatile("movl $9,%0":"=a"(*slot));
    __asm__ volatile("addl $3,%0":"+m"(*slot));
    assert(guard[0]==1 && guard[1]==12 && guard[2]==3);
    char data[8]={0};
    for(int i=0;i<128;i++) {
        int first=socketpair(&a,&b);
        assert(first==a && a>0 && b>0 && a!=b);
        assert(recv(b,data,1,MSG_DONTWAIT)==-1 && errno==EWOULDBLOCK);
        assert(send(a,"data",4,0)==4);
        assert(recv(b,0,0,MSG_PEEK)==4);
        assert(send(b,"abc",3,0)==3);
        assert(recv(a,data,3,0)==3 && !memcmp(data,"abc",3));
        assert(!close(a) && close(a)<0);
        assert(recv(b,data,8,0)==4 && !memcmp(data,"data",4));
        assert(recv(b,data,8,0)==0);
        assert(send(b,"!",1,0)<0 && errno==ECONNABORTED);
        assert(!close(b));
    }
    puts("pairs OK");
}
static void datagrams(void) {
    int a=socket(AF_INET,SOCK_DGRAM,0),b=socket(AF_INET,SOCK_DGRAM|SO_NONBLOCK,IPPROTO_UDP);
    struct sockaddr x={AF_INET,0,0x0100007f,0},y=x;
    char data[16];
    assert(a>0 && b>0 && a!=b);
    assert(!bind(a,&x,16) && !getsockname(a,&x,16) && x.sin_port);
    assert(bind(b,&x,16)<0 && errno==EADDRINUSE);
    assert(!bind(b,&y,16) && !getsockname(b,&y,16) && y.sin_port!=x.sin_port);
    assert(!connect(a,&y,16) && !connect(b,&x,16));
    assert(recv(b,data,16,0)<0 && errno==EWOULDBLOCK);
    optstruct opt={IPPROTO_IP,IP_TTL,1,51};
    assert(!setsockopt(a,&opt));
    opt.options=0;
    assert(!getsockopt(a,&opt) && opt.options==51);
    assert(send(a,"hello",5,0)==5 && recv(b,0,0,MSG_PEEK)==5);
    assert(recv(b,data,4,0)<0 && errno==EMSGSIZE);
    assert(recv(b,data,16,0)==5 && !memcmp(data,"hello",5));
    assert(send(b,"reply",5,0)==5 && recv(a,data,5,0)==5 && !memcmp(data,"reply",5));
    assert(send(b,data,65508,0)<0 && errno==EMSGSIZE);
    assert(!close(a) && !close(b));
    puts("datagrams OK");
}
static void nonblocking(void) {
    int server=socket(AF_INET,SOCK_STREAM,0);
    int client=socket(AF_INET,SOCK_STREAM|SO_NONBLOCK,0);
    struct sockaddr x={AF_INET,0,0,0};
    char data;
    assert(server>0 && client>0);
    assert(!bind(server,&x,16) && !getsockname(server,&x,16) && x.sin_port);
    assert(!listen(server,1));
    x.sin_addr=0x0100007f;
    assert(connect(client,&x,16)<0 && errno==EINPROGRESS);
    int accepted=accept(server,0,0);
    assert(accepted>0);
    assert(!connect(client,&x,16));
    assert(connect(client,&x,16)<0 && errno==EISCONN);
    assert(send(client,"a",1,0)==1 && recv(accepted,&data,1,0)==1 && data=='a');
    assert(!close(client) && !close(accepted) && !close(server));
    puts("nonblocking OK");
}
static void streams(void) {
    int server=socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);
    int client=socket(AF_INET,SOCK_STREAM,0);
    struct sockaddr x={AF_INET,htons(32001),0x0100007f,0},y={AF_INET,0,0x0100007f,0},peer;
    char data[16];
    assert(server>0 && client>0 && server!=client);
    optstruct ttl={IPPROTO_IP,IP_TTL,1,47},nb={SOL_SOCKET,SO_NONBLOCK,1,1};
    assert(!setsockopt(server,&ttl) && !setsockopt(server,&nb));
    assert(!bind(server,&x,16));
    assert(bind(client,&x,16)<0 && errno==EADDRINUSE);
    assert(!bind(client,&y,16) && !getsockname(client,&y,16) && y.sin_port);
    assert(!listen(server,2));
    assert(accept(server,0,0)<0 && errno==EWOULDBLOCK);
    nb.options=0;
    assert(!setsockopt(server,&nb));
    assert(!connect(client,&x,16));
    int accepted=accept(server,&peer,16);
    assert(accepted>0 && !memcmp(&peer,&y,16));
    assert(!getpeername(client,&peer,16) && !memcmp(&peer,&x,16));
    ttl.options=0;
    assert(!getsockopt(accepted,&ttl) && ttl.options==47);
    assert(!close(server));
    assert(recv(client,0,0,MSG_PEEK|MSG_DONTWAIT)<0 && errno==EWOULDBLOCK);
    assert(send(client,"request",7,0)==7);
    assert(recv(accepted,0,0,MSG_PEEK)==7);
    assert(recv(accepted,data,7,0)==7 && !memcmp(data,"request",7));
    assert(send(accepted,"reply",5,0)==5 && !close(accepted));
    assert(recv(client,data,5,0)==5 && !memcmp(data,"reply",5));
    assert(recv(client,data,16,0)==0 && !close(client));
    puts("streams OK");
}
int main(void) {
    assert(socket(AF_INET6,SOCK_STREAM,0)<0 && errno==EOPNOTSUPP);
    resolve();
    pairs();
    datagrams();
    nonblocking();
    streams();
    return 0;
}
