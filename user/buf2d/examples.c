/* Ports of examples e0 through e8. Coordinates, palette
 * and embedded inputs follow the original FASM programs. */
#include "buf2d.h"
#include "../common/zsea-raw.h"
extern long native_call(long,long,long,long,long);
extern unsigned read_key(void);
extern unsigned long pointer(void);
extern void png_decode(Request *),jpg_decode(Request *);
extern const Byte photo[],photo_end[],picture[],picture_end[],mask_png[],mask_end[],fontbmp[];
extern const char sample_text[];
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
static Buf canvas,a,b,c;

static int create(Buf *dst,int x,int y,int w,int h,Color bg,const void *pixels) {
    *dst=(Buf){0,x,y,w,h,bg,24};
    return pixels?buf2d_create_f_img(dst,pixels):buf2d_create(dst);
}
static int image(Buf *dst,int x,int y,const Byte *input,const Byte *end,int jpg) {
    Request r={input,0,1,(unsigned)((unsigned long)end-(unsigned long)input)};
    if (jpg) jpg_decode(&r); else png_decode(&r);
    if (r.status || !r.raw) return 0;
    RawHeader *h=(void*)r.raw;
    Byte *pixels=r.raw+h->pixels_offset;
    int ok=0;
    if (h->bits==24) ok=create(dst,x,y,h->width,h->height,0,pixels);
    else if (h->bits==8 && h->palette_size==1024 && create(dst,x,y,h->width,h->height,0,0)) {
        for (unsigned i=0;i<h->width*h->height;i++)
            for (unsigned k=0;k<3;k++) dst->data[3*i+k]=r.raw[44+4*pixels[i]+k];
        ok=1;
    }
    OS(10,49,r.raw,0,0);
    return ok;
}
static int lines(int scaling) {
    if (!create(&a,20,10,160,128,0x80,0)) return 0;
    buf2d_line(&a,110,20,125,90,0xffff00);
    buf2d_line(&a,60,120,110,20,0xd000);
    buf2d_curve_bezier(&a,(10<<16)+20,(110<<16)+10,(50<<16)+90,0xff);
    buf2d_circle(&a,125,90,30,0xffffff);
    buf2d_circle(&a,25,70,15,0xff0000);
    if (scaling) {
        buf2d_img_hdiv2(&a);
        buf2d_img_wdiv2(&a);
        if (!create(&b,10,10,80,64,0x80,a.data)) return 0;
        buf2d_clear(&a,0xffffff);
        buf2d_bit_blt(&a,15,10,&b);
        buf2d_bit_blt(&a,110,65,&b);
        buf2d_conv_24_to_8(&b,0);
    }
    return 1;
}
static int images(void) {
    if (!image(&a,5,5,photo,photo_end,1) || !image(&b,25,25,mask_png,mask_end,0) ||
        !image(&c,235,25,picture,picture_end,0)) return 0;
    if (!buf2d_conv_24_to_8(&b,1) || !buf2d_conv_24_to_32(&c,&b)) return 0;
    buf2d_bit_blt(&a,10,170,&c);
    buf2d_bit_blt_transp(&a,210,270,&c);
    buf2d_bit_blt_alpha(&a,410,170,&b,0xff8080);
    return 1;
}
static int text_sample(void) {
    if (!create(&a,5,5,640,480,0xffffff,0) || !create(&b,25,25,128,144,0,0)) return 0;
    for (int y=0;y<144;y++) for (int x=0;x<128;x++) {
        unsigned bits=fontbmp[62+(143-y)*16+x/8];
        buf2d_set_pixel(&b,x,y,bits&(128>>(x&7))?0xffffff:0);
    }
    buf2d_conv_24_to_8(&b,1);
    buf2d_bit_blt_alpha(&a,70,10,&b,0x20d020);
    if (!buf2d_convert_text_matrix(&b)) return 0;
    buf2d_bit_blt_alpha(&a,10,10,&b,0xff8080);
    buf2d_draw_text(&a,&b,sample_text,70,170,0x4040ff);
    return 1;
}
static void smooth(int x,int y) {
    buf2d_clear(&a,a.color);
    buf2d_filled_rect_by_size(&a,50,45,100,50,0xffffff);
    buf2d_line(&a,10,10,x,y,0xff0000);
    buf2d_line_sm(&a,190,140,x,y,0xff0000);
}
static int filters(void) {
    if (!image(&a,5,5,picture,picture_end,0) ||
        !create(&b,5,200,200,186,0,a.data) || !create(&c,210,200,200,186,0,a.data)) return 0;
    return buf2d_filter_dither(&b,2) && buf2d_filter_dither(&c,3);
}
#include "voxel-demo.c"

