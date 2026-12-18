extern long native_call(long,long,long,long,long);
extern long resolve_start(const char *), resolve_poll(void), clock_ticks(void);
extern long trace_result(unsigned long *);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
enum { SYS_PROCESS=10, SYS_SYSTEM=13, SYS_CONSOLE=14, PROC_SLEEP=4, SPAWN_CHECKED=26,
       CON_READ=0, CON_WRITE, CON_INFO, CON_ATTACHED=1, UDP_OPEN=21, UDP_CLOSE=24,
       NET_CONFIG=25, AGAIN=-12,
       PENDING=1, REACHED=2, TIMEOUT=3, HOP=4, UNREACHABLE=5 };

static char launch[4096], name[254], line[80];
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
