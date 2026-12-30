/* Original functions 0, 1, 4, 7, 8, 13, 17, 38, 47, 48, 65 and 67. */
#include <sys/ksys.h>
#include <string.h>
#include "prims.h"

static void fail(void)
{
    _ksys_set_window_title("Failed");
    for (;;) _ksys_delay(10);
}

static void pixels(void)
{
    static unsigned char bgr[] = {0x66,0x55,0x44, 0x99,0x88,0x77, 0xcc,0xbb,0xaa,
                                  0x33,0x22,0x11, 0xff,0xee,0xdd, 0x12,0x34,0x56};
    static unsigned char bits[] = {0xa5,0xff,0x3c,0xff};
    static unsigned palette[] = {0x12a345,0xfe3298};
    ksys_colors_table_t system, colors;
    ksys_pos_t size = _ksys_screen_size();
    if (size.x != 1023 || size.y != 767 || _ksys_get_skin_height() != 24) fail();
    if (sizeof(colors) != 40 || k64_call(13,120,(long)&system,sizeof(system),0) != 40) fail();
    memset(&colors,0xcc,sizeof(colors));
    _ksys_get_system_colors(&colors);
    if (memcmp(&colors,&system,sizeof(colors))) fail();
    primitives();
    /* The final visible pixel is both the clipped line endpoint and
       the target of an RGB inversion. The adjacent pixel is offscreen. */
    _ksys_draw_line(315,197,324,197,0x217acc);
    _ksys_draw_pixel(319,197,0x01000000);
    _ksys_draw_pixel(320,197,0xffffff);
    _ksys_draw_line(319,198,319,198,0xbca987);
    _ksys_draw_bitmap(bgr,15,4,3,2);
    _ksys_draw_bitmap(bgr,318,199,3,2);
    _ksys_draw_bitmap(NULL,39,40,3,2);
    _ksys_draw_bitmap(bgr,39,40,0,2);
    ksys_draw_bitmap_palette(bits,22,4,8,2,1,palette,1);
    _ksys_draw_text("K64!",38,3,3,0xabc456);
    int fps1=123456, x=90, y=3;
    /* programs/demos/gears/fps.c */
    _ksys_draw_number(fps1, x, y, 4, 0xfafafa);
    _ksys_draw_number(-1,120,3,10,0x123456);
    _ksys_draw_number_bg(42,205,3,5,0x50abcdef,0x345678);
    _ksys_draw_number_bg(0,250,3,3,0x40765432,0xedcbab);
    _ksys_draw_number_bg(91,267,3,2,0xcafeba,0x11ffaa);
}

#define SHARED 0x123456
static void buttons(void)
{
    long old = k64_call(13,123,0,0,0);
    _ksys_change_window(-1,-1,320,200);
    _ksys_start_draw();
    /* Repaint does not move the window. Preserve the gradient across
       no-fill, type 1 (client-owned), and invalid requests. */
    _ksys_create_window(10,10,211,162,"Drawing",0x12346a,0xb4);
    _ksys_create_window(10,10,211,162,NULL,0xffffff,0x74);
    _ksys_create_window(10,10,211,162,NULL,0xff0000,0x31);
    _ksys_create_window(10,10,211,162,"Invalid",0x00ff00,0x35);
    k64_call(13,124,0,0,0);
    _ksys_define_button(10,20,70,20,SHARED|0x20000000,0xa4726c);
    k64_call(13,124,1,0,0);
    _ksys_define_button(110,20,70,20,SHARED,0xe80490);
    _ksys_define_button(210,20,60,20,0x40000099,0xffffff);
    _ksys_define_button(5,50,0,18,SHARED,0xffffff);
    _ksys_define_button(5,50,0x8000,18,SHARED,0xffffff);
    k64_call(13,124,old,0,0);
    _ksys_end_draw();
    _ksys_set_window_title("Buttons");
}

int main(void)
{
    int hits = 0;
    _ksys_set_event_mask(KSYS_EVM_KEY | KSYS_EVM_BUTTON);
    _ksys_start_draw();
    _ksys_create_window(110,110,320,200,"Drawing",0x123456,0x34);
    pixels();
    _ksys_end_draw();
    _ksys_set_window_title("Pixels");
    for (;;) {
        switch (_ksys_wait_event()) {
        case KSYS_EVENT_KEY:
            switch (_ksys_get_key().code) {
            case 'c': _ksys_clear_window_title(); break;
            case 'r': _ksys_set_window_title("Restored"); break;
            case 'b': buttons(); break;
            case 'q': return 0;
            }
            break;
        case KSYS_EVENT_BUTTON: {
            unsigned id = _ksys_get_button();
            if (_ksys_get_button()) fail();
            if (hits < 2 && id == SHARED) {
                if (++hits == 2) _ksys_delete_button(SHARED);
                _ksys_set_window_title(hits == 1 ? "First" : "Second");
            } else if (hits == 2 && id == 0x99) {
                ++hits;
                _ksys_set_window_title("Done");
            } else fail();
            break;
        }
        }
    }
}
