/* Native console mode for the original KolibriOS Ping command line. */
#include "net-console.h"

extern long echo_start(unsigned long, unsigned long, unsigned long, unsigned long);

static int interrupted(void)
{
    unsigned char key;
    long n=OS(SYS_CONSOLE,CON_READ,&key,1,1);
    return n!=AGAIN && (n!=1 || key==3 || key==4);
}

static int wait_second(void)
{
    long end=clock_ticks()+100;
    while(clock_ticks()<end) {
        if(interrupted()) return 0;
        OS(SYS_PROCESS,PROC_SLEEP,2,0,0);
    }
    return 1;
}

static int ping(const char *args)
{
    unsigned long count=4, size=32, ttl=128, timeout=300;
    char host[254];
    int have_host=0;
    while(*args) {
        while(*args==' ') ++args;
        if(!*args) break;
        if(*args!='-') {
            if(have_host) goto invalid;
            unsigned n=0;
            while(*args && *args!=' ') {
                if(n==sizeof(host)-1) goto invalid;
                host[n++]=*args++;
            }
            host[n]=0;
            have_host=1;
            continue;
        }
        char option=*++args;
        if(!option) goto invalid;
        ++args;
        if(option=='t') {
            count=0;
        } else {
            while(*args==' ') ++args;
            unsigned long value=0;
            while(*args>='0' && *args<='9') {
                value=value*10+*args++-'0';
                if(value>0xffffffffUL) goto invalid;
            }
            if(!value) goto invalid;
            if(option=='n') count=value;
            else if(option=='l' && value<=65500) size=value;
            else if(option=='i' && value<=255) ttl=value;
            else if(option=='w') timeout=value;
            else goto invalid;
        }
        if(*args && *args!=' ') goto invalid;
    }
    if(!have_host) goto invalid;
    unsigned addr=resolve(host);
    if(!addr) {
        write("Name resolution failed.\n");
        return 1;
    }
    char *p=ipv4(text(line,"Pinging "),addr);
    text(number(text(p," with "),size)," data bytes\n");
    if(!write(line)) return 1;
    unsigned long sent=0, received=0, total=0;
    int cancelled=0;
    do {
        if(echo_start(addr,size,ttl,timeout)<0) {
            write("Could not start ICMP echo.\n");
            return 1;
        }
        ++sent;
        unsigned long reply[3];
        long status;
        while((status=trace_result(reply))==PENDING) {
            if(interrupted()) {
                cancelled=1;
                break;
            }
            OS(SYS_PROCESS,PROC_SLEEP,1,0,0);
        }
        if(cancelled) break;
        if(status==TIMEOUT) {
            text(line,"Timeout\n");
        } else if(status==REACHED) {
            ++received;
            total+=reply[0];
            p=ipv4(text(line,"Answer from "),reply[1]);
            p=number(text(p,"  bytes="),size);
            p=number(text(p," time="),reply[0]*10);
            text(number(text(p," ms TTL="),reply[2]),"\n");
        } else if(status==HOP || status==UNREACHABLE) {
            p=ipv4(text(line,"From "),reply[1]);
            if(status==HOP) text(p,"  TTL exceeded\n");
            else text(number(text(p,"  Destination unreachable, code "),reply[2]),"\n");
        } else return 1;
        if(!write(line)) return 1;
    } while((!count || sent<count) && wait_second());
    p=number(text(line,"\nStatistics\n"),sent);
    text(number(text(p," packets sent, "),received)," packets received\n");
    write(line);
    unsigned long tenths=received?total*100/received:0;
    p=number(text(line,"Average response time="),tenths/10);
    text(number(text(p,"."),tenths%10)," ms\n");
    write(line);
    /* Exiting releases an in-flight kernel probe even on Ctrl+C. */
    return cancelled?2:0;
invalid:
    write("Invalid parameter(s)\n");
    return 1;
}

int ping_main(const char *args)
{
    if(OS(SYS_CONSOLE,CON_INFO,0,0,0)!=CON_ATTACHED) {
        char *out=text(launch,"--exec /PROGRAMS/PING.BIN ");
        if(length(args)>=(int)sizeof(launch)-(out-launch)) return 1;
        text(out,args);
        return OS(SYS_PROCESS,SPAWN_CHECKED,"/PROGRAMS/TERM.BIN",launch,0)<0;
    }
    if(*args) return ping(args)==1;
    write("Ping host [-n count] [-t] [-i TTL] [-l bytes] [-w hundredths]\n"
          "Ctrl+C stops a series. Enter alone exits.\n");
    while(read_name()) if(ping(name)==2) break;
    return 0;
}
