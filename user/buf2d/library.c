/* Native implementation of the 2D exports in KolibriOS buf2d.asm and
 * fun_draw.inc. Preserve packed BGR rows and signed client offsets. */
#include "buf2d.h"
#include <string.h>
extern long native_call(long,long,long,long,long);

static void *alloc(long size) {
    long p=native_call(10,48,size,0,0);
    return p>0?(void*)p:0;
}
static void release(void *p) { if (p) native_call(10,49,(long)p,0,0); }
static int min(int a,int b) { return a<b?a:b; }
static int max(int a,int b) { return a>b?a:b; }
static int clamp(int a) { return max(0,min(a,255)); }
static long bytes(const Buf *b) {
    return b && b->w>0 && b->h>0 && b->w<=32768 && b->h<=32768 &&
        (b->bits==8 || b->bits==24 || b->bits==32)?(long)b->w*b->h*(b->bits/8):0;
}
static int valid(const Buf *b) { return bytes(b) && b->data; }
static int inside(const Buf *b,int x,int y) {
    return (unsigned)x<(unsigned)b->w && (unsigned)y<(unsigned)b->h;
}
static Byte *pixel(const Buf *b,int x,int y) {
    return b->data+((long)y*b->w+x)*(b->bits/8);
}
static unsigned mask(const Buf *b) {
    return b->bits==8?255:b->bits==24?0xffffff:~0u;
}
static Color get(const Buf *b,int x,int y) {
    Byte *p=pixel(b,x,y);
    Color c=p[0];
    if (b->bits>=24) c|=p[1]<<8|p[2]<<16;
    if (b->bits==32) c|=(unsigned)p[3]<<24;
    return c;
}
static void put(Buf *b,int x,int y,Color c) {
    if (!inside(b,x,y)) return;
    Byte *p=pixel(b,x,y);
    p[0]=c;
    if (b->bits>=24) { p[1]=c>>8; p[2]=c>>16; }
    if (b->bits==32) p[3]=c>>24;
}
int lib_init(void) { return 1; }
void buf2d_set_pixel(Buf *b,int x,int y,Color c) { if (valid(b)) put(b,x,y,c); }
Color buf2d_get_pixel(const Buf *b,int x,int y) {
    return valid(b) && inside(b,x,y)?get(b,x,y):0;
}
int buf2d_clear(Buf *b,Color c) {
    if (!valid(b)) return 0;
    for (int y=0;y<b->h;y++) for (int x=0;x<b->w;x++) put(b,x,y,c);
    return 1;
}
int buf2d_create_f_img(Buf *b,const void *data) {
    long n=bytes(b);
    if (!n || !(b->data=alloc(n))) return 0;
    if (data) memcpy(b->data,data,n);
    else buf2d_clear(b,b->color);
    return 1;
}
int buf2d_create(Buf *b) { return buf2d_create_f_img(b,0); }
void buf2d_delete(Buf *b) {
    if (b) { release(b->data); b->data=0; }
}
int buf2d_draw(const Buf *b) {
    if (!valid(b)) return 0;
    unsigned *pixels=(void*)b->data;
    if (b->bits!=32) {
        pixels=alloc((long)b->w*b->h*4);
        if (!pixels) return 0;
        for (int y=0;y<b->h;y++) for (int x=0;x<b->w;x++)
            pixels[y*b->w+x]=get(b,x,y)*(b->bits==8?0x10101:1);
    }
    struct { int x,y,w,h,sx,sy,sw,sh; unsigned *data; int stride,reserved; }
        blit={b->left,b->top,b->w,b->h,0,0,b->w,b->h,pixels,b->w*4,0};
    long result=native_call(13,155,1<<29,(long)&blit,0);
    if (b->bits!=32) release(pixels);
    return result==0;
}

