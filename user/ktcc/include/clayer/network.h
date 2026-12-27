/* KTCC libc.obj clayer/network.h using the native NETWORK.K64 ABI. */
#ifndef KOLIBRI_NETWORK_H
#define KOLIBRI_NETWORK_H
#include <sys/socket.h>
#include <sys/dll.h>

#define EAI_ADDRFAMILY 1
#define EAI_AGAIN 2
#define EAI_BADFLAGS 3
#define EAI_FAIL 4
#define EAI_FAMILY 5
#define EAI_MEMORY 6
#define EAI_NONAME 8
#define EAI_SERVICE 9
#define EAI_SOCKTYPE 10
#define EAI_BADHINTS 12
#define EAI_PROTOCOL 13
#define EAI_OVERFLOW 14
#define AI_PASSIVE 1
#define AI_CANONNAME 2
#define AI_NUMERICHOST 4
#define AI_NUMERICSERV 8
#define AI_ADDRCONFIG 0x400
#define AI_SUPPORTED 0x40f

#pragma pack(push,1)
struct ARP_entry {
    unsigned IP;
    unsigned char MAC[6];
    unsigned short status,TTL;
};
#pragma pack(pop)

/* The library owns the entire list, including the inline socket addresses. */
typedef struct addrinfo {
    int ai_flags,ai_family,ai_socktype,ai_protocol;
    unsigned ai_addrlen;
    char *ai_canonname;
    struct sockaddr *ai_addr;
    struct addrinfo *ai_next;
} addrinfo;
typedef struct {
    unsigned long deadline;
    unsigned server,length;
    int flags,socktype,service;
    unsigned active;
    char name[254];
    unsigned char query[272];
} gai_request;

unsigned inet_addr(const char *name);
char *inet_ntoa(unsigned address);
int getaddrinfo(const char *host,const char *service,const addrinfo *h,addrinfo **result);
int getaddrinfo_start(const char *host,const char *service,const addrinfo *h,
                                    addrinfo **result,gai_request *request);
int getaddrinfo_process(gai_request *request,addrinfo **result);
void getaddrinfo_abort(gai_request *request);
void freeaddrinfo(addrinfo *list);
#endif
