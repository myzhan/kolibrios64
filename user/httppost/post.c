// SPDX-License-Identifier: GPL-2.0-only
// KolibriOS team 2009-2015, programs/develop/libraries/http/examples/post.asm
#include "../libhttp/http.h"
extern long native_call(long,long,long,long,long);
extern void blit(void *,int,int);
extern void text_to(void *,unsigned,unsigned,const char *);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
enum { WIDTH=520, HEIGHT=88 };
static struct { unsigned w,h,pixels[WIDTH*HEIGHT]; } screen;
static struct K64HttpState http;
static char cookie[1024],result[4096];
static const char body[]="code=test+from+KolibriOS+2%0D%0A&language=text&webpage=";
static const char headers[]="Content-Type: application/x-www-form-urlencoded\r\nContent-Length: 55\r\n\r\n";
_Static_assert(sizeof(body)-1==55,"Update Content-Length");

static int read_cookie(void) {
    const char *key="set-cookie:";
    for(unsigned i=0;i<http.fields;) {
        unsigned j=i;
        while(j<http.fields && http.lines[j]) ++j;
        if(j==http.fields) return 0;
        const char *p=http.lines+i;
        i=j+1;
        int k=0;
        while(key[k] && (p[k]|32)==key[k]) ++k;
        if(key[k]) continue;
        p+=k;
        while(*p==' ' || *p=='\t') ++p;
        unsigned n=0;
        int pair=0;
        while(*p && *p!=';') {
            if(n>=sizeof(cookie)-1 || *p<' ' || *p==127) return 0;
            if(n && *p=='=') pair=1;
            cookie[n++]=*p++;
        }
        cookie[n]=0;
        return pair;
    }
    cookie[0]=0;
    return 1;
}
static char *append_string(char *p,const char *s) {
    while(*s) *p++=*s++;
    return p;
}
static int make_post(void) {
    unsigned n=http.length;
    char *r=http.request;
    if(n<8 || n>http.capacity || r[0]!='G' || r[1]!='E' || r[2]!='T' || r[3]!=' ' ||
       r[n-4]!='\r' || r[n-3]!='\n' || r[n-2]!='\r' || r[n-1]!='\n') return 0;
    unsigned len=0;
    while(cookie[len]) len++;
    if(http.capacity-n < sizeof(headers)+sizeof(body)+len+10) return 0;
    for(unsigned i=n-2;i>3;i--) r[i]=r[i-1];
    r[0]='P'; r[1]='O'; r[2]='S'; r[3]='T';
    char *p=r+n-1;
    if(len) p=append_string(append_string(append_string(p,"Cookie: "),cookie),"\r\n");
    http.length=append_string(append_string(p,headers),body)-r;
    return 1;
}
static void paint(const char *status,unsigned color) {
    screen.w=WIDTH; screen.h=HEIGHT;
    for(unsigned i=0;i<WIDTH*HEIGHT;i++) screen.pixels[i]=0x182532;
    text_to(&screen,12<<16|12,0x88ade8f4,"HTTP POST");
    text_to(&screen,12<<16|44,color|0x88000000,status);
    blit(screen.pixels,WIDTH,HEIGHT);
}
static int transfer(const char *url,int post) {
    if(prepare(&http,url)) return -1;
    int code=-1;
    if((post && !make_post()) || start(&http)) goto done;
    for(;;) {
        int rc=receive(&http);
        if(rc<0) goto done;
        if(!rc) break;
        long ev=OS(15,17,1,0,0);
        if(ev<0 || (ev&16) || ((ev&1) && OS(13,204,0,0,0)==27)) { code=-2; goto done; }
    }
    if(!post) {
        if(http.status>=200 && http.status<300 && read_cookie()) code=0;
    } else if(http.status==302) {
        const char *target=response_target(&http);
        if(target && *target) {
            unsigned i=0;
            while(i<sizeof(result)-1 && target[i]) { result[i]=target[i]; ++i; }
            result[i]=0;
            if(!target[i]) code=0;
        }
    }
done:
    stop(&http);
    return code;
}
// Same card as @notify "..." -N. Keep server data out of command parsing.
static int notify(const char *message) {
    static struct {
        unsigned length, icon, flags, current, maximum;
        char text[120];
    } notice;
    unsigned n=0;
    while(message[n]) {
        if(n==sizeof(notice.text)) return 0;
        notice.text[n]=message[n];
        ++n;
    }
    notice.length=n;
    notice.icon=5;
    notice.maximum=100;
    return OS(13,76,&notice,0,0)>0;
}
int post_main(const char *url) {
    if(OS(13,31,WIDTH|(HEIGHT<<16),50|(80<<16),0)<0) return 1;
    OS(13,72,1,0,0);
    OS(13,35,"HTTP POST",9,0);
    if(!url || !*url) url="http://paste.kolibrios.org/";
    paint("Getting session...",0xe9edf2);
    int rc=transfer(url,0);
    if(!rc) { paint("Posting form...",0xe9edf2); rc=transfer(url,1); }
    if(rc==-2) return 0;
    const char *message=rc?"Paste failed!":result;
    if(notify(message)) return rc!=0;
    unsigned offset=0;
    for(;;) {
        paint(message+offset,rc?0xff8877:0x66ddaa);
        long ev=OS(15,17|2048,-1,0,0);
        if(ev<0 || (ev&16)) break;
        if(ev&1) {
            long key=OS(13,204,0,0,0);
            if(key==27) break;
            if(key==' ' && message[offset]) {
                unsigned n=0;
                while(n<82 && message[offset+n]) ++n;
                offset=message[offset+n]?offset+n:0;
            }
        }
    }
    return rc!=0;
}
