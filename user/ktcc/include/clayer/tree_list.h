/* SPDX-License-Identifier: GPL-2.0-only
 * Native C interface for BoxLib TreeList, based on kolibri_treelist.h.
 * Link with -lbox_lib. Pointer fields are native, node indices remain 32-bit.
 */
#ifndef K64_TREE_LIST_H
#define K64_TREE_LIST_H

#include <clayer/boxlib.h>
#include <stdlib.h>

enum tl_style {
    TL_KEY_NO_EDIT = 1, TL_DRAW_PAR_LINE = 2, TL_LISTBOX_MODE = 4,
    TL_CURSOR_POS_LIMITED = 8
};
enum tl_err {
    TL_ERR_LOAD_CAPTION = 1, TL_ERR_SAVE_MEMORY_SIZE = 2,
    TL_ERR_SAVE_MEMOTY_SIZE = 2, /* original spelling */
    TL_ERR_LOAD_INFO_SIZE = 4
};
enum { TL_LOAD_MODE_ADD = 0x20000 };

typedef struct {
    uint16_t type;
    uint8_t lev, clo;
    uint32_t prev, next, tcreat, tdel;
} treelist_node;

typedef struct {
    uint32_t left, top, width, height;
    void *data_info;
    uint16_t info_size;
    uint32_t info_max_count; /* includes head and tail sentinels */
    uint32_t style;
    treelist_node *data_nodes;
    void *data_img;
    uint16_t img_cx, img_cy;
    void *data_img_sys;
    uint32_t ch_tim, tim_undo, cur_pos;
    color_t col_bkg, col_zag, col_txt;
    uint16_t capt_cy, info_capt_offs, info_capt_len;
    void *el_focus; /* address of the active control pointer, or NULL */
    scrollbar *p_scroll;
    void (*on_press)(void);
} treelist;

extern const unsigned version_tree_list;
unsigned get_font_size(unsigned color);
void tl_data_init(treelist *);
void tl_data_clear(treelist *);
void tl_info_clear(treelist *);
void tl_key(treelist *, unsigned key_value);
void tl_mouse(treelist *);
void tl_draw(treelist *);
void tl_info_undo(treelist *);
void tl_info_redo(treelist *);
void tl_node_add(treelist *, unsigned options, const void *data);
void tl_node_set_data(treelist *, const void *data);
void *tl_node_get_data(treelist *);
void tl_node_delete(treelist *);
void tl_cur_beg(treelist *);
void tl_cur_next(treelist *);
void tl_cur_perv(treelist *);
void tl_node_close_open(treelist *);
void tl_node_lev_inc(treelist *);
void tl_node_lev_dec(treelist *);
void tl_node_move_up(treelist *);
void tl_node_move_down(treelist *);
treelist_node *tl_node_poi_get_info(treelist *, int position);
treelist_node *tl_node_poi_get_next_info(treelist *, treelist_node *);
void *tl_node_poi_get_data(treelist *, treelist_node *);
int tl_save_mem(treelist *, int append, void *buffer, int size);
int tl_load_mem(treelist *, int options, const void *buffer, int size);
/* For a trusted, NUL-terminated stream returned by tl_save_mem. Excludes NUL. */
int tl_get_mem_size(treelist *, const void *buffer);
#define _tl_load_mem tl_load_mem
#define _tl_node_poi_get_data tl_node_poi_get_data

static inline treelist *kolibri_new_treelist(uint32_t x_w, uint32_t y_h,
    uint16_t capt_cy, uint32_t icon_size_xy, uint16_t info_size, uint32_t info_max_count,
    uint16_t info_capt_len, uint16_t info_capt_offs, enum tl_style style,
    void *el_focus, color_t back, color_t title, color_t txt)
{
    treelist *t = calloc(1, sizeof(*t));
    if (!t) return NULL;
    t->p_scroll = calloc(1, sizeof(scrollbar));
    if (!t->p_scroll) {
        free(t);
        return NULL;
    }
    t->p_scroll->btn_height = t->p_scroll->size_x = 16;
    t->left = x_w >> 16;
    t->width = x_w & 65535;
    t->top = y_h >> 16;
    t->height = y_h & 65535;
    t->img_cx = icon_size_xy >> 16;
    t->img_cy = icon_size_xy;
    t->capt_cy = capt_cy;
    t->info_size = info_size;
    t->info_max_count = info_max_count;
    t->info_capt_len = info_capt_len;
    t->info_capt_offs = info_capt_offs;
    t->style = style;
    t->el_focus = el_focus;
    t->col_bkg = back;
    t->col_zag = title;
    t->col_txt = txt;
    return t;
}

static inline void treelist_node_add(treelist *t, const void *p, uint16_t type,
                                    uint8_t closed, uint8_t level)
{
    tl_node_add(t, ((unsigned)type << 16) | (closed << 8) | level, p);
}

static inline void treelist_key(treelist *t, ksys_oskey_t key)
{
    tl_key(t, key.val);
}

static inline void treelist_draw(treelist *t)
{
    if (t->p_scroll) t->p_scroll->all_redraw = 1;
    tl_draw(t);
}

/* Use this variant for a scrollbar allocated by kolibri_new_treelist.
 * As in C_Layer, the caller frees the treelist itself. */
static inline void treelist_data_clear(treelist *t)
{
    tl_data_clear(t);
    free(t->p_scroll);
    t->p_scroll = NULL;
}
#endif