static void blend(Buf *b,int x,int y,Color c,unsigned a) {
    if (!inside(b,x,y) || !a) return;
    Color d=get(b,x,y),out=d&0xff000000u;
    for (int i=0;i<24;i+=8)
        out|=((((d>>i)&255)*(255-a)+((c>>i)&255)*a+127)/255)<<i;
    put(b,x,y,out);
}
static int coord(int n) { return n>=-65536 && n<=65536; }
static int bounds(int x,int y,int u,int v) {
    return coord(x) && coord(y) && coord(u) && coord(v);
}
void buf2d_line(Buf *b,int x,int y,int u,int v,Color c) {
    if (!valid(b) || !bounds(x,y,u,v)) return;
    int sx=x<u?1:-1,sy=y<v?1:-1,dx=(u-x)*sx,dy=(y-v)*sy,err=dx+dy;
    for (;;) {
        put(b,x,y,c);
        if (x==u && y==v) break;
        int e=2*err;
        if (e>=dy) { err+=dy; x+=sx; }
        if (e<=dx) { err+=dx; y+=sy; }
    }
}
void buf2d_line_sm(Buf *b,int x,int y,int u,int v,Color c) {
    if (!valid(b) || !bounds(x,y,u,v)) return;
    int dx=u-x,dy=v-y,steep=__builtin_abs(dy)>__builtin_abs(dx);
    int n=__builtin_abs(steep?dy:dx);
    if (!n) { put(b,x,y,c); return; }
    for (int i=0;i<=n;i++) {
        long minor=(long)(steep?x:y)*65536+(long)(steep?dx:dy)*65536*i/n;
        int major=steep?y+(dy>0?i:-i):x+(dx>0?i:-i);
        int lo=minor>>16,a=(minor>>8)&255;
        blend(b,steep?lo:major,steep?major:lo,c,255-a);
        blend(b,steep?lo+1:major,steep?major:lo+1,c,a);
    }
}
// A signed size counts pixels starting at the supplied corner inclusive.
static void extent(int *origin,int *size) {
    if (*size<0) { *origin+=1+*size; *size=-*size; }
}
void buf2d_rect_by_size(Buf *b,int x,int y,int w,int h,Color c) {
    if (!bounds(x,y,w,h) || !w || !h) return;
    extent(&x,&w); extent(&y,&h);
    int u=x+w-1,v=y+h-1;
    buf2d_line(b,x,y,u,y,c); buf2d_line(b,x,v,u,v,c);
    buf2d_line(b,x,y,x,v,c); buf2d_line(b,u,y,u,v,c);
}
void buf2d_filled_rect_by_size(Buf *b,int x,int y,int w,int h,Color c) {
    if (!valid(b) || !bounds(x,y,w,h)) return;
    extent(&x,&w); extent(&y,&h);
    for (int j=max(y,0);j<min(y+h,b->h);j++)
        for (int i=max(x,0);i<min(x+w,b->w);i++) put(b,i,j,c);
}
void buf2d_circle(Buf *b,int x,int y,int r,Color c) {
    if (!valid(b) || !bounds(x,y,r,0)) return;
    int j=0,d=1-r;
    while (j<=r) {
        for (int a=-1;a<=1;a+=2) for (int k=-1;k<=1;k+=2) {
            put(b,x+a*r,y+k*j,c); put(b,x+a*j,y+k*r,c);
        }
        if (d>=0) d-=2*--r;
        d+=2*++j+1;
    }
}
static int curve(int p,int q,int r,int t) {
    long s=256-t;
    return (s*s*p+2*s*t*q+(long)t*t*r+32768)>>16;
}
void buf2d_curve_bezier(Buf *b,unsigned p,unsigned q,unsigned r,Color c) {
    int x=(short)(p>>16),y=(short)p;
    for (int t=1;t<=256;t++) {
        int u=curve((short)(p>>16),(short)(q>>16),(short)(r>>16),t);
        int v=curve((short)p,(short)q,(short)r,t);
        buf2d_line(b,x,y,u,v,c); x=u; y=v;
    }
}
// The original combine_colors_0/2 store transparency rather than opacity:
// zero selects the source, 255 keeps the destination.
static void transparent(Buf *b,int x,int y,Color c,unsigned t) {
    if (t==255) return;
    if (t) t++;
    Color d=get(b,x,y),out=d&0xff000000u;
    for (int i=0;i<24;i+=8)
        out|=((((d>>i)&255)*t+((c>>i)&255)*(256-t))>>8)<<i;
    put(b,x,y,out);
}
static void copy(Buf *b,int x,int y,const Buf *s,int mode,Color tint) {
    if (!valid(b) || !valid(s) || !coord(x) || !coord(y)) return;
    int w=min(s->w,b->w-x),h=min(s->h,b->h-y);
    // Traverse backwards along overlapping axes for self-blits.
    for (int j=max(-y,0);j<h;j++) {
        int v=b->data==s->data && y>0?h-1-j:j;
        for (int i=max(-x,0);i<w;i++) {
            int u=b->data==s->data && x>0?w-1-i:i;
            Color src=get(s,u,v);
            if (mode==2) transparent(b,x+u,y+v,tint,src&255);
            else if (mode==1 && s->bits==32) transparent(b,x+u,y+v,src,src>>24);
            else if (!mode || src!=(s->color&mask(s))) put(b,x+u,y+v,src);
        }
    }
}
void buf2d_bit_blt(Buf *b,int x,int y,const Buf *s) { copy(b,x,y,s,0,0); }
void buf2d_bit_blt_transp(Buf *b,int x,int y,const Buf *s) { copy(b,x,y,s,1,0); }
void buf2d_bit_blt_alpha(Buf *b,int x,int y,const Buf *s,Color c) { copy(b,x,y,s,2,c); }

