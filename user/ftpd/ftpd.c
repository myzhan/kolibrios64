/* SPDX-License-Identifier: GPL-2.0-only */
extern long native_call(long, long, long, long, long);
extern long accept_peer(long, unsigned *);
extern long clock_ticks(void);
extern int key_event(void);
extern void present(int, int);
extern __attribute__((visibility("hidden"))) void ftp_session_start(void);
extern const unsigned char *glyphs(void);

#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
#define NET(op,a,b,h) OS(13,op,a,b,h)
enum { FRAME_W=520, FRAME_H=152, MAX_CLIENTS=3, MAX_USERS=8, PATH=128,
       AGAIN=-12, TIMEOUT=1500, IDLE=12000, DATA_BYTES=2048 };
enum { NET_CONFIG=25, READDIR=30, CONNECT=52, SEND, RECV, CLOSE, CONNECT_STATE, LISTEN=66 };
enum { MAY_LIST=1, MAY_READ=2, MAY_WRITE=4, MAY_DELETE=8, MAY_CWD=16 };
enum { FILE_REGULAR, FILE_DIRECTORY, FILE_ABSENT };
enum { DIR_LIST, DIR_NAMES, DIR_MACHINE, DOWNLOAD, UPLOAD };

struct account {
    char name[32], password[64], home[PATH];
    int mode, valid;
};
struct session {
    volatile int busy;
    int user, logged_in, active_port, used, dropped;
    unsigned peer;
    long control, passive, data, deadline;
    char cwd[PATH], line[512];
    unsigned char incoming[1024], buffer[DATA_BYTES];
};
struct stat_info {
    unsigned long size;
    unsigned attr, ignored;
    unsigned char padding[48];
};

static struct account users[MAX_USERS];
static struct session sessions[MAX_CLIENTS];
static int control_port, first_data, last_data, next_data, client_limit, user_count;
static unsigned local_ipv4, advertised_ipv4;
static long listener;
static int upload_owner;
static int *const pixels=(int *)0x100600000UL;
static char ini[4097];

static int length(const char *s) { int n=0; while(s[n]) ++n; return n; }
static int equal(const char *a, const char *b) {
    while(*a && *a==*b) { ++a; ++b; }
    return *a==*b;
}
static int append(char *out, int cap, const char *value) {
    int used=length(out), n=length(value);
    if(n>=cap-used) return 0;
    for(int i=0;i<=n;++i) out[used+i]=value[i];
    return 1;
}
static int copy(char *out, int cap, const char *value) {
    out[0]=0;
    return append(out,cap,value);
}
static char *number(char *out, unsigned long value) {
    char reversed[21];
    int used=0;
    do {
        reversed[used++]='0'+value%10;
        value/=10;
    } while(value);
    while(used) *out++=reversed[--used];
    *out=0;
    return out;
}
static int read_number(const char **input) {
    int value=0;
    if(**input<'0' || **input>'9') return -1;
    while(**input>='0' && **input<='9') {
        value=value*10+*(*input)++-'0';
        if(value>65535) return -1;
    }
    return value;
}
static int read_integer(const char *input) {
    int value=read_number(&input);
    return *input ? -1 : value;
}
static unsigned ipv4(const char *input) {
    unsigned result=0;
    for(int i=0;i<4;++i) {
        int octet=read_number(&input);
        if(octet<0 || octet>255) return 0;
        result|=(unsigned)octet<<(8*i);
        if(i<3 && *input++!='.') return 0;
    }
    return *input ? 0 : result;
}
static char *address(char *out, unsigned ip, char separator) {
    for(int i=0;i<4;++i) {
        if(i) *out++=separator;
        out=number(out,ip&255);
        ip>>=8;
    }
    return out;
}
static char *trim(char *p) {
    while(*p==' ' || *p=='\t') ++p;
    int n=length(p);
    while(n && (p[n-1]==' ' || p[n-1]=='\r' || p[n-1]=='\t')) p[--n]=0;
    return p;
}
static char *split(char *p, int delimiter) {
    while(*p && *p!=delimiter) ++p;
    if(!*p) return 0;
    *p=0;
    return p+1;
}
static int file_kind(const char *path, struct stat_info *info) {
    if(OS(8,path,info,0,0)<0) return FILE_ABSENT;
    return (info->attr&16) ? FILE_DIRECTORY : FILE_REGULAR;
}
static int read_config(const char *path) {
    long fd=OS(4,path,0,0,0);
    if(fd<0) return 0;
    int n=0;
    while(n<(int)sizeof(ini)) {
        long got=OS(5,fd,ini+n,sizeof(ini)-n,0);
        if(got<=0) {
            OS(6,fd,0,0,0);
            if(got<0) return 0;
            ini[n]=0;
            return 1;
        }
        n+=got;
    }
    OS(6,fd,0,0,0);
    return 0;
}

