// Native translation of programs/develop/libraries/network/network.asm.
// Preserve network.inc's hint errors, IPv4 shorthand, service expansion,
// linked results, async calls and five-second timeout.
#include "network.h"
typedef unsigned char Byte;
typedef struct { long rc; unsigned long value; } Reply;
extern Reply native_call(long,long,long,long,long);
extern long dns_send(const void *,unsigned,unsigned,unsigned);
extern long dns_receive(void *,unsigned,unsigned);
#define OS(n,op,a,b) native_call(n,op,(long)(a),(long)(b),0).rc
static unsigned long ticks(void) { return native_call(13,164,0,0,0).value; }
static char buffer[16];
int lib_init(void) { return 0; }
static int address(const char *p,unsigned *result) {
    unsigned value=0,part=0;
    if(!p) return 0;
    for(;;) {
        unsigned base=10,n=0,seen=0;
        if(*p=='0') {
            base=8;
            if((p[1]|32)=='x') { p+=2; base=16; }
        }
        while(*p && *p!='.') {
            unsigned d=(Byte)*p++;
            if(d>='0' && d<='9') d-='0';
            else if((d|32)>='a' && (d|32)<='f') d=(d|32)-'a'+10;
            else return 0;
            if(d>=base || n>(~0u-d)/base) return 0;
            n=n*base+d;
            seen=1;
        }
        if(!seen) return 0;
        if(!*p) {
            if(n>(~0u>>(8*part))) return 0;
            *result=__builtin_bswap32(value|n);
            return 1;
        }
        if(part==3 || n>255) return 0;
        value|=n<<(24-8*part++);
        p++;
    }
}
unsigned inet_addr(const char *host) {
    unsigned result;
    return address(host,&result)?result:~0u;
}
char *inet_ntoa(unsigned ip) {
    char *p=buffer;
    for(int i=0;i<4;i++,ip>>=8) {
        unsigned n=ip&255;
        if(i) *p++='.';
        if(n>=100) *p++='0'+n/100;
        if(n>=10) *p++='0'+n/10%10;
        *p++='0'+n%10;
    }
    *p=0;
    return buffer;
}
typedef struct { addrinfo info; sockaddr_in addr; char name[254]; } Node;
void freeaddrinfo(addrinfo *list) {
    while(list) {
        addrinfo *next=list->ai_next;
        OS(10,49,list,0);
        list=next;
    }
}
static void copy(char *dst,const char *src) {
    while((*dst++=*src++)) {}
}
static int generate(gai_request *r,addrinfo **result,const unsigned *ips,unsigned count,const char *name) {
    if(!result) return 0;
    addrinfo **tail=result;
    unsigned first=r->socktype,last=first;
    if(!first && r->service>=0) { first=SOCK_STREAM; last=SOCK_DGRAM; }
    for(unsigned i=0;i<count;i++) for(unsigned type=first;type<=last;type++) {
        long p=OS(10,48,sizeof(Node),0);
        if(p<=0) { freeaddrinfo(*result); *result=0; return EAI_MEMORY; }
        Node *n=(void*)p;
        n->info.ai_next=0;
        n->info.ai_canonname=0;
        n->info.ai_flags=r->flags;
        n->info.ai_family=AF_INET4;
        n->info.ai_socktype=type;
        n->info.ai_protocol=type==SOCK_STREAM?IPPROTO_TCP:type==SOCK_DGRAM?IPPROTO_UDP:0;
        n->info.ai_addrlen=sizeof(sockaddr_in);
        n->info.ai_addr=&n->addr;
        n->addr.sin_family=AF_INET4;
        n->addr.sin_addr=ips[i];
        n->addr.sin_port=r->service<0?0:__builtin_bswap16(r->service);
        for(unsigned j=0;j<8;j++) n->addr.sin_zero[j]=0;
        if(tail==result && (r->flags&AI_CANONNAME)) {
            n->info.ai_canonname=n->name;
            copy(n->name,name);
        }
        *tail=&n->info;
        tail=&n->info.ai_next;
    }
    return 0;
}
static int parameters(gai_request *r,const addrinfo *h,const char *host,const char *service) {
    r->flags=h?h->ai_flags:0;
    if((r->flags&~AI_SUPPORTED) || (!host && (r->flags&AI_CANONNAME))) return EAI_BADFLAGS;
    if(!host && !service) return EAI_NONAME;
    if(h && h->ai_family && h->ai_family!=AF_INET4) return EAI_FAMILY;
    int type=h?h->ai_socktype:0,proto=h?h->ai_protocol:0;
    if(!type && proto) {
        if(proto==IPPROTO_TCP) type=SOCK_STREAM;
        else if(proto==IPPROTO_UDP) type=SOCK_DGRAM;
        else return EAI_SERVICE;
    }
    if(type && type!=SOCK_STREAM && type!=SOCK_DGRAM) return EAI_SOCKTYPE;
    if(proto && proto!=(type==SOCK_STREAM?IPPROTO_TCP:IPPROTO_UDP)) return EAI_SOCKTYPE;
    r->socktype=type;
    r->service=-1;
    if(service) {
        if(!*service) return EAI_NONAME;
        int n=0;
        while(*service) {
            unsigned digit=(Byte)*service++-'0';
            if(digit>9 || (n=n*10+digit)>65535) return EAI_NONAME;
        }
        r->service=n;
    }
    return 0;
}
static unsigned lower(unsigned c) { return c>='A' && c<='Z'?c+32:c; }
static int equal(const char *a,const char *b) {
    while(*a && lower(*a)==lower(*b)) { a++; b++; }
    return !*a && !*b;
}
// Encode the original A/IN question in the request itself. The native
// UDP endpoint is exclusive, so a second live lookup returns EAI_AGAIN.
static int question(gai_request *r) {
    Byte *q=r->query;
    for(unsigned i=0;i<12;i++) q[i]=0;
    q[2]=q[5]=1;
    unsigned field=12,i=13;
    for(const char *s=r->name;;s++) {
        unsigned c=(Byte)*s;
        if(c=='.' || !c) {
            if(i==field+1 || i>field+64 || q[field+1]=='-' || q[i-1]=='-') return 0;
            q[field]=i-field-1;
            if(!c) break;
            field=i++;
        } else {
            if(c<=32 || c>=127) return 0;
            q[i++]=c;
        }
    }
    q[i++]=0; q[i++]=0; q[i++]=1; q[i++]=0; q[i++]=1;
    r->length=i;
    return 1;
}
void getaddrinfo_abort(gai_request *r) {
    if(r && r->active) { OS(13,190,r->active,0); r->active=0; }
}
int getaddrinfo_start(const char *host,const char *service,const addrinfo *h,addrinfo **result,gai_request *r) {
    if(result) *result=0;
    if(!r) return EAI_BADHINTS;
    r->active=0;
    int error=parameters(r,h,host,service);
    if(error) return error;
    unsigned ip=(r->flags&AI_PASSIVE)?0:0x0100007f;
    if(!host) return generate(r,result,&ip,1,0);
    unsigned n=0;
    while(host[n]) {
        if(n==253) return EAI_NONAME;
        r->name[n]=host[n]; n++;
    }
    r->name[n]=0;
    if(address(host,&ip)) return generate(r,result,&ip,1,r->name);
    if(r->flags&AI_NUMERICHOST) return EAI_NONAME;
    if(n && r->name[n-1]=='.') r->name[--n]=0;
    if(equal(r->name,"localhost")) { ip=0x0100007f; return generate(r,result,&ip,1,r->name); }
    if(!question(r)) return EAI_NONAME;
    unsigned config[4];
    if(OS(13,25,config,0)<0 || !config[3]) return EAI_AGAIN;
    r->server=config[3];
    Reply endpoint=native_call(13,187,0,0,0);
    if(endpoint.rc<=0) return EAI_AGAIN;
    r->active=(unsigned)endpoint.rc;
    unsigned long now=ticks();
    unsigned id=now^endpoint.value;
    r->query[0]=id>>8; r->query[1]=id;
    r->deadline=now+500;
    if(dns_send(r->query,r->length,r->server,r->active)<0) { getaddrinfo_abort(r); return EAI_AGAIN; }
    return -1;
}
static unsigned u16(const Byte *p) { return p[0]*256+p[1]; }
// Decode names with compressed suffixes. Only follow backward pointers,
// limiting expanded names to the DNS maximum and bounding all reads.
static unsigned decode(const Byte *packet,unsigned length,unsigned at,char out[254]) {
    unsigned end=0,n=0,limit=length;
    while(at<limit) {
        unsigned c=packet[at++];
        if(!c) { out[n]=0; return end?end:at; }
        if(c>=192) {
            if(at==limit) return 0;
            unsigned next=((c&63)<<8)|packet[at];
            if(next<12 || next>=at-1) return 0;
            if(!end) end=at+1;
            limit=at-1; at=next;
            continue;
        }
        if(c>63 || at+c>limit) return 0;
        if(n) out[n++]='.';
        if(n+c>253) return 0;
        while(c--) {
            unsigned ch=packet[at++];
            if(ch<=32 || ch>=127 || ch=='.') return 0;
            out[n++]=ch;
        }
    }
    return 0;
}
typedef struct { unsigned short owner,type,data,end; } Record;
static int answer(gai_request *r,addrinfo **result,const Byte *packet,unsigned length) {
    if(length<r->length || u16(packet)!=u16(r->query) || (packet[2]&0xf8)!=0x80 ||
       u16(packet+4)!=1) return -1;
    for(unsigned i=12;i<r->length;i++) if(packet[i]!=r->query[i]) return -1;
    if(packet[2]&2) return EAI_OVERFLOW;
    if((packet[3]&15)==3) return EAI_NONAME;
    if(packet[3]&15) return EAI_FAIL;
    Record records[128];
    unsigned used=0,end=r->length;
    char owner[254],canonical[254];
    copy(canonical,r->name);
    for(unsigned i=0;i<u16(packet+6);i++) {
        unsigned start=end;
        unsigned at=decode(packet,length,start,owner);
        if(!at || at+10>length) return EAI_FAIL;
        end=at+10+u16(packet+at+8);
        if(end>length) return EAI_FAIL;
        unsigned type=u16(packet+at);
        if(u16(packet+at+2)!=1 || (type!=1 && type!=5)) continue;
        if(used==128) return EAI_OVERFLOW;
        if(type==1 && end!=at+14) return EAI_FAIL;
        records[used++]=(Record){start,type,at+10,end};
    }
    // Follow only CNAMEs rooted at the queried name; unrelated answers
    // must never enter a caller's addrinfo list.
    for(unsigned hop=0;;hop++) {
        unsigned i;
        for(i=0;i<used;i++) {
            Record rec=records[i];
            if(rec.type!=5) continue;
            if(!decode(packet,length,rec.owner,owner)) return EAI_FAIL;
            if(!equal(owner,canonical)) continue;
            if(hop>=used || decode(packet,length,rec.data,canonical)!=rec.end) return EAI_FAIL;
            break;
        }
        if(i==used) break;
    }
    unsigned ips[128],count=0;
    for(unsigned i=0;i<used;i++) {
        Record rec=records[i];
        if(rec.type!=1) continue;
        if(!decode(packet,length,rec.owner,owner)) return EAI_FAIL;
        if(!equal(owner,canonical)) continue;
        const Byte *ip=packet+rec.data;
        ips[count++]=ip[0]|(ip[1]<<8)|(ip[2]<<16)|((unsigned)ip[3]<<24);
    }
    if(!count) return EAI_NONAME;
    return generate(r,result,ips,count,canonical);
}
int getaddrinfo_process(gai_request *r,addrinfo **result) {
    if(result) *result=0;
    if(!r || !r->active) return EAI_BADHINTS;
    Byte packet[1472];
    int status=EAI_AGAIN;
    if((long)(ticks()-r->deadline)<0) {
        long length=dns_receive(packet,r->server,r->active);
        if(length==-12) return -1;
        if(length>0 && length<=(long)sizeof packet) status=answer(r,result,packet,length);
        if(status==-1) return -1;
    }
    getaddrinfo_abort(r);
    return status;
}
int getaddrinfo(const char *host,const char *service,const addrinfo *h,addrinfo **result) {
    gai_request request;
    int status=getaddrinfo_start(host,service,h,result,&request);
    while(status<0) {
        OS(10,4,1,0);
        status=getaddrinfo_process(&request,result);
    }
    return status;
}
