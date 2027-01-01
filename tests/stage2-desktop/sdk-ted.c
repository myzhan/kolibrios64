/* Exercise the BoxLib TextEditor archive. Only the window surface and
 * mouse input are local. Clipboard and file operations use the guest OS. */
#include <clayer/t_edit.h>
#include <stdio.h>
#include <string.h>
#include "trace.h"

#define VERIFY(ok) do { if (!(ok)) { printf("TED failed line %d\n", __LINE__); return 1; } } while (0)
static tedit editor;
static void *focus;
static unsigned pixels[48][64], inks[3][8], buttons, wheel, command, misses, errors, lines;
static char glyphs[3][8];
static ksys_pos_t pointer;

void _ksys_draw_bar(unsigned x, unsigned y, unsigned w, unsigned h, unsigned color)
{
    for (unsigned j = y; j < 48 && j-y < h; ++j)
        for (unsigned i = x; i < 64 && i-x < w; ++i) pixels[j][i] = color;
}

void _ksys_draw_text(const char *s, unsigned x, unsigned y, unsigned n, unsigned color)
{
    if (n == 1 && x < 64 && y < 48) {
        glyphs[y/16][x/8] = *s;
        inks[y/16][x/8] = color;
    }
}

ksys_pos_t _ksys_get_mouse_pos(int origin) { return pointer; }
unsigned _ksys_get_mouse_eventstate(void) { return buttons; }
unsigned _ksys_get_mouse_wheels(void) { return wheel; }
void _ksys_delay(unsigned ticks) { k64_call(10, 4, ticks, 0, 0); }
void _ksys_draw_number(int n, int x, int y, int len, unsigned color)
{
    if (x == 3 && y == (n-1)*16 && len == 4) ++lines;
}
static void ctrl(tedit *t, unsigned code) { if (t == &editor) command = code; }
static void missing(tedit *t) { if (t == &editor) ++misses; }
static void failed(tedit *t) { if (t == &editor && t->err_save) ++errors; }