/* FAT32 has no symlinks. Pass only canonical paths to the file syscalls:
 * a request cannot select a volume or interpret a segment beyond its home. */
static int component(const char *p, int n) {
    if(!n || p[0]==' ' || p[n-1]==' ' || p[n-1]=='.') return 0;
    for(int i=0;i<n;++i) {
        unsigned char c=p[i];
        if(c<32 || c==127 || c==':' || c=='\\' || c=='"' || c=='*' || c=='?') return 0;
    }
    return 1;
}
static int parse_path(char *out, const char *cwd, const char *input) {
    int used=0;
    if(*input!='/') {
        if(!copy(out,PATH,cwd)) return 0;
        used=length(out);
    }
    while(*input) {
        while(*input=='/') ++input;
        const char *start=input;
        while(*input && *input!='/') ++input;
        int n=input-start;
        if(!n || (n==1 && start[0]=='.')) continue;
        if(n==2 && start[0]=='.' && start[1]=='.') {
            while(used && out[used-1]!='/') --used;
            if(used) --used;
            continue;
        }
        if(!component(start,n) || used+n+1>=PATH) return 0;
        out[used++]='/';
        for(int i=0;i<n;++i) out[used++]=start[i];
    }
    out[used]=0;
    return 1;
}
static int full_path(struct session *s, const char *input, char *virtual_path, char *physical) {
    if(!parse_path(virtual_path,s->cwd,input)) return 0;
    const char *home=users[s->user].home;
    return copy(physical,PATH,home) && append(physical,PATH,
           virtual_path+(*virtual_path && home[length(home)-1]=='/'));
}
static int account_home(struct account *user, const char *value) {
    const char *path=value;
    if(path[0]>='0' && path[0]<='9' && path[1]==':') path+=2;
    if(*path!='/' || !parse_path(user->home,"",path)) return 0;
    /* Keep the volume and root explicit even when it is the filesystem root. */
    char qualified[PATH]="0:";
    if(path!=value) qualified[0]=value[0];
    const char *dir=*user->home ? user->home : "/";
    if(!append(qualified,PATH,dir) || !copy(user->home,PATH,qualified)) return 0;
    struct stat_info info;
    return file_kind(user->home,&info)==FILE_DIRECTORY;
}
static void load_settings(void) {
    control_port=21;
    first_data=2000;
    last_data=5000;
    client_limit=MAX_CLIENTS;
    if(read_config("/SETTINGS/FTPD.INI")) {
        for(char *p=ini; p;) {
            char *next=split(p,'\n');
            p=trim(p);
            char *v=split(p,'=');
            if(v) {
                char *key=trim(p);
                v=trim(v);
                int n=read_integer(v);
                if(equal(key,"port") && n>0) control_port=n;
                else if(equal(key,"conn") && n>0) client_limit=n<MAX_CLIENTS?n:MAX_CLIENTS;
                else if(equal(key,"start") && n>=1024) first_data=n;
                else if(equal(key,"end") && n>=1024) last_data=n;
                else if(equal(key,"ip")) advertised_ipv4=ipv4(v);
            }
            p=next;
        }
    }
    if(first_data>last_data) { first_data=2000; last_data=5000; }
    next_data=first_data;
    if(!read_config("/SETTINGS/FTPUSERS.INI")) return;
    struct account *user=0;
    for(char *p=ini; p;) {
        char *next=split(p,'\n');
        p=trim(p);
        if(*p=='[') {
            user=0;
            char *end=split(++p,']');
            if(end && *p && user_count<MAX_USERS && copy(users[user_count].name,32,p))
                user=&users[user_count++];
        } else if(user && *p!=';') {
            char *value=split(p,'=');
            if(value) {
                p=trim(p);
                value=trim(value);
                if(equal(p,"pass") && !copy(user->password,64,value)) user->valid=-1;
                else if(equal(p,"mode")) {
                    int mode=read_integer(value);
                    if(mode>=0 && mode<=31) user->mode=mode;
                } else if(equal(p,"home") && user->valid>=0) {
                    user->valid=account_home(user,value);
                }
            }
        }
        p=next;
    }
}
static void close_socket(long *socket) {
    if(*socket>0) NET(CLOSE,0,0,*socket);
    *socket=0;
}
static void reset_data(struct session *s) {
    close_socket(&s->passive);
    close_socket(&s->data);
    s->active_port=0;
}
static void pause_io(void) { OS(10,4,2,0,0); }
static void deadline(struct session *s, long interval) { s->deadline=clock_ticks()+interval; }