static Buf shape(const Buf *b,int w,int h,int bits) {
    return (Buf){0,b->left,b->top,w,h,b->color,bits};
}
static int replace(Buf *b,Buf result) {
    buf2d_delete(b);
    *b=result;
    return 1;
}
int buf2d_resize(Buf *b,int w,int h,int options) {
    if (!valid(b) || options<1 || options>3) return 0;
    if (!w) w=b->w;
    if (!h) h=b->h;
    Buf dst=shape(b,w,h,b->bits);
    if (!buf2d_create(&dst)) return 0;
    if (options&2) {
        for (int j=0;j<h;j++) for (int i=0;i<w;i++)
            put(&dst,i,j,get(b,i*b->w/w,j*b->h/h));
    } else buf2d_bit_blt(&dst,0,0,b);
    if (options&1) return replace(b,dst);
    buf2d_bit_blt(b,0,0,&dst);
    buf2d_delete(&dst);
    return 1;
}
int buf2d_rotate(Buf *b,int angle) {
    if (!valid(b)) return 0;
    angle=(angle%360+360)%360;
    if (angle%90) return 0;
    if (!angle) return 1;
    Buf dst=shape(b,angle==180?b->w:b->h,angle==180?b->h:b->w,b->bits);
    if (!buf2d_create(&dst)) return 0;
    for (int y=0;y<b->h;y++) for (int x=0;x<b->w;x++) {
        int u=angle==180?b->w-1-x:angle==90?b->h-1-y:y;
        int v=angle==180?b->h-1-y:angle==90?x:b->w-1-x;
        put(&dst,u,v,get(b,x,y));
    }
    return replace(b,dst);
}
static void flip(Buf *b,int vertical) {
    if (!valid(b)) return;
    for (int y=0;y<(vertical?b->h/2:b->h);y++) for (int x=0;x<(vertical?b->w:b->w/2);x++) {
        int u=vertical?x:b->w-1-x,v=vertical?b->h-1-y:y;
        Color old=get(b,x,y);
        put(b,x,y,get(b,u,v)); put(b,u,v,old);
    }
}
void buf2d_flip_h(Buf *b) { flip(b,0); }
void buf2d_flip_v(Buf *b) { flip(b,1); }

