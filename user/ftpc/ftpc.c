/* SPDX-License-Identifier: GPL-2.0-only
 * Native FTPC. The control stream stays open while each passive transfer
 * opens a separate data stream. All waits yield to the desktop scheduler.
 */
extern long native_call(long, long, long, long, long);
extern long clock_ticks(void), resolve_start(const char *), resolve_poll(void);
extern int key_event(void), click_event(void);
extern void present(int, int);
extern const unsigned char *glyphs(void);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
#define SYS(op,a,b,c) OS(13,op,a,b,c)
enum { OPEN_STREAM=52, SEND_STREAM, RECV_STREAM, CLOSE_STREAM };
enum { AGAIN=-12, NAME=224, PATH=256, MAX_ENTRIES=256, ROWS=14 };
enum { USER, PASS, HOST, PORT, DIRECTORY };
struct entry { char name[NAME]; int directory; };
struct pane {
    struct entry entries[MAX_ENTRIES];
    char path[PATH];
    int count, selected, first, truncated;
};
static struct pane panes[2];
static char fields[5][PATH], message[PATH], line[1024], command_buf[520];
static unsigned char chunk[4096], ctrl_buf[1024];
static int ctrl_pos, ctrl_len, field, active, connected, width, height, confirm;
enum { NO_EDIT, LOCAL_PATH, REMOTE_NAME, FILTER };
enum { NO_CONFIRM, OVERWRITE, REMOVE_FILE, REMOVE_DIR };
static int editor, show_log, log_count, log_next, names_only;
static char log_lines[10][96], edit_text[4][PATH], filter[PATH];
static long ctrl, data, peer, deadline;
static int *const pixels=(int *)0x100600000UL;

