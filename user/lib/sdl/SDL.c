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

#ifdef K64_SDL_AUDIO
#include "SDL_audio.c"
#endif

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
#ifdef K64_SDL_AUDIO
    if (flags&~(SDL_INIT_VIDEO|SDL_INIT_AUDIO)) return fail("Unsupported SDL subsystem");
    if ((flags&SDL_INIT_AUDIO) && SDL_AudioInit(0)<0) return -1;
#else
    if (flags&~SDL_INIT_VIDEO) return fail("Only SDL video is available");
#endif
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
#ifdef K64_SDL_AUDIO
    SDL_AudioQuit();
#endif
    release_video();
    video.ready=0;
    SYSTEM(72,0,0,0,0);
}
SDL_Surface *SDL_GetVideoSurface(void) {
    return video.surface.pixels ? &video.surface : 0;
}
static Uint32 rgb(Uint8 r,Uint8 g,Uint8 b) { return ((Uint32)r<<16)|(g<<8)|b; }
Uint32 SDL_MapRGB(const SDL_PixelFormat *f,Uint8 r,Uint8 g,Uint8 b) {
    if (!f->palette) {
        if (f==&video.format) return rgb(r,g,b);
        return (((Uint32)r>>f->Rloss)<<f->Rshift) |
               (((Uint32)g>>f->Gloss)<<f->Gshift) |
               (((Uint32)b>>f->Bloss)<<f->Bshift) | f->Amask;
    }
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
    // Retain the last presented pixels for partial window updates.
    int convert=!video.full || bits==8 || tw!=w || th!=h;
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
        .Aloss=8,.alpha=255,.Rshift=16,.Gshift=8,.Rmask=0xff0000,.Gmask=0x00ff00,.Bmask=0x0000ff};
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
// K64 process blocks are zeroed, page-aligned and independently releasable.
// Keeping the surface as the first field avoids a separate lifetime table.
typedef struct {
    SDL_Surface surface;
    SDL_PixelFormat format;
    SDL_Palette palette;
    SDL_Color colors[256];
} Software;