// The original div2 operations write packed data at the beginning of the
// existing allocation. The caller retains the initial buffer dimensions.
static int half(Buf *b,int vertical) {
    if (!valid(b)) return 0;
    int step=b->bits/8,inc=vertical?b->w*step:step;
    Byte *out=b->data;
    for (int y=0;y<(vertical?b->h/2:b->h);y++)
        for (int x=0;x<(vertical?b->w:b->w/2);x++) {
            Byte *p=pixel(b,vertical?x:2*x,vertical?2*y:y);
            for (int i=0;i<step;i++) *out++=(p[i]>>1)+(p[i+inc]>>1);
        }
    return out!=b->data;
}
int buf2d_img_hdiv2(Buf *b) { return half(b,1); }
int buf2d_img_wdiv2(Buf *b) { return half(b,0); }
int buf2d_conv_24_to_8(Buf *b,unsigned plane) {
    if (!valid(b) || b->bits!=24) return 0;
    if (plane>2) plane=0;
    for (int i=0;i<b->w*b->h;i++) b->data[i]=b->data[3L*i+plane];
    b->bits=8;
    return 1;
}
int buf2d_conv_24_to_32(Buf *b,const Buf *a) {
    if (!valid(b) || b->bits!=24 || !valid(a) || a->bits!=8 || a->w!=b->w || a->h!=b->h) return 0;
    Buf dst=shape(b,b->w,b->h,32);
    if (!buf2d_create(&dst)) return 0;
    for (int i=0;i<b->w*b->h;i++) {
        Byte *p=b->data+3L*i;
        ((unsigned*)dst.data)[i]=p[0]|p[1]<<8|p[2]<<16|(unsigned)a->data[i]<<24;
    }
    return replace(b,dst);
}
int buf2d_crop_color(Buf *b,Color c,unsigned flags) {
    if (!valid(b)) return 0;
    int l=b->w,t=b->h,r=-1,d=-1;
    for (int y=0;y<b->h;y++) for (int x=0;x<b->w;x++) if (get(b,x,y)!=(c&mask(b))) {
        l=min(l,x); t=min(t,y); r=max(r,x); d=max(d,y);
    }
    if (r<0) return 0;
    if (!(flags&1)) t=0;
    if (!(flags&2)) l=0;
    if (!(flags&4)) d=b->h-1;
    if (!(flags&8)) r=b->w-1;
    Buf dst=shape(b,r-l+1,d-t+1,b->bits);
    if (!buf2d_create(&dst)) return 0;
    buf2d_bit_blt(&dst,-l,-t,b);
    return replace(b,dst);
}
int buf2d_offset_h(Buf *b,int delta,int top,int height) {
    if (!valid(b) || !bounds(delta,top,height,0) || height<1 || top<0 || top+delta<0 ||
        top+height>b->h || top+delta+height>b->h) return 0;
    long stride=b->w*(b->bits/8);
    memmove(b->data+(top+delta)*stride,b->data+top*stride,height*stride);
    return 1;
}
static int paintable(Buf *b,int x,int y,int mode,Color paint,Color boundary) {
    if (!inside(b,x,y)) return 0;
    Color p=get(b,x,y);
    return p!=paint && (mode?p==boundary:p!=boundary);
}
int buf2d_flood_fill(Buf *b,int x,int y,int mode,Color paint,Color boundary) {
    if (!valid(b) || !inside(b,x,y)) return 0;
    paint&=mask(b); boundary&=mask(b);
    if (!paintable(b,x,y,mode,paint,boundary)) return 1;
    unsigned *todo=alloc((long)b->w*b->h*4);
    if (!todo) return 0;
    unsigned n=0;
    todo[n++]=x+y*b->w;
    put(b,x,y,paint);
    while (n) {
        unsigned pos=todo[--n];
        x=pos%b->w; y=pos/b->w;
        for (int k=0;k<4;k++) {
            int u=x+(k==0)-(k==1),v=y+(k==2)-(k==3);
            if (paintable(b,u,v,mode,paint,boundary)) {
                put(b,u,v,paint); todo[n++]=v*b->w+u;
            }
        }
    }
    release(todo);
    return 1;
}
int buf2d_convert_text_matrix(Buf *b) {
    if (!valid(b) || b->bits!=8 || (b->w&15) || (b->h&15)) return 0;
    int w=b->w/16,h=b->h/16;
    Buf dst=shape(b,w,256*h,8);
    if (!buf2d_create(&dst)) return 0;
    for (int i=0;i<256;i++) for (int j=0;j<h;j++)
        memcpy(pixel(&dst,0,i*h+j),pixel(b,(i%16)*w,(i/16)*h+j),w);
    return replace(b,dst);
}
void buf2d_draw_text(Buf *b,const Buf *font,const char *s,int x,int y,Color c) {
    if (!valid(b) || !valid(font) || font->bits!=8 || (font->h%256) || !s || !coord(y)) return;
    int origin=x;
    Buf glyph=*font;
    glyph.h/=256;
    while (*s && y<b->h) {
        unsigned ch=(Byte)*s++;
        if (ch==13 || ch==10) {
            if (ch==13 && *s==10) s++;
            y+=glyph.h; x=origin;
        } else if (coord(x) && x<b->w) {
            glyph.data=pixel(font,0,ch*glyph.h);
            buf2d_bit_blt_alpha(b,x,y,&glyph,c);
            x+=glyph.w;
        }
    }
}

static void diffuse(Buf *b,int x,int y,int channel,int amount) {
    if (inside(b,x,y)) {
        Byte *p=pixel(b,x,y)+channel;
        *p=clamp(*p+amount);
    }
}
int buf2d_filter_dither(Buf *b,int mode) {
    if (!valid(b) || b->bits!=24) return 0;
    for (int y=0;y<b->h;y++) for (int x=0;x<b->w;x++) for (int k=0;k<3;k++) {
        Byte *p=pixel(b,x,y)+k;
        int v=*p>=128?255:0,error=*p-v;
        *p=v;
        if (!error) continue;
#define SPREAD(dx,dy,e) diffuse(b,x+(dx),y+(dy),k,(e))
        if (!mode) { // Sierra Lite
            SPREAD(1,0,error>>1); SPREAD(-1,1,error>>2); SPREAD(0,1,error>>2);
        } else if (mode==1) { // Floyd-Steinberg
            SPREAD(1,0,error*7>>4); SPREAD(-1,1,error*3>>4);
            SPREAD(0,1,error*5>>4); SPREAD(1,1,error>>4);
        } else if (mode==2) { // Burkes
            SPREAD(1,0,error>>2); SPREAD(2,0,error>>3);
            for (int i=-2;i<=2;i++) SPREAD(i,1,error>>(2+__builtin_abs(i)));
        } else if (mode==3) { // Heavyiron_mod
            SPREAD(1,0,error>>2); SPREAD(-1,1,error>>2); SPREAD(0,1,error>>2);
        } else { // Atkinson
            SPREAD(1,0,error>>3); SPREAD(2,0,error>>3); SPREAD(0,2,error>>3);
            for (int i=-1;i<=1;i++) SPREAD(i,1,error>>3);
        }
#undef SPREAD
    }
    return 1;
}

#include "voxel.c"
