/* Exercise both caller-owned and heap descriptors through BUF2D.K64. */
#include <clayer/buf2d.h>
#include <assert.h>
#include <stdio.h>

static void shapes(void)
{
    assert(!buf2d_create(0,0,0,10,0,24));
    assert(!buf2d_create(0,0,1,1,0,16));
    buf2d_struct b = {NULL,3,7,11,9,0,24};
    assert(buf2d_create_asm(&b) && b.buf_pointer);
    buf2d_line(&b,-1,-1,8,8,0x345678);
    assert(buf2d_get_pixel(&b,0,0) == 0x345678);
    buf2d_line_sm(&b,0,0,8,4);
    assert(!buf2d_get_pixel(&b,0,0));
    assert(buf2d_clear(&b,0));
    buf2d_line_sm(&b,0,0,8,4,0xff);
    assert(buf2d_get_pixel(&b,1,0) == 127 && buf2d_get_pixel(&b,1,1) == 128);
    buf2d_circle(&b,5,4,3,0xff00);
    assert(buf2d_get_pixel(&b,8,4) == 0xff00);
    buf2d_curve_bezier(&b,0,0,5,8,10,0,0x123456);
    assert(buf2d_get_pixel(&b,5,4) == 0x123456 && buf2d_get_pixel(&b,10,0) == 0x123456);
    assert(buf2d_clear(&b,0));
    buf2d_rect_by_size(&b,9,7,-9,-7,15);
    assert(buf2d_flood_fill(&b,2,2,0,42,15));
    assert(buf2d_get_pixel(&b,1,2) == 15 && buf2d_get_pixel(&b,8,6) == 42);
    assert(buf2d_flood_fill(&b,0,0,1,7));
    assert(buf2d_get_pixel(&b,0,0) == 7);
    assert(buf2d_crop_color(&b,7,BUF2D_OPT_CROP_TOP | BUF2D_OPT_CROP_LEFT |
                                BUF2D_OPT_CROP_BOTTOM | BUF2D_OPT_CROP_RIGHT));
    assert(b.width == 9 && b.height == 7 && b.left == 3 && b.top == 7);
    buf2d_set_pixel(&b,0,0,8);
    buf2d_flip_h(&b);
    buf2d_flip_v(&b);
    assert(buf2d_get_pixel(&b,8,6) == 8);
    assert(buf2d_rotate(&b,90) && b.width == 7 && b.height == 9);
    assert(buf2d_get_pixel(&b,0,8) == 8 && !buf2d_rotate(&b,45));
    assert(buf2d_offset_h(&b,-1,8,1) && !buf2d_offset_h(&b,-1,0,1));
    assert(buf2d_get_pixel(&b,0,7) == 8);
    buf2d_bit_blt(&b,2,0,&b);
    assert(buf2d_resize(&b,14,18,3) && buf2d_get_pixel(&b,4,14) == 8);
    buf2d_delete(&b);
    assert(!b.buf_pointer);
    buf2d_delete(&b);
}

static void images(void)
{
    unsigned char bgr[] = {255,128,64,255,128,64};
    buf2d_struct image = {NULL,0,0,2,1,0,24};
    assert(buf2d_create_f_img(&image,bgr));
    buf2d_struct *alpha = buf2d_create(0,0,2,1,0x8000,24);
    buf2d_struct *out = buf2d_create(0,0,4,4,0,24);
    assert(alpha && out);
    assert(buf2d_conv_24_to_8(alpha,1) && alpha->color_bit == 8);
    assert(buf2d_conv_24_to_32(&image,alpha) && image.color_bit == 32);
    assert(image.buf_pointer[0] == 0x804080ff);
    buf2d_bit_blt_transp(out,0,0,&image);
    assert(buf2d_get_pixel(out,0,0) == 0x1f3f7e);
    buf2d_bit_blt_alpha(out,0,1,alpha,0xffffff);
    assert(buf2d_get_pixel(out,0,1) == 0x7e7e7e);
    buf2d_bit_blt_alpha(out,0,1,alpha);
    assert(buf2d_get_pixel(out,0,1) == 0x3f3f3f);
    for (int i = SIERRA_LITE; i <= ATKINSON; ++i) {
        assert(buf2d_clear(out,0x5678ab) && buf2d_filter_dither(out,i));
        unsigned char *p = (unsigned char *)out->buf_pointer;
        for (int j=0; j<48; j++) assert(p[j] == 0 || p[j] == 255);
    }
    assert(buf2d_clear(out,0xffffff) && buf2d_img_wdiv2(out));
    assert(buf2d_get_pixel(out,0,0) == 0xfefefe);
    assert(buf2d_clear(out,0xffffff) && buf2d_img_hdiv2(out));
    assert(buf2d_get_pixel(out,0,0) == 0xfefefe);
    buf2d_struct *font = buf2d_create(0,0,16,16,255,8);
    assert(font);
    buf2d_set_pixel(font,1,4,0);
    assert(buf2d_convert_text_matrix(font) && font->width == 1 && font->height == 256);
    buf2d_draw_text(out,font,"A\r\nA",0,0,0x102030);
    buf2d_draw_text(out,font,"A",1,0);
    assert(buf2d_get_pixel(out,0,1) == 0x102030 && !buf2d_get_pixel(out,1,0));
    buf2d_destroy(font);
    buf2d_destroy(alpha);
    buf2d_destroy(out);
    buf2d_delete(&image);
}

static int display(void)
{
    buf2d_struct *b = buf2d_create(16,12,160,96,0x112233,24);
    if (!b) return 1;
    buf2d_rect_by_size(b,0,0,160,96,0x556677);
    buf2d_filled_rect_by_size(b,32,24,96,48,0x40d080);
    buf2d_line(b,0,0,95,95,0xff6600);
    int armed = 0, queued = 0;
    for (;;) {
        unsigned event = _ksys_get_event();
        if (event == KSYS_EVENT_REDRAW) {
            _ksys_start_draw();
            _ksys_create_window(50,50,192,120,"KTCC BUF2D",0x909090,0x34);
            if (!buf2d_draw(b)) return 2;
            _ksys_end_draw();
        }
        if (event == KSYS_EVENT_KEY && !queued) {
            if (!armed) {
                armed = _ksys_get_key().code == 'a';
                continue;
            }
            /* Preserve the peeked key while waiting for a window close. */
            queued = 1;
            _ksys_set_window_title("BUF2D pending");
        }
        if (event == KSYS_EVENT_BUTTON && _ksys_get_button() == 1) {
            assert(queued && _ksys_check_event() == KSYS_EVENT_KEY);
            _ksys_get_key();
            k64_call(11, 0, (long)"/peek.ok", (long)"OK", 2);
            break;
        }
    }
    buf2d_destroy(b);
    return 0;
}

int main(int argc, char **argv)
{
    if (argc > 1) return display();
    shapes();
    images();
    puts("BUF2D exports OK");
    return 0;
}
