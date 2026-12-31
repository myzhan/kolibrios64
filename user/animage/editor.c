/* Native ANIMAGE 1.53 frontend. Three raster slots implement the original
 * two-step undo. The fourth holds traversal or clipboard data. */
#include "color-dialog.h"

typedef unsigned char Byte;
typedef unsigned Pixel;
extern long native_call(long,long,long,long,long), color_dialog_wait(long);
extern unsigned editor_key(void);
extern int pick_pending(void);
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
// Keep the allocation stride fixed across crops. Each undo slot stores
// its own tightly packed raster and dimensions.
static unsigned area,stride;
static int slot_width[3],slot_height[3];
static int width,height,slot,back,forward;
static int tool,brush,zoom_index,pan_x,pan_y,menu,modal,quit;
static int dragging,first_x,first_y,last_x,last_y,sel,x1,y1,x2,y2,move_sel,poly;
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
    stride=area;
    slot_width[0]=w; slot_height[0]=h;
}
static int blank(int w,int h) {
    if(!dimensions(w,h) || !allocate(16UL*w*h+28)) return 0;
    install(w,h); for(unsigned i=0;i<area;++i) canvas[i]=0xffffff; filename[0]=0; status=0; return 1;
}
static void snapshot(void) {
    slot=(slot+1)%3;
    slot_width[slot]=width; slot_height[slot]=height;
    Pixel *next=arena+slot*stride;
    memcpy(next,canvas,area*4); canvas=next;
    if(back<2) ++back;
    forward=0;
}
static void history(int redo) {
    if(redo && forward) { slot=(slot+1)%3; --forward; ++back; }
    else if(!redo && back) { slot=(slot+2)%3; --back; ++forward; }
    if(width!=slot_width[slot] || height!=slot_height[slot]) {
        width=slot_width[slot]; height=slot_height[slot]; area=width*height;
        sel=pan_x=pan_y=0;
    }
    canvas=arena+slot*stride; poly=0;
}
static Pixel *scratch(void) { return arena+stride*3; }
static void crop_selection(void) {
    if(!sel) { status="Select an area to crop"; return; }
    int cols=x2-x1+1,rows=y2-y1+1;
    if(cols==width && rows==height) return;
    Pixel *source=canvas;
    snapshot();
    for(int y=0;y<rows;++y)
        memcpy(canvas+y*cols,source+(y+y1)*width+x1,cols*4);
    width=slot_width[slot]=cols;
    height=slot_height[slot]=rows;
    area=width*height;
    sel=pan_x=pan_y=0;
}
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
/* programs/media/animage/graphlib.inc: calculate_circle and calculate_ellips.
 * Keep the original decision thresholds and emit directly into the preview
 * through the width_pixels stamp instead of saving 32-bit pixel pointers. */
static void quadrant(int cx,int cy,int x,int y) {
    stamp(cx+x,cy+y,ink); stamp(cx+x,cy-y,ink);
    stamp(cx-x,cy+y,ink); stamp(cx-x,cy-y,ink);
}
static void circle(int cx,int cy,int radius) {
    int y=radius,d=3-2*radius;
    for(int x=0;y>=x;++x) {
        quadrant(cx,cy,x,y); quadrant(cx,cy,y,x);
        if(d<0) d+=4*x+6;
        else { d+=4*(x-y)+10; --y; }
    }
}
static void ellipse(int cx,int cy,int a,int b) {
    if(!a || !b) { line(cx-a,cy-b,cx+a,cy+b,ink); return; }
    /* Squared semiaxes occur together in the initial error terms. Use
     * 64 bits throughout so large canvases cannot wrap the recurrence. */
    long aa=(long)a*a,bb=(long)b*b;
    int col=0,row=b;
    long d=2*aa*(row-1)*row+aa+2*bb*(1-aa);
    while(aa*row>bb*col) {
        quadrant(cx,cy,col,row);
        if(d>=0) { --row; d-=4*aa*row; }
        d+=2*bb*(3+2*col);
        ++col;
    }
    d=2*bb*(col+1)*col+2*aa*(row-1)*(row-1)+(1-2*aa)*bb;
    while(row>=0) {
        quadrant(cx,cy,col,row);
        if(d<0) { ++col; d+=4*bb*col; }
        --row;
        d+=2*aa*(3-2*row);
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
        /* Hard contour starts a new segment at the last committed vertex.
         * Keep that anchor fixed while rebuilding the live preview. */
        first_x=tool==10 && poly?last_x:x;
        first_y=tool==10 && poly?last_y:y;
        if(tool!=5 && tool!=11) snapshot();
        if(tool==11) {
            /* Original icons_instruments.inc crossing states 1 and 3.
             * Moving the marquee preserves both its size and the image. */
            move_sel=sel && x>=x1 && x<=x2 && y>=y1 && y<=y2;
            if(move_sel) { first_x-=x1; first_y-=y1; }
        }
        last_x=x; last_y=y;
    }
    switch(tool) {
    case 0: case 1: case 3: line(last_x,last_y,x,y,tool==3?0xffffff:ink); break;
    case 2: stamp(x,y,ink); break;
    case 4: if(first) flood(x,y); break;
    case 5: ink=canvas[y*width+x]&0xffffff; break;
    case 6: case 7: case 8: case 9: case 10:
        memcpy(canvas,arena+((slot+2)%3)*stride,area*4);
        if(tool==6 || tool==10) {
            line(first_x,first_y,x,y,ink);
            poly=tool==10;
        }
        if(tool==7) {
            line(first_x,first_y,x,first_y,ink); line(x,first_y,x,y,ink);
            line(x,y,first_x,y,ink); line(first_x,y,first_x,first_y,ink);
        }
        if(tool==8 || tool==9) {
            /* icons_instruments.inc rounds the midpoint toward the drag
             * origin and reserves room for the line mask on both axes. */
            int dx=x-first_x,dy=y-first_y;
            int cx=first_x+dx/2,cy=first_y+dy/2;
            int a=max(0,min(cx,width-brush-cx)),b=max(0,min(cy,height-brush-cy));
            if(tool==8) {
                double distance;
                __asm__("sqrtsd %1,%0" : "=x"(distance) : "x"((double)(dx*dx+dy*dy)));
                circle(cx,cy,min((int)(distance+.5)/2,min(a,b)));
            } else if(!dx || !dy) line(first_x,first_y,x,y,ink);
            else ellipse(cx,cy,min(absval(dx)/2,a),min(absval(dy)/2,b));
        }
        break;
    case 11:
        if(move_sel) {
            int dx=x2-x1,dy=y2-y1;
            int left=clamp(x-first_x,0,width-1-dx),top=clamp(y-first_y,0,height-1-dy);
            selection(left,top,left+dx,top+dy);
        } else selection(first_x,first_y,x,y);
        break;
    }
    last_x=x;last_y=y;
}
