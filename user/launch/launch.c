// SPDX-License-Identifier: GPL-3.0-or-later
// Native Launch, based on Vasiliy Kosenko's Launch 0.2 beta (2009).
#include <stdint.h>

enum { PATH_CAP=4096, CONFIG_CAP=16384 };
static char config[CONFIG_CAP+1], paths[2*CONFIG_CAP+3], candidate[PATH_CAP];
static unsigned used, debug, verbose, notify;
extern long load_bounded(const char *,char *,long);
extern long exec_path(char *);
extern long run_checked(const char *,const char *,uint64_t *);
extern long console_out(const char *,long);
extern long get_broker(void);
extern long send_thread(long,const char *,long);
extern void retry_tick(void);
extern long wait_answer(char *);

static unsigned length(const char *p) {
    unsigned i=0;
    while(p[i]) i++;
    return i;
}
static int space(char c) {return c==' ' || c=='\t' || c=='\r';}
static char *skip(char *p) {
    while(space(*p)) p++;
    return p;
}
static char *trim(char *p) {
    p=skip(p);
    unsigned n=length(p);
    while(n && space(p[n-1])) p[--n]=0;
    return p;
}
static int equal(const char *p,const char *lower) {
    for(;*p;p++,lower++) {
        char c=*p;
        if(c>='A' && c<='Z') c+='a'-'A';
        if(c!=*lower) return 0;
    }
    return !*lower;
}
static void read_config(const char *path) {
    long n=load_bounded(path,config,CONFIG_CAP);
    if(n<=0) return;
    config[n]=0;
    char *p=config,*section="",*dirs=0;
    if(n>=3 && (unsigned char)p[0]==239 && (unsigned char)p[1]==187 &&
       (unsigned char)p[2]==191) p+=3;
    while(*p) {
        char *line=p;
        while(*p && *p!='\n') p++;
        if(*p) *p++=0;
        line=trim(line);
        if(!*line || *line=='#' || *line==';') continue;
        if(*line=='[') {
            unsigned last=length(line)-1;
            section="";
            if(line[last]==']') {line[last]=0;section=trim(line+1);}
            continue;
        }
        char *value=line;
        while(*value && *value!='=') value++;
        if(!*value) continue;
        *value++=0;
        line=trim(line);
        value=trim(value);
        if(equal(section,"main") && equal(line,"path")) dirs=value;
        if(equal(section,"debug")) {
            if(equal(line,"debug")) debug=equal(value,"console");
            if(equal(line,"level")) verbose=equal(value,"1");
        }
        if(equal(section,"kobra") && equal(line,"use"))
            notify=equal(value,"yes") || equal(value,"true") || equal(value,"1");
    }
    if(dirs && *dirs) {
        while(*dirs) paths[used++]=*dirs++;
        paths[used++]=';';
        paths[used]=0;
    }
}
static void write_text(const char *s) {
    long n=length(s);
    while(n>0) {
        long result=console_out(s,n);
        if(result<=0) return;
        s+=result;
        n-=result;
    }
}
static void digits(uint64_t value,unsigned base) {
    char text[22];
    char *p=text+21;
    *p=0;
    do {
        *--p="0123456789ABCDEF"[value%base];
        value/=base;
    } while(value);
    write_text(p);
}
static int post(long tid,const char *p,long size) {
    for(unsigned i=0;i<50;i++) {
        long rc=send_thread(tid,p,size);
        if(rc!=-12) return !rc;
        retry_tick();
    }
    return 0;
}
static void announce(uint64_t child) {
    long broker=get_broker();
    if(broker<=0 || !post(broker,"R",1)) return;
    // Native message = command, NUL-terminated group, LE u32 state, LE u64 TID.
    char packet[29],reply[128];
    for(unsigned i=0;i<17;i++) packet[i]="Slaunch_reactive"[i];
    for(unsigned i=0;i<4;i++) packet[17+i]=i==0;
    for(unsigned i=0;i<8;i++) packet[21+i]=(char)(child>>(8*i));
    if(!post(broker,packet,sizeof(packet))) return;
    // Order a directory reply after S so the sender stays registered
    // until the broker has consumed the multicast.
    if(post(broker,"G",1)) (void)wait_answer(reply);
}
static int attempt(const char *dir,const char *name,const char *args) {
    unsigned d=length(dir),n=length(name);
    int slash=d && dir[d-1]!='/';
    if(d+slash+n>=PATH_CAP) return 0;
    for(unsigned i=0;i<d;i++) candidate[i]=dir[i];
    if(slash) candidate[d++]='/';
    for(unsigned i=0;i<=n;i++) candidate[d+i]=name[i];
    int suffix=1;
    for(unsigned i=0;i<n;i++) {
        if(name[i]=='/') suffix=1;
        if(name[i]=='.') suffix=0;
    }
    for(unsigned pass=0;pass<2;pass++) {
        if(pass) {
            if(!suffix || d+n+4>=PATH_CAP) break;
            for(unsigned i=0;i<5;i++) candidate[d+n+i]=".BIN"[i];
        }
        uint64_t tid;
        long pid=run_checked(candidate,args,&tid);
        if(pid>0) {
            if(notify) announce(tid);
            if(debug) {
                write_text(candidate);
                write_text(" loaded successfully. PID ");
                digits(pid,10);
                write_text(" (0x");
                digits(pid,16);
                write_text(")\n");
            }
            return 1;
        }
        if(debug && verbose) {write_text(candidate);write_text(" not found\n");}
    }
    return 0;
}
int launch_main(const char *input) {
    read_config("/SYS/ETC/LAUNCH.CFG");
    long n=exec_path(candidate);
    if(n>0) {
        while(n && candidate[n-1]!='/') n--;
        if(n+11<=PATH_CAP) {
            for(int i=0;i<11;i++) candidate[n+i]="LAUNCH.CFG"[i];
            if(!equal(candidate,"/sys/etc/launch.cfg")) read_config(candidate);
        }
    }
    if(!used) {
        const char *fallback="/sys/;/programs/;";
        while(*fallback) paths[used++]=*fallback++;
    }
    // The argument page is read-only. Split the program name in a local copy.
    static char name[PATH_CAP];
    while(space(*input)) input++;
    int quoted=*input=='"';
    if(quoted) input++;
    unsigned len=0;
    while(*input && (quoted?*input!='"':!space(*input))) {
        if(len>=PATH_CAP-1) return 2;
        name[len++]=*input++;
    }
    if(!len || (quoted && (*input!='"' || (input[1] && !space(input[1]))))) {
        if(debug) write_text("Usage: launch program [arguments]\n");
        return 2;
    }
    if(quoted) input++;
    while(space(*input)) input++;
    if(name[0]=='/' || (len>1 && name[1]==':')) {
        if(attempt("",name,input)) return 0;
    } else {
        char *p=paths;
        while(*p) {
            char *dir=p;
            while(*p && *p!=';') p++;
            if(*p) *p++=0;
            dir=trim(dir);
            if(*dir && attempt(dir,name,input)) return 0;
        }
    }
    if(debug) {write_text("File (");write_text(name);write_text(") not found!\n");}
    return 1;
}
