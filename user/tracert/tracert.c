/* UDP trace route through the native network and console services. */
#include "net-console.h"
enum { TRACE=111, MAX_HOPS=30 };
extern long ptr_send(const void *, unsigned, unsigned);
extern long ptr_recv(void *, unsigned, unsigned *);
static char reversed_host[32], ptr_name[254];
static unsigned char ptr_query[48], ptr_answer[1472];

static unsigned be16(const unsigned char *p)
{
    return ((unsigned)p[0]<<8)|p[1];
}

/* Decode a possibly compressed wire name while tracking where this RR
 * continues. Backward pointers and an output bound prevent loops. */
static int dns_name(const unsigned char *packet, int size, int at, char *out)
{
    int next=-1, count=0;
    while(at<size) {
        int label=packet[at++];
        if(!label) {
            out[count]=0;
            return next>=0 ? next : at;
        }
        if(label>=192) {
            if(at>=size) return -1;
            int offset=((label&63)<<8)|packet[at++];
            if(offset<12 || offset>=at-2) return -1;
            if(next<0) next=at;
            at=offset;
            continue;
        }
        if(label>63 || label>size-at || count+label+(count!=0)>=254) return -1;
        if(count) out[count++]='.';
        for(int i=0;i<label;++i) {
            unsigned char c=packet[at++];
            if(c<33 || c>126 || c=='.') return -1;
            out[count++]=(c>='A' && c<='Z') ? c+32 : c;
        }
    }
    return -1;
}

static int answer_ptr(int size, int query_bytes)
{
    if(size<query_bytes || be16(ptr_answer)!=be16(ptr_query) ||
       (be16(ptr_answer+2)&0xfa0f)!=0x8000 || be16(ptr_answer+4)!=1) return 0;
    for(int i=12;i<query_bytes;++i) if(ptr_answer[i]!=ptr_query[i]) return 0;
    int at=query_bytes, records=be16(ptr_answer+6);
    while(records--) {
        at=dns_name(ptr_answer,size,at,ptr_name);
        if(at<0 || size-at<10) return 0;
        int owns_name=1;
        const char *wanted=reversed_host, *owner=ptr_name;
        while(*wanted && *wanted==*owner) { ++wanted; ++owner; }
        if(*wanted!=*owner) owns_name=0;
        unsigned type=be16(ptr_answer+at), class=be16(ptr_answer+at+2);
        int len=be16(ptr_answer+at+8);
        at+=10;
        if(len>size-at) return 0;
        if(owns_name && type==12 && class==1) {
            return dns_name(ptr_answer,size,at,ptr_name)==at+len && *ptr_name;
        }
        at+=len;
    }
    return 0;
}

static int reverse_dns(unsigned address)
{
    unsigned settings[4], source[2];
    if(OS(SYS_SYSTEM,NET_CONFIG,settings,0,0)<0 || !settings[3]) return 0;
    long port=OS(SYS_SYSTEM,UDP_OPEN,0,0,0);
    if(port<0) return 0;
    unsigned id=port^(unsigned)clock_ticks();
    ptr_query[0]=id>>8;
    ptr_query[1]=id;
    ptr_query[2]=1;                    /* recursion desired */
    ptr_query[5]=1;                    /* one question */
    unsigned reversed=(address>>24)|((address>>8)&0xff00)|
                      ((address<<8)&0xff0000)|(address<<24);
    text(ipv4(reversed_host,reversed),".in-addr.arpa");
    int end=12;
    for(const char *label=reversed_host;*label;) {
        int count=end++;
        while(*label && *label!='.') ptr_query[end++]=*label++;
        ptr_query[count]=end-count-1;
        if(*label) ++label;
    }
    ptr_query[end++]=0;
    ptr_query[end++]=0;
    ptr_query[end++]=12;
    ptr_query[end++]=0;
    ptr_query[end++]=1;
    int ok=0;
    if(ptr_send(ptr_query,end,settings[3])>=0) {
        long deadline=clock_ticks()+100;
        while(clock_ticks()<deadline) {
            long n=ptr_recv(ptr_answer,sizeof(ptr_answer),source);
            if(n>=0 && source[0]==settings[3] && source[1]==53 && answer_ptr(n,end)) {
                ok=1;
                break;
            }
            if(n<0 && n!=AGAIN) break;
            OS(SYS_PROCESS,PROC_SLEEP,2,0,0);
        }
    }
    OS(SYS_SYSTEM,UDP_CLOSE,0,0,0);
    return ok;
}

static int trace(const char *host)
{
    unsigned target=resolve(host);
    if(!target) {
        write("Name resolution failed.\n");
        return 1;
    }
    if(!write("Tracing route to ") || !write(host)) return 1;
    text(ipv4(text(line," ["),target),"]\n");
    if(!write(line)) return 1;
    for(int ttl=1;ttl<=MAX_HOPS;++ttl) {
        if(OS(SYS_SYSTEM,TRACE,target,ttl,0)<0) {
            write("Could not start probe.\n");
            return 1;
        }
        unsigned long data[3];
        long status=trace_result(data);
        while(status==PENDING) {
            OS(SYS_PROCESS,PROC_SLEEP,2,0,0);
            status=trace_result(data);
        }
        char *out=text(number(line,ttl),"  ");
        if(status==TIMEOUT) {
            text(out,"*  Timeout\n");
        } else if(status==REACHED || status==HOP || status==UNREACHABLE) {
            out=text(number(out,data[0]*10)," ms  [");
            out=text(ipv4(out,data[1]),"]");
            if(status==UNREACHABLE) out=number(text(out,"  Unreachable "),data[2]);
            text(out,"\n");
        } else {
            write("Probe was cancelled.\n");
            return 1;
        }
        if(status!=TIMEOUT && reverse_dns(data[1])) {
            *out=0;
            if(!write(line) || !write("  ") || !write(ptr_name) || !write("\n")) return 1;
        } else if(!write(line)) return 1;
        if(status==REACHED) return 0;
        if(status==UNREACHABLE) return 1;
    }
    write("Maximum hop count reached.\n");
    return 1;
}

int tracert_main(const char *args)
{
    if(OS(SYS_CONSOLE,CON_INFO,0,0,0)!=CON_ATTACHED) {
        char *out=text(launch,"--exec /PROGRAMS/TRACERT.BIN ");
        if(length(args)>=(int)sizeof(launch)-(out-launch)) return 1;
        text(out,args);
        return OS(SYS_PROCESS,SPAWN_CHECKED,"/PROGRAMS/TERM.BIN",launch,0)<0;
    }
    if(*args) return trace(args);
    write("Enter a hostname or IPv4 address. Enter alone exits.\n");
    while(read_name()) trace(name);
    return 0;
}