static int send_all(struct session *s, long socket, const void *buffer, int count) {
    const unsigned char *p=buffer;
    while(count) {
        long sent=NET(SEND,p,count,socket);
        if(sent==AGAIN) {
            if(clock_ticks()>=s->deadline) return 0;
            pause_io();
        } else if(sent<=0) {
            return 0;
        } else {
            count-=sent;
            p+=sent;
            deadline(s,TIMEOUT);
        }
    }
    return 1;
}
static int reply(struct session *s, const char *line) {
    return send_all(s,s->control,line,length(line));
}
static long receive_data(struct session *s) {
    for(;;) {
        long got=NET(RECV,s->buffer,sizeof(s->buffer),s->data);
        if(got!=AGAIN) {
            if(got>0) deadline(s,TIMEOUT);
            return got;
        }
        if(clock_ticks()>=s->deadline) return -1;
        pause_io();
    }
}
static int require_access(struct session *s, int bits) {
    if((users[s->user].mode&bits)==bits) return 1;
    reply(s,"550 Permission denied.\r\n");
    return 0;
}
static void passive(struct session *s, int extended) {
    reset_data(s);
    int attempts=last_data-first_data+1;
    if(attempts>32) attempts=32;
    while(attempts--) {
        int port=next_data++;
        if(next_data>last_data) next_data=first_data;
        long handle=NET(LISTEN,port,1,0);
        if(handle<=0) continue;
        s->passive=handle;
        char response[96];
        if(extended) {
            copy(response,sizeof(response),"229 Entering Extended Passive Mode (|||");
            number(response+length(response),port);
            append(response,sizeof(response),"|)\r\n");
        } else {
            copy(response,sizeof(response),"227 Entering Passive Mode (");
            char *end=address(response+length(response),advertised_ipv4?advertised_ipv4:local_ipv4,',');
            *end++=',';
            end=number(end,port>>8);
            *end++=',';
            number(end,port&255);
            append(response,sizeof(response),")\r\n");
        }
        reply(s,response);
        return;
    }
    reply(s,"425 No passive port available.\r\n");
}
static void active(struct session *s, const char *input) {
    reset_data(s);
    unsigned remote=0;
    int port=0;
    for(int i=0;i<6;++i) {
        int n=read_number(&input);
        if(n<0 || n>255 || (i<5 && *input++!=',')) goto reject;
        if(i<4) remote|=(unsigned)n<<(8*i);
        else port=(port<<8)|n;
    }
    if(*input || remote!=s->peer || port<1024) goto reject;
    s->active_port=port;
    reply(s,"200 PORT accepted.\r\n");
    return;
reject:
    reply(s,"501 PORT must name the control peer and a port above 1023.\r\n");
}
static int open_data(struct session *s) {
    if(s->passive>0) {
        while(clock_ticks()<s->deadline) {
            unsigned peer;
            long child=accept_peer(s->passive,&peer);
            if(child>0) {
                if(peer==s->peer) { s->data=child; close_socket(&s->passive); return 1; }
                close_socket(&child);
            } else if(child!=AGAIN) break;
            pause_io();
        }
    } else if(s->active_port) {
        s->data=NET(CONNECT,s->peer,s->active_port,0);
        while(s->data>0 && clock_ticks()<s->deadline) {
            long state=NET(CONNECT_STATE,0,0,s->data);
            if(state==1) return 1;
            if(state<0) break;
            pause_io();
        }
    }
    return 0;
}
static unsigned long size_of(const unsigned char *entry) {
    unsigned long result=0;
    for(int i=7;i>=0;--i) result=(result<<8)|entry[8+i];
    return result;
}
static void short_name(const unsigned char *entry, char *name) {
    int n=0;
    while(n<8 && entry[16+n]!=' ') { name[n]=entry[16+n]; ++n; }
    if(entry[24]!=' ') {
        name[n++]='.';
        for(int i=24;i<27 && entry[i]!=' ';++i) name[n++]=entry[i];
    }
    name[n]=0;
}
static int directory_list(struct session *s, long fd, int kind) {
    unsigned char entry[256];
    long count;
    while((count=NET(READDIR,fd,entry,sizeof(entry)))>0) {
        if(count!=sizeof(entry)) return 0;
        if(entry[0]&8) continue;
        char alias[13];
        short_name(entry,alias);
        const char *name=entry[32]?(const char *)entry+32:alias;
        if(equal(name,".") || equal(name,"..") || !component(name,length(name))) continue;
        int directory=(entry[0]&16)!=0;
        char line[346];
        line[0]=0;
        if(kind!=DIR_NAMES) {
            if(kind==DIR_MACHINE) copy(line,sizeof(line),directory?"type=dir;size=":"type=file;size=");
            else copy(line,sizeof(line),directory?"drwxr-xr-x 1 user group ":"-rw-r--r-- 1 user group ");
            number(line+length(line),directory?0:size_of(entry));
            append(line,sizeof(line),kind==DIR_MACHINE?"; ":" Jan  1  1980 ");
        }
        if(!append(line,sizeof(line),name) || !append(line,sizeof(line),"\r\n") ||
           !send_all(s,s->data,line,length(line))) return 0;
    }
    return count==0;
}
static int file_download(struct session *s, long fd) {
    long count;
    while((count=OS(5,fd,s->buffer,sizeof(s->buffer),0))>0)
        if(!send_all(s,s->data,s->buffer,count)) return 0;
    return count==0;
}
static int file_upload(struct session *s, const char *path) {
    /* The native staged writer is per process, not per thread. */
    if(!__sync_bool_compare_and_swap(&upload_owner,0,1)) return 0;
    int success=0;
    if(OS(11,6,path,0,0)==0) {
        long count;
        while((count=receive_data(s))>0)
            if(OS(11,7,s->buffer,count,0)!=0) { count=-1; break; }
        if(count==0 && OS(11,8,0,0,0)==0) success=1;
        else OS(11,9,0,0,0);
    }
    __sync_lock_release(&upload_owner);
    return success;
}
static void transfer(struct session *s, int kind, const char *name) {
    int bits=kind==DOWNLOAD?MAY_READ:kind==UPLOAD?MAY_WRITE:MAY_LIST;
    if(!require_access(s,bits)) { reset_data(s); return; }
    if(s->passive<=0 && !s->active_port) { reply(s,"425 Use PASV, EPSV or PORT first.\r\n"); return; }
    char virtual_path[PATH], physical[PATH];
    if(!full_path(s,name,virtual_path,physical)) {
        reset_data(s);
        reply(s,"550 Invalid path.\r\n");
        return;
    }
    struct stat_info info;
    int object=file_kind(physical,&info);
    int need=kind==DOWNLOAD ? FILE_REGULAR : FILE_DIRECTORY;
    long fd=-1;
    if(kind!=UPLOAD && object==need) fd=OS(4,physical,0,0,0);
    if((kind!=UPLOAD && fd<0) || (kind==UPLOAD && (!*virtual_path || object==FILE_DIRECTORY))) {
        reset_data(s);
        reply(s,"550 File or directory unavailable.\r\n");
        return;
    }
    deadline(s,TIMEOUT);
    if(!reply(s,"150 Opening data connection.\r\n") || !open_data(s)) {
        if(fd>=0) OS(6,fd,0,0,0);
        reset_data(s);
        deadline(s,TIMEOUT);
        reply(s,"425 Data connection failed.\r\n");
        return;
    }
    int ok;
    if(kind==UPLOAD) ok=file_upload(s,physical);
    else {
        ok=kind==DOWNLOAD?file_download(s,fd):directory_list(s,fd,kind);
        OS(6,fd,0,0,0);
    }
    reset_data(s);
    deadline(s,TIMEOUT);
    reply(s,ok?"226 Transfer complete.\r\n":"426 Transfer failed.\r\n");
}
static void change_dir(struct session *s, const char *path) {
    if(!require_access(s,MAY_CWD)) return;
    char virtual_path[PATH], physical[PATH];
    struct stat_info info;
    if(!full_path(s,path,virtual_path,physical) || file_kind(physical,&info)!=FILE_DIRECTORY) {
        reply(s,"550 Directory unavailable.\r\n");
        return;
    }
    copy(s->cwd,PATH,virtual_path);
    reply(s,"250 Directory changed.\r\n");
}
static void change_file(struct session *s, const char *path, int expected, int create) {
    if(!require_access(s,create?MAY_WRITE:MAY_DELETE)) return;
    char virtual_path[PATH], physical[PATH];
    struct stat_info info;
    if(!*path || !full_path(s,path,virtual_path,physical) || !*virtual_path ||
       file_kind(physical,&info)!=expected || (create && equal(virtual_path,s->cwd)) ||
       OS(11,create?1:2,physical,0,0)!=0) {
        reply(s,"550 File operation failed.\r\n");
        return;
    }
    if(create) {
        char response[PATH+32]="257 \"";
        append(response,sizeof(response),virtual_path);
        append(response,sizeof(response),"\" created.\r\n");
        reply(s,response);
    } else {
        reply(s,"250 Deleted.\r\n");
    }
}
static void pwd(struct session *s) {
    char response[PATH+40]="257 \"";
    append(response,sizeof(response),*s->cwd?s->cwd:"/");
    append(response,sizeof(response),"\" is the current directory.\r\n");
    reply(s,response);
}
static void user(struct session *s,const char *name) {
    reset_data(s);
    s->user=-1;
    s->logged_in=0;
    s->cwd[0]=0;
    for(int i=0;i<user_count;++i)
        if(users[i].valid>0 && users[i].mode && equal(users[i].name,name)) s->user=i;
    reply(s,"331 Password required.\r\n");
}
static int dispatch(struct session *s, char *command) {
    char *arg=split(command,' ');
    if(!arg) arg="";
    else while(*arg==' ') ++arg;
    for(char *p=command;*p;++p) if(*p>='a' && *p<='z') *p-=32;
    if(equal(command,"QUIT")) { reply(s,"221 Goodbye.\r\n"); return 0; }
    if(equal(command,"USER")) { user(s,arg); return 1; }
    if(equal(command,"PASS")) {
        s->logged_in=0;
        if(s->user!=-1 && (!*users[s->user].password || equal(users[s->user].password,arg))) {
            s->logged_in=1;
            reply(s,"230 Login successful.\r\n");
        } else reply(s,"530 Login failed.\r\n");
        return 1;
    }
    if(!s->logged_in) { reply(s,"530 Log in with USER and PASS.\r\n"); return 1; }
    if(equal(command,"SYST")) reply(s,"215 UNIX Type: L8\r\n");
    else if(equal(command,"FEAT")) reply(s,"211-Features\r\n EPSV\r\n MLSD\r\n211 End\r\n");
    else if(equal(command,"HELP")) reply(s,"214 USER PASS PWD CWD CDUP PASV EPSV PORT LIST NLST MLSD RETR STOR MKD DELE RMD TYPE SYST NOOP ABOR QUIT\r\n");
    else if(equal(command,"NOOP")) reply(s,"200 OK.\r\n");
    else if(equal(command,"TYPE"))
        reply(s,equal(arg,"I") || equal(arg,"L 8") || equal(arg,"A") ?
                "200 Type accepted.\r\n":"504 Type unsupported.\r\n");
    else if(equal(command,"PWD") || equal(command,"XPWD")) pwd(s);
    else if(equal(command,"CWD") || equal(command,"XCWD")) change_dir(s,arg);
    else if(equal(command,"CDUP")) change_dir(s,"..");
    else if(equal(command,"PASV") || equal(command,"EPSV")) passive(s,equal(command,"EPSV"));
    else if(equal(command,"PORT")) active(s,arg);
    else if(equal(command,"ABOR")) { reset_data(s); reply(s,"226 Data connection closed.\r\n"); }
    else if(equal(command,"LIST")) transfer(s,DIR_LIST,arg);
    else if(equal(command,"NLST")) transfer(s,DIR_NAMES,arg);
    else if(equal(command,"MLSD")) transfer(s,DIR_MACHINE,arg);
    else if(equal(command,"RETR") && *arg) transfer(s,DOWNLOAD,arg);
    else if(equal(command,"STOR") && *arg) transfer(s,UPLOAD,arg);
    else if(equal(command,"MKD")) change_file(s,arg,FILE_ABSENT,1);
    else if(equal(command,"DELE")) change_file(s,arg,FILE_REGULAR,0);
    else if(equal(command,"RMD")) change_file(s,arg,FILE_DIRECTORY,0);
    else reply(s,"502 Command unsupported.\r\n");
    return 1;
}

