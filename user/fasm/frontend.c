/* The stock English FASM form fronts the fork's native fasmg engine.
 * The source, result and directory are distinct editable values. */
typedef unsigned char Byte;
extern long native_call(long,long,long,long,long);
extern long compile_source(const char *,const char *,unsigned long);
extern const char *engine_version(void),*log_text(void),*pick_result(void);
extern void open_file_dialog(void),present(int,int);
extern int click_event(void),key_event(void),pick_pending(void);
extern const Byte *glyphs(void);
extern void *memcpy(void *,const void *,unsigned long);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
enum { W=450,H=326 };
static unsigned *const frame=(unsigned *)0x100600000UL;
static char fields[3][128],source[256],output[256],summary[96];
static int editing,scroll,ran;
static long child;
static unsigned length(const char *s) { unsigned n=0;while(s[n]) ++n;return n; }
static void copy(char *out,const char *s,unsigned cap) {
    unsigned n=length(s); if(n>=cap)n=cap-1;
    memcpy(out,s,n);out[n]=0;
}
static void status(const char *s) { copy(summary,s,sizeof(summary)); }
static void path_fields(const char *s) {
    const char *base=s; for(const char *p=s;*p;++p) if(*p=='/') base=p+1;
    if(base>s) {
        unsigned n=base-s; if(n>127)n=127;
        memcpy(fields[2],s,n); fields[2][n]=0;
    }
    copy(fields[0],base,128);copy(fields[1],base,128);
    unsigned dot=length(fields[1]);
    while(dot && fields[1][dot-1]!='.') --dot;
    if(dot && dot+3<128) copy(fields[1]+dot,"BIN",128-dot);
    else if(length(base)+4<128) copy(fields[1]+length(base),".BIN",128-length(base));
}
static int absolute(const char *s) {
    return s[0]=='/' || (s[0]>='0' && s[0]<='9' && s[1]==':' && s[2]=='/');
}
static int join(char *out,const char *name) {
    if(!*name) return 0;
    unsigned n=0;
    if(!absolute(name)) {
        if(!absolute(fields[2])) return 0;
        copy(out,fields[2],256);n=length(out);
        if(out[n-1]!='/')out[n++]='/';
    }
    if(n+length(name)>=256) return 0;
    copy(out+n,name,256-n);return 1;
}
static void box(int x,int y,int w,int h,unsigned c) {
    for(int j=0;j<h;++j) for(int i=0;i<w;++i) frame[(y+j)*W+x+i]=c;
}
static void text(int x,int y,const char *s,unsigned n,unsigned c) {
    const Byte *font=glyphs();
    while(n-- && *s && x+5<W) {
        const Byte *glyph=font+(Byte)*s++*9;
        for(int j=0;j<9;++j) for(int i=0;i<6;++i)
            if(glyph[j]&(1<<i)) frame[(y+j)*W+x+i]=c;
        x+=6;
    }
}
static void button(int x,int y,int w,const char *s,int enabled) {
    box(x,y,w,21,0x888888);box(x+1,y+1,w-2,19,0xcccccc);
    text(x+5,y+6,s,12,enabled?0x202020:0x777777);
}
static void draw(void) {
    static const char *const names[]={" InFile:","OutFile:","   Path:"};
    box(0,0,W,H,0xe6e6e6);
    for(int i=0;i<3;++i) {
        int y=3+i*25;
        if(i==2) button(5,y,62,names[i],1); else text(6,y+3,names[i],8,0x333333);
        box(72,y,290,21,editing==i?0x3377aa:0xa4c4e4);box(73,y+1,288,19,0xffffff);
        unsigned n=length(fields[i]);text(77,y+6,fields[i]+(n>46?n-46:0),46,0);
    }
    button(369,3,80,"COMPILE",1);button(369,28,80,"  RUN",1);button(369,53,80," DEBUG",0);
    box(5,78,15,15,0xaaaaaa);box(6,79,13,13,0xffffff);
    text(25,81,"Generate debug information",29,0x777777);
    box(4,99,442,222,0x888888);box(5,100,440,220,0xffffff);
    text(8,104,engine_version(),62,0);
    text(8,119,summary,sizeof(summary),0);
    const char *p=ran?log_text():"";
    int row=0;
    while(*p && row<scroll+15) {
        const char *start=p;
        while(*p && *p!='\n' && p-start<71) ++p;
        if(row>=scroll) text(8,136+12*(row-scroll),start,p-start,0);
        ++row;
        if(*p=='\n') ++p;
    }
    present(W,H);
}
static unsigned long timestamp(void) {
    long date=OS(13,0,0,0,0),t=OS(13,3,0,0,0);
    if(date<=0 || t<0) return 0;
    int year=date>>16,month=(date>>8)&255,day=date&255;
    year-=month<=2;
    int era=year/400,y=year-era*400;
    long days=era*146097+y*365+y/4-y/100+(153*(month+(month>2?-3:9))+2)/5+day-1-719468;
    if(days<0) return 0;
    return days*86400+(t>>16)*3600+((t>>8)&255)*60+(t&255);
}
static int compile(void) {
    if(!join(source,fields[0]) || !join(output,fields[1])) { status("Enter input and output paths");return 0; }
    ran=0;scroll=0;status("Assembling...");draw();
    long passes=compile_source(source,output,timestamp());
    ran=1;
    if(passes<0) { status("Assembly failed"); return 0; }
    status("Assembly successful");
    return 1;
}
static void execute(void) {
    if(child>0 && OS(10,5,child,0,0)==-12) { status("Program is running");return; }
    child=0;
    if(!join(output,fields[1])) {status("Enter an output path");return;}
    char header[8];
    int fd=OS(4,output,0,0,0);
    if(fd<0) {status("Cannot open output file");return;}
    long n=OS(5,fd,header,sizeof(header),0);OS(6,fd,0,0,0);
    int ok=n==8;
    for(int i=0;ok && i<8;++i) ok=header[i]=="K64APP01"[i];
    if(!ok) {status("Run requires a native K64APP01 executable");return;}
    child=OS(10,0,output,0,0);
    status(child>0?"Program started":"Cannot start program");
}
void fasm_ui(const char *arg) {
    copy(fields[2],"/",128);path_fields(arg && *arg?arg:"/EXAMPLE.ASM");
    if(arg && *arg) compile();
    draw();
    for(;;) {
        if(pick_pending()) {
            const char *chosen=pick_result();
            if(chosen) {path_fields(chosen);ran=0;status("");draw();}
        }
        long ev=OS(15,3,pick_pending()?4:-1,0,0);
        if(ev&2) {
            int pos=click_event();
            if(pos<0) continue;
            int x=pos&65535,y=pos>>16;
            if(y>=3 && y<74) {
                int row=(y-3)/25;
                if(x>=72 && x<362) editing=row;
                else if(x>=369) {
                    if(!row) compile(); else if(row==1) execute(); else status("Native debugger is unavailable");
                } else if(row==2 && x>=5 && x<67) open_file_dialog();
            }
            draw();
        }
        if(ev&1) {
            int key=key_event(),scan=key>>8,ch=key&255;
            if(scan&128) continue;
            char *s=fields[editing];unsigned n=length(s);
            if(scan==1) return;
            if(scan==15) editing=(editing+1)%3;
            else if(scan==14 && n) s[n-1]=0;
            else if(scan==0x153) s[0]=0;
            else if(scan==28 || scan==0x3f) compile();
            else if(scan==0x40) execute();
            else if(scan==0x149) scroll=scroll<10?0:scroll-10;
            else if(scan==0x151 && ran) { int lines=0;for(const char *p=log_text();*p;++p) if(*p=='\n')++lines;
                 if(scroll+15<lines) scroll+=10; }
            else if(ch>=32 && ch<127 && n<127) {s[n]=ch;s[n+1]=0;}
            draw();
        }
    }
}
