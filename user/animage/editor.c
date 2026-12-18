/* Native ANIMAGE 1.53 frontend. Three raster slots implement the original
 * two-step undo. The fourth holds traversal or clipboard data. */
#include "color-dialog.h"

typedef unsigned char Byte;
typedef unsigned Pixel;
extern long native_call(long,long,long,long,long), color_dialog_wait(long);
extern int key_event(void),pick_pending(void);
extern unsigned long pointer_state(void);
extern const char *pick_result(void);
extern void open_file_dialog(void),present(int,int);
extern const Byte *glyphs(void);
extern void *memcpy(void *,const void *,unsigned long),*memset(void *,int,unsigned long);
extern int decode_png(int,long,Pixel *,int,int),encode_png(const Pixel *,int,int);
extern __attribute__((visibility("hidden"))) const Pixel tools_atlas[46][417],zoom_atlas[6][21][18];
extern __attribute__((visibility("hidden"))) const Byte brush_masks[5][400],spray_mask[400],width_masks[2][5][25];
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
enum { W=575,H=376,VX=3,VY=74,VW=553,VH=283,MAX_SIDE=4096,MAX_PIXELS=2097152 };
static Pixel *arena,*canvas;
static unsigned area,scratch_capacity;
static int width,height,slot,back,forward;
static int tool,brush,zoom_index,pan_x,pan_y,menu,modal,quit;
static int dragging,first_x,first_y,last_x,last_y,sel,x1,y1,x2,y2,poly;
static unsigned ink;
enum { PATH_BYTES=4096 };
static char filename[PATH_BYTES],edit[PATH_BYTES],width_text[8],height_text[8];
static int dimension_field;
static const char *status;
static const int zooms[]={1,2,3,4,8,16};
static Pixel *const frame=(Pixel *)0x100600000UL;
static int clamp(int v,int lo,int hi) { return v<lo?lo:(v>hi?hi:v); }
static int absval(int v) { return v<0?-v:v; }
static int min(int a,int b) { return a<b?a:b; }
static int max(int a,int b) { return a>b?a:b; }
static unsigned count(const char *s) { unsigned n=0; while(s[n]) ++n; return n; }
static void copy_name(char *dst,const char *s) {
    if(dst!=s) memcpy(dst,s,count(s)+1);
}
static int dimensions(unsigned w,unsigned h) {
    return w && h && w<=MAX_SIDE && h<=MAX_SIDE && w*h<=MAX_PIXELS;
}
static int allocate(unsigned bytes) {
    long p=OS(13,57,bytes,0,0);
    if(p<0) { status="Not enough memory"; return 0; }
    arena=(Pixel *)p; return 1;
}
static void install(int w,int h) {
    width=w; height=h; area=(unsigned)w*h;
    canvas=arena; slot=back=forward=0; sel=poly=dragging=pan_x=pan_y=zoom_index=0;
    scratch_capacity=area*4+28;
}
static int blank(int w,int h) {
    if(!dimensions(w,h) || !allocate(16UL*w*h+28)) return 0;
    install(w,h); for(unsigned i=0;i<area;++i) canvas[i]=0xffffff; filename[0]=0; status=0; return 1;
}
static void snapshot(void) {
    slot=(slot+1)%3;
    Pixel *next=arena+slot*area;
    memcpy(next,canvas,area*4); canvas=next;
    if(back<2) ++back;
    forward=0;
}
static void history(int redo) {
    if(redo && forward) { slot=(slot+1)%3; --forward; ++back; }
    else if(!redo && back) { slot=(slot+2)%3; --back; ++forward; }
    canvas=arena+slot*area; poly=0;
}
static Pixel *scratch(void) { return arena+area*3; }
static void dot(int x,int y,Pixel color) {
    if((unsigned)x<(unsigned)width && (unsigned)y<(unsigned)height) canvas[y*width+x]=color;
}
static void stamp(int x,int y,Pixel color) {
    if(tool==0) { dot(x,y,color); return; }
    if(tool==1 || tool==2 || tool==3) {
        static const int bx[]={4,6,8,14,6},by[]={4,4,7,14,6};
        const Byte *mask=tool==2?spray_mask:brush_masks[brush-1];
        x=clamp(x,0,max(0,width-bx[brush-1]));
        y=clamp(y,0,max(0,height-by[brush-1]));
        for(int j=0;j<20;++j) for(int i=0;i<20;++i)
            if(mask[j*20+i]) dot(x+i,y+j,color);
    } else {
        const Byte *mask=width_masks[tool==7][brush-1];
        for(int j=0;j<5;++j) for(int i=0;i<5;++i) if(mask[j*5+i]) dot(x+i,y+j,color);
    }
}
static void line(int x,int y,int tx,int ty,Pixel color) {
    int dx=absval(tx-x),sx=x<tx?1:-1,dy=-absval(ty-y),sy=y<ty?1:-1;
    int err=dx+dy;
    for(;;) {
        stamp(x,y,color);
        if(x==tx && y==ty) break;
        int step=2*err;
        if(step>=dy) { err+=dy; x+=sx; }
        if(step<=dx) { err+=dx; y+=sy; }
    }
}
static void flood(int x,int y) {
    Pixel old=canvas[y*width+x];
    if(old==ink) return;
    unsigned *queue=scratch(),tail=1;
    queue[0]=y*width+x; canvas[queue[0]]=ink;
    for(unsigned head=0;head<tail;++head) {
        int i=queue[head],col=i%width;
        int near[]={col?i-1:-1,col+1<width?i+1:-1,i-width,i+width};
        for(int k=0;k<4;++k) if((unsigned)near[k]<area && canvas[near[k]]==old) {
            canvas[near[k]]=ink; queue[tail++]=near[k];
        }
    }
}
static void ellipse(int ax,int ay,int bx,int by) {
    int a=absval(bx-ax),b=absval(by-ay),odd=b&1;
    long dx=4L*(1-a)*b*b,dy=4L*(odd+1)*a*a,err=dx+dy+(long)odd*a*a;
    int left=min(ax,bx),right=max(ax,bx),bottom=min(ay,by)+(b+1)/2,top=bottom-odd;
    if(!a || !b) { line(ax,ay,bx,by,ink); return; }
    long aa=8L*a*a,bb=8L*b*b;
    do {
        stamp(right,bottom,ink); stamp(left,bottom,ink); stamp(left,top,ink); stamp(right,top,ink);
        long step=2*err;
        if(step<=dy) { ++bottom; --top; err+=dy+=aa; }
        if(step>=dx || 2*err>dy) { ++left; --right; err+=dx+=bb; }
    } while(left<=right);
    while(bottom-top<b) {
        stamp(left-1,bottom,ink); stamp(right+1,bottom++,ink);
        stamp(left-1,top,ink); stamp(right+1,top--,ink);
    }
}
static void selection(int ax,int ay,int bx,int by) {
    sel=1; x1=min(ax,bx); x2=max(ax,bx); y1=min(ay,by); y2=max(ay,by);
}
static void reflect(int vertical) {
    snapshot();
    int left=sel?x1:0,right=sel?x2:width-1,top=sel?y1:0,bottom=sel?y2:height-1;
    for(int y=top;y<=(vertical?(top+bottom-1)/2:bottom);++y)
        for(int x=left;x<=(vertical?right:(left+right-1)/2);++x) {
            unsigned i=y*width+x,j=vertical?(bottom+top-y)*width+x:y*width+right+left-x;
            Pixel a=canvas[i]; canvas[i]=canvas[j]; canvas[j]=a;
        }
}
static void stroke(int x,int y,int first) {
    if(first) {
        first_x=x; first_y=y;
        if(tool!=5 && tool!=11) snapshot();
        if(tool!=10 || !poly) { last_x=x; last_y=y; }
    }
    switch(tool) {
    case 0: case 1: case 3: line(last_x,last_y,x,y,tool==3?0xffffff:ink); break;
    case 2: stamp(x,y,ink); break;
    case 4: if(first) flood(x,y); break;
    case 5: ink=canvas[y*width+x]&0xffffff; break;
    case 6: case 7: case 8: case 9:
        memcpy(canvas,arena+((slot+2)%3)*area,area*4);
        if(tool==6) line(first_x,first_y,x,y,ink);
        if(tool==7) {
            line(first_x,first_y,x,first_y,ink); line(x,first_y,x,y,ink);
            line(x,y,first_x,y,ink); line(first_x,y,first_x,first_y,ink);
        }
        if(tool==8) {
            int dx=x-first_x,dy=y-first_y;
            int cx=first_x+dx/2,cy=first_y+dy/2;
            double distance;
            __asm__("sqrtsd %1,%0" : "=x"(distance) : "x"((double)(dx*dx+dy*dy)));
            int radius=min((int)(distance+.5)/2,min(min(cx,cy),min(width-brush-cx,height-brush-cy)));
            radius=max(0,radius);
            ellipse(cx-radius,cy-radius,cx+radius,cy+radius);
        }
        if(tool==9) ellipse(first_x,first_y,x,y);
        break;
    case 10: if(first) { line(last_x,last_y,x,y,ink); poly=1; } break;
    case 11: selection(first_x,first_y,x,y); break;
    }
    last_x=x;last_y=y;
}
