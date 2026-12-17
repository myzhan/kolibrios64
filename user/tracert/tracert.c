/* UDP trace route through the native network and console services. */
extern long native_call(long,long,long,long,long);
extern long resolve_start(const char *), resolve_poll(void), clock_ticks(void);
extern long trace_result(unsigned long *);
extern long ptr_send(const void *, unsigned, unsigned);
extern long ptr_recv(void *, unsigned, unsigned *);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
enum { SYS_PROCESS=10, SYS_SYSTEM=13, SYS_CONSOLE=14, PROC_SLEEP=4, SPAWN_CHECKED=26,
       CON_READ=0, CON_WRITE, CON_INFO, CON_ATTACHED=1, UDP_OPEN=21, UDP_CLOSE=24,
       NET_CONFIG=25, TRACE=111, AGAIN=-12,
       PENDING=1, REACHED=2, TIMEOUT=3, HOP=4, UNREACHABLE=5, MAX_HOPS=30 };

static char launch[4096], name[254], line[80];
static char reversed_host[32], ptr_name[254];
static unsigned char ptr_query[48], ptr_answer[1472];

static int length(const char *s)
{
    int n=0;
    while(s[n]) ++n;
    return n;
}

static char *text(char *out, const char *s)
{
    while(*s) *out++=*s++;
    *out=0;
    return out;
}

static int write(const char *s)
{
    int n=length(s);
    while(n) {
        long done=OS(SYS_CONSOLE,CON_WRITE,s,n,0);
        if(done<=0) return 0;
        n-=done;
        s+=done;
    }
    return 1;
}

static char *number(char *out, unsigned long value)
{
    char reversed[21];
    int n=0;
    do {
        reversed[n++]='0'+value%10;
        value/=10;
    } while(value);
    while(n) *out++=reversed[--n];
    *out=0;
    return out;
}

static char *ipv4(char *out, unsigned address)
{
    for(int i=0;i<4;++i) {
        if(i) *out++='.';
        out=number(out,address&255);
        address>>=8;
    }
    return out;
}

static int read_name(void)
{
    if(!write("> ")) return 0;
    int used=0;
    for(;;) {
        char key[2]={0,0};
        if(OS(SYS_CONSOLE,CON_READ,key,1,0)!=1 || key[0]==4 || key[0]==27) return 0;
        if(key[0]=='\r' || key[0]=='\n') break;
        if(key[0]=='\b') {
            if(used) {
                --used;
                write("\b \b");
            }
        } else if(key[0]>=32 && key[0]<127 && used<(int)sizeof(name)-1) {
            name[used++]=key[0];
            write(key);
        }
    }
    name[used]=0;
    write("\n");
    return used!=0;
}

static unsigned resolve(const char *host)
{
    int bytes=length(host);
    if(!bytes || bytes>=(int)sizeof(name)) return 0;
    for(int i=0;i<bytes;++i) {
        unsigned char c=host[i];
        unsigned char lower=c|32;
        if((lower<'a'||lower>'z') && (c<'0'||c>'9') && c!='.' && c!='-') return 0;
    }
    long address=resolve_start(host);
    long deadline=clock_ticks()+300;
    while(!address && clock_ticks()<deadline) {
        OS(SYS_PROCESS,PROC_SLEEP,2,0,0);
        address=resolve_poll();
    }
    OS(SYS_SYSTEM,UDP_CLOSE,0,0,0);
    return address>0 ? address : 0;
}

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
