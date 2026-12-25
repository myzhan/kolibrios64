/* TinyPy socket subset backed by K64's IPv4 stream services. */
#define TP_SOCKET_DOMAIN_STREAM 1
#define TP_SOCKET_DOMAIN_DGRAM 2
#define TP_SOCKET_AF_INET 2
#define TP_SOCKET_IPPROTO_IP 0
#define TP_SOCKET_IPPROTO_TCP 6
#define TP_SOCKET_IPPROTO_UDP 17
#define TP_SOCKET_DGRAM_SEND 188
#define TP_SOCKET_DGRAM_RECV 189
#define TP_SOCKET_DGRAM_CLOSE 190
#define TP_SOCKET_STREAM_OPEN 52
#define TP_SOCKET_STREAM_SEND 53
#define TP_SOCKET_STREAM_RECV 54
#define TP_SOCKET_STREAM_CLOSE 55
#define TP_SOCKET_STREAM_STATUS 56
#define TP_SOCKET_TCP_LISTEN 66
#define TP_SOCKET_TCP_ACCEPT 67
#define TP_SOCKET_AGAIN (-12)
extern long py_call6(long,long,long,long,long,long);

#define TP_SOCKET_DGRAM_OPEN 187
#define TP_SOCKET_DGRAM_CONNECT 198

