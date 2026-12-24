// SPDX-License-Identifier: GPL-2.0-only
// KolibriOS team 2009-2015, programs/develop/libraries/http/examples/deflate.asm
#include "../libhttp/http.h"
extern long native_call(long,long,long,long,long);
extern int inflate_start(void),inflate_next(void),pointer(void);
extern long open_save_dialog(void),poll_file_dialog(void),dialog_pid;
extern char dialog_path[];
extern void blit(void *,int,int),text_to(void *,unsigned,unsigned,const char *);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
enum { WIDTH=370, HEIGHT=162, KEY=1, CLICK=2, CLOSE=16, REDRAW=2048,
       BEGIN=6, APPEND=7, COMMIT=8, ABORT=9 };
static struct { unsigned w,h,pixels[WIDTH*HEIGHT]; } screen;
static struct K64HttpState http;
static char url[4096],path[4096];
static unsigned char buffer[16384];
static unsigned pos;
static int pending,cancelled,silent,request_deflate;

static int interrupt(long timeout) {
    long ev=OS(15,KEY|CLICK|CLOSE,timeout,0,0);
    if(ev<0 || (ev&CLOSE)) cancelled=2;
    else if((ev&KEY) && OS(13,204,0,0,0)==27) cancelled=1;
    if(ev&CLICK) {
        unsigned xy=pointer();
        if((xy&65535u)-298u<58 && (xy>>16)-43u<19) cancelled=1;
    }
    return cancelled;
}

static int pump(void) {
    while(pending) {
        pos=0;
        pending=receive(&http);
        if(pending<0) return -1;
        if(http.delivered || !pending) break;
        if(!silent && interrupt(1)) return -1;
        if(silent) OS(15,REDRAW,1,0,0);
    }
    return 0;
}

// The inflater pulls only the bytes it needs, including the Adler-32 trailer.
int next_byte(void) {
    if(pos==http.delivered) {
        if(!pending) return -1;
        if(pump() || !http.delivered) return -1;
    }
    return http.span[pos++];
}

static int matches(const char *p,const char *word) {
    while(*word) {
        char c=*p++;
        if(c>='A' && c<='Z') c+=32;
        if(c!=*word++) return 0;
    }
    return 1;
}
static int encoding(void) {
    int mode=-1;
    for(unsigned i=0;i<http.fields;) {
        char *p=http.lines+i;
        while(i<http.fields && http.lines[i]) ++i;
        if(i==http.fields) return -1;
        ++i;
        if(!matches(p,"content-encoding:")) continue;
        if(mode!=-1) return -1;
        p+=17;
        while(*p==' ' || *p=='\t') ++p;
        if(matches(p,"deflate")) mode=1;
        else if(matches(p,"identity")) mode=0;
        else return -1;
        p+=mode?7:8;
        while(*p==' ' || *p=='\t') ++p;
        if(*p) return -1;
    }
    return mode==1;
}
static int add_encoding_header(void) {
    static const char header[]="Accept-Encoding: deflate\r\n\r\n";
    unsigned n=http.length;
    if(n<4 || n>http.capacity || http.capacity-n<sizeof(header)-3 ||
       http.request[n-2]!='\r' || http.request[n-1]!='\n') return 1;
    n-=2;
    for(unsigned i=0;i<sizeof(header)-1;++i) http.request[n++]=header[i];
    http.length=n;
    return 0;
}
static int transfer(void) {
    if(request_deflate && add_encoding_header()) return 1;
    if(start(&http)) return 1;
    pending=1;
    if(pump() || http.status!=200) return 1;
    int compressed=encoding();
    if(compressed<0 || (compressed && inflate_start())) return 1;
    if(OS(11,BEGIN,path,0,0)) return 1;
    if(compressed) {
        unsigned count=0;
        for(;;) {
            int c=inflate_next();
            if(c==-2) break;
            if(c<0) goto fail;
            buffer[count++]=c;
            if(count==sizeof(buffer)) {
                if(OS(11,APPEND,buffer,count,0) || (!silent && interrupt(0))) goto fail;
                count=0;
            }
        }
        if(pos!=http.delivered || (pending && (pump() || http.delivered))) goto fail;
        if(count && OS(11,APPEND,buffer,count,0)) goto fail;
    } else {
        for(;;) {
            if(http.delivered && OS(11,APPEND,http.span,http.delivered,0)) goto fail;
            if(!pending) break;
            if((!silent && interrupt(0)) || pump()) goto fail;
        }
    }
    if(!OS(11,COMMIT,0,0,0)) return 0;
fail:
    OS(11,ABORT,0,0,0);
    return 1;
}
static int download(void) {
    cancelled=0;
    if(prepare(&http,url)) return 1;
    int error=transfer();
    stop(&http);
    return error;
}