static int length(const char *s) { int n=0; while(s[n]) ++n; return n; }
static int copy(char *to, int cap, const char *s) {
    int n=length(s);
    if(n>=cap) return 0;
    for(int i=0;i<=n;++i) to[i]=s[i];
    return 1;
}
static int equal(const char *a,const char *b) {
    while(*a && *a==*b) { ++a; ++b; }
    return *a==*b;
}
static int starts(const char *s,const char *prefix) {
    while(*prefix) if(*s++!=*prefix++) return 0;
    return 1;
}
static char *find(char *s,int c) { while(*s && *s!=c) ++s; return *s?s:0; }
static int decimal(const char **s) {
    int n=0;
    if(**s<'0' || **s>'9') return -1;
    while(**s>='0' && **s<='9') {
        n=n*10+*(*s)++-'0';
        if(n>65535) return -1;
    }
    return n;
}
static int safe(const char *s) {
    for(;*s;++s) if((unsigned char)*s<32 || *s==127) return 0;
    return 1;
}
static int join(char *out,const char *dir,const char *name) {
    if(!*name || !safe(name) || equal(name,".") || equal(name,"..")) return 0;
    for(const char *p=name;*p;++p) if(*p=='/' || *p=='\\') return 0;
    int n=length(dir);
    if(n+length(name)+2>PATH) return 0;
    copy(out,PATH,dir);
    if(!n || out[n-1]!='/') out[n++]='/';
    return copy(out+n,PATH-n,name);
}
static void parent(char *p) {
    int n=length(p);
    while(n>1 && p[n-1]!='/') --n;
    p[n>1?n-1:1]=0;
}
static void rect(int x,int y,int w,int h,int color) {
    for(int j=y;j<y+h;++j) for(int i=x;i<x+w;++i) pixels[j*width+i]=color;
}
static void text(int x,int y,const char *s,int chars,int color,int mask) {
    const unsigned char *font=glyphs();
    while(*s && chars-->0) {
        const unsigned char *g=font+16*(mask?'*':(unsigned char)*s);
        for(int j=0;j<16;++j) for(int i=0;i<8;++i)
            if(g[j]&(128>>i)) pixels[(y+j)*width+x+i]=color;
        ++s; x+=8;
    }
}
static void button(int x,int y,int w,const char *s) {
    rect(x,y,w,25,0x888888); rect(x+1,y+1,w-2,23,0xcccccc);
    text(x+4,y+4,s,(w-4)/8,0x333333,0);
}
static void log_message(const char *s) {
    int i=0;
    while(i<95 && s[i]) { log_lines[log_next][i]=s[i]; ++i; }
    log_lines[log_next][i]=0;
    log_next=(log_next+1)%10;
    if(log_count<10) ++log_count;
}
static void edit_box(int x,int y,int w,const char *value,int focus) {
    rect(x,y,w,21,focus?0x336699:0x94aece);
    rect(x+1,y+1,w-2,19,0xffffff);
    int chars=(w-8)/8, offset=length(value)-chars;
    text(x+4,y+2,value+(offset>0?offset:0),chars,0x333333,0);
}
static void draw(void) {
    rect(0,0,width,height,0xe6e6e6);
    if(!connected) {
        const char *const labels[]={"Username:","Password:","Server:","Port:","Path:"};
        for(int f=0;f<5;++f) {
            int y=f*28+5, w=f==PORT?56:300;
            text(3,y+2,labels[f],9,0x333333,0);
            rect(75,y,w,22,f==field?0x336699:0x94aece);
            rect(76,y+1,w-2,20,0xffffff);
            int off=length(fields[f])-(w-8)/8;
            text(79,y+3,fields[f]+(off>0?off:0),(w-8)/8,0,f==PASS);
        }
        button(162,150,65,"Connect");
        text(3,185,message,47,0x992222,0);
    } else {
        button(50,25,114,"Disconnect");
        edit_box(409,20,309,edit_text[FILTER],editor==FILTER);
        button(724,20,26,"?");
        button(575,50,40,"LIST"); button(620,50,40,"DELE");
        button(665,50,40,"RDIR"); button(710,50,40,"RMD");
        edit_box(50,80,280,editor==LOCAL_PATH?edit_text[LOCAL_PATH]:panes[0].path,editor==LOCAL_PATH);
        button(336,80,60,"Change");
        edit_box(409,80,295,editor==REMOTE_NAME?edit_text[REMOTE_NAME]:panes[1].path,editor==REMOTE_NAME);
        button(710,80,40,"MKD");
        for(int side=0;side<2;++side) {
            struct pane *p=&panes[side];
            int x=side?409:50;
            rect(x,105,340,ROWS*15+2,side==active?0x6688aa:0xaaaaaa);
            rect(x+1,106,338,ROWS*15,0xffffff);
            for(int row=0;row<ROWS && row+p->first<p->count;++row) {
                int idx=p->first+row, y=106+row*15;
                struct entry *e=&p->entries[idx];
                if(idx==p->selected) rect(x+1,y,338,15,side==active?0xb4d8ff:0xdddddd);
                if(e->directory) text(x+2,y,"/",1,0x225588,0);
                text(x+12,y,e->name,40,0x292929,0);
            }
        }
        button(50,326,80,show_log?"Hide log":"Show log");
        if(show_log) button(134,326,45,"Copy");
        text(185,323,message,78,0x333333,0);
        text(50,347,"Tab: pane    Enter: open / transfer    Backspace: parent    F5: refresh",93,0x555555,0);
        if(show_log) {
            rect(50,371,750,160,0xffffff);
            for(int i=0;i<log_count;++i)
                text(54,371+i*16,log_lines[(10+log_next-log_count+i)%10],92,0x333333,0);
        }
    }
    present(width,height);
}
static void status(const char *s) {
    int i=0;
    while(s[i] && i<PATH-1) { message[i]=s[i]; ++i; }
    message[i]=0;
    draw();
}
static void layout(void) {
    width=connected?830:390; height=connected?(show_log?531:371):206;
    SYS(31,width+(height<<16),connected?(35+(20<<16)):(320+(300<<16)),0);
}
static void reset_deadline(void) { deadline=clock_ticks()+1500; }
static int wait_io(void) {
    int events=OS(15,1,2,0,0);
    if(events&1 && (key_event()>>8)==1) { status("Cancelled."); return 0; }
    if(clock_ticks()>=deadline) { status("Connection timed out."); return 0; }
    return 1;
}
static void close_stream(long *h) {
    if(*h>0) SYS(CLOSE_STREAM,0,0,*h);
    *h=0;
}
static void disconnect(void) {
    close_stream(&data); close_stream(&ctrl); SYS(24,0,0,0);
    ctrl_len=ctrl_pos=connected=confirm=editor=names_only=show_log=0;
    filter[0]=0; edit_text[FILTER][0]=0;
    layout(); draw();
}
static long receive(long h,void *buf,int cap) {
    for(;;) {
        long n=SYS(RECV_STREAM,buf,cap,h);
        if(n!=AGAIN) { if(n>0) reset_deadline(); return n; }
        if(!wait_io()) return -1;
    }
}
static int send_all(long h,const unsigned char *p,int n) {
    while(n) {
        long sent=SYS(SEND_STREAM,p,n,h);
        if(sent==AGAIN) { if(!wait_io()) return 0; continue; }
        if(sent<=0) return 0;
        n-=sent; p+=sent; reset_deadline();
    }
    return 1;
}
static int next_line(void) {
    int n=0;
    for(;;) {
        if(ctrl_pos==ctrl_len) {
            long size=receive(ctrl,ctrl_buf,sizeof(ctrl_buf));
            if(size<=0) return 0;
            ctrl_len=size; ctrl_pos=0;
        }
        int ch=ctrl_buf[ctrl_pos++];
        if(ch=='\n') { line[n]=0; return 1; }
        if(ch!='\r' && n<(int)sizeof(line)-1) line[n++]=ch;
    }
}
/* Multiline replies end only at the original three digits plus a space. */
static int reply(void) {
    if(!next_line() || length(line)<4) return 0;
    for(int i=0;i<3;++i) if(line[i]<'0' || line[i]>'9') return 0;
    char digits[4]={line[0],line[1],line[2],0};
    int code=100*(digits[0]-'0')+10*(digits[1]-'0')+digits[2]-'0';
    if(line[3]=='-') {
        do { if(!next_line()) return 0; } while(!starts(line,digits) || line[3]!=' ');
    } else if(line[3]!=' ') return 0;
    log_message(line);
    return code;
}
static int command(const char *verb,const char *arg) {
    int n=length(verb);
    copy(command_buf,sizeof(command_buf),verb);
    if(arg) {
        if(!safe(arg) || n+length(arg)+4>(int)sizeof(command_buf)) return 0;
        command_buf[n++]=' '; copy(command_buf+n,sizeof(command_buf)-n,arg);
        n+=length(arg);
    }
    command_buf[n++]='\r'; command_buf[n++]='\n';
    reset_deadline();
    log_message(verb);
    if(!send_all(ctrl,(unsigned char *)command_buf,n)) return 0;
    return reply();
}
static int passive_port(int extended) {
    const char *p=find(line,'(');
    if(!p) return 0;
    ++p;
    if(extended) {
        char delim=*p++;
        if(!delim || *p++!=delim || *p++!=delim) return 0;
        int port=decimal(&p);
        return port>0 && *p++==delim && *p==')'?port:0;
    }
    int port=0;
    for(int i=0;i<6;++i) {
        int v=decimal(&p);
        if(v<0 || v>255 || *p++!=(i<5?',':')')) return 0;
        if(i>=4) port=port*256+v;
    }
    return port;
}
static int passive(void) {
    int code=command("EPSV",0), port=0;
    if(code==229) port=passive_port(1);
    else if(code>=400 && command("PASV",0)==227) port=passive_port(0);
    if(!port) return 0;
    data=SYS(OPEN_STREAM,peer,port,0);
    if(data<=0) return 0;
    for(;;) {
        long state=SYS(56,0,0,data);
        if(state==1) return 1;
        if(state<0 || !wait_io()) return 0;
    }
}
static void clear_pane(struct pane *p) {
    p->count=p->selected=p->first=p->truncated=0;
    if(!equal(p->path,"/")) {
        copy(p->entries[0].name,NAME,"..");
        p->entries[0].directory=1; p->count=1;
    }
}
static void add_entry(struct pane *p,const char *name,int dir) {
    if(!*name || !safe(name) || equal(name,".") || equal(name,"..")) return;
    for(const char *s=name;*s;++s) if(*s=='/' || *s=='\\') return;
    if(p==&panes[1] && *filter) {
        const char *at=name;
        while(*at && !starts(at,filter)) ++at;
        if(!*at) return;
    }
    if(p->count>=MAX_ENTRIES || length(name)>=NAME) { p->truncated=1; return; }
    struct entry *e=&p->entries[p->count++];
    copy(e->name,NAME,name); e->directory=dir;
}
static int local_list(void) {
    struct pane *p=&panes[0];
    long fd=OS(4,p->path,0,0,0);
    if(fd<0) return 0;
    clear_pane(p);
    long n;
    while((n=SYS(30,fd,chunk,sizeof(chunk)))>0) {
        for(int i=0;i<n;i+=256) {
            unsigned char *e=chunk+i;
            if(e[0]&8) continue;
            char alias[13]; int k=0;
            for(int j=0;j<8 && e[16+j]!=' ';++j) alias[k++]=e[16+j];
            if(e[24]!=' ') alias[k++]='.';
            for(int j=8;j<11 && e[16+j]!=' ';++j) alias[k++]=e[16+j];
            alias[k]=0;
            add_entry(p,e[32]?(char *)e+32:alias,(e[0]&16)!=0);
        }
    }
    OS(6,fd,0,0,0); return n==0;
}
static int istarts(const char *p,const char *s) {
    for(;*s;++s,++p) {
        int ch=*p;
        if(ch>='A' && ch<='Z') ch+=32;
        if(ch!=*s) return 0;
    }
    return 1;
}
static void list_line(char *s,int machine) {
    if(names_only) { log_message(s); return; }
    if(machine) {
        char *name=find(s,' ');
        if(!name) return;
        *name++=0;
        for(char *fact=s;fact && *fact;) {
            if(istarts(fact,"type=dir;")) { add_entry(&panes[1],name,1); return; }
            if(istarts(fact,"type=file;")) { add_entry(&panes[1],name,0); return; }
            fact=find(fact,';'); if(fact) ++fact;
        }
    } else {
        if(*s!='-' && *s!='d') return;
        int dir=*s=='d';
        for(int i=0;i<8;++i) {
            while(*s && *s!=' ' && *s!='\t') ++s;
            while(*s==' ' || *s=='\t') ++s;
        }
        add_entry(&panes[1],s,dir);
    }
}
static int initial(int c) { return c==125 || c==150; }
static int complete(int c) { return c==226 || c==250; }
static int remote_list(void) {
    if(!passive()) return 0;
    int machine=!names_only, code=command(names_only?"NLST":"MLSD",0);
    if(code>=400 && !names_only) {
        close_stream(&data);
        if(!passive()) return 0;
        machine=0; code=command("LIST",0);
    }
    if(!initial(code)) return 0;
    if(!names_only) clear_pane(&panes[1]);
    int used=0, overflow=0;
    long n;
    while((n=receive(data,chunk,sizeof(chunk)))>0) {
        for(int i=0;i<n;++i) {
            int ch=chunk[i];
            if(ch=='\n') {
                line[used]=0;
                if(!overflow) list_line(line,machine);
                used=overflow=0;
            } else if(ch=='\r') continue;
            else if(used+1<(int)sizeof(line) && ch) line[used++]=ch;
            else overflow=1;
        }
    }
    if(used && !overflow) { line[used]=0; list_line(line,machine); }
    close_stream(&data);
    return n==0 && complete(reply());
}
static int exists(int side,const char *s) {
    struct pane *p=&panes[side];
    for(int i=0;i<p->count;++i) if(equal(p->entries[i].name,s)) return 1;
    return 0;
}
static int transfer(const struct entry *e,int upload) {
    char path[PATH]; long fd=-1,n; int staged=0,ok=0;
    if(!join(path,panes[0].path,e->name)) return 0;
    if(upload) {
        fd=OS(4,path,0,0,0);
        if(fd<0) return 0;
    } else {
        if(OS(11,6,path,0,0)<0) return 0;
        staged=1;
    }
    status(upload?"Uploading...":"Downloading...");
    if(passive() && initial(command(upload?"STOR":"RETR",e->name))) {
        for(;;) {
            if(upload) {
                n=OS(5,fd,chunk,sizeof(chunk),0);
                if(n<=0 || !send_all(data,chunk,n)) break;
            } else {
                n=receive(data,chunk,sizeof(chunk));
                if(n<=0 || OS(11,7,chunk,n,0)<0) break;
            }
        }
        close_stream(&data);
        if(n==0 && complete(reply())) {
            if(upload) ok=1;
            else if(OS(11,8,0,0,0)==0) { staged=0; ok=1; }
        }
    }
    if(staged) OS(11,9,0,0,0);
    if(fd>=0) OS(6,fd,0,0,0);
    return ok;
}
static void ready(void) {
    status(panes[0].truncated || panes[1].truncated?"Directory display limit reached.":"Ready");
}
static void session_error(const char *s) { disconnect(); status(s); }
static void connect_server(void) {
    const char *digits=fields[PORT]; int port=decimal(&digits);
    if(port<1 || *digits || !*fields[HOST]) { status("Enter a server and port (1-65535)."); return; }
    const char *path=fields[DIRECTORY];
    if(!*path) path="/";
    status("Connecting..."); reset_deadline();
    peer=resolve_start(fields[HOST]);
    while(peer==0 && wait_io()) peer=resolve_poll();
    SYS(24,0,0,0);
    if(peer<=0) { status("Name resolution failed."); return; }
    ctrl=SYS(OPEN_STREAM,peer,port,0);
    if(ctrl<=0) { session_error("Connection failed."); return; }
    int code=reply();
    if(code==120) code=reply();
    if(code!=220) { session_error("Server greeting failed."); return; }
    code=command("USER",fields[USER]);
    if(code==331) code=command("PASS",fields[PASS]);
    if(code!=230) { session_error("Login failed."); return; }
    if(command("TYPE","I")!=200 || command("CWD",path)/100!=2) {
        session_error("Cannot open the requested directory."); return;
    }
    copy(panes[0].path,PATH,"/");
    if(*path=='/') copy(panes[1].path,PATH,path);
    else if(!join(panes[1].path,"/",path)) copy(panes[1].path,PATH,"/");
    /* PWD supplies the canonical path for relative login paths and aliases. */
    if(command("PWD",0)==257 && line[4]=='"') {
        char *p=line+5, *end=find(p,'"');
        if(end && *p=='/') { *end=0; copy(panes[1].path,PATH,p); }
    }
    connected=1; active=1; layout(); status("Reading directories...");
    if(!local_list() || !remote_list()) { session_error("Directory listing failed."); return; }
    ready();
}
static void refresh(void) {
    if(!local_list() || !remote_list()) session_error("Directory listing failed.");
    else ready();
}
static void change_dir(int side,const char *name) {
    struct pane *p=&panes[side]; char next[PATH],previous[PATH];
    copy(previous,PATH,p->path);
    if(equal(name,"..")) { copy(next,PATH,previous); parent(next); }
    else if(!join(next,previous,name)) { status("Path too long."); return; }
    if(side && command("CWD",next)/100!=2) { status("Directory unavailable."); return; }
    copy(p->path,PATH,next);
    if(side && !remote_list()) { session_error("Directory listing failed."); return; }
    if(!side && !local_list()) { copy(p->path,PATH,previous); local_list(); status("Directory unavailable."); return; }
    ready();
}
static void activate(void) {
    struct pane *p=&panes[active];
    if(p->selected>=p->count) return;
    struct entry *e=&p->entries[p->selected];
    if(e->directory) { change_dir(active,e->name); return; }
    if(!confirm) {
        int overwrite=exists(!active,e->name);
        if(active) {
            char path[PATH];
            if(!join(path,panes[0].path,e->name)) { status("Invalid filename."); return; }
            long fd=OS(4,path,0,0,0);
            if(fd>=0) { OS(6,fd,0,0,0); overwrite=1; }
        }
        if(overwrite || (!active && (panes[1].truncated || *filter))) {
            confirm=1; status("Replace destination file? Enter confirms, Esc cancels."); return;
        }
    }
    confirm=0;
    if(!transfer(e,!active)) { session_error("Transfer failed."); return; }
    refresh(); if(connected) status("Transfer complete.");
}
static void select_row(struct pane *p,int idx) {
    if(idx>=0 && idx<p->count) {
        p->selected=idx;
        if(idx<p->first) p->first=idx;
        if(idx>=p->first+ROWS) p->first=idx-ROWS+1;
    }
    draw();
}
static void remove_remote(int dir) {
    struct pane *p=&panes[1];
    if(p->selected>=p->count) return;
    struct entry *e=&p->entries[p->selected];
    if(e->directory!=dir || equal(e->name,"..")) { status("Select a matching remote entry."); return; }
    int action=dir?REMOVE_DIR:REMOVE_FILE;
    if(confirm!=action) { confirm=action; status("Remove selected remote entry? Enter confirms, Esc cancels."); return; }
    confirm=0;
    if(command(dir?"RMD":"DELE",e->name)/100!=2) { status("Server refused removal."); return; }
    refresh();
}
static void submit_editor(int which) {
    char *value=edit_text[which];
    editor=0; confirm=0;
    if(which==FILTER) { copy(filter,PATH,value); refresh(); return; }
    if(which==REMOTE_NAME) {
        char checked[PATH];
        if(!join(checked,panes[1].path,value) || command("MKD",value)/100!=2) {
            status("Cannot create directory."); return;
        }
        value[0]=0; refresh(); return;
    }
    char old[PATH]; copy(old,PATH,panes[0].path);
    if(*value!='/' || !copy(panes[0].path,PATH,value) || !local_list()) {
        copy(panes[0].path,PATH,old); local_list(); status("Local directory unavailable."); return;
    }
    ready();
}
static void copy_log(void) {
    char lines[970]; int used=0;
    for(int i=0;i<log_count;++i) {
        const char *s=log_lines[(10+log_next-log_count+i)%10];
        while(*s) lines[used++]=*s++;
        lines[used++]='\n';
    }
    if(used) SYS(6,lines,used,0);
}
static int key(int event) {
    int scan=event>>8,ch=event&255;
    if(scan&128) return 1;
    if(scan==1) {
        if(editor) { editor=0; ready(); return 1; }
        if(confirm) { confirm=0; ready(); return 1; }
        if(connected) { disconnect(); status("Disconnected."); return 1; }
        return 0;
    }
    if(!connected) {
        char *s=fields[field]; int n=length(s);
        if(scan==15) field=(field+1)%5;
        else if(scan==28) { connect_server(); return 1; }
        else if(scan==0x153) s[0]=0;
        else if(scan==14 && n) s[n-1]=0;
        else if(ch>=32 && ch<127 && n<(field==PORT?5:253)) { s[n]=ch; s[n+1]=0; }
    } else {
        if(editor) {
            char *s=edit_text[editor]; int n=length(s);
            if(scan==28) { submit_editor(editor); return 1; }
            if(scan==14 && n) s[n-1]=0;
            else if(scan==0x153) *s=0;
            else if(ch>=32 && ch<127 && n<PATH-1) { s[n]=ch; s[n+1]=0; }
            draw(); return 1;
        }
        if(scan==28) {
            if(confirm==REMOVE_FILE || confirm==REMOVE_DIR) remove_remote(confirm==REMOVE_DIR);
            else activate();
            return 1;
        }
        confirm=0;
        struct pane *p=&panes[active];
        if(scan==15 || scan==0x14b || scan==0x14d) active=scan==15?!active:scan==0x14d;
        else if(scan==0x148 || scan==0x150) select_row(p,p->selected+(scan==0x148?-1:1));
        else if(scan==14) change_dir(active,"..");
        else if(scan==0x3f) refresh();
    }
    draw(); return 1;
}
static void click(int xy) {
    if(xy<0) return;
    int x=xy&65535,y=xy>>16;
    if(!connected) {
        if(y<140 && x>=75) field=y/28;
        if(x>=162 && x<227 && y>=150 && y<175) connect_server();
    } else {
        int side=x>=409; int left=side?409:50;
        if(y>=105 && y<106+ROWS*15) {
            if(x<left || x>=left+340) return;
            editor=0;
            int row=panes[side].first+(y-105)/15;
            if(row>=panes[side].count) return;
            if(active==side && panes[side].selected==row && confirm<REMOVE_FILE) activate();
            else { confirm=0; active=side; select_row(&panes[side],row); }
        } else if(y>=20 && y<50) {
            confirm=0;
            if(x>=50 && x<164 && y>=25) { disconnect(); status("Disconnected."); }
            else if(x>=409 && x<718) editor=FILTER;
            else if(x>=724 && x<750) submit_editor(FILTER);
        } else if(y>=50 && y<75) {
            editor=0; confirm=0;
            if(x>=575 && x<615) refresh();
            else if(x>=620 && x<660) remove_remote(0);
            else if(x>=710 && x<750) remove_remote(1);
            else if(x>=665 && x<705) {
                names_only=1; show_log=1; layout();
                if(!remote_list()) session_error("Name listing failed.");
                names_only=0;
            }
        } else if(y>=80 && y<105) {
            confirm=0;
            if(x>=50 && x<330) { editor=LOCAL_PATH; copy(edit_text[editor],PATH,panes[0].path); }
            else if(x>=336 && x<396) submit_editor(LOCAL_PATH);
            else if(x>=409 && x<704) editor=REMOTE_NAME;
            else if(x>=710 && x<750) submit_editor(REMOTE_NAME);
        } else if(y>=326 && y<351) {
            if(x>=50 && x<130) { show_log=!show_log; layout(); }
            else if(x>=134 && x<179 && show_log) copy_log();
        }
    }
    draw();
}
static int url(const char *arg) {
    if(starts(arg,"ftp://")) arg+=6;
    char spec[512];
    if(!*arg || !copy(spec,sizeof(spec),arg) || !safe(spec)) return 0;
    char *slash=find(spec,'/');
    if(slash) { if(!copy(fields[DIRECTORY],PATH,slash)) return 0; *slash=0; }
    char *host=spec,*at=find(spec,'@');
    if(at) {
        *at=0; host=at+1;
        char *password=find(spec,':');
        if(password) { *password++=0; if(!copy(fields[PASS],PATH,password)) return 0; }
        if(!copy(fields[USER],PATH,spec)) return 0;
    }
    char *port=find(host,':');
    if(port) { *port++=0; if(!copy(fields[PORT],6,port)) return 0; }
    return *host && copy(fields[HOST],PATH,host);
}
void ftp_main(const char *arg) {
    copy(fields[USER],PATH,"anonymous");
    copy(fields[HOST],PATH,"ftp.kolibrios.org");
    copy(fields[PORT],PATH,"21"); copy(fields[DIRECTORY],PATH,"/");
    layout(); draw();
    if(url(arg)) connect_server();
    for(;;) {
        int events=OS(15,3,-1,0,0);
        if(events&1 && !key(key_event())) break;
        if(events&2) click(click_event());
    }
}