static void discard(void) {
    buf2d_delete(&a); buf2d_delete(&b); buf2d_delete(&c); buf2d_delete(&canvas);
}
static int show(int id) {
    int big=id==2 || id==3 || id==8;
    int w=big?670:id==4?500:id==7?394:330;
    int h=big?496:id==4?346:id==7?458:id==6?275:251;
    int pos=big?20+(20<<16):50+(30<<16);
    discard();
    if (OS(13,31,w+(h<<16),pos,0)<0 || !create(&canvas,0,0,w,h,0xd4d0c8,0)) return 0;
    const char *title=id==0?"Test buf2d library":id==1?"Scaling":id==2?"Draw images":
        id==3?"Draw text":id==4?"Press left mouse button":id==5?"Smooth lines":
        id==6?"Voxel 1G":id==7?"Voxel 3G":"Filters";
    char label[64]="BUF2D 0  ";
    label[6]='0'+id;
    int n=9;
    while (*title) label[n++]=*title++;
    const char *help="  [Space] Next";
    while (*help) label[n++]=*help++;
    OS(13,35,label,n,0);
    if (id<=1) return lines(id);
    if (id==2) return images();
    if (id==3) return text_sample();
    if (id==4) return create(&a,5,5,480,320,0xffffff,0);
    if (id==5) {
        if (!create(&a,20,10,200,150,0x80,0)) return 0;
        smooth(100,75);
        return 1;
    }
    if (id==6 || id==7) return vox_show(id);
    return filters();
}
static int page(int id) { return id>=0 && id<=8; }
int examples_main(const char *args) {
    if (lib_init()!=1) return 1;
    int id=args && page(*args-'0')?*args-'0':0;
    int dirty=1,ok=show(id);
    while (ok) {
        if (dirty) {
            buf2d_bit_blt(&canvas,a.left,a.top,&a);
            if (id==8) {
                buf2d_bit_blt(&canvas,b.left,b.top,&b);
                buf2d_bit_blt(&canvas,c.left,c.top,&c);
            }
            if (!buf2d_draw(&canvas)) { ok=0; break; }
            dirty=0;
        }
        int mask=1|2|2048;
        if (id==4 || id==5) mask|=1<<26;
        long event=OS(15,mask,-1,0,0);
        if (event<0) break;
        if (event&2048) dirty=1;
        if (event&1) {
            unsigned key=read_key();
            if (key==1) break;
            int next=key==11?0:(key>=2 && key<=9?(int)key-1:-1);
            if (key==57 || key==77) next=id==8?0:id+1;
            if (key==75) next=id==0?8:id-1;
            if (page(next)) {
                id=next; ok=show(id); dirty=1;
                continue;
            }
        }
        if (event&(2|(1<<26))) {
            unsigned long state=pointer();
            int x=(short)state-a.left,y=(short)(state>>16)-a.top;
            if (((state>>32)&257) && (unsigned)x<(unsigned)a.w && (unsigned)y<(unsigned)a.h) {
                if (id==4) buf2d_filled_rect_by_size(&a,x,y,10,10,0xff0000);
                if (id==5) smooth(x,y);
                dirty=1;
            }
        }
    }
    discard();
    return !ok;
}
