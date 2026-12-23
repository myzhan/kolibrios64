#include "SDL.h"

typedef struct { long value,extra; } Result;
extern Result sdl_sys(long,long,long,long,long,long);
extern Result sdl_keyboard(void);
#define OS(n,a,b,c,d,e) sdl_sys(n,(long)(a),(long)(b),(long)(c),(long)(d),(long)(e))
#define SYSTEM(a,b,c,d,e) OS(13,a,b,c,d,e)
#define FULL(op,p,y,n) SYSTEM(28,op,p,y,n)
static struct {
    SDL_Surface surface;
    SDL_PixelFormat format;
    SDL_Palette palette;
    SDL_Color colors[256];
    Uint32 physical[256];
    Uint32 *output;
    int width,height,full,ready;
    Uint32 started;
    int x,y,w,h;
    char title[128];
    const char *error;
} video;

static int fail(const char *why) { video.error=why; return -1; }
const char *SDL_GetError(void) { return video.error ? video.error : ""; }
Uint32 SDL_GetTicks(void) { return (Uint32)SYSTEM(164,0,0,0,0).extra*10-video.started; }
void SDL_Delay(Uint32 ms) { OS(10,4,((long)ms+9)/10,0,0,0); }

void SDL_WM_SetCaption(const char *title,const char *icon) {
    (void)icon;
    unsigned n=0;
    if (title) while (n+1<sizeof(video.title) && title[n]) {
        video.title[n]=title[n];
        ++n;
    }
    video.title[n]=0;
    SYSTEM(35,video.title,n,0,0);
}
static void clear_events(void);
int SDL_Init(Uint32 flags) {
    if (flags&~SDL_INIT_VIDEO) return fail("Only SDL video is available");
    if (!video.ready) video.started=(Uint32)SYSTEM(164,0,0,0,0).extra*10;
    video.ready=1;
    video.error=0;
    SYSTEM(72,1,0,0,0);
    return 0;
}
static void release_video(void) {
    if (video.full) FULL(3,0,0,0);
    video.full=0;
    if (video.surface.pixels) OS(10,49,video.surface.pixels,0,0,0);
    video.surface.pixels=0;
    clear_events();
}
void SDL_Quit(void) {
    release_video();
    video.ready=0;
    SYSTEM(72,0,0,0,0);
}
SDL_Surface *SDL_GetVideoSurface(void) {
    return video.surface.pixels ? &video.surface : 0;
}
static Uint32 rgb(Uint8 r,Uint8 g,Uint8 b) { return ((Uint32)r<<16)|(g<<8)|b; }
Uint32 SDL_MapRGB(const SDL_PixelFormat *f,Uint8 r,Uint8 g,Uint8 b) {
    if (!f->palette) return rgb(r,g,b);
    unsigned best=~0u,index=0;
    for (int i=0;i<f->palette->ncolors;i++) {
        SDL_Color c=f->palette->colors[i];
        int dr=r-c.r,dg=g-c.g,db=b-c.b;
        unsigned dist=dr*dr+dg*dg+db*db;
        if (dist<best) { index=i; best=dist; }
        if (!dist) break;
    }
    return index;
}
static SDL_Surface *mode_error(const char *why) {
    release_video();
    fail(why);
    return 0;
}
SDL_Surface *SDL_SetVideoMode(int w,int h,int bits,Uint32 flags) {
    if (!bits) bits=32;
    if (!video.ready || w<1 || h<1 || w>8192 || h>8192 ||
        (bits!=8 && bits!=32) || (long)w*h>16*1024*1024) {
        fail("Invalid video mode");
        return 0;
    }
    release_video();
    int tw=w,th=h;
    if (flags&SDL_FULLSCREEN) {
        Result mode=FULL(6,0,0,0);
        if (mode.value<0) {
            if (FULL(0,0,0,0).value<0) return mode_error("Fullscreen not available");
            tw=1024; th=768;
        } else {
            tw=mode.extra&65535;
            th=(mode.extra>>16)&65535;
        }
        video.full=1;
    } else {
        if (SYSTEM(31,w|(h<<16),192|(224<<16),0,0).value<0)
            return mode_error("Window size rejected");
        if (!*video.title) SDL_WM_SetCaption("SDL",0);
    }
    int pitch=((w*(bits/8))+3)&~3;
    long size=(long)pitch*h;
    int convert=bits==8 || tw!=w || th!=h;
    long bytes=size+(convert ? 4L*tw*th : 0);
    long block=OS(10,48,bytes,0,0,0).value;
    if (block<=0) return mode_error("Could not allocate video memory");
    video.width=tw;
    video.height=th;
    video.w=tw;
    video.h=th;
    if ((long)tw*h>(long)th*w) video.w=(long)th*w/h;
    else video.h=(long)tw*h/w;
    if (video.w<1) video.w=1;
    if (video.h<1) video.h=1;
    video.x=(tw-video.w)/2;
    video.y=(th-video.h)/2;
    video.output=(Uint32 *)(block+(convert ? size : 0));
    SDL_Surface *s=&video.surface;
    *s=(SDL_Surface){flags&SDL_FULLSCREEN,&video.format,w,h,pitch,(void *)block,{0,0,w,h},0};
    video.format=(SDL_PixelFormat){.BitsPerPixel=bits,.BytesPerPixel=bits/8,
        .Rshift=16,.Gshift=8,.Rmask=0xff0000,.Gmask=0x00ff00,.Bmask=0x0000ff};
    if (bits==8) {
        video.palette=(SDL_Palette){256,video.colors};
        video.format.palette=&video.palette;
        video.format.Rmask=video.format.Gmask=video.format.Bmask=0;
        for (int i=0;i<256;i++) {
            SDL_Color c={(i>>5)*255/7,((i>>2)&7)*255/7,(i&3)*85,0};
            video.colors[i]=c;
            video.physical[i]=rgb(c.r,c.g,c.b);
        }
    }
    if (SDL_Flip(s)<0) return mode_error("Initial display failed");
    return s;
}
int SDL_LockSurface(SDL_Surface *s) {
    if (!s || !s->pixels) return fail("Invalid surface");
    ++s->locked;
    return 0;
}
void SDL_UnlockSurface(SDL_Surface *s) { if (s && s->locked) --s->locked; }
int SDL_FillRect(SDL_Surface *s,SDL_Rect *rect,Uint32 color) {
    if (!s || !s->pixels) return fail("Invalid surface");
    SDL_Rect r=rect ? *rect : s->clip_rect;
    int x1=r.x<0 ? 0 : r.x,y1=r.y<0 ? 0 : r.y,x2=r.x+r.w,y2=r.y+r.h;
    if (x2>s->w) x2=s->w;
    if (y2>s->h) y2=s->h;
    if (x1>x2) x1=x2;
    if (y1>y2) y1=y2;
    if (rect) *rect=(SDL_Rect){x1,y1,x2-x1,y2-y1};
    for (int y=y1;y<y2;y++) {
        Uint8 *line=(Uint8 *)s->pixels+y*s->pitch;
        for (int x=x1;x<x2;x++) {
            if (s->format->BytesPerPixel==1) line[x]=color;
            else ((Uint32 *)line)[x]=color;
        }
    }
    return 0;
}
int SDL_Flip(SDL_Surface *s) {
    if (!s || s!=SDL_GetVideoSurface() || s->locked) return fail("Cannot present surface");
    if (video.output!=s->pixels) {
        for (int y=0;y<video.h;y++) {
            Uint32 *dst=video.output+(y+video.y)*video.width+video.x;
            Uint8 *line=(Uint8 *)s->pixels+(y*s->h/video.h)*s->pitch;
            for (int x=0;x<video.w;x++) {
                int sx=x*s->w/video.w;
                dst[x]=s->format->palette ? video.physical[line[sx]] : ((Uint32 *)line)[sx];
            }
        }
    }
    if (video.full) {
        if (FULL(1,video.output,0,video.height).value<0 || FULL(2,0,0,0).value<0)
            return fail("Fullscreen update failed");
    } else if (OS(1,video.output,192,224,s->w,s->h).value<0) return fail("Window update failed");
    return 0;
}
void SDL_UpdateRect(SDL_Surface *s,Sint32 x,Sint32 y,Uint32 w,Uint32 h) {
    (void)x; (void)y; (void)w; (void)h;
    SDL_Flip(s);
}
int SDL_SetPalette(SDL_Surface *s,int flags,SDL_Color *colors,int first,int count) {
    if (!s || !colors || !s->format->palette || first<0 || first>=256 || count<0) return 0;
    int all=count<=256-first;
    if (!all) count=256-first;
    for (int i=0;i<count;i++) {
        SDL_Color c=colors[i];
        if (flags&SDL_LOGPAL) s->format->palette->colors[first+i]=c;
        if (flags&SDL_PHYSPAL) video.physical[first+i]=rgb(c.r,c.g,c.b);
    }
    if ((flags&SDL_PHYSPAL) && !s->locked && SDL_Flip(s)<0) return 0;
    return all;
}
int SDL_SetColors(SDL_Surface *s,SDL_Color *colors,int first,int count) {
    return SDL_SetPalette(s,SDL_LOGPAL|SDL_PHYSPAL,colors,first,count);
}

