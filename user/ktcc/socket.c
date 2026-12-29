/* Native backend for ktcc/libc.obj/source/sys/socket.c. Each descriptor
 * retains a full-width kernel handle. Socket pairs use the duplex pipe ABI. */
#include <sys/socket.h>

typedef struct { long value,extra; } SocketResult;
extern SocketResult k64_call6(long,long,long,long,long,long,long);
#define NET(op,a,b,h) k64_call6(13,op,(long)(a),(long)(b),h,0,0).value
#define UDP(op,a,b,h) k64_call6(13,op,(long)(a),(long)(b),0,0,h).value
enum { FRESH,BOUND,LISTENING,CONNECTING,CONNECTED };
enum { LOCAL_PAIR=4, FD_FIRST=3, FD_LIMIT=256, AGAIN=-12, SOCKET_BASE=0x7e000000 };
enum { DGRAM_READ=1<<20, STREAM_READ=1<<21, STREAM_WRITE=1<<22, PAIR_READ=128 };
typedef struct {
    int type,state,nonblock,ttl;
    long handle;
    struct sockaddr local,peer;
} Socket;
static Socket sockets[FD_LIMIT];
/* The descriptor layer stays independent of the optional network library.
   Only install the handler on first use. Keep the kernel's raw endpoint
   numbers, stdio and regular files disjoint from these libc sockets. */
extern long (*__k64_socket_io)(int,void *,size_t,int);
static long socket_io(int fd,void *data,size_t n,int op);

