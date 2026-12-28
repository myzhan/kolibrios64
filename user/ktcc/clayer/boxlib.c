// BOXLIB EXAMPLE (scrollbar, progressbar, editbox and checkbox)
// Written by maxcodehack and superturbocat2001

#include <clayer/boxlib.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ksys.h>

#define WIN_W 640
#define WIN_H 563
#define ED_BUFF_LEN 50
#define TEXT_SIZE 0x10000000
#define SCROLL_BUTTON_SIZE 15
#define SCROLL_MAX_LEN 215
#define BLACK 0x000000
#define WHITE 0xFFFFFF
#define BLUE 0x0000FF
#define BACKGROUND 0x858585

char *title = "Boxlib example";
char ed_buff[ED_BUFF_LEN + 1];

scrollbar scroll = { 15, WIN_W - 26, WIN_H - 29, 0, 0, 2, SCROLL_MAX_LEN,
                     SCROLL_BUTTON_SIZE, 0, 0x707070, 0xD2CED0, 0x555555 };
progressbar pg = { 0, 10, 10, 270, 35, 1, 0, SCROLL_MAX_LEN - SCROLL_BUTTON_SIZE,
                   0xB4B4B4, 0x2728FF, 0xA9A9A9 };
edit_box ed = { WIN_W - 140, 10, 60, WHITE, 0x6a9480, 0, 0x6a9480, BLACK | TEXT_SIZE,
                ED_BUFF_LEN, ed_buff, NULL, ed_focus };
check_box output_off = { (10 << 16) | 15, (120 << 16) | 15, 10, WHITE, BLUE, BLACK | TEXT_SIZE,
                         "Disable duplicate output", 0 };

static void draw_output(void)
{
    _ksys_draw_bar(10, 90, ed.width, 16, BACKGROUND);
    if (!(output_off.flags & ch_flag_en))
        _ksys_draw_text(ed_buff, 10, 90, strlen(ed_buff), BLACK | TEXT_SIZE);
}

void draw_window(void)
{
    _ksys_start_draw();
    _ksys_create_window(215, 100, WIN_W, WIN_H, title, BACKGROUND, 0x34);
    edit_box_draw(&ed);
    check_box_draw2(&output_off);
    draw_output();
    scrollbar_v_draw(&scroll);
    progressbar_draw(&pg);
    _ksys_end_draw();
}

int main(void)
{
    if (!kolibri_boxlib_init()) {
        puts("BoxLib unavailable");
        return 1;
    }
    init_checkbox2(&output_off);
    _ksys_set_event_mask(KSYS_EVM_REDRAW | KSYS_EVM_KEY | KSYS_EVM_BUTTON |
                         KSYS_EVM_MOUSE | KSYS_EVM_MOUSE_FILTER);
    while (1) {
        switch (_ksys_get_event()) {
        case KSYS_EVENT_BUTTON:
            if (_ksys_get_button() == 1) {
                kolibri_boxlib_close();
                return 0;
            }
            break;
        case KSYS_EVENT_KEY:
            edit_box_key_safe(&ed, _ksys_get_key());
            draw_output();
            break;
        case KSYS_EVENT_REDRAW:
            draw_window();
            break;
        case KSYS_EVENT_MOUSE: {
            unsigned previous = output_off.flags;
            edit_box_mouse(&ed);
            scrollbar_v_mouse(&scroll);
            check_box_mouse2(&output_off);
            if (previous != output_off.flags) draw_output();
            int wheel = (short)_ksys_get_mouse_wheels();
            if (wheel) {
                int next = (int)scroll.position + (wheel > 0 ? 10 : -10);
                int limit = scroll.max_area - scroll.cur_area;
                scroll.position = next < 0 ? 0 : next > limit ? limit : next;
                scrollbar_v_draw(&scroll);
            }
            if (pg.value != scroll.position) {
                pg.value = scroll.position;
                progressbar_draw(&pg);
            }
            break;
        }
        }
    }
}