// K64 Set-1 scancodes are stable across keyboard layouts. Preserve the
// translated scalar independently so key-up retains the same SDL symbol.
static SDLKey key_symbol(unsigned scan) {
    static const char ascii[]="\0\0331234567890-=\b\tqwertyuiop[]\r\0asdfghjkl;'\140\0\\zxcvbnm,./\0*\0 ";
    static const SDLKey arrows[]={SDLK_HOME,SDLK_UP,SDLK_PAGEUP,'-',SDLK_LEFT,
        '5',SDLK_RIGHT,'+',SDLK_END,SDLK_DOWN,SDLK_PAGEDOWN,SDLK_INSERT,SDLK_DELETE};
    if (scan==0x11d) return SDLK_RCTRL;
    if (scan==0x138) return SDLK_RALT;
    scan&=127;
    if (scan==29) return SDLK_LCTRL;
    if (scan==42) return SDLK_LSHIFT;
    if (scan==54) return SDLK_RSHIFT;
    if (scan==56) return SDLK_LALT;
    if (scan>=59 && scan<=68) return SDLK_F1+scan-59;
    if (scan>=71 && scan<=83) return arrows[scan-71];
    if (scan==87 || scan==88) return SDLK_F11+scan-87;
    return scan<sizeof(ascii) ? ascii[scan] : SDLK_UNKNOWN;
}
static struct {
    int x,y,mask,first,last;
    SDLMod mods;
    Uint8 keys[SDLK_LAST];
    SDL_Event events[9];
} input;
static void clear_events(void) {
    input.first=input.last=input.x=input.y=input.mask=input.mods=0;
    for (int i=0;i<SDLK_LAST;i++) input.keys[i]=0;
}
Uint8 *SDL_GetKeyState(int *count) {
    if (count) *count=SDLK_LAST;
    return input.keys;
}
SDLMod SDL_GetModState(void) { return input.mods; }
Uint8 SDL_GetMouseState(int *x,int *y) {
    if (x) *x=input.x;
    if (y) *y=input.y;
    return input.mask;
}
static void button(int n,int pressed) {
    input.events[input.last++].button=(SDL_MouseButtonEvent){
        pressed ? SDL_MOUSEBUTTONDOWN : SDL_MOUSEBUTTONUP,0,n,pressed,input.x,input.y};
}
static void pointer_events(void) {
    Result p=OS(3,video.full ? 0 : 0x434c4e54,0,0,0,0);
    int buttons=(p.extra|(p.extra>>8))&7;
    int mask=(buttons&1)|((buttons&2)<<1)|((buttons&4)>>1);
    if (p.value!=-1) {
        int x=(p.value&65535)-video.x,y=((p.value>>16)&65535)-video.y;
        x=x<0 ? 0 : x>=video.w ? video.surface.w-1 : x*video.surface.w/video.w;
        y=y<0 ? 0 : y>=video.h ? video.surface.h-1 : y*video.surface.h/video.h;
        if (x!=input.x || y!=input.y)
            input.events[input.last++].motion=(SDL_MouseMotionEvent){
                SDL_MOUSEMOTION,0,mask,x,y,x-input.x,y-input.y};
        input.x=x;
        input.y=y;
    }
    for (int i=0;i<3;i++) if ((input.mask^mask)&(1<<i)) button(i+1,(mask>>i)&1);
    input.mask=mask;
}
static int next_event(SDL_Event *out,int block) {
    if (!video.ready) return 0;
    while (input.first==input.last) {
        input.first=input.last=0;
        // A stationary button release changes the sampled state, but does
        // not generate motion. Bound the wait while a button is held.
        long bits=OS(15,1|2|4|8|16|2048|(1u<<26),block ? (input.mask ? 1 : -1) : 0,0,0,0).value;
        if (bits<0) { fail("Input wait failed"); return 0; }
        if (bits&16) input.events[input.last++].type=SDL_QUIT;
        if (bits&1) {
            Result r=sdl_keyboard();
            unsigned scan=r.extra&0x1ff,flags=r.extra>>16;
            int down=!(scan&128);
            int mods=(flags&3)|((flags&0x3c00)>>4);
            if ((flags&4) && !(mods&KMOD_CTRL)) mods|=KMOD_LCTRL;
            if ((flags&8) && !(mods&KMOD_ALT)) mods|=KMOD_LALT;
            if (scan || r.value) {
                SDLKey sym=key_symbol(scan&~128u);
                if (sym) input.keys[sym]=down;
                input.mods=mods;
                input.events[input.last++].key=(SDL_KeyboardEvent){
                    down ? SDL_KEYDOWN : SDL_KEYUP,0,down,
                    {scan&127,sym,mods,down && r.value<=65535 ? r.value : 0}};
            }
        }
        if (bits&2048) input.events[input.last++].type=SDL_VIDEOEXPOSE;
        if ((bits&(2|4|(1u<<26))) || input.mask) pointer_events();
        if (bits&8) {
            int n=SYSTEM(50,0,0,0,0).value>0 ? SDL_BUTTON_WHEELUP : SDL_BUTTON_WHEELDOWN;
            button(n,1);
            button(n,0);
        }
        if (!block && !input.last) return 0;
    }
    if (out) *out=input.events[input.first++];
    return 1;
}
int SDL_PollEvent(SDL_Event *event) { return next_event(event,0); }
int SDL_WaitEvent(SDL_Event *event) { return next_event(event,1); }