static int fail(int code) { errno=code; return -1; }
static int error(long rc) {
    switch(rc) {
    case -2: return fail(ENOMEM);
    case -3: return fail(ENOTCONN);
    case -7: return fail(ECONNRESET);
    case -10: return fail(EMSGSIZE);
    case -11: return fail(EFAULT);
    case AGAIN: return fail(EWOULDBLOCK);
    case -18: return fail(ECONNABORTED);
    default: return fail(EINVAL);
    }
}
static Socket *lookup(int fd) {
    if(fd>=SOCKET_BASE+FD_FIRST && fd<SOCKET_BASE+FD_LIMIT && sockets[fd-SOCKET_BASE].type>0)
        return &sockets[fd-SOCKET_BASE];
    fail(EINVAL);
    return 0;
}
static int allocate(int type,int nonblock) {
    for(int i=FD_FIRST;i<FD_LIMIT;i++) {
        Socket *s=&sockets[i];
        int old=0;
        __asm__ volatile("lock cmpxchgl %2,%1" : "+a"(old), "+m"(s->type)
                         : "r"(-1) : "memory","cc");
        if(old) continue;
        s->handle=0;
        s->state=FRESH;
        s->nonblock=nonblock;
        s->ttl=128;
        s->local=(struct sockaddr){AF_INET4,0,0,0};
        s->peer=s->local;
        s->type=type;
        __k64_socket_io=socket_io;
        return SOCKET_BASE+i;
    }
    return fail(ENOBUFS);
}
int socket(int domain,int type,int protocol) {
    int nonblock=!!(type&SO_NONBLOCK);
    type&=~SO_NONBLOCK;
    if(domain!=AF_INET4 || (type!=SOCK_STREAM && type!=SOCK_DGRAM) ||
       (protocol && protocol!=(type==SOCK_STREAM ? IPPROTO_TCP : IPPROTO_UDP)))
        return fail(EOPNOTSUPP);
    return allocate(type,nonblock);
}
static long socket_io(int fd,void *data,size_t n,int op) {
    Socket *s=lookup(fd);
    if(!s) return fail(EBADF);
    if(op==0) return recv(fd,data,n,0);
    if(op==1) return send(fd,data,n,0);
    if(op!=2) return fail(ESPIPE);
    long rc=0;
    if(s->handle) {
        if(s->type==LOCAL_PAIR) rc=k64_call6(10,21,s->handle,0,0,0,0).value;
        else if(s->type==SOCK_DGRAM) rc=NET(190,s->handle,0,0);
        else rc=NET(55,0,0,s->handle);
    }
    s->type=0;
    return rc<0 ? error(rc) : 0;
}
int socketpair(int *left,int *right) {
    if(!left || !right || left==right) return fail(EINVAL);
    int a=allocate(LOCAL_PAIR,0);
    if(a<0) return -1;
    int b=allocate(LOCAL_PAIR,0);
    if(b<0) { close(a); return -1; }
    SocketResult pair=k64_call6(10,83,0,0,0,0,0);
    if(pair.value<=0) { close(a); close(b); return error(pair.value); }
    sockets[a-SOCKET_BASE].handle=pair.value;
    sockets[b-SOCKET_BASE].handle=pair.extra;
    sockets[a-SOCKET_BASE].state=sockets[b-SOCKET_BASE].state=CONNECTED;
    *left=a;
    *right=b;
    return a; /* original KTCC returns the first descriptor */
}
static long ttl(Socket *s,int value) {
    if(!s->handle) return value ? value : s->ttl;
    if(s->type==SOCK_DGRAM) return UDP(202,value,0,s->handle);
    return NET(203,value,0,s->handle);
}
int setsockopt(int fd,const optstruct *o) {
    Socket *s=lookup(fd);
    if(!s) return -1;
    if(!o || !o->optlenght) return fail(EINVAL);
    if(o->level==SOL_SOCKET && o->optionname==SO_NONBLOCK) {
        s->nonblock=!!o->options;
        return 0;
    }
    if(o->level!=IPPROTO_IP || o->optionname!=IP_TTL || s->type==LOCAL_PAIR)
        return fail(EOPNOTSUPP);
    if(!o->options) return fail(EINVAL);
    long rc=ttl(s,o->options);
    if(rc<0) return error(rc);
    s->ttl=rc;
    return 0;
}
int getsockopt(int fd,optstruct *o) {
    Socket *s=lookup(fd);
    if(!s) return -1;
    if(!o || !o->optlenght) return fail(EINVAL);
    if(o->level==SOL_SOCKET && o->optionname==SO_NONBLOCK) o->options=s->nonblock;
    else if(o->level==IPPROTO_IP && o->optionname==IP_TTL && s->type!=LOCAL_PAIR) {
        long rc=ttl(s,0);
        if(rc<0) return error(rc);
        o->options=rc;
    } else return fail(EOPNOTSUPP);
    o->optlenght=1;
    return 0;
}
static int reserve(Socket *s,unsigned ip,unsigned port) {
    SocketResult r=k64_call6(13,s->type==SOCK_DGRAM?214:210,port,ip,0,0,0);
    if(r.value==AGAIN) return fail(EADDRINUSE);
    if(r.value<0) return error(r.value);
    s->handle=r.value;
    s->state=BOUND;
    s->local.sin_addr=ip;
    s->local.sin_port=htons(r.extra);
    if(s->ttl!=128) ttl(s,s->ttl);
    return 0;
}
int bind(int fd,const struct sockaddr *a,int len) {
    Socket *s=lookup(fd);
    if(!s) return -1;
    if(!a || len<(int)sizeof(*a) || a->sin_family!=AF_INET4 || s->state!=FRESH)
        return fail(EINVAL);
    return reserve(s,a->sin_addr,ntohs(a->sin_port));
}
int listen(int fd,int backlog) {
    Socket *s=lookup(fd);
    if(!s) return -1;
    if(s->type!=SOCK_STREAM) return fail(EOPNOTSUPP);
    if(backlog<0 || s->state!=BOUND) return fail(EINVAL);
    long rc=NET(211,0,backlog,s->handle);
    if(rc<0) return error(rc);
    s->state=LISTENING;
    return 0;
}
static int endpoint(Socket *s,int peer,struct sockaddr *a,int len) {
    if(!a || len<(int)sizeof(*a)) return fail(EINVAL);
    if(s->type==LOCAL_PAIR) return fail(EOPNOTSUPP);
    if(peer && s->state!=CONNECTED) return fail(ENOTCONN);
    if(s->type==SOCK_STREAM && s->handle) {
        long value=NET(213,peer,0,s->handle);
        if(value<0) return error(value);
        a->sin_family=AF_INET4;
        a->sin_addr=(unsigned)value;
        a->sin_port=htons(value>>32);
        a->sin_zero=0;
    } else if(peer) *a=s->peer;
    else *a=s->local;
    return 0;
}
int getsockname(int fd,struct sockaddr *a,int len) {
    Socket *s=lookup(fd);
    return s ? endpoint(s,0,a,len) : -1;
}
int getpeername(int fd,struct sockaddr *a,int len) {
    Socket *s=lookup(fd);
    return s ? endpoint(s,1,a,len) : -1;
}
static int wait_ready(Socket *s,long event) {
    long h=s->handle;
    long rc=k64_call6(15,event,-1,event==PAIR_READ?h:0,0,
                      event==DGRAM_READ?h:0,event==STREAM_READ||event==STREAM_WRITE?h:0).value;
    if(rc<0) return error(rc);
    if(s->handle!=h || !s->type) return fail(ENOTCONN);
    return 0;
}
static int finish_connect(Socket *s,int nonblock) {
    for(;;) {
        long status=NET(56,0,0,s->handle);
        if(status<0) return fail(ECONNREFUSED);
        if(status) { s->state=CONNECTED; return 0; }
        if(nonblock) return fail(EWOULDBLOCK);
        if(wait_ready(s,STREAM_WRITE)) return -1;
    }
}
int connect(int fd,const struct sockaddr *a,int len) {
    Socket *s=lookup(fd);
    if(!s) return -1;
    if(!a || len<(int)sizeof(*a) || a->sin_family!=AF_INET4) return fail(EINVAL);
    if(s->type==LOCAL_PAIR || s->state==LISTENING) return fail(EOPNOTSUPP);
    if(s->state==CONNECTING) {
        int rc=finish_connect(s,1);
        return rc<0 && errno==EWOULDBLOCK ? fail(EALREADY) : rc;
    }
    if(s->type==SOCK_STREAM && s->state==CONNECTED) return fail(EISCONN);
    if(s->state==FRESH && reserve(s,0,0)) return -1;
    if(s->type==SOCK_DGRAM) {
        long rc=k64_call6(13,198,0,0,a->sin_addr,ntohs(a->sin_port),s->handle).value;
        if(rc<0) return error(rc);
        s->state=a->sin_port?CONNECTED:BOUND;
        s->peer=*a;
        return 0;
    }
    long rc=NET(212,a->sin_addr,ntohs(a->sin_port),s->handle);
    if(rc<0) return error(rc);
    s->state=CONNECTING;
    if(s->nonblock) return fail(EINPROGRESS);
    return finish_connect(s,0);
}
int accept(int fd,struct sockaddr *a,int len) {
    Socket *s=lookup(fd);
    if(!s) return -1;
    if(s->state!=LISTENING || (a && len<(int)sizeof(*a))) return fail(EINVAL);
    for(;;) {
        long h=NET(67,0,0,s->handle);
        if(h==AGAIN && !s->nonblock) {
            if(wait_ready(s,STREAM_READ)) return -1;
            continue;
        }
        if(h<0) return error(h);
        int client=allocate(SOCK_STREAM,0);
        if(client<0) { NET(55,0,0,h); return -1; }
        sockets[client-SOCKET_BASE].handle=h;
        sockets[client-SOCKET_BASE].state=CONNECTED;
        if(a && getpeername(client,a,len)) { close(client); return -1; }
        return client;
    }
}
static int transfer(int fd,void *data,size_t n,int flags,int writing) {
    Socket *s=lookup(fd);
    if(!s) return -1;
    if(flags&~(MSG_DONTWAIT|MSG_PEEK) || (writing && (flags&MSG_PEEK))) return fail(EINVAL);
    int nowait=s->nonblock || (flags&MSG_DONTWAIT);
    int peek=flags&MSG_PEEK;
    if(s->state==CONNECTING && finish_connect(s,nowait)) return -1;
    if(s->state!=CONNECTED && !(s->type==SOCK_DGRAM && !writing && s->state==BOUND))
        return fail(ENOTCONN);
    if(!peek && !data && n) return fail(EFAULT);
    if(!peek && !n && s->type!=SOCK_DGRAM) return 0;
    if(s->type==SOCK_DGRAM && writing && n>65507) return fail(EMSGSIZE);
    for(;;) {
        long rc,h=s->handle;
        if(s->type==LOCAL_PAIR) {
            if(peek) rc=k64_call6(10,84,h,0,0,0,0).value;
            else rc=k64_call6(10,writing?20:19,h,(long)data,n,!!nowait,0).value;
        } else if(s->type==SOCK_DGRAM) {
            if(peek) rc=UDP(191,0,0,h);
            else rc=UDP(writing?188:189,data,n,h);
        } else {
            if(peek) rc=NET(192,0,0,h);
            else rc=NET(writing?53:54,data,n,h);
        }
        if(rc>=0) return rc;
        if(rc!=AGAIN || nowait) return error(rc);
        if(s->type==SOCK_DGRAM && writing) {
            k64_call6(10,4,1,0,0,0,0);
            if(!s->type || s->handle!=h) return fail(ENOTCONN);
        } else if(wait_ready(s,s->type==LOCAL_PAIR?PAIR_READ:s->type==SOCK_DGRAM?
                              DGRAM_READ:writing?STREAM_WRITE:STREAM_READ)) return -1;
    }
}
int send(int fd,const void *data,size_t n,int flags) {
    return transfer(fd,(void *)data,n,flags,1);
}
int recv(int fd,void *data,size_t n,int flags) {
    return transfer(fd,data,n,flags,0);
}
