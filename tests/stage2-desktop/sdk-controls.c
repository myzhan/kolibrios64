#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <clayer/menubar.h>
#include <clayer/filebrowser.h>
#include <clayer/tooltip.h>
#include "trace.h"

/* Supply queued mouse samples and observe drawing. The modal menu and
 * tooltip windows have their own interactive guest tests. */
static ksys_pos_t pointer;
static unsigned buttons, bars, captions;
void _ksys_draw_bar(unsigned x, unsigned y, unsigned w, unsigned h, unsigned color)
{
    assert(w && h && x+w <= 160 && y+h <= 80);
    ++bars;
}

void _ksys_draw_text(const char *s, unsigned x, unsigned y, unsigned n, unsigned color)
{
    assert(n && x < 160 && y < 80);
    if (!strncmp(s, "Action", n) || !strncmp(s, "main.c", n) ||
        !strncmp(s, "main.o", n)) ++captions;
}

ksys_pos_t _ksys_get_mouse_pos(int origin)
{
    assert(origin == KSYS_MOUSE_WINDOW_POS);
    return pointer;
}
unsigned _ksys_get_mouse_eventstate(void) { return buttons; }
unsigned _ksys_get_mouse_buttons(void) { return buttons & 7; }
unsigned _ksys_get_mouse_wheels(void) { return 0; }
ksys_key_input_mode_t _ksys_get_key_input_mode(void) { return KSYS_KEY_INPUT_MODE_ASCII; }
void _ksys_delay(unsigned ticks) { assert(0); }
unsigned _ksys_set_event_mask(unsigned mask) { assert(0); return 0; }
unsigned _ksys_wait_event(void) { assert(0); return 0; }
ksys_oskey_t _ksys_get_key(void) { ksys_oskey_t key = {0}; assert(0); return key; }
int _ksys_thread_info(ksys_thread_t *t, int slot) { assert(0); return -1; }
void _ksys_get_system_colors(ksys_colors_table_t *c) { assert(0); }

static void menu(void)
{
    assert(*DATA(version_menu_bar) == 0x10002);
    menubar m;
    char *items[] = { "Action", NULL };
    assert(kolibri_menubar(&m, 80, 20, 80, 20, items, 1, 2, 3, 4, 5, 6) == &m);
    assert(m.type == 1);
    CALL(menu_bar_draw)(&m);
    assert(bars && captions == 1);
    pointer.x = pointer.y = 8;
    CALL(menu_bar_mouse)(&m);
    assert(m.select && !m.click);
    CALL(menu_bar_activate)(&m);
    assert(m.click && m.cursor_out == 1 && !strcmp(m.out_select, "Action"));
    free(m.text_pointer);
}

static void browser(void)
{
    assert(*DATA(version_FileBrowser) == 0x10001);
    struct { struct fs_dirheader header; struct fsBDFE file[2]; } dir = {0};
    dir.header.curn_blocks = dir.header.totl_blocks = 2;
    strcpy(dir.file[0].fname, "main.c");
    strcpy(dir.file[1].fname, "main.o");
    filebrowser fb = {0};
    fb.folder_data = &dir;
    fb.x_w = 120;
    fb.y_h = 32;
    fb.font_size_xy = (6u << 16) | 9;
    fb.line_size_y = 16;
    fb.select_panel_counter = 1;
    captions = 0;
    CALL(FileBrowser_draw)(&fb);
    assert(captions == 2 && fb.selected_BDVK_adress == &dir.file[0]);
    fb.key_action = FB_DOWN;
    CALL(FileBrowser_key)(&fb);
    assert(fb.start_draw_cursor_line == 16 && fb.selected_BDVK_adress == &dir.file[1]);
    buttons = 0x101;
    CALL(FileBrowser_mouse)(&fb);
    assert(!fb.start_draw_cursor_line && fb.selected_BDVK_adress == &dir.file[0]);
    buttons = 0;
}

static void tip(void)
{
    assert(CALL(get_font_size)(0) == 0x60009);
    assert(CALL(get_font_size)(0x10000000) == 0x80010);
    tooltip t = { "Title", NULL, 0, 20, 0, 20, 1, 2, 60000 };
    assert(CALL(tooltip_init)(&t) && t.video && t.font_sz == 0x60009);
    CALL(tooltip_mouse)(&t);
    assert(t.tm_strt != 0 && t.mouse == pointer.val);
    CALL(tooltip_test_show)(&t);
    assert(!t.video_y && t.tm_strt);
    pointer.x = 30;
    CALL(tooltip_test_show)(&t);
    assert(!t.tm_strt);
    CALL(tooltip_delete)(&t);
    assert(!t.video);
}

int main(void)
{
    menu();
    browser();
    tip();
    return 0;
}
