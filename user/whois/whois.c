/* Native WHOIS client using the existing DNS resolver and TCP stream API. */
extern long native_call(long, long, long, long, long);
extern long resolve_start(const char *), resolve_poll(void), clock_ticks(void);

#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
#define NET(op,a,b,h) OS(SYS_SYSTEM,op,a,b,h)

enum { SYS_PROCESS=10, SYS_MUTATE=11, SYS_SYSTEM=13, SYS_CONSOLE=14 };
enum { PROC_SLEEP=4, PROC_SPAWN_CHECKED=26, CONSOLE_WRITE=1, CONSOLE_INFO=2 };
enum { CONSOLE_ATTACHED=1, STREAM_BEGIN=6, STREAM_APPEND, STREAM_COMMIT, STREAM_ABORT };
enum { UDP_CLOSE=24, TCP_OPEN=52, TCP_SEND, TCP_RECV, TCP_CLOSE, TCP_STATUS };
enum { ARG_BYTES=4096, DOMAIN_BYTES=254, PORT=43, AGAIN=-12, HOPS=3,
       DNS_DEADLINE=300, TCP_DEADLINE=1500, RESPONSE_BYTES=1024, LINE_BYTES=320 };

static char launch[ARG_BYTES], path[ARG_BYTES], domain[DOMAIN_BYTES];
static char peers[HOPS][DOMAIN_BYTES];
static char request[DOMAIN_BYTES+2], buffer[RESPONSE_BYTES], line[LINE_BYTES];
static int staged, line_used, referral_rank;

static int length(const char *s)
{
    int n=0;
    while(s[n]) ++n;
    return n;
}

static int space(char c) { return c==' ' || c=='\t'; }

static char lower(char c) { return c>='A' && c<='Z' ? c+('a'-'A') : c; }

static int starts(const char *s, const char *prefix)
{
    while(*prefix && lower(*s)==*prefix) { ++s; ++prefix; }
    return !*prefix;
}

static int equal(const char *a, const char *b)
{
    while(*a && *a==*b) { ++a; ++b; }
    return *a==*b;
}

/* The command tail can contain a quoted output path. */
static int token(const char **tail, char *out, int cap)
{
    const char *s=*tail;
    while(space(*s)) ++s;
    int quoted=*s=='"', used=0;
    if(quoted) ++s;
    while(*s && (quoted ? *s!='"' : !space(*s))) {
        if(used==cap-1) return 0;
        out[used++]=*s++;
    }
    if(quoted) {
        if(*s!='"') return 0;
        ++s;
        if(*s && !space(*s)) return 0;
    }
    out[used]=0;
    *tail=s;
    return used!=0;
}

/* Validate a DNS name before using it in a DNS question or WHOIS request. */
static int name(char *out, const char *value, int size)
{
    if(size>0 && value[size-1]=='.') --size;
    if(size<=0 || size>=DOMAIN_BYTES) return 0;
    int label=0;
    for(int i=0; i<size; ++i) {
        char c=lower(value[i]);
        if(c=='.') {
            if(!label || value[i-1]=='-') return 0;
            label=0;
        } else if((c>='a' && c<='z') || (c>='0' && c<='9') || (c=='-' && label)) {
            if(++label>63) return 0;
        } else {
            return 0;
        }
    }
    if(!label || value[size-1]=='-') return 0;
    for(int i=0; i<size; ++i) out[i]=lower(value[i]);
    out[size]=0;
    return 1;
}

static int arguments(const char *tail)
{
    if(!token(&tail,launch,sizeof(launch))) return 0;
    const char *host=launch;
    if(starts(host,"http://")) host+=7;
    else if(starts(host,"https://")) host+=8;
    if(starts(host,"www.")) host+=4;
    if(!name(domain,host,length(host))) return 0;
    while(space(*tail)) ++tail;
    if(!*tail) return 1;
    char option[3];
    if(!token(&tail,option,sizeof(option)) || !equal(option,"-f") ||
       !token(&tail,path+1,sizeof(path)-1)) return 0;
    while(space(*tail)) ++tail;
    if(*tail) return 0;
    path[0]='/';
    return 1;
}

static int terminal(const char *args)
{
    const char *prefix="--exec /PROGRAMS/WHOIS.BIN ";
    int head=length(prefix), count=length(args);
    if(count>=ARG_BYTES-head) return 1;
    for(int i=0; i<head; ++i) launch[i]=prefix[i];
    for(int i=0; i<=count; ++i) launch[head+i]=args[i];
    return OS(SYS_PROCESS,PROC_SPAWN_CHECKED,"/PROGRAMS/TERM.BIN",launch,0)<0;
}

static int console(const char *text, int bytes)
{
    while(bytes) {
        long n=OS(SYS_CONSOLE,CONSOLE_WRITE,text,bytes,0);
        if(n<=0) return 0;
        text+=n;
        bytes-=n;
    }
    return 1;
}

static int output(char *text, int bytes)
{
    if(staged) return OS(SYS_MUTATE,STREAM_APPEND,text,bytes,0)==0;
    /* Keep the terminal from interpreting control sequences in remote replies. */
    for(int i=0; i<bytes; ++i) {
        unsigned char c=text[i];
        if((c<32 && c!='\r' && c!='\n' && c!='\t') || c==127) text[i]='.';
    }
    return console(text,bytes);
}

