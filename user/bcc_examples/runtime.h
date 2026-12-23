// Native callback subset of programs/bcc32/include/kolibri.h.
using Byte = unsigned char;
using Word = unsigned;
using Size = unsigned long;
extern "C" {
long native_call(long,long,long,long,long);
void blit(void *,unsigned,unsigned);
void text_to(void *,unsigned,unsigned,const char *);
Size pointer_event();
Size keyboard_event();
void *memset(void *p,int value,Size n) {
    for (Size i=0;i<n;i++) ((Byte *)p)[i]=value;
    return p;
}
}
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
namespace Kolibri {
struct TWindowData {
    unsigned short WindowType,HeaderType;
    Word WindowColor,HeaderColor,BorderColor,TitleColor;
    const char *Title;
};
struct TStartData {
    unsigned short Left,Width,Top,Height;
    TWindowData WinData;
};
using TThreadData = void **;
struct Surface { unsigned w,h,pixels[]; };
struct Button { int id,x,y,w,h; };
static Surface *screen;
static TStartData start;
static Button buttons[32];
static unsigned count;
static int mx,my;
static unsigned mb,key,scan,mods;

static void *Alloc(Size n) {
    long p=OS(10,48,n,0,0);
    return p>0 ? (void *)p : nullptr;
}
static void Free(void *p) { if (p) OS(10,49,p,0,0); }
static void SetWindowCaption(const char *title) {
    unsigned n=0;
    while (title[n]) ++n;
    OS(13,35,title,n,0);
}
static void DrawRect(int x,int y,int w,int h,unsigned color) {
    if (x<0) { w+=x; x=0; }
    if (y<0) { h+=y; y=0; }
    for (int j=0;j<h && y+j<(int)screen->h;++j)
        for (int i=0;i<w && x+i<(int)screen->w;++i)
            screen->pixels[(y+j)*screen->w+x+i]=color;
}
static void DrawText(int x,int y,unsigned color,const char *s) {
    text_to(screen,((unsigned)x<<16)|(y&65535),color|0x88000000u,s);
}
static void DrawButton(int id,unsigned color,int x,int y,int w,int h) {
    if (count<32) buttons[count++]={id,x,y,w,h};
    DrawRect(x,y,w,h,0x888888);
    DrawRect(x,y,w-1,h-1,0xffffff);
    DrawRect(x+1,y+1,w-2,h-2,color);
}
static void PutImage(const void *data,int x,int y,int w,int h) {
    const Byte *b=(const Byte *)data;
    for (int j=0;j<h && y+j<(int)screen->h;++j)
        for (int i=0;i<w && x+i<(int)screen->w;++i) {
            const Byte *p=b+3*(j*w+i);
            screen->pixels[(y+j)*screen->w+x+i]=p[0]|p[1]<<8|p[2]<<16;
        }
}
static long GetKey() { return scan==75 ? 176 : scan==77 ? 179 : key; }

static Surface *surface(unsigned w,unsigned h) {
    auto p=(Surface *)Alloc(8+4UL*w*h);
    if (p) { p->w=w; p->h=h; }
    return p;
}
}

static void DrawWindow();