void ftpd_session(struct session *s) {
    deadline(s,TIMEOUT);
    if(!reply(s,"220 KolibriOS FTP Server ready.\r\n")) goto done;
    deadline(s,IDLE);
    for(;;) {
        long count=NET(RECV,s->incoming,sizeof(s->incoming),s->control);
        if(count==AGAIN) {
            if(clock_ticks()>=s->deadline) break;
            pause_io();
            continue;
        }
        if(count<=0) break;
        for(int i=0;i<count;++i) {
            unsigned char c=s->incoming[i];
            if(c=='\n') {
                int used=s->used;
                if(used && s->line[used-1]=='\r') --used;
                s->line[used]=0;
                deadline(s,TIMEOUT);
                if(s->dropped) reply(s,"500 Invalid command line.\r\n");
                else if(!dispatch(s,s->line)) goto done;
                s->used=s->dropped=0;
                deadline(s,IDLE);
            } else if(!c || (c<32 && c!='\r') || c==127 || s->used+1>=sizeof(s->line)) {
                s->dropped=1;
            } else {
                if(s->used && s->line[s->used-1]=='\r') s->dropped=1;
                s->line[s->used++]=c;
            }
        }
    }
done:
    reset_data(s);
    close_socket(&s->control);
    __sync_lock_release(&s->busy);
}
static void text(int x, int y, const char *s, int color) {
    const unsigned char *font=glyphs();
    while(*s && x+8<=FRAME_W) {
        const unsigned char *glyph=font+16*(unsigned char)*s++;
        for(int row=0;row<16;++row)
            for(int col=0;col<8;++col)
                if(glyph[row]&(128>>col)) pixels[(y+row)*FRAME_W+x+col]=color;
        x+=8;
    }
}
static void draw(const char *status, int connected) {
    for(int i=0;i<FRAME_W*FRAME_H;++i) pixels[i]=0x182532;
    text(16,12,"KolibriOS FTP Server",0xe9edf2);
    text(16,42,status,0xade8f4);
    if(listener>0) {
        char line[96]="Listening at ";
        char *out=address(line+length(line),local_ipv4,'.');
        *out++=':';
        number(out,control_port);
        text(16,69,line,0xe9edf2);
        copy(line,sizeof(line),"Connected clients: ");
        number(line+length(line),connected);
        text(16,93,line,0xe9edf2);
    }
    text(16,124,"Esc closes the server and its connections.",0xacbccd);
    present(FRAME_W,FRAME_H);
}
void ftpd_main(void) {
    load_settings();
    struct { unsigned ip, mask, gateway, dns; } config;
    if(NET(NET_CONFIG,&config,0,0)==0) local_ipv4=config.ip;
    if(local_ipv4) listener=NET(LISTEN,control_port,client_limit,0);
    const char *status=listener>0?"Ready.":"Could not listen. Check the network and FTPD.INI.";
    int shown=-1;
    for(;;) {
        int connected=0;
        for(int i=0;i<client_limit;++i) if(sessions[i].busy) ++connected;
        if(connected!=shown) { draw(status,connected); shown=connected; }
        if(listener>0 && connected<client_limit) {
            unsigned peer;
            long socket=accept_peer(listener,&peer);
            if(socket>0) {
                for(int i=0;i<client_limit;++i) {
                    struct session *s=&sessions[i];
                    if(s->busy) continue;
                    s->peer=peer;
                    s->busy=1;
                    s->control=socket;
                    s->user=-1;
                    s->logged_in=s->used=s->dropped=0;
                    s->cwd[0]=0;
                    if(OS(10,2,ftp_session_start,s,0)<0) {
                        close_socket(&s->control);
                        s->busy=0;
                    }
                    break;
                }
            }
        }
        if((OS(15,1,3,0,0)&1) && (key_event()>>8)==1) break;
    }
    close_socket(&listener);
}