static int heading(const char *peer)
{
    const char *parts[]={"\nResponse from ",peer,":\n"};
    for(int i=0; i<3; ++i) {
        int bytes=length(parts[i]);
        if(staged ? OS(SYS_MUTATE,STREAM_APPEND,parts[i],bytes,0)!=0
                  : !console(parts[i],bytes)) return 0;
    }
    return 1;
}

/* Referral fields are complete logical lines, even across TCP segments. */
static void referral(char *next)
{
    if(line_used>=LINE_BYTES) return;
    line[line_used]=0;
    int rank;
    const char *value=line;
    while(space(*value)) ++value;
    if(starts(value,"registrar whois server:")) { value+=23; rank=3; }
    else if(starts(value,"whois server:")) { value+=13; rank=2; }
    else if(starts(value,"whois:")) { value+=6; rank=2; }
    else if(starts(value,"refer:")) { value+=6; rank=1; }
    else return;
    if(rank<=referral_rank) return;
    while(space(*value)) ++value;
    int size=length(value);
    while(size && (space(value[size-1]) || value[size-1]=='\r')) --size;
    if(name(next,value,size)) referral_rank=rank;
}

static void observe(char *next, int bytes)
{
    for(int i=0; i<bytes; ++i) {
        char c=buffer[i];
        if(c=='\n') {
            referral(next);
            line_used=0;
        } else if(line_used<LINE_BYTES) {
            if(!c) line_used=LINE_BYTES;
            else line[line_used++]=c;
        }
    }
}

static long resolve(const char *peer)
{
    long deadline=clock_ticks()+DNS_DEADLINE;
    long address=resolve_start(peer);
    while(!address && clock_ticks()<deadline) {
        OS(SYS_PROCESS,PROC_SLEEP,2,0,0);
        address=resolve_poll();
    }
    NET(UDP_CLOSE,0,0,0);
    return address;
}

static int exchange(long stream, const char *query, char *next)
{
    int used=length(query);
    for(int i=0; i<used; ++i) request[i]=query[i];
    request[used++]='\r';
    request[used++]='\n';
    int sent=0;
    long deadline=clock_ticks()+TCP_DEADLINE;
    while(clock_ticks()<deadline) {
        long status=NET(TCP_STATUS,0,0,stream);
        if(status<0) return 0;
        if(status) break;
        OS(SYS_PROCESS,PROC_SLEEP,2,0,0);
    }
    while(sent<used && clock_ticks()<deadline) {
        long n=NET(TCP_SEND,request+sent,used-sent,stream);
        if(n>0) sent+=n;
        else if(n==AGAIN) OS(SYS_PROCESS,PROC_SLEEP,2,0,0);
        else return 0;
    }
    if(sent!=used) return 0;
    line_used=referral_rank=0;
    deadline=clock_ticks()+TCP_DEADLINE;
    while(clock_ticks()<deadline) {
        long n=NET(TCP_RECV,buffer,sizeof(buffer),stream);
        if(!n) {
            if(line_used) referral(next);
            return 1;
        }
        if(n==AGAIN) {
            OS(SYS_PROCESS,PROC_SLEEP,2,0,0);
            continue;
        }
        if(n<0) return 0;
        observe(next,n);
        if(!output(buffer,n)) return 0;
        deadline=clock_ticks()+TCP_DEADLINE;
    }
    return 0;
}

int whois_main(const char *args)
{
    if(OS(SYS_CONSOLE,CONSOLE_INFO,0,0,0)!=CONSOLE_ATTACHED) return terminal(args);
    if(!arguments(args)) {
        const char *usage="Usage: whois domain [-f file]\n";
        console(usage,length(usage));
        return 1;
    }
    if(path[0]) {
        const char *destination=path;
        if(path[1]=='/' || (path[2]==':' && path[3]=='/')) ++destination;
        if(OS(SYS_MUTATE,STREAM_BEGIN,destination,0,0)!=0) {
            const char *error="WHOIS: could not open output file.\n";
            console(error,length(error));
            return 1;
        }
        staged=1;
    }
    const char *tld=domain;
    for(const char *p=domain; *p; ++p) if(*p=='.') tld=p+1;
    const char iana[]="whois.iana.org";
    name(peers[0],iana,sizeof(iana)-1);
    const char *error="WHOIS: DNS lookup or TCP query failed.\n";
    for(int i=0; i<HOPS; ++i) {
        char *peer=peers[i];
        if(!*peer) break;
        int seen=0;
        for(int j=0; j<i; ++j) if(equal(peer,peers[j])) seen=1;
        if(seen) break;
        long address=resolve(peer);
        if(address<=0) goto failed;
        long stream=NET(TCP_OPEN,address,PORT,0);
        if(stream<=0) goto failed;
        char unused[DOMAIN_BYTES];
        char *next=i+1<HOPS ? peers[i+1] : unused;
        int ok=heading(peer) && exchange(stream,i ? domain : tld,next);
        NET(TCP_CLOSE,0,0,stream);
        if(!ok) goto failed;
    }
    if(!staged || OS(SYS_MUTATE,STREAM_COMMIT,0,0,0)==0) return 0;
    error="WHOIS: could not commit output file.\n";
failed:
    if(staged) OS(SYS_MUTATE,STREAM_ABORT,0,0,0);
    console(error,length(error));
    return 1;
}