int main(void)
{
    static const char initial[] = "mov ab12XY\rHi_2\rthree\rfour";
    static const char edited[] = "mov doc#XY\r#_ih\rthree\rfour";
    static unsigned char table[256];
    tedit *t = &editor;
    t->wnd_w = 64;
    t->wnd_h = 48;
    t->max_chars = 8;
    t->increase_size = 8;
    t->el_focus = &focus;
    t->fun_on_key_ctrl_all = ctrl;
    t->fun_find_err = missing;
    t->fun_save_err = failed;
    VERIFY(*DATA(version_text_edit) == 6);
    VERIFY(CALL(ted_init)(t) && !CALL(ted_init)(t));
    VERIFY(!CALL(ted_can_save)(t) && !CALL(ted_is_select)(t));
    VERIFY(!CALL(ted_but_cut)(t) && !CALL(ted_but_copy)(t));
    VERIFY(!CALL(ted_but_undo)(t) && !CALL(ted_but_redo)(t));
    CALL(ted_init_scroll_bars)(t, 7);
    VERIFY(t->scr_w->start_x == 64 && t->scr_w->cur_area == 3);
    VERIFY(t->scr_h->start_y == 48 && t->scr_h->cur_area == 7);

    /* Two palette entries and one 48-byte TexColViv keyword record. */
    unsigned *syn = (unsigned *)t->syntax_file;
    syn[0] = 2; syn[1] = 1; syn[2] = 0xc0ffee; syn[4] = 0xffffff;
    syn[6] = 0x123456; syn[8] = 0x333333; syn[9] = 0x987654;
    memcpy(t->syntax_file+40, "mov", 4);
    t->syntax_file[84] = 3;
    t->syntax_file[87] = 1;
    t->syntax_file_size = 87;
    VERIFY(!CALL(ted_init_syntax_file)(t));
    t->syntax_file_size = 88;
    t->mode_color = t->cur_ins = 1;
    VERIFY(CALL(ted_init_syntax_file)(t));
    VERIFY(CALL(ted_text_add)(t, initial, sizeof(initial)-1, TED_CHANGE_TIME));
    CALL(ted_text_colored)(t);
    VERIFY(!memcmp(t->colors, "\1\1\1\0\0", 5) && CALL(ted_can_save)(t));
    CALL(ted_go_to_position)(t, 1, 7);
    CALL(ted_draw)(t);
    VERIFY(inks[0][0] == syn[9] && glyphs[0][0] == 'm' && glyphs[1][3] == '2');
    VERIFY(pixels[0][48] == syn[2] && pixels[0][50] == syn[4]);

    /* Unfocused edits are ignored. A real drag becomes a selection only
       once the left button is released. */
    CALL(ted_key)(t, NULL, 0, 'Q' << 8);
    VERIFY(!strcmp(t->tex, initial));
    pointer.x = 33; pointer.y = 3; buttons = 1;
    CALL(ted_mouse)(t);
    pointer.x = 57;
    CALL(ted_mouse)(t);
    VERIFY(focus == t && !CALL(ted_is_select)(t));
    buttons = 0;
    CALL(ted_mouse)(t);
    VERIFY(CALL(ted_is_select)(t) && t->sel_x0 == 4 && t->sel_x1 == 7);
    VERIFY(pixels[0][32] == syn[6] && pixels[0][55] == syn[6]);

    /* Horizontal cur_area is the last visible column. Keyboard movement
       must not apply the five-column search margin. */
    CALL(ted_key)(t, NULL, 0, 75 << 16);
    VERIFY(!CALL(ted_is_select)(t) && t->cur_x == 6);
    CALL(ted_key)(t, NULL, 0, 77 << 16);
    VERIFY(t->cur_x == 7 && !t->scr_h->position);
    CALL(ted_key)(t, NULL, 0, 77 << 16);
    VERIFY(t->cur_x == 7 && t->scr_h->position == 1);
    for (int i = 0; i < 7; ++i) CALL(ted_key)(t, NULL, 0, 75 << 16);
    VERIFY(t->cur_x == 0 && t->scr_h->position == 1);
    CALL(ted_key)(t, NULL, 0, 75 << 16);
    VERIFY(!t->cur_x && !t->scr_h->position);
    wheel = 1;
    CALL(ted_mouse)(t);
    wheel = 0;
    VERIFY(t->scr_w->position == 3);
    CALL(ted_key)(t, NULL, TED_CTRL, 207 << 8);
    VERIFY(t->cur_y == 2 && t->scr_w->position == 1 && t->cur_x == 4);
    CALL(ted_key)(t, NULL, TED_CTRL, 199 << 8);
    VERIFY(!t->cur_x && !t->cur_y && !t->scr_w->position);
    CALL(ted_key)(t, NULL, TED_CTRL | TED_SHIFT, 31 << 8);
    VERIFY(command == ('S' | 256));

    CALL(ted_go_to_position)(t, 2, 2);
    CALL(ted_but_select_word)(t);
    VERIFY(CALL(ted_is_select)(t) && t->sel_x0 == 0 && t->sel_x1 == 4);
    VERIFY(CALL(ted_but_sumb_upper)(t) == 1 && !memcmp(t->tex+11, "HI_2", 4));
    VERIFY(CALL(ted_but_sumb_lover)(t) == 2 && !memcmp(t->tex+11, "hi_2", 4));
    VERIFY(CALL(ted_but_reverse)(t) == 4 && !memcmp(t->tex+11, "2_ih", 4));
    table['2'] = '#';
    VERIFY(CALL(ted_but_convert_by_table)(t, table) == 2);
    strcpy(t->buffer_find, "MOV");
    VERIFY(!CALL(ted_but_find)(t, TED_FIND_FIRST) && misses == 1);
    VERIFY(CALL(ted_but_find)(t, TED_FIND_FIRST | TED_FIND_NOCASE));
    VERIFY(t->sel_y0 == 0 && t->sel_x0 == 0 && t->sel_x1 == 3);
    strcpy(t->buffer_find, "ab1");
    VERIFY(CALL(ted_but_replace)(t, "doc", TED_FIND_NEXT, 1) && !strcmp(t->tex, edited));
    VERIFY(CALL(ted_but_undo)(t) && !memcmp(t->tex+4, "ab1", 3));
    VERIFY(CALL(ted_but_redo)(t) && !strcmp(t->tex, edited));

    t->sel_y0 = 1; t->sel_x0 = 1; t->sel_y1 = 0; t->sel_x1 = 4;
    VERIFY(CALL(ted_but_copy)(t) && !strcmp((char *)t->buffer+12, "doc#XY\r\n#"));
    VERIFY(CALL(ted_but_cut)(t) && !strcmp(t->tex, "mov _ih\rthree\rfour"));
    memset(t->buffer, 0, t->buffer_size); /* require the OS clipboard */
    VERIFY(CALL(ted_but_paste)(t) && !strcmp(t->tex, edited));
    VERIFY(CALL(ted_save_file)(t, NULL, "/missing/ted.txt") && errors == 1);
    VERIFY(CALL(ted_can_save)(t) && !CALL(ted_save_file)(t, NULL, "/ted.out"));
    VERIFY(!CALL(ted_can_save)(t));
    FILE *f = fopen("/ted.out", "rb");
    char bytes[sizeof(edited)];
    VERIFY(f && fread(bytes, 1, sizeof(bytes), f) == sizeof(edited)-1);
    VERIFY(!fclose(f) && !memcmp(bytes, edited, sizeof(edited)-1));
    CALL(ted_clear)(t, 1);
    VERIFY(!t->length && !t->tex[0] && !CALL(ted_but_undo)(t));
    VERIFY(!CALL(ted_open_file)(t, NULL, "/ted.out") && !strcmp(t->tex, edited));
    VERIFY(CALL(ted_open_file)(t, NULL, "/missing.txt") && !strcmp(t->tex, edited));
    t->rec_l = 32;
    CALL(ted_init_scroll_bars)(t, 2);
    CALL(ted_draw)(t);
    VERIFY(lines == 3);
    CALL(ted_delete)(t);
    VERIFY(!focus && !t->tex && !t->buffer && !t->syntax_file);
    return 0;
}
