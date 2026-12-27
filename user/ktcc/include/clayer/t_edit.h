/* SPDX-License-Identifier: GPL-2.0-only
 * Native API for the BoxLib TextEditor. Based on IgorA's t_edit.asm and
 * box_lib.mac. Initialize a zeroed structure, then release it with ted_delete.
 * All pointers are native. A document byte is one CP866 cell, CR ends a line.
 */
#ifndef K64_T_EDIT_H
#define K64_T_EDIT_H
#include <clayer/boxlib.h>

enum {
    TED_MOVE_CURSOR = 1, TED_CHANGE_TIME = 2,
    TED_FIND_NEXT = 0, TED_FIND_PREV = 1, TED_FIND_FIRST = 2,
    TED_FIND_NOCASE = 0x40000000, TED_FIND_SILENT = 0x80000000u,
    TED_SHIFT = 0x10000, TED_CTRL = 0x20000, TED_ALT = 0x40000, TED_NUMLOCK = 0x80000
};
typedef struct tedit tedit;
struct ted_change;
struct tedit {
    unsigned wnd_l, wnd_t, wnd_w, wnd_h, rec_l, rec_t, rec_w, rec_h;
    unsigned char drag_m, drag_k;
    unsigned sel_x0, sel_y0, sel_x1, sel_y1, seln_x0, seln_y0, seln_x1, seln_y1;
    char *tex;
    unsigned length;
    unsigned char *colors;
    /* Cursor is relative to the viewport. Selection endpoints are absolute. */
    unsigned cur_x, cur_y, max_chars;
    unsigned colors_text_count, key_words_count;
    unsigned color_cursor, color_wnd_capt, color_wnd_work, color_wnd_bord;
    unsigned color_select, color_cur_text, color_wnd_text;
    unsigned char *syntax_file;
    unsigned syntax_file_size, syntax_capacity;
    unsigned *text_colors;
    char *help_text_f1;
    unsigned help_id;
    unsigned char *key_words_data;
    unsigned tim_ch, tim_undo, tim_ls, tim_co;
    void **el_focus;
    unsigned char err_save, panel_id, key_new, symbol_new_line;
    scrollbar *scr_w, *scr_h;
    unsigned *arr_key_pos;
    unsigned char *buffer;
    char *buffer_find;
    unsigned char cur_ins, mode_color, mode_invis, gp_opt;
    void (*fun_on_key_ctrl_all)(tedit *, unsigned);
    unsigned buffer_size;
    void (*fun_find_err)(tedit *);
    void (*fun_draw_panel_buttons)(tedit *);
    void (*fun_draw_panels)(tedit *);
    void (*fun_save_err)(tedit *);
    unsigned increase_size, font_size;
    /* Private storage. The caller may provide scrollbars, buffer and
       buffer_find before init. Caller-provided storage stays caller-owned. */
    scrollbar vertical, horizontal;
    unsigned char *own_buffer;
    char find_storage[256];
    struct ted_change *undo, *redo;
};

extern const unsigned version_text_edit;
int ted_init(tedit *);
void ted_delete(tedit *);
void ted_clear(tedit *, unsigned wipe);
int ted_can_save(tedit *);
int ted_is_select(tedit *);
void ted_init_scroll_bars(tedit *, unsigned opt);
void ted_draw(tedit *);
void ted_mouse(tedit *);
void ted_key(tedit *, const unsigned char *table, unsigned control, unsigned key_value);
int ted_init_syntax_file(tedit *);
void ted_text_colored(tedit *);
int ted_show_help_f1(tedit *);
const char *ted_help_text(tedit *);
const char *ted_help_word(tedit *);
/* Native stdio handles the legacy file request block. Pass NULL for it.
   File operations return 0 on success. */
int ted_open_file(tedit *, void *request, const char *name);
int ted_save_file(tedit *, void *request, const char *name);
int ted_text_add(tedit *, const char *text, unsigned len, unsigned opt);
void ted_go_to_position(tedit *, unsigned row, unsigned col); /* one-based */
void ted_but_select_word(tedit *);
int ted_but_cut(tedit *);
int ted_but_copy(tedit *);
int ted_but_paste(tedit *);
int ted_but_undo(tedit *);
int ted_but_redo(tedit *);
int ted_but_sumb_upper(tedit *);
int ted_but_sumb_lover(tedit *);
int ted_but_convert_by_table(tedit *, const unsigned char *table);
int ted_but_reverse(tedit *);
int ted_but_find(tedit *, unsigned opt);
int ted_but_replace(tedit *, const char *text, unsigned opt, unsigned new_time);

/* Helpers use zero-based absolute coordinates and half-open byte ranges. */
void ted_position(tedit *, unsigned row, unsigned col);
unsigned ted_offset(tedit *, unsigned row, unsigned col);
void ted_coords(tedit *, unsigned offset, unsigned *row, unsigned *col);
int ted_replace_range(tedit *, unsigned start, unsigned end, const char *, unsigned len, unsigned opt);
void ted_select_all(tedit *);
void ted_unselect(tedit *);
#endif
