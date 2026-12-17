// Native vectors.asm. Keep the packed contour format, signed 16-bit
// points, single-precision polar records and quadratic midpoint splines.
#include "vectors.h"
#include "../inputbox/system.h"
typedef struct { Byte *pixels; U color,w,h,pos; } Buffer;
typedef struct __attribute__((packed,may_alias)) { float a,l; } Pair;
typedef struct __attribute__((packed,may_alias)) { U value; } Dword;
extern long show_buffer(Byte *,U,U);
extern U project_point(const Transform *,const Pair *);
extern void direction(const Transform *,float *);
float vect_o_len,vect_o_ang;
static Buffer buffers[9];
static U active;
static int available(U id) { return id && id<=8 && buffers[id].pixels; }
int vect_buf_clear(U id) {
    if(!available(id)) return -1;
    Buffer *b=&buffers[id];
    Byte *p=b->pixels;
    for(U i=b->w*b->h;i;i--) {
        *p++=b->color; *p++=b->color>>8; *p++=b->color>>16;
    }
    return 0;
}
int vect_buf_create(U tag,U color,U size,U pos) {
    U id=tag&255,w=size>>16,h=size&65535;
    if(!id || id>8 || ((tag>>8) && (tag>>8)!=24) || !w || !h) return -1;
    Buffer *b=&buffers[id];
    long bytes=3ul*w*h;
    long p=OS(10,b->pixels?50:48,b->pixels?(long)b->pixels:bytes,bytes,0).value;
    if(p<=0) return -1;
    *b=(Buffer){(Byte*)p,color,w,h,pos};
    active=id;
    return vect_buf_clear(id);
}
int vect_buf_set_active(U id) {
    if(id && !available(id)) return -1;
    active=id;
    return 0;
}
int vect_buf_draw(U id) {
    if(!available(id)) return -1;
    Buffer *b=&buffers[id];
    return show_buffer(b->pixels,(b->w<<16)|b->h,b->pos);
}
int vect_buf_delete(U id) {
    if(!available(id) || OS(10,49,buffers[id].pixels,0,0).value<0) return -1;
    buffers[id].pixels=0;
    if(active==id) active=0;
    return 0;
}
static void pixel(int x,int y,U color) {
    if(x<0 || y<0) return;
    if(!active) { SYS(156,x,y,color); return; }
    Buffer *b=&buffers[active];
    if((U)x>=b->w || (U)y>=b->h) return;
    Byte *p=b->pixels+3ul*(y*b->w+x);
    p[0]=color; p[1]=color>>8; p[2]=color>>16;
}
static int px(U p) { return (short)(p>>16); }
static int py(U p) { return (short)p; }
static U point(int x,int y) { return ((U)x<<16)|(unsigned short)y; }
static void swap_axis(int *a,int *b) { int t=*a; *a=*b; *b=t; }
void vect_line(U a,U b,U color) {
    int x0=px(a),x1=px(b),y0=py(a),y1=py(b);
    int steep=__builtin_abs(y1-y0)>__builtin_abs(x1-x0);
    if(steep) { swap_axis(&x0,&y0); swap_axis(&x1,&y1); }
    if(x0>x1) { swap_axis(&x0,&x1); swap_axis(&y0,&y1); }
    int dx=x1-x0,dy=__builtin_abs(y1-y0),error=dx/2,step=y0<y1?1:-1;
    for(int x=x0;x<=x1;x++) {
        pixel(steep?y0:x,steep?x:y0,color);
        error-=dy;
        if(error<0) { y0+=step; error+=dx; }
    }
}
extern int rounded(float f);
void vect_c_bezier(U a,U b,U c,U color) {
    float length=vect_line_len4i(a,b);
    length+=vect_line_len4i(b,c);
    float delta=length>0?1/(2*length):1;
    // Restore both lengths before sampling. The old FINIT in line_len4i
    // discarded the first segment left on the x87 stack by its caller.
    for(double t=0;t<1;t+=delta) {
        double s=1-t;
        int x=rounded((float)(s*s*px(a)+2*t*s*px(b)+t*t*px(c)));
        int y=rounded((float)(s*s*py(a)+2*t*s*py(b)+t*t*py(c)));
        pixel(x,y,color);
    }
    pixel(px(c),py(c),color);
}
static U midpoint(U a,U b) {
    return point((px(a)+px(b))>>1,(py(a)+py(b))>>1);
}
static void draw_group(const Transform *base,const Pair *points,U n,U color,int curve) {
    if(n<2) return;
    U a=project_point(base,points),b=project_point(base,points+1);
    if(!curve || n==2) {
        vect_line(a,b,color);
        for(U i=2;i<n;i++) { a=b; b=project_point(base,points+i); vect_line(a,b,color); }
        return;
    }
    U left=midpoint(a,b);
    vect_line(a,left,color);
    for(U i=2;i<n;i++) {
        U c=project_point(base,points+i),right=midpoint(b,c);
        vect_c_bezier(left,b,right,color);
        left=right; b=c;
    }
    vect_line(left,b,color);
}
static int parse(Byte *p,U size,const Transform *base,U color,int convert) {
    U props=VECT_CONT_LINE;
    while(size>=2) {
        U tag=p[0]|(p[1]<<8),n=tag&4095;
        if(!n) return 0;
        Byte *header=p; p+=2; size-=2;
        if(tag&VECT_PARAM_COLOR) {
            if(size<4) return -1;
            color=((Dword*)p)->value; p+=4; size-=4;
        }
        if(tag&VECT_PARAM_PROP_L) {
            if(size<4) return -1;
            props=((Dword*)p)->value; p+=4; size-=4;
        }
        if(n>size/8) return -1;
        Pair *points=(Pair*)p;
        if(!(tag&VECT_POINTS_IS_POLAR)) {
            for(U i=0;i<n;i++) {
                float x=points[i].a,y=points[i].l;
                if(!(x>=-32768 && x<=32767 && y>=-32768 && y<=32767)) return -1;
                if(convert) {
                    vect_opred2i(point(rounded(y),rounded(x)));
                    points[i]=(Pair){vect_o_ang,vect_o_len};
                }
            }
            if(convert) header[1]|=VECT_POINTS_IS_POLAR>>8;
        }
        if(base) {
            U group=props&255;
            if(!group) group=n;
            for(U i=0;i<n;i+=group)
                draw_group(base,points+i,n-i<group?n-i:group,color,props&VECT_CONT_BEZIER);
        }
        p+=8*n; size-=8*n;
    }
    return -1;
}
int vect_conv_cont(Byte *data,U size) {
    if(!data || parse(data,size,0,0,0)) return -1;
    return parse(data,size,0,0,1);
}
int vect_draw_cont(const Transform *base,Byte *data,U color,U size) {
    if(!base || !data || parse(data,size,0,0,0)) return -1;
    return parse(data,size,base,color,1);
}
int vect_draw_text(Byte *font,const Text *style,const char *string,U size) {
    if(!font || !style || !string || size<32+256*4) return -1;
    Pair *metrics=(Pair*)font;
    if(!(metrics->l>0)) return -1;
    Transform pos={style->x,style->y,style->angle,style->height/metrics->l};
    float unit[2];
    direction(&pos,unit);
    float dx=metrics->a*pos.scale;
    U row=0;
    for(;*string;string++) {
        if(*string=='\r') {
            float dy=(float)++row*style->height;
            pos.x=style->x-unit[1]*dy;
            pos.y=style->y+unit[0]*dy;
            continue;
        }
        U offset=((Dword*)(font+32+4*(Byte)*string))->value;
        if(offset && (offset<32+256*4 || offset>=size ||
                     vect_draw_cont(&pos,font+offset,style->color,size-offset))) return -1;
        pos.x+=unit[0]*dx;
        pos.y+=unit[1]*dx;
    }
    return 0;
}
