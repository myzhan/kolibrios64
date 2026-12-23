/* Host regression of pixel packing, dimensions, clipping and ownership. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "buf2d.h"

static int blocks;
long native_call(long n,long op,long arg,long x,long y) {
    (void)x; (void)y;
    assert(n==10);
    if (op==48) { blocks++; return (long)malloc(arg); }
    assert(op==49 && arg && blocks>0);
    blocks--;
    free((void*)arg);
    return 0;
}
int main(void) {
    for (int bits=8;bits<=32;bits+=bits==8?16:8) {
        Buf a={0,0,0,11,9,0,bits};
        assert(buf2d_create(&a));
        buf2d_filled_rect_by_size(&a,3,5,-2,-3,13);
        assert(buf2d_get_pixel(&a,2,3)==13 && buf2d_get_pixel(&a,1,3)==0);
        buf2d_rect_by_size(&a,9,7,-9,-7,15);
        assert(buf2d_flood_fill(&a,2,2,0,42,15));
        assert(buf2d_get_pixel(&a,1,2)==15 && buf2d_get_pixel(&a,0,2)==0);
        assert(buf2d_flood_fill(&a,3,2,1,7,42));
        assert(buf2d_get_pixel(&a,8,6)==7);
        assert(buf2d_crop_color(&a,0,15) && a.w==9 && a.h==7);
        buf2d_set_pixel(&a,0,0,8);
        buf2d_flip_h(&a);
        assert(buf2d_get_pixel(&a,8,0)==8);
        buf2d_flip_v(&a);
        assert(buf2d_get_pixel(&a,8,6)==8);
        assert(buf2d_rotate(&a,90) && a.w==7 && a.h==9 && buf2d_get_pixel(&a,0,8)==8);
        assert(buf2d_rotate(&a,-90) && buf2d_get_pixel(&a,8,6)==8);
        assert(buf2d_offset_h(&a,-2,2,5) && buf2d_get_pixel(&a,8,4)==8);
        assert(!buf2d_offset_h(&a,-1,0,4));
        buf2d_bit_blt(&a,-2,1,&a);
        assert(buf2d_get_pixel(&a,6,5)==8);
        assert(buf2d_resize(&a,18,14,3) && buf2d_get_pixel(&a,12,10)==8);
        assert(buf2d_resize(&a,19,15,1) && buf2d_get_pixel(&a,18,14)==0);
        buf2d_line(&a,-20,-20,20,20,10);
        assert(buf2d_get_pixel(&a,0,0)==10 && buf2d_get_pixel(&a,14,14)==10);
        buf2d_circle(&a,0,0,8,30);
        assert(buf2d_get_pixel(&a,8,0)==30);
        buf2d_line_sm(&a,0,-20,20,35,40);
        buf2d_delete(&a);
    }
    Buf a={0,0,0,4,4,0x4080ff,24},alpha={0,0,0,4,4,0x8000,24},out={0,0,0,4,4,0,24};
    assert(buf2d_create(&a) && buf2d_create(&alpha) && buf2d_create(&out));
    assert(buf2d_conv_24_to_8(&alpha,1) && alpha.data[0]==128);
    assert(buf2d_conv_24_to_32(&a,&alpha) && buf2d_get_pixel(&a,0,0)==0x804080ff);
    buf2d_bit_blt_transp(&out,0,0,&a);
    assert(buf2d_get_pixel(&out,0,0)==0x1f3f7e);
    buf2d_bit_blt_alpha(&out,0,0,&alpha,0x1f3f7e);
    assert(buf2d_get_pixel(&out,0,0)==0x1f3f7e);
    for (int mode=0;mode<5;mode++) {
        assert(buf2d_clear(&out,0x5678ab) && buf2d_filter_dither(&out,mode));
        for (int i=0;i<48;i++) assert(out.data[i]==0 || out.data[i]==255);
    }
    buf2d_clear(&out,0xffffff);
    assert(buf2d_img_wdiv2(&out) && buf2d_get_pixel(&out,0,0)==0xfefefe);
    buf2d_delete(&a); buf2d_delete(&alpha); buf2d_delete(&out);
    assert(!blocks);
    puts("PASS native BUF2D CPU buffer checks");
    return 0;
}