static unsigned length(const char *s) {
    unsigned i=0;
    while(s[i]) ++i;
    return i;
}
static void copy(char *out,const char *s) {
    while((*out++=*s++)) {}
}
static void draw_label(int x,int y,const char *s,unsigned color) {
    text_to(&screen,(x<<16)|y,0x88000000|color,s);
}
static void box(int x,int y,int w,int h,unsigned color) {
    for(int row=y;row<y+h;row++)
        for(int col=x;col<x+w;col++) screen.pixels[row*WIDTH+col]=color;
}
static void field(int y,const char *value,unsigned max,int focus) {
    unsigned n=length(value);
    box(12,y,max*6+8,19,focus?0x365672:0x263b4c);
    draw_label(16,y+5,value+(n>max?n-max:0),0xe9edf2);
}
static void paint(int focus,const char *message) {
    screen.w=WIDTH; screen.h=HEIGHT;
    box(0,0,WIDTH,HEIGHT,0x182532);
    draw_label(12,6,"NETWORK ADDRESS",0xade8f4);
    field(20,url,56,!focus);
    box(207,43,84,19,0x365672);
    draw_label(225,48,"DOWNLOAD",0xe9edf2);
    box(298,43,58,19,0x365672);
    draw_label(315,48,"STOP",0xe9edf2);
    draw_label(12,75,"PATH TO SAVE FILE",0xade8f4);
    field(90,path,44,focus);
    box(290,90,66,19,0x365672);
    draw_label(305,95,"SELECT",0xe9edf2);
    draw_label(12,135,message,0xade8f4);
    blit(screen.pixels,WIDTH,HEIGHT);
}
int download_main(const char *arg,int negotiate) {
    request_deflate=negotiate;
    copy(path,"/sys/.download");
    silent=arg && *arg;
    if(silent) {
        unsigned i=0;
        while(arg[i] && arg[i]!=' ') { url[i]=arg[i]; ++i; }
        while(arg[i]==' ') ++i;
        if(arg[i]) copy(path,arg+i);
        return download();
    }
    copy(url,"http://");
    if(OS(13,31,WIDTH|(HEIGHT<<16),50|(350<<16),0)<0) return 1;
    OS(13,72,1,0,0);
    OS(13,35,"HTTP Downloader",15,0);
    int focus=0;
    const char *message="Enter to download, Tab to change field";
    for(;;) {
        paint(focus,message);
        long ev=OS(15,KEY|CLICK|CLOSE|REDRAW,dialog_pid?5:-1,0,0);
        if(ev<0 || (ev&CLOSE)) break;
        if(dialog_pid && poll_file_dialog()==1) copy(path,dialog_path);
        int run=0;
        if(ev&KEY) {
            int k=OS(13,204,0,0,0);
            if(k==27) break;
            if(k==13) run=1;
            if(k==9) focus=!focus;
            char *s=focus?path:url;
            unsigned n=length(s);
            if(k==8 && n) s[n-1]=0;
            if(k>=32 && k<=126 && n<4095) { s[n]=k; s[n+1]=0; }
        }
        if(ev&CLICK) {
            unsigned xy=pointer(),x=xy&65535,y=xy>>16;
            if(x-12<344 && y-20<19) focus=0;
            if(x-12<272 && y-90<19) focus=1;
            if(x-290<66 && y-90<19 && open_save_dialog()<0) message="Cannot open Files";
            if(x-207<84 && y-43<19) run=1;
        }
        if(run) {
            paint(focus,"Downloading...");
            int rc=download();
            if(cancelled==2) break;
            message=cancelled?"Stopped":rc?"Download failed":"FILE SAVED!";
        }
    }
    return 0;
}
