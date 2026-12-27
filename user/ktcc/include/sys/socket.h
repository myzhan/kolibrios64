/* Copyright (C) 2019-2021 Logaev Maxim (turbocat2001), GPLv2
 * Native counterpart of ktcc/libc.obj/include/sys/socket.h. */
#ifndef K64_SYS_SOCKET_H
#define K64_SYS_SOCKET_H
#include <stddef.h>
#include <errno.h>

#define SOCK_STREAM 1
#define SOCK_DGRAM 2
#define SOCK_RAW 3
#define IPPROTO_IP 0
#define IPPROTO_ICMP 1
#define IPPROTO_TCP 6
#define IPPROTO_UDP 17
#define IPPROTO_RAW 255
#define IP_TTL 2
#define AF_UNSPEC 0
#define AF_LOCAL 1
#define AF_INET 2
#define AF_INET4 2
#define AF_INET6 10
#define PF_UNSPEC AF_UNSPEC
#define PF_LOCAL AF_LOCAL
#define PF_INET AF_INET
#define PF_INET4 AF_INET4
#define PF_INET6 AF_INET6
#define MSG_NOFLAG 0
#define MSG_PEEK 2
#define MSG_DONTWAIT 0x40
#define SOL_SOCKET 0xffff
#define SO_BINDTODEVICE (1u << 9)
#define SO_NONBLOCK (1u << 31)
#define INADDR_ANY 0
#define PORT(n) ((unsigned short)((((unsigned)(n)&255)<<8)|(((unsigned)(n)>>8)&255)))
static inline unsigned short htons(unsigned short port) { return PORT(port); }
static inline unsigned short ntohs(unsigned short port) { return PORT(port); }
static inline unsigned htonl(unsigned ip) { return ((unsigned)PORT(ip)<<16)|PORT(ip>>16); }
static inline unsigned ntohl(unsigned ip) { return htonl(ip); }

#pragma pack(push,1)
struct sockaddr {
    unsigned short sin_family, sin_port;
    unsigned sin_addr;
    unsigned long long sin_zero;
};
typedef struct {
    unsigned level,optionname,optlenght;
    unsigned char options;
} optstruct;
#pragma pack(pop)

int socket(int domain,int type,int protocol);
int close(int fd);
int bind(int fd,const struct sockaddr *address,int length);
int listen(int fd,int backlog);
int connect(int fd,const struct sockaddr *address,int length);
int accept(int fd,struct sockaddr *address,int length);
int send(int fd,const void *data,size_t length,int flags);
int recv(int fd,void *data,size_t length,int flags);
int setsockopt(int fd,const optstruct *option);
int getsockopt(int fd,optstruct *option);
int socketpair(int *left,int *right);
int getsockname(int fd,struct sockaddr *address,int length);
int getpeername(int fd,struct sockaddr *address,int length);
#endif
