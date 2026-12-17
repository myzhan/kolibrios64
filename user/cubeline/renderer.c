/* Cubeline's original GL_LINES endpoints are appended by tools/gen-cubeline.py.
 * The vertex colours and geometry come from the stock draw_cube function. */
extern long native_call(long,long,long,long,long), clock_ticks(void), acquire_screen(void), upload_band(void *,int,int);
extern int key_event(void), click_event(void);
extern void present(int,int), clear_pixels(void *,unsigned long);
extern void angle_sincos(float,float *,float *);
#define HIDDEN __attribute__((visibility("hidden")))
extern HIDDEN unsigned frame[],window_depth[];
extern HIDDEN const unsigned char font[],small_font[];

enum { WINDOW=400, BAND=512, HEADER=20 };
static int width,height,fullscreen,top,bottom;
static unsigned *pixels,*depth;
static float sine[3],cosine[3];
struct Vertex { int x,y,r,g,b; float inverse_z; };
static struct Vertex first;
static int red,green,blue,have_first;
static void draw_cube(void);

static int channel(float value) {
    return (int)(value*255.0f+0.5f);
}
static void glColor3f(float r,float g,float b) {
    red=channel(r); green=channel(g); blue=channel(b);
}
static void interpolate_line(const struct Vertex *a,const struct Vertex *b) {
    if ((a->y<top && b->y<top) || (a->y>=bottom && b->y>=bottom)) return;
    int dx=b->x-a->x,dy=b->y-a->y;
    int abs_x=dx<0?-dx:dx,abs_y=dy<0?-dy:dy;
    int steps=abs_x>abs_y?abs_x:abs_y;
    float reciprocal=steps?1.0f/steps:0;
    for (int i=0;i<=steps;++i) {
        float t=i*reciprocal;
        int x=(int)(a->x+t*dx+0.5f),y=(int)(a->y+t*dy+0.5f);
        if ((unsigned)x>=(unsigned)width || y<HEADER || y<top || y>=bottom) continue;
        int index=(y-top)*width+x;
        unsigned z=(unsigned)((a->inverse_z+(b->inverse_z-a->inverse_z)*t)*16777216);
        if (z<=depth[index]) continue;
        depth[index]=z;
        int r=(int)(a->r+(b->r-a->r)*t+0.5f);
        int g=(int)(a->g+(b->g-a->g)*t+0.5f);
        int bl=(int)(a->b+(b->b-a->b)*t+0.5f);
        pixels[index]=(r<<16)|(g<<8)|bl;
    }
}
static void glVertex3f(float x,float y,float z) {
    /* OpenGL post-multiplication applies Rz, Ry, Rx, then the translation. */
    float x1=x*cosine[2]-y*sine[2], y1=x*sine[2]+y*cosine[2];
    float x2=x1*cosine[1]+z*sine[1], z2=z*cosine[1]-x1*sine[1];
    float y3=y1*cosine[0]-z2*sine[0], z3=y1*sine[0]+z2*cosine[0];
    float inv=1.0f/(3.0f-z3);
    float scale=1.20710678f*inv; /* cot(45 degrees / 2) / 2 */
    struct Vertex v={(int)(width*0.5f+x2*height*scale),
                     (int)((height+HEADER)*0.5f-y3*(height-HEADER)*scale),
                     red,green,blue,inv};
    if (have_first) interpolate_line(&first,&v);
    else first=v;
    have_first=!have_first;
}
enum { GL_LINES=1 };
static void glBegin(int mode) { (void)mode; have_first=0; }
static void glEnd(void) {}

static void caption_at(int x,const char *text,int large) {
    int w=large?8:6,h=large?16:9;
    for (;*text && x+w<=width;++text,x+=w) {
        const unsigned char *glyph=(large?font:small_font)+(unsigned char)*text*h;
        for (int j=0;j<h;++j)
            for (int i=0;i<w;++i)
                if (glyph[j]&(large?(128>>i):(1<<i))) pixels[(8+j)*width+x+i]=0xffffff;
    }
}
static void use_window(void) {
    fullscreen=0; width=height=WINDOW; pixels=frame; depth=window_depth;
}
static void toggle_full(void) {
    if (fullscreen) {
        native_call(13,28,3,0,0);
        use_window();
        native_call(13,57,0,0,0);
        return;
    }
    long size=acquire_screen();
    if (size<0) return;
    int w=size&65535,h=size>>16;
    /* A fixed number of scanlines bounds the colour and depth buffers
       together to 16 MiB even at the maximum logical width. */
    long heap=native_call(13,57,2*w*(h<BAND?h:BAND)*sizeof(unsigned),0,0);
    if (heap<=0) {
        native_call(13,28,3,0,0);
        return;
    }
    fullscreen=1; width=w; height=h;
    pixels=(unsigned *)heap; depth=pixels+w*(h<BAND?h:BAND);
}
static int render(unsigned fps) {
    for (top=0;top<height;top+=BAND) {
        bottom=top+BAND<height?top+BAND:height;
        clear_pixels(pixels,width*(bottom-top));
        clear_pixels(depth,width*(bottom-top));
        draw_cube();
        if (!top) {
            caption_at(8,"TinyGL in KolibriOS",1);
            caption_at(180,"F full screen",0);
            caption_at(300,"FPS:",1);
            caption_at(600,"ESC - exit",0);
            char number[5]; number[4]=0;
            unsigned n=fps;
            for (int i=3;i>=0;--i) { number[i]='0'+n%10; n/=10; }
            caption_at(330,number,0);
        }
        if (fullscreen && upload_band(pixels,top,bottom-top)<0) return -1;
    }
    if (fullscreen) return native_call(13,28,2,1,0);
    present(width,height);
    return 0;
}
void cubeline_main(void) {
    use_window();
    long last=clock_ticks(),second=last;
    unsigned frames=0,fps=0;
    float degrees=0;
    for (;;) {
        long now=clock_ticks();
        degrees+=0.001f+0.1f*(float)(now-last);
        if (degrees>=360) degrees=0;
        last=now;
        if (now-second>=100) { fps=frames*100/(now-second); second=now; frames=0; }
        for (int i=0;i<3;++i) angle_sincos(degrees*((i+1)*0.0174532925f),&sine[i],&cosine[i]);
        if (render(fps)<0) toggle_full();
        ++frames;
        long events=native_call(15,3,2,0,0);
        if (events&2) click_event();
        if (events&1) {
            int scan=key_event()>>8;
            if (scan==1) return;
            if (scan==33) toggle_full();
        }
    }
}
