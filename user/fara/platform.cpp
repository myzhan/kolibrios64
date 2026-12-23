// Native AMD64 window, event and storage services for Pharaoh's Crypt.
extern "C" {
#include "../common/raster-image.h"
long native_call(long,long,long,long,long);
long load_bounded(const char *,void *,unsigned long);
int decode_kp(Byte *,unsigned,const Byte *,unsigned);
int key_event(),click_event();
unsigned clock_ticks();
void present(int,int);
const Byte *glyphs();
void *memcpy(void *,const void *,unsigned long);
void *memset(void *,int,unsigned long);
}

static constexpr unsigned arena_bytes=3*1024*1024;
static const char score_path[]="/KOLIBRIOS/GAMES/FARA/FARA.T10";
[[noreturn]] static void stop() {
    native_call(0,0,0,0,0);
    __builtin_unreachable();
}
[[noreturn]] void kos_ExitApp();
#define rskos_exit stop
#include "../common/rs-heap.inc.c"
void *operator new(unsigned long n) { return malloc(n); }
void *operator new[](unsigned long n) { return malloc(n); }
void operator delete(void *p) noexcept { free(p); }
void operator delete[](void *p) noexcept { free(p); }

static unsigned strlen(const char *p) {
    unsigned n=0;
    while(p[n]) ++n;
    return n;
}
static void sprintf(char *out,const char *fmt,unsigned value) {
    while(*fmt && *fmt!='%') *out++=*fmt++;
    char tmp[10];
    unsigned i=0;
    do { tmp[i++]='0'+value%10; value/=10; } while(value);
    while(i) *out++=tmp[--i];
    *out=0;
}

static Dword seed;
Dword kos_GetSystemClock() { return clock_ticks()+1; }
void rtlSrand(Dword s) { seed=s?s:1; }
Dword rtlRand() {
    for(int i=0;i<32;i++) seed=(seed<<1)|__builtin_parity(seed&0x80000776u);
    return seed;
}
static void score_word(Byte *p,unsigned k,bool saving) {
    Dword v;
    memcpy(&v,p,4);
    if(saving) v=__builtin_bswap32(__builtin_rotateleft32(v,k));
    else v=__builtin_rotateright32(__builtin_bswap32(v),k);
    memcpy(p,&v,4);
}
int kos_FileSystemAccess(kosFileInfo *fi) {
    if(fi->rwMode==FO_READ)
        return load_bounded(score_path,fi->bufferPtr,fi->dataCount)!=fi->dataCount;
    return native_call(11,0,(long)score_path,(long)fi->bufferPtr,fi->dataCount)<0;
}

extern "C" Dword frame[505*406];
Dword frame[505*406];
static int width,height,left_offset,top_offset;
static bool pending,dirty;
static int px,py,button;
struct Button { int x,y,w,h; };
static Button buttons[11];

static void flush() {
    if(dirty) present(width,height);
    dirty=false;
}
void kos_Pause(unsigned ticks) {
    flush();
    native_call(15,0,ticks,0,0);
}

void kos_ChangeWindow(int,int,int w,int h) {
    // The board and menu use frame coordinates including the legacy
    // one-pixel border and caption. The score table is client-relative.
    bool table=w==176;
    left_offset=table?0:1;
    top_offset=table?0:21;
    int pos=64|(64<<16);
    if(width) {
        int old=native_call(13,40,0,0,0);
        if(old>=24<<16) pos=old-(24<<16);
    }
    width=w-left_offset;
    height=h-(table?24:21);
    if(width<=0 || height<=0 || width>505 || height>406) stop();
    if(native_call(13,31,width|(height<<16),pos,0)<0) stop();
    memset(frame,0,width*height*4);
    memset(buttons,0,sizeof buttons);
    pending=true;
}
void kos_ChangeWindowCaption(const char *s) { native_call(13,35,(long)s,strlen(s),0); }
void kos_DrawBar(int x,int y,int w,int h,Dword c) {
    x-=left_offset; y-=top_offset;
    for(int j=0;j<h;j++) for(int i=0;i<w;i++)
        if((unsigned)(x+i)<width && (unsigned)(y+j)<height) frame[(y+j)*width+x+i]=c;
    dirty=true;
}
void kos_PutImage(RGB *s,int w,int h,int x,int y) {
    x-=left_offset; y-=top_offset;
    for(int j=0;j<h;j++) for(int i=0;i<w;i++) {
        RGB p=*s++;
        if((unsigned)(x+i)<width && (unsigned)(y+j)<height)
            frame[(y+j)*width+x+i]=p.b|(p.g<<8)|(p.r<<16);
    }
    dirty=true;
}
void kos_WriteTextToWindow(int x,int y,int,Dword c,const char *s,int n) {
    const Byte *font=glyphs();
    for(int i=0;i<n;i++) {
        const Byte *p=font+9*(Byte)s[i];
        for(int r=0;r<9;r++) for(int b=0;b<6;b++)
            if(p[r]&(1<<b)) kos_DrawBar(x+i*6+b,y+r,1,1,c);
    }
}
enum { nbDecimal };
void kos_DisplayNumberToWindow(Dword v,int n,int x,int y,Dword c,int,bool) {
    char digits[12];
    for(int i=n-1;i>=0;i--) { digits[i]='0'+v%10; v/=10; }
    kos_WriteTextToWindow(x,y,0,c,digits,n);
}
void kos_DefineButton(int x,int y,int w,int h,Dword id,Dword c) {
    int k=id&255;
    if(k>=11) return;
    buttons[k]={x,y,w,h};
    if(!(id&0xe0000000)) {
        kos_DrawBar(x,y,w,h,c);
        kos_DrawBar(x,y,w,1,0xffffff);
        kos_DrawBar(x,y,1,h,0xffffff);
        kos_DrawBar(x+w-1,y,1,h,0x808080);
        kos_DrawBar(x,y+h-1,w,1,0x808080);
    }
}
bool take_press(int &x,int &y) {
    if(button) return false;
    x=px; y=py;
    return true;
}
bool kos_GetButtonID(Dword &id) { id=button; return id!=0; }
bool kos_GetKey(Byte &key) {
    int event=key_event();
    key=event;
    if((event>>8)==1) key=27;
    return !(event&0x8000) && key;
}
int kos_WaitForEvent() {
    if(pending) { pending=false; return 1; }
    flush();
    for(;;) {
        long e=native_call(15,19,-1,0,0);
        if(e<0 || (e&16)) kos_ExitApp();
        if(e&1) return 2;
        if(e&2) {
            int p=click_event();
            if(p<0) continue;
            px=(p&65535)+left_offset;
            py=(p>>16)+top_offset;
            button=0;
            for(int i=1;i<11;i++) {
                Button b=buttons[i];
                if(px>=b.x && py>=b.y && px<b.x+b.w && py<b.y+b.h) {
                    button=i; return 3;
                }
            }
            return 6;
        }
    }
}
void kos_WindowRedrawStatus(int state) { if(state==WRS_END) flush(); }
void kos_DefineAndDrawWindow(int,int,int,int,int type,Dword color,int,int,const char *) {
    if(type==0x34) kos_DrawBar(0,0,width,height,color);
}
int kos_CheckForEvent() { return native_call(15,1,0,0,0)&1 ? 2 : 0; }
