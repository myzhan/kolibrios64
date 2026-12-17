// Native port of programs/network.inc. Addresses and ports are in wire order.
#pragma once
enum { AF_UNSPEC=0, AF_INET4=2, AF_INET6=10, SOCK_STREAM=1, SOCK_DGRAM=2,
       IPPROTO_TCP=6, IPPROTO_UDP=17 };
enum { AI_PASSIVE=1, AI_CANONNAME=2, AI_NUMERICHOST=4, AI_NUMERICSERV=8,
       AI_ADDRCONFIG=0x400, AI_SUPPORTED=0x40f };
enum { EAI_ADDRFAMILY=1, EAI_AGAIN=2, EAI_BADFLAGS=3, EAI_FAIL=4, EAI_FAMILY=5,
       EAI_MEMORY=6, EAI_NONAME=8, EAI_SERVICE=9, EAI_SOCKTYPE=10,
       EAI_BADHINTS=12, EAI_PROTOCOL=13, EAI_OVERFLOW=14 };
typedef struct {
    unsigned short sin_family,sin_port;
    unsigned sin_addr;
    unsigned char sin_zero[8];
} sockaddr_in;
typedef struct addrinfo {
    int ai_flags,ai_family,ai_socktype,ai_protocol;
    unsigned ai_addrlen;
    char *ai_canonname;
    sockaddr_in *ai_addr;
    struct addrinfo *ai_next;
} addrinfo;
// Keep the request at its original address until completion or abort.
// Each live request owns a UDP handle. -1 means still pending.
typedef struct {
    unsigned long deadline;
    unsigned server,length;
    int flags,socktype,service;
    unsigned active;
    char name[254];
    unsigned char query[272];
} gai_request;
int lib_init(void);
unsigned inet_addr(const char *);
char *inet_ntoa(unsigned);
int getaddrinfo(const char *,const char *,const addrinfo *,addrinfo **);
int getaddrinfo_start(const char *,const char *,const addrinfo *,addrinfo **,gai_request *);
int getaddrinfo_process(gai_request *,addrinfo **);
void getaddrinfo_abort(gai_request *);
void freeaddrinfo(addrinfo *);