static unsigned socket_ipv4(TP) {
    tp_obj text=TP_TYPE(TP_STRING);
    unsigned result=0, value=0, octet=0, digits=0;
    for(int i=0;i<=text.string.len;i++) {
        int c=i==text.string.len ? '.' : text.string.val[i];
        if(c=='.') {
            if(!digits || octet==4) return 0;
            result |= value << (8*octet++);
            digits=value=0;
        } else {
            if(c<'0' || c>'9' || ++digits>3) return 0;
            value=value*10+c-'0';
            if(value>255) return 0;
        }
    }
    return octet==4 ? result : 0;
}
static long socket_number(TP,long min,long max,long fallback) {
    if(!tp->params.list.val->len && fallback>=min) return fallback;
    double n=TP_NUM();
    if(!(n>=min && n<=max) || (long)n!=n)
        tp_raise(0,tp_string("socket: invalid integer argument"));
    return (long)n;
}
static long socket_field(TP,tp_obj self,const char *key) {
    double n=tp_type(tp,TP_NUMBER,tp_get(tp,self,tp_string(key))).number.val;
    if(!(n>=0 && n<=9007199254740991.0) || n!=(long)n)
        tp_raise(0,tp_string("socket: invalid field"));
    return (long)n;
}
static long socket_id(TP,tp_obj self) {
    if(socket_field(tp,self,"closed"))
        tp_raise(0,tp_string("socket: closed"));
    return socket_field(tp,self,"id");
}
static int datagram(TP,tp_obj self) {
    return socket_field(tp,self,"type")==TP_SOCKET_DOMAIN_DGRAM;
}
static tp_obj socket_close(TP) {
    tp_obj self=TP_TYPE(TP_DICT);
    if(socket_field(tp,self,"closed")) return tp_None;
    long id=socket_id(tp,self);
    if(id) {
        long r=datagram(tp,self) ? call(13,TP_SOCKET_DGRAM_CLOSE,id,0,0)
                                 : call(13,TP_SOCKET_STREAM_CLOSE,0,0,id);
        if(r<0) tp_raise(tp_None,tp_string("socket: close failed"));
    }
    tp_set(tp,self,tp_string("id"),tp_number(0));
    tp_set(tp,self,tp_string("closed"),tp_True);
    return tp_None;
}
static tp_obj socket_connect(TP) {
    tp_obj self=TP_TYPE(TP_DICT);
    long id=socket_id(tp,self);
    unsigned addr=socket_ipv4(tp);
    if(!addr) tp_raise(tp_None,tp_string("socket: invalid IPv4 address"));
    long port=socket_number(tp,1,65535,0);
    if(datagram(tp,self)) {
        if(py_call6(TP_SOCKET_DGRAM_CONNECT,0,0,addr,port,id)<0)
            tp_raise(tp_None,tp_string("socket: UDP connect failed"));
    } else {
        if(id || socket_field(tp,self,"bind_port"))
            tp_raise(tp_None,tp_string("socket: already bound or connected"));
        id=call(13,TP_SOCKET_STREAM_OPEN,addr,port,0);
        if(id<=0) tp_raise(tp_None,tp_string("socket: connection failed"));
        tp_set(tp,self,tp_string("id"),tp_number(id));
    }
    tp_set(tp,self,tp_string("connected"),tp_True);
    return tp_None;
}
static tp_obj socket_send_data(TP,int explicit_peer) {
    tp_obj self=TP_TYPE(TP_DICT), msg=TP_TYPE(TP_STRING);
    long id=socket_id(tp,self),r;
    if(datagram(tp,self)) {
        unsigned addr=0,port=0;
        if(explicit_peer) {
            addr=socket_ipv4(tp);
            if(!addr) tp_raise(tp_None,tp_string("socket: invalid IPv4 address"));
            port=socket_number(tp,1,65535,0);
        }
        r=py_call6(TP_SOCKET_DGRAM_SEND,(long)msg.string.val,msg.string.len,addr,port,id);
    } else {
        r=call(13,TP_SOCKET_STREAM_SEND,msg.string.val,msg.string.len,id);
    }
    if(r==TP_SOCKET_AGAIN) return tp_number(0);
    if(r<0) tp_raise(tp_None,tp_string("socket: send failed"));
    return tp_number(r);
}
static tp_obj socket_send(TP) { return socket_send_data(tp,0); }
static tp_obj socket_sendto(TP) { return socket_send_data(tp,1); }
static tp_obj socket_recv(TP) {
    tp_obj self=TP_TYPE(TP_DICT);
    long id=socket_id(tp,self);
    int udp=datagram(tp,self);
    long cap=socket_number(tp,1,udp?65507:131072,udp?1472:4096);
    tp_obj data=tp_track(tp,tp_string_t(tp,cap));
    char *buf=data.string.info->s;
    long r=udp ? py_call6(TP_SOCKET_DGRAM_RECV,(long)buf,cap,0,0,id)
               : call(13,TP_SOCKET_STREAM_RECV,buf,cap,id);
    if(r==TP_SOCKET_AGAIN) return tp_None;
    if(r<0 || r>cap) tp_raise(tp_None,tp_string("socket: receive failed"));
    data.string.len=r;
    buf[r]=0;
    return data;
}
extern long py_wait_socket(long,long,long,long,long,long);
static tp_obj socket_wait(TP) {
    tp_obj self=TP_TYPE(TP_DICT);
    long id=socket_id(tp,self);
    int udp=datagram(tp,self);
    long timeout=socket_number(tp,-1,2147483647,0);
    int write=socket_number(tp,0,1,0);
    if(!id || (udp && write)) tp_raise(tp_None,tp_string("socket: invalid wait"));
    long mask=udp ? 1<<20 : write ? 1<<22 : 1<<21;
    long r=py_wait_socket(mask,timeout,0,0,udp?id:0,udp?0:id);
    if(r<0) tp_raise(tp_None,tp_string("socket: wait failed"));
    return tp_number((r&mask)!=0);
}
static tp_obj socket_status(TP) {
    tp_obj self=TP_TYPE(TP_DICT);
    return tp_number(call(13,TP_SOCKET_STREAM_STATUS,0,0,socket_id(tp,self)));
}
static tp_obj socket_bind(TP) {
    tp_obj self=TP_TYPE(TP_DICT), host=TP_TYPE(TP_STRING);
    long id=socket_id(tp,self);
    if(host.string.len && (host.string.len!=7 || memcmp(host.string.val,"0.0.0.0",7)))
        tp_raise(tp_None,tp_string("socket: only wildcard bind supported"));
    if(socket_field(tp,self,"bind_port") || socket_field(tp,self,"connected"))
        tp_raise(tp_None,tp_string("socket: already bound or connected"));
    long port=socket_number(tp,1,65535,0);
    if(datagram(tp,self)) {
        long next=call(13,TP_SOCKET_DGRAM_OPEN,port,0,0);
        if(next<=0) tp_raise(tp_None,tp_string("socket: UDP bind failed"));
        if(call(13,TP_SOCKET_DGRAM_CLOSE,id,0,0)<0) {
            call(13,TP_SOCKET_DGRAM_CLOSE,next,0,0);
            tp_raise(tp_None,tp_string("socket: UDP close failed"));
        }
        tp_set(tp,self,tp_string("id"),tp_number(next));
    }
    tp_set(tp,self,tp_string("bind_port"),tp_number(port));
    return tp_None;
}
static tp_obj socket_listen(TP) {
    tp_obj self=TP_TYPE(TP_DICT);
    long port=socket_field(tp,self,"bind_port");
    if(socket_id(tp,self) || !port) tp_raise(tp_None,tp_string("socket: bind first"));
    long backlog=socket_number(tp,1,65535,5);
    long id=call(13,TP_SOCKET_TCP_LISTEN,port,backlog,0);
    if(id<=0) tp_raise(tp_None,tp_string("socket: listen failed"));
    tp_set(tp,self,tp_string("id"),tp_number(id));
    return tp_None;
}
static tp_obj socket_object(TP,int type,long id);
static tp_obj socket_accept(TP) {
    tp_obj self=TP_TYPE(TP_DICT);
    long id=call(13,TP_SOCKET_TCP_ACCEPT,0,0,socket_id(tp,self));
    if(id==TP_SOCKET_AGAIN) return tp_None;
    if(id<=0) tp_raise(tp_None,tp_string("socket: accept failed"));
    return socket_object(tp,TP_SOCKET_DOMAIN_STREAM,id);
}
static tp_obj socket_object(TP,int type,long id) {
    tp_obj self=tp_dict(tp);
    int udp=type==TP_SOCKET_DOMAIN_DGRAM;
    tp_set(tp,self,tp_string("id"),tp_number(id));
    tp_set(tp,self,tp_string("closed"),tp_False);
    tp_set(tp,self,tp_string("connected"),tp_number(!udp && id!=0));
    tp_set(tp,self,tp_string("bind_port"),tp_number(0));
    tp_set(tp,self,tp_string("domain"),tp_number(TP_SOCKET_AF_INET));
    tp_set(tp,self,tp_string("type"),tp_number(type));
    tp_set(tp,self,tp_string("protocol"),tp_number(udp?TP_SOCKET_IPPROTO_UDP:TP_SOCKET_IPPROTO_TCP));
    tp_set(tp,self,tp_string("connect"),tp_method(tp,self,socket_connect));
    tp_set(tp,self,tp_string("bind"),tp_method(tp,self,socket_bind));
    tp_set(tp,self,tp_string("send"),tp_method(tp,self,socket_send));
    tp_set(tp,self,tp_string("wait"),tp_method(tp,self,socket_wait));
    tp_set(tp,self,tp_string("recv"),tp_method(tp,self,socket_recv));
    tp_set(tp,self,tp_string("close"),tp_method(tp,self,socket_close));
    if(udp) {
        tp_set(tp,self,tp_string("sendto"),tp_method(tp,self,socket_sendto));
    } else {
        tp_set(tp,self,tp_string("status"),tp_method(tp,self,socket_status));
        tp_set(tp,self,tp_string("listen"),tp_method(tp,self,socket_listen));
        tp_set(tp,self,tp_string("accept"),tp_method(tp,self,socket_accept));
    }
    return self;
}
static tp_obj socket_stream(TP) {
    socket_number(tp,TP_SOCKET_AF_INET,TP_SOCKET_AF_INET,TP_SOCKET_AF_INET);
    int type=socket_number(tp,1,2,TP_SOCKET_DOMAIN_STREAM);
    int protocol=socket_number(tp,0,255,0);
    int udp=type==TP_SOCKET_DOMAIN_DGRAM;
    if(protocol && protocol!=(udp?TP_SOCKET_IPPROTO_UDP:TP_SOCKET_IPPROTO_TCP))
        tp_raise(tp_None,tp_string("socket: incompatible protocol"));
    long id=udp ? call(13,TP_SOCKET_DGRAM_OPEN,0,0,0) : 0;
    if(id<0) tp_raise(tp_None,tp_string("socket: UDP open failed"));
    return socket_object(tp,type,id);
}
static void socket_init(TP) {
    tp_obj m=tp_dict(tp);
    tp_set(tp,tp->modules,tp_string("socket"),m);
    tp_set(tp,m,tp_string("socket"),tp_fnc(tp,socket_stream));
    tp_set(tp,m,tp_string("AF_INET"),tp_number(TP_SOCKET_AF_INET));
    tp_set(tp,m,tp_string("AF_INET6"),tp_number(10));
    tp_set(tp,m,tp_string("AF_LOCAL"),tp_number(1));
    tp_set(tp,m,tp_string("AF_UNSPEC"),tp_number(0));
    tp_set(tp,m,tp_string("SOCK_STREAM"),tp_number(TP_SOCKET_DOMAIN_STREAM));
    tp_set(tp,m,tp_string("SOCK_DGRAM"),tp_number(TP_SOCKET_DOMAIN_DGRAM));
    tp_set(tp,m,tp_string("SOCK_RAW"),tp_number(3));
    tp_set(tp,m,tp_string("IPPROTO_IP"),tp_number(TP_SOCKET_IPPROTO_IP));
    tp_set(tp,m,tp_string("IPPROTO_TCP"),tp_number(TP_SOCKET_IPPROTO_TCP));
    tp_set(tp,m,tp_string("IPPROTO_UDP"),tp_number(TP_SOCKET_IPPROTO_UDP));
    tp_set(tp,m,tp_string("__name__"),tp_string("Sockets"));
}
