/* KOSGL bridge for the original Mesa gears demo. The module has one
   active GL state. Keep the window buffer across display transitions. */
#include <kosgl.h>
#undef _ksys_change_window
#undef _ksys_thread_info
#undef _ksys_draw_bar
#undef _ksys_draw_number

extern void tgl_open(unsigned *,int,int,void *,size_t);
extern void init(void),reshape(void);
extern unsigned char FullScreen,skin;

enum { HEADER=20, DISPLAY=28, ACQUIRE=0, UPLOAD=1, PRESENT=2, RELEASE=3 };
struct surface {
    unsigned *pixels;
    unsigned width,height;
    size_t words,arena;
};
struct gears_context {
    struct surface window,display;
    struct surface *active;
    unsigned scan_width,scan_height;
    int borrowed;
    int x,y;
};
static struct gears_context ctx;

/* The color plane includes the overlay at the top. The TinyGL heap
   follows at a 16-byte boundary and includes two depth bytes per pixel. */
static int allocate(struct surface *s,unsigned w,unsigned h)
{
    if (!w || w>8192 || h<=HEADER || h>8192) return 0;
    s->width=w;
    s->height=h;
    s->words=((size_t)w*h+3)&~3UL;
    s->arena=2*s->words+(1UL<<20);
    s->pixels=_ksys_alloc(4*s->words+s->arena);
    return s->pixels!=NULL;
}

static void activate(struct surface *s)
{
    int rebuild=ctx.active!=NULL;
    if (rebuild) glClose();
    ctx.active=s;
    tgl_open(s->pixels+HEADER*s->width,s->width,s->height-HEADER,
             s->pixels+s->words,s->arena);
    /* Recreate display lists using the application's original gear()
       and material setup. The caller invokes reshape after resizing. */
    if (rebuild) init();
}

KOSGLContext kosglCreateContext(void *shared,int direct)
{
    return &ctx;
}

int kosglMakeCurrent(int x,int y,int w,int h,KOSGLContext c)
{
    if (c!=&ctx || !allocate(&ctx.window,w,h)) exit(1);
    ctx.x=x;
    ctx.y=y;
    activate(&ctx.window);
    return 1;
}

static void leave_display(void)
{
    k64_call(13,DISPLAY,RELEASE,0,0);
    if (!ctx.borrowed) _ksys_free(ctx.display.pixels);
    ctx.borrowed=0;
    ctx.display.pixels=NULL;
}

/* If a second color/depth allocation fails, the original window is
   inactive. Reserve a scanout strip at its front and render with TinyGL
   in the remaining space. Both surfaces include the same 1 MiB arena
   overhead. activate() closes the old context before reusing its bytes. */
static int prepare_display(unsigned w,unsigned h)
{
    ctx.scan_width=w;
    ctx.scan_height=h;
    if (allocate(&ctx.display,w,h)) return 1;
    if (w<8 || w>8192 || h<=HEADER || h>8192) return 0;
    size_t strip=(size_t)w*HEADER;
    size_t capacity=ctx.window.words*4+ctx.window.arena;
    struct surface *s=&ctx.display;
    do {
        w=(w/2)&~3U;
        h/=2;
        if (w<4 || h<=HEADER) return 0;
        s->width=w;
        s->height=h;
        s->words=(size_t)w*h;
        s->arena=2*s->words+(1UL<<20);
    } while (4*(strip+s->words)+s->arena>capacity);
    s->pixels=ctx.window.pixels+strip;
    ctx.borrowed=1;
    return 1;
}

void kosglDestroyContext(KOSGLContext c)
{
    if (c!=&ctx || !ctx.active) return;
    glClose();
    if (ctx.active==&ctx.display) leave_display();
    _ksys_free(ctx.window.pixels);
    ctx.active=NULL;
}

void gears_resize(int x,int y,int w,int h)
{
    if (x==0 && y==0) {
        /* Fullscreen acquisition reports the exact logical size in RDX.
           Original screen_size() returns inclusive maximum coordinates. */
        long status,size;
        __asm__ volatile("mov $13, %%eax; mov $28, %%edi; mov $6, %%esi; syscall"
                         : "=a"(status), "=d"(size) : : "edi","esi","memory");
        if (status==-2) {
            status=k64_call(13,DISPLAY,ACQUIRE,0,0);
            size=1024|(768<<16);
        }
        if (status) return;
        if (!prepare_display(size&65535,(size>>16)&65535)) {
            k64_call(13,DISPLAY,RELEASE,0,0);
            return;
        }
        activate(&ctx.display);
    } else {
        if (ctx.active==&ctx.display) {
            activate(&ctx.window);
            leave_display();
        }
        _ksys_change_window(x,y,w,h);
    }
}