static int channel(Uint32 mask,Uint8 *shift,Uint8 *loss) {
    *shift=0;
    *loss=8;
    if (!mask) return 1;
    while (!(mask&1)) { ++*shift; mask>>=1; }
    while ((mask&1) && *loss) { --*loss; mask>>=1; }
    return !mask;
}
static SDL_Surface *new_surface(void *pixels,int w,int h,int bits,int pitch,
                                Uint32 r,Uint32 g,Uint32 b,Uint32 a) {
    if (w<=0 || h<=0 || w>32767 || h>32767 ||
        (bits!=1 && bits!=8 && bits!=15 && bits!=16 && bits!=24 && bits!=32)) {
        fail("Invalid software surface");
        return 0;
    }
    int bytes=(bits+7)/8;
    int row=bits==1 ? (w+7)/8 : w*bytes;
    if (!pixels) pitch=(row+3)&~3;
    if (pitch<row || pitch>65535) { fail("Invalid surface pitch"); return 0; }
    if (bits<=8) r=g=b=a=0;
    else if (!(r|g|b)) {
        r=bits==15 ? 0x7c00 : bits==16 ? 0xf800 : 0xff0000;
        g=bits==15 ? 0x03e0 : bits==16 ? 0x07e0 : 0x00ff00;
        b=bits<=16 ? 0x1f : 0xff;
    }
    long size=sizeof(Software)+(pixels ? 0 : (long)pitch*h);
    long base=OS(10,48,size,0,0,0).value;
    if (base<=0) { fail("Could not allocate software surface"); return 0; }
    Software *block=(Software *)base;
    SDL_PixelFormat *f=&block->format;
    f->BitsPerPixel=bits;
    f->BytesPerPixel=bytes;
    f->Rmask=r; f->Gmask=g; f->Bmask=b; f->Amask=a;
    f->alpha=255;
    if ((r&(g|b|a)) || (g&(b|a)) || (b&a) || ((unsigned long)(r|g|b|a)>>(8*bytes)) ||
        !channel(r,&f->Rshift,&f->Rloss) || !channel(g,&f->Gshift,&f->Gloss) ||
        !channel(b,&f->Bshift,&f->Bloss) || !channel(a,&f->Ashift,&f->Aloss)) {
        OS(10,49,base,0,0,0);
        fail("Invalid RGB masks");
        return 0;
    }
    if (bits<=8) {
        f->palette=&block->palette;
        *f->palette=(SDL_Palette){1<<bits,block->colors};
        // SDL 1.2's monochrome default is white paper with black ink.
        if (bits==1) block->colors[0]=(SDL_Color){255,255,255,0};
    }
    SDL_Surface *s=&block->surface;
    *s=(SDL_Surface){a ? SDL_SRCALPHA : 0,f,w,h,pitch,pixels ? pixels : block+1,{0,0,w,h},0};
    return s;
}
SDL_Surface *SDL_CreateRGBSurface(Uint32 flags,int w,int h,int bits,
                                  Uint32 r,Uint32 g,Uint32 b,Uint32 a) {
    (void)flags;
    return new_surface(0,w,h,bits,0,r,g,b,a);
}
SDL_Surface *SDL_CreateRGBSurfaceFrom(void *pixels,int w,int h,int bits,int pitch,
                                      Uint32 r,Uint32 g,Uint32 b,Uint32 a) {
    if (!pixels) { fail("No pixel data"); return 0; }
    return new_surface(pixels,w,h,bits,pitch,r,g,b,a);
}
void SDL_FreeSurface(SDL_Surface *s) {
    if (s && s!=&video.surface) OS(10,49,s,0,0,0);
}
Uint32 SDL_MapRGBA(const SDL_PixelFormat *f,Uint8 r,Uint8 g,Uint8 b,Uint8 a) {
    return (SDL_MapRGB(f,r,g,b)&~f->Amask)|(((Uint32)a>>f->Aloss)<<f->Ashift);
}
static Uint8 unpack(Uint32 n,Uint32 mask,Uint8 shift) {
    return mask ? ((n&mask)>>shift)*255/(mask>>shift) : 0;
}
void SDL_GetRGB(Uint32 n,const SDL_PixelFormat *f,Uint8 *r,Uint8 *g,Uint8 *b) {
    if (f->palette) {
        SDL_Color c=f->palette->colors[n&(f->palette->ncolors-1)];
        *r=c.r; *g=c.g; *b=c.b;
    } else {
        *r=unpack(n,f->Rmask,f->Rshift);
        *g=unpack(n,f->Gmask,f->Gshift);
        *b=unpack(n,f->Bmask,f->Bshift);
    }
}
void SDL_GetRGBA(Uint32 n,const SDL_PixelFormat *f,Uint8 *r,Uint8 *g,Uint8 *b,Uint8 *a) {
    SDL_GetRGB(n,f,r,g,b);
    *a=f->Amask ? unpack(n,f->Amask,f->Ashift) : 255;
}
static SDL_Rect intersect(SDL_Rect r,SDL_Rect clip) {
    int l=r.x>clip.x ? r.x : clip.x,t=r.y>clip.y ? r.y : clip.y;
    int end=r.x+r.w,bot=r.y+r.h;
    if (end>clip.x+clip.w) end=clip.x+clip.w;
    if (bot>clip.y+clip.h) bot=clip.y+clip.h;
    return (SDL_Rect){l,t,l<end ? end-l : 0,t<bot ? bot-t : 0};
}
SDL_bool SDL_SetClipRect(SDL_Surface *s,const SDL_Rect *r) {
    if (!s) return SDL_FALSE;
    SDL_Rect all={0,0,s->w,s->h};
    s->clip_rect=r ? intersect(*r,all) : all;
    return s->clip_rect.w && s->clip_rect.h;
}
void SDL_GetClipRect(SDL_Surface *s,SDL_Rect *r) { if (s && r) *r=s->clip_rect; }
int SDL_SetColorKey(SDL_Surface *s,Uint32 flags,Uint32 color) {
    if (!s) return fail("Invalid surface");
    s->flags=(s->flags&~SDL_SRCCOLORKEY)|(flags&SDL_SRCCOLORKEY);
    s->format->colorkey=color;
    return 0;
}
int SDL_SetAlpha(SDL_Surface *s,Uint32 flags,Uint8 alpha) {
    if (!s) return fail("Invalid surface");
    s->flags=(s->flags&~SDL_SRCALPHA)|(flags&SDL_SRCALPHA);
    s->format->alpha=alpha;
    return 0;
}
static Uint32 read_pixel(const SDL_Surface *s,int x,int y) {
    Uint8 *line=(Uint8 *)s->pixels+y*s->pitch;
    if (s->format->BitsPerPixel==1) return (line[x>>3]>>(7-(x&7)))&1;
    int bytes=s->format->BytesPerPixel;
    Uint32 n=0;
    for (int i=0;i<bytes;i++) n|=(Uint32)line[x*bytes+i]<<(8*i);
    return n;
}
static void write_pixel(SDL_Surface *s,int x,int y,Uint32 color) {
    Uint8 *line=(Uint8 *)s->pixels+y*s->pitch;
    if (s->format->BitsPerPixel==1) {
        Uint8 bit=128>>(x&7);
        if (color&1) line[x>>3]|=bit;
        else line[x>>3]&=~bit;
        return;
    }
    int bytes=s->format->BytesPerPixel;
    for (int i=0;i<bytes;i++) line[x*bytes+i]=color>>(8*i);
}
int SDL_FillRect(SDL_Surface *s,SDL_Rect *rect,Uint32 color) {
    if (!s || !s->pixels) return fail("Invalid surface");
    SDL_Rect r=rect ? intersect(*rect,s->clip_rect) : s->clip_rect;
    if (rect) *rect=r;
    for (int y=r.y;y<r.y+r.h;y++) for (int x=r.x;x<r.x+r.w;x++) write_pixel(s,x,y,color);
    return 0;
}
static Uint8 mix(Uint8 src,Uint8 dst,int a) {
    return (src*a+dst*(255-a)+127)/255;
}
int SDL_BlitSurface(SDL_Surface *src,SDL_Rect *from,SDL_Surface *dst,SDL_Rect *to) {
    if (!src || !dst || !src->pixels || !dst->pixels || src->locked || dst->locked)
        return fail("Invalid or locked surface");
    SDL_Rect a=from ? *from : (SDL_Rect){0,0,src->w,src->h};
    int x=to ? to->x : 0,y=to ? to->y : 0;
    SDL_Rect cut=intersect(a,(SDL_Rect){0,0,src->w,src->h});
    x+=cut.x-a.x; y+=cut.y-a.y;
    if (x>=dst->w || y>=dst->h || !cut.w || !cut.h) {
        if (to) to->w=to->h=0;
        return 0;
    }
    SDL_Rect out=intersect((SDL_Rect){x,y,cut.w,cut.h},dst->clip_rect);
    if (to) *to=out;
    if (!out.w || !out.h) return 0;
    int sx=cut.x+out.x-x,sy=cut.y+out.y-y;
    // A same-surface move can overlap in either direction.
    for (int row=0;row<out.h;row++) {
        int j=src==dst && out.y>sy ? out.h-1-row : row;
        for (int col=0;col<out.w;col++) {
            int i=src==dst && out.x>sx ? out.w-1-col : col;
            Uint32 n=read_pixel(src,sx+i,sy+j);
            if ((src->flags&SDL_SRCCOLORKEY) && n==src->format->colorkey) continue;
            if (src->format!=dst->format || (src->flags&SDL_SRCALPHA)) {
                Uint8 r,g,b,alpha;
                SDL_GetRGBA(n,src->format,&r,&g,&b,&alpha);
                if (src->flags&SDL_SRCALPHA) {
                    int opacity=src->format->Amask ? alpha : src->format->alpha;
                    if (!opacity) continue;
                    Uint8 dr,dg,db;
                    SDL_GetRGBA(read_pixel(dst,out.x+i,out.y+j),dst->format,&dr,&dg,&db,&alpha);
                    r=mix(r,dr,opacity); g=mix(g,dg,opacity); b=mix(b,db,opacity);
                }
                n=SDL_MapRGBA(dst->format,r,g,b,alpha);
            }
            write_pixel(dst,out.x+i,out.y+j,n);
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
void SDL_UpdateRects(SDL_Surface *s,int count,SDL_Rect *rects) {
    if (!s || s!=SDL_GetVideoSurface() || !rects || count<=0 || s->locked) return;
    if (video.full) { SDL_Flip(s); return; }
    for (int i=0;i<count;i++) {
        SDL_Rect r=intersect(rects[i],(SDL_Rect){0,0,s->w,s->h});
        for (int y=r.y;y<r.y+r.h;y++) {
            Uint8 *src=(Uint8 *)s->pixels+y*s->pitch;
            Uint32 *dst=video.output+y*s->w;
            for (int x=r.x;x<r.x+r.w;x++)
                dst[x]=s->format->palette ? video.physical[src[x]] : ((Uint32 *)src)[x];
        }
    }
    // The compositor accepts a single packed frame. Pixels outside the
    // submitted rectangles keep their previously presented values.
    if (OS(1,video.output,192,224,s->w,s->h).value<0) fail("Window update failed");
}
void SDL_UpdateRect(SDL_Surface *s,Sint32 x,Sint32 y,Uint32 w,Uint32 h) {
    if (!s || x<0 || y<0 || x>=s->w || y>=s->h) return;
    if (!w && !h && !x && !y) { SDL_Flip(s); return; }
    if (!w || w>(unsigned)(s->w-x)) w=s->w-x;
    if (!h || h>(unsigned)(s->h-y)) h=s->h-y;
    SDL_Rect rect={x,y,w,h};
    SDL_UpdateRects(s,1,&rect);
}
int SDL_SetPalette(SDL_Surface *s,int flags,SDL_Color *colors,int first,int count) {
    if (!s || !colors || !s->format->palette || first<0 || count<0) return 0;
    int n=s->format->palette->ncolors;
    if (first>=n) return 0;
    int all=count<=n-first;
    if (!all) count=n-first;
    if (s!=&video.surface) flags&=~SDL_PHYSPAL;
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