int gears_geometry(ksys_thread_t *thread,int slot)
{
    int result=_ksys_thread_info(thread,slot);
    /* The original projects into the drawing area only. The native
       thread record also counts the title bar in its outer dimensions. */
    if (slot==-1 && ctx.active) {
        thread->winx_size=ctx.active->width;
        thread->winy_size=ctx.active->height;
    }
    return result;
}

/* The text interrupt in main.c and the numeric drawing in fps.c target
   the window. Only the exclusive display needs a software overlay.
   These are the 6x9 cells for 0123456789FPS: from cp866-6x9.raw. */
static const unsigned char glyphs[14][9]={
    {14,17,25,21,19,17,14,0,0},
    {4,6,4,4,4,4,4,0,0},
    {14,17,16,14,1,1,31,0,0},
    {14,17,16,12,16,17,14,0,0},
    {16,24,20,18,30,16,16,0,0},
    {31,1,1,15,16,17,14,0,0},
    {14,17,1,15,17,17,14,0,0},
    {31,16,8,4,2,2,2,0,0},
    {14,17,17,14,17,17,14,0,0},
    {14,17,17,30,16,17,14,0,0},
    {31,1,1,15,1,1,1,0,0},
    {15,17,17,15,1,1,1,0,0},
    {14,17,1,14,16,17,14,0,0},
    {0,6,6,0,0,6,6,0,0},
};
static unsigned number,paper=0x555555,ink=0xfafafa;

void gears_bar(unsigned x,unsigned y,unsigned w,unsigned h,unsigned color)
{
    paper=color;
    if (ctx.active==&ctx.window) _ksys_draw_bar(x,y,w,h,color);
}

void gears_number(int n,int x,int y,int len,unsigned color)
{
    number=n;
    ink=color;
    if (ctx.active==&ctx.window) _ksys_draw_number(n,x,y,len,color);
}

static void glyph(struct surface *s,unsigned x,unsigned index,unsigned fg,unsigned bg)
{
    for (int y=0;y<9;y++) {
        unsigned *dst=s->pixels+(8+y)*s->width+x;
        for (int i=0;i<6;i++) dst[i]=(glyphs[index][y]&(1<<i)) ? fg : bg;
    }
}

static void show_rate(struct surface *s)
{
    if (s->width<354) return;
    unsigned value=number;
    for (int i=0;i<4;i++) {
        glyph(s,300+6*i,10+i,0xffffff,0);
        glyph(s,348-6*i,value%10,ink,paper);
        value/=10;
    }
}

static int upload_display(struct surface *s)
{
    if (!ctx.borrowed) {
        show_rate(s);
        return !k64_call6(13,DISPLAY,UPLOAD,(long)s->pixels,0,s->height,0);
    }
    /* Keep the 6x9 FPS cells at native resolution. Only the low-memory
       path expands the 3D viewport to the requested scanout dimensions. */
    unsigned w=ctx.scan_width,h=ctx.scan_height;
    struct surface band=ctx.window;
    band.width=w;
    for (unsigned i=0;i<w*HEADER;i++) band.pixels[i]=0;
    show_rate(&band);
    if (k64_call6(13,DISPLAY,UPLOAD,(long)band.pixels,0,HEADER,0)) return 0;
    for (unsigned y=HEADER;y<h;y+=HEADER) {
        unsigned rows=h-y<HEADER ? h-y : HEADER;
        for (unsigned r=0;r<rows;r++) {
            unsigned sy=HEADER+(y+r-HEADER)*(s->height-HEADER)/(h-HEADER);
            unsigned *src=s->pixels+sy*s->width;
            unsigned *dst=band.pixels+r*w;
            for (unsigned x=0;x<w;x++) dst[x]=src[x*s->width/w];
        }
        if (k64_call6(13,DISPLAY,UPLOAD,(long)band.pixels,y,rows,0)) return 0;
    }
    return 1;
}

void kosglSwapBuffers(void)
{
    struct surface *s=ctx.active;
    glFlush();
    if (s==&ctx.display) {
        if (upload_display(s) &&
            !k64_call(13,DISPLAY,PRESENT,1,0)) return;
        /* Recover the original window if the display changed under us. */
        activate(&ctx.window);
        leave_display();
        reshape();
    }
    if (FullScreen) {
        /* A refused acquire or failed upload cannot leave F inverted. */
        FullScreen=0;
        skin=0x34;
    }
    ksys_blitter_params_t b={0};
    b.dst_x=ctx.x;
    b.dst_y=ctx.y+HEADER;
    b.dst_w=b.src_w=ctx.window.width;
    b.dst_h=b.src_h=ctx.window.height-HEADER;
    b.pitch=4*b.src_w;
    b.bitmap=ctx.window.pixels+b.src_w*HEADER;
    _ksys_blitter(KSYS_BLIT_CLIENT_RELATIVE,&b);
}
