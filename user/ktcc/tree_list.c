/* SPDX-License-Identifier: GPL-2.0-only
 * C port of programs/develop/libraries/box_lib/tree_list.asm
 * Copyright (C) 2009-2025 IgorA <aie85playm@gmail.com>
 *
 * Indices 0 and 1 are the head and tail. Deleted nodes stay linked so the
 * undo timeline can be traversed without changing callers' node pointers.
 */
/* The public header normally maps these to per-client function pointers.
 * Use the archive wrappers to share their module handle and its lifetime. */
#define K64_BUILD_BOX_LIB
#define scrollbar_v_draw native_scrollbar_v_draw
#define scrollbar_v_mouse native_scrollbar_v_mouse
#include <clayer/tree_list.h>
#undef scrollbar_v_draw
#undef scrollbar_v_mouse
#include <string.h>
#include <stdio.h>

extern void scrollbar_v_draw(scrollbar *);
extern void scrollbar_v_mouse(scrollbar *);

const unsigned version_tree_list = 1;

unsigned get_font_size(unsigned color)
{
    unsigned zoom = 1 + ((color >> 24) & 7);
    return zoom * ((color & 0x10000000) ? 0x80010 : 0x60009);
}

static unsigned tl_rows(treelist *t)
{
    if (!t->img_cy || t->height <= t->capt_cy) return 0;
    return (t->height - t->capt_cy) / t->img_cy;
}

static unsigned tl_first(treelist *t)
{
    return t->p_scroll ? t->p_scroll->position : 0;
}

/* Visible traversal skips descendants of closed nodes. Serialization and
 * pointer-based traversal still include them, but skip deleted nodes. */
static unsigned tl_after(treelist *t, unsigned i, int visible)
{
    treelist_node *n = t->data_nodes;
    unsigned now = t->ch_tim - t->tim_undo;
    unsigned depth = visible && n[i].clo ? n[i].lev : 255;
    for (i = n[i].next; i > 1; i = n[i].next)
        if (n[i].tcreat <= now && (!n[i].tdel || n[i].tdel > now) && n[i].lev <= depth)
            return i;
    return 1;
}

static unsigned tl_count(treelist *t, int visible)
{
    unsigned count = 0;
    for (unsigned i = tl_after(t, 0, visible); i > 1; i = tl_after(t, i, visible))
        ++count;
    return count;
}

static unsigned tl_at(treelist *t, unsigned pos)
{
    unsigned i = tl_after(t, 0, 1);
    while (i > 1 && pos--) i = tl_after(t, i, 1);
    return i;
}

static unsigned tl_limit(treelist *t, unsigned count)
{
    return count && (t->style & TL_CURSOR_POS_LIMITED) ? count - 1 : count;
}

static void tl_resize(treelist *t)
{
    unsigned count = tl_count(t, 1);
    unsigned last = tl_limit(t, count);
    if (t->cur_pos > last) t->cur_pos = last;
    scrollbar *s = t->p_scroll;
    if (!s) return;
    s->cur_area = tl_rows(t);
    s->max_area = count > s->cur_area ? count : 0;
    unsigned bottom = count > s->cur_area ? count - s->cur_area : 0;
    if (s->position > bottom) s->position = bottom;
}

void tl_info_clear(treelist *t)
{
    if (!t || !t->data_nodes) return;
    t->ch_tim = t->tim_undo = t->cur_pos = 0;
    memset(t->data_nodes, 0, t->info_max_count * sizeof(treelist_node));
    t->data_nodes[0].next = 1;
    tl_resize(t);
}

void tl_data_init(treelist *t)
{
    if (!t) return;
    t->data_img = t->data_img_sys = t->data_info = NULL;
    t->data_nodes = NULL;
    if (!t->info_size || t->info_max_count < 2 ||
        t->info_max_count > INT_MAX / sizeof(treelist_node) ||
        t->info_max_count > INT_MAX / t->info_size) return;
    t->data_info = calloc(t->info_max_count, t->info_size);
    if (!t->data_info) return;
    t->data_nodes = malloc(t->info_max_count * sizeof(treelist_node));
    if (!t->data_nodes) {
        free(t->data_info);
        t->data_info = NULL;
        return;
    }
    tl_info_clear(t);
    scrollbar *s = t->p_scroll;
    if (!s) return;
    s->bckg_col = t->col_bkg;
    s->frnt_col = t->col_zag;
    s->line_col = t->col_txt;
    s->start_x = t->left + t->width;
    s->start_y = t->top;
    s->size_y = t->height;
}

void tl_data_clear(treelist *t)
{
    if (!t) return;
    if (t->el_focus && *(void **)t->el_focus == t) *(void **)t->el_focus = NULL;
    if (t->data_img != t->data_img_sys) free(t->data_img);
    free(t->data_img_sys);
    free(t->data_info);
    free(t->data_nodes);
    t->data_img = t->data_img_sys = t->data_info = NULL;
    t->data_nodes = NULL;
    t->cur_pos = t->ch_tim = t->tim_undo = 0;
}

void tl_info_undo(treelist *t)
{
    if (t && t->data_nodes && t->tim_undo < t->ch_tim) {
        ++t->tim_undo;
        tl_resize(t);
    }
}

void tl_info_redo(treelist *t)
{
    if (t && t->data_nodes && t->tim_undo) {
        --t->tim_undo;
        tl_resize(t);
    }
}

static void tl_link(treelist_node *n, unsigned a, unsigned b)
{
    n[a].next = b;
    n[b].prev = a;
}

/* A new insertion or deletion after Undo discards the abandoned branch.
 * Moving a row, changing its depth or replacing its bytes has no timestamp. */
static void tl_branch(treelist *t)
{
    if (!t->tim_undo) return;
    treelist_node *n = t->data_nodes;
    t->ch_tim -= t->tim_undo;
    t->tim_undo = 0;
    unsigned next;
    for (unsigned i = n[0].next; i > 1; i = next) {
        next = n[i].next;
        if (n[i].tcreat > t->ch_tim) {
            tl_link(n, n[i].prev, next);
            memset(n+i, 0, sizeof(*n));
        } else if (n[i].tdel > t->ch_tim) n[i].tdel = 0;
    }
}

static unsigned tl_index(treelist *t, treelist_node *node)
{
    if (!t || !t->data_nodes || !node) return 0;
    uintptr_t offset = (uintptr_t)node - (uintptr_t)t->data_nodes;
    if (offset % sizeof(*node) || offset / sizeof(*node) >= t->info_max_count) return 0;
    return offset / sizeof(*node);
}

treelist_node *tl_node_poi_get_info(treelist *t, int position)
{
    if (!t || !t->data_nodes || position < 0) return NULL;
    unsigned i = tl_at(t, position);
    return i > 1 ? t->data_nodes+i : NULL;
}

treelist_node *tl_node_poi_get_next_info(treelist *t, treelist_node *node)
{
    unsigned i = tl_index(t, node);
    if (!t || !t->data_nodes || (!i && node != t->data_nodes)) return NULL;
    i = tl_after(t, i, 0);
    return i > 1 ? t->data_nodes+i : NULL;
}

static unsigned char *tl_bytes(treelist *t, unsigned i)
{
    return (unsigned char *)t->data_info + i * t->info_size;
}

void *tl_node_poi_get_data(treelist *t, treelist_node *node)
{
    unsigned i = tl_index(t, node);
    return i > 1 && node->tcreat ? tl_bytes(t, i) : NULL;
}

void *tl_node_get_data(treelist *t)
{
    if (!t || !t->data_nodes) return NULL;
    unsigned i = tl_at(t, t->cur_pos);
    return i > 1 ? tl_bytes(t, i) : NULL;
}

static unsigned tl_caption_size(treelist *t)
{
    if (t->info_capt_offs >= t->info_size) return 0;
    unsigned room = t->info_size - t->info_capt_offs;
    return t->info_capt_len && t->info_capt_len < room ? t->info_capt_len : room;
}

static void tl_copy(treelist *t, unsigned char *dest, const void *data)
{
    memmove(dest, data, t->info_size);
    unsigned size = tl_caption_size(t);
    if (size) dest[t->info_capt_offs + size - 1] = 0;
}

void tl_node_set_data(treelist *t, const void *data)
{
    unsigned char *dest = tl_node_get_data(t);
    if (dest && data) tl_copy(t, dest, data);
}

static void tl_insert(treelist *t, unsigned i, unsigned before, unsigned options, const void *data)
{
    treelist_node *n = t->data_nodes;
    n[i].tcreat = ++t->ch_tim;
    n[i].type = options >> 16;
    n[i].clo = options >> 8;
    n[i].lev = (t->style & TL_LISTBOX_MODE) ? 0 : options;
    tl_copy(t, tl_bytes(t, i), data);
    tl_link(n, n[before].prev, i);
    tl_link(n, i, before);
}

void tl_node_add(treelist *t, unsigned options, const void *data)
{
    if (!t || !data || !t->data_nodes) return;
    tl_branch(t);
    for (unsigned i = 2; i < t->info_max_count; ++i) {
        if (t->data_nodes[i].tcreat) continue;
        tl_insert(t, i, tl_at(t, t->cur_pos), options, data);
        tl_resize(t);
        return;
    }
}

void tl_node_delete(treelist *t)
{
    if (!t || !t->data_nodes) return;
    unsigned i = tl_at(t, t->cur_pos);
    if (i <= 1) return;
    tl_branch(t);
    t->data_nodes[i].tdel = ++t->ch_tim;
    tl_resize(t);
}

static void tl_select(treelist *t, long position)
{
    unsigned last = tl_limit(t, tl_count(t, 1));
    t->cur_pos = position < 0 ? 0 : position > last ? last : position;
    scrollbar *s = t->p_scroll;
    if (s && s->cur_area) {
        if (t->cur_pos < s->position) s->position = t->cur_pos;
        if (t->cur_pos >= s->position + s->cur_area)
            s->position = t->cur_pos + 1 - s->cur_area;
    }
    tl_draw(t);
}

void tl_cur_beg(treelist *t)
{
    if (t && t->data_nodes) tl_select(t, 0);
}

void tl_cur_next(treelist *t)
{
    if (t && t->data_nodes) tl_select(t, t->cur_pos + 1L);
}

void tl_cur_perv(treelist *t)
{
    if (t && t->data_nodes) tl_select(t, t->cur_pos - 1L);
}

static int tl_is_parent(treelist *t, unsigned i)
{
    unsigned j = tl_after(t, i, 0);
    return j > 1 && t->data_nodes[i].lev < t->data_nodes[j].lev;
}

void tl_node_close_open(treelist *t)
{
    if (!t || !t->data_nodes) return;
    unsigned i = tl_at(t, t->cur_pos);
    if (i > 1 && tl_is_parent(t, i)) {
        t->data_nodes[i].clo ^= 1;
        tl_resize(t);
        tl_draw(t);
    }
}

void tl_node_lev_inc(treelist *t)
{
    if (!t || !t->data_nodes || !t->cur_pos || (t->style & TL_LISTBOX_MODE)) return;
    unsigned prev = tl_at(t, t->cur_pos - 1);
    unsigned i = tl_after(t, prev, 1);
    treelist_node *n = t->data_nodes;
    if (i > 1 && n[i].lev <= n[prev].lev && n[i].lev < 255) {
        ++n[i].lev;
        tl_resize(t);
    }
}

void tl_node_lev_dec(treelist *t)
{
    if (!t || !t->data_nodes) return;
    unsigned i = tl_at(t, t->cur_pos);
    if (i > 1 && t->data_nodes[i].lev) {
        --t->data_nodes[i].lev;
        tl_resize(t);
    }
}

/* Swap adjacent visible rows. There may be deleted or folded rows between
 * them. Keep all records in their original slots, including both payloads. */
static void tl_swap(treelist *t, unsigned pos, unsigned destination)
{
    unsigned a = tl_at(t, pos);
    unsigned b = tl_after(t, a, 1);
    if (b <= 1) return;
    treelist_node *n = t->data_nodes;
    unsigned left = n[a].prev, right = n[b].next;
    unsigned middle = n[a].next, back = n[b].prev;
    tl_link(n, left, b);
    if (middle == b) tl_link(n, b, a);
    else {
        tl_link(n, b, middle);
        tl_link(n, back, a);
    }
    tl_link(n, a, right);
    tl_resize(t);
    tl_select(t, destination);
}

void tl_node_move_up(treelist *t)
{
    if (t && t->data_nodes && t->cur_pos) tl_swap(t, t->cur_pos-1, t->cur_pos-1);
}

void tl_node_move_down(treelist *t)
{
    if (t && t->data_nodes) tl_swap(t, t->cur_pos, t->cur_pos+1);
}

/* Original little-endian 26-byte header and 8-byte per-node prefix. Never
 * serialize native pointers or assume the packed fields are aligned. */
enum { TL_HEADER = 26, TL_PREFIX = 8 };

static unsigned tl_u16(const unsigned char *p)
{
    return p[0] | ((unsigned)p[1] << 8);
}

static unsigned tl_u32(const unsigned char *p)
{
    return tl_u16(p) | (tl_u16(p+2) << 16);
}

static void tl_put16(unsigned char *p, unsigned value)
{
    p[0] = value;
    p[1] = value >> 8;
}

static void tl_put32(unsigned char *p, unsigned value)
{
    tl_put16(p, value);
    tl_put16(p+2, value >> 16);
}

static unsigned tl_block_size(const unsigned char *p, unsigned available)
{
    if (available < TL_HEADER || memcmp(p, "tree", 4)) return 0;
    unsigned stride = TL_PREFIX + tl_u16(p+4);
    unsigned count = tl_u32(p+6);
    if (count > (available - TL_HEADER) / stride) return 0;
    return TL_HEADER + count * stride;
}

static int tl_stream_size(const unsigned char *p, int size)
{
    unsigned off = 0;
    while (off < size && p[off]) {
        unsigned length = tl_block_size(p+off, size-off);
        if (!length) return -1;
        off += length;
    }
    return off < size ? (int)off : -1;
}

int tl_get_mem_size(treelist *t, const void *buffer)
{
    (void)t;
    if (!buffer) return 0;
    int size = tl_stream_size(buffer, INT_MAX);
    return size < 0 ? 0 : size;
}

int tl_save_mem(treelist *t, int append, void *buffer, int size)
{
    if (!buffer || size <= TL_HEADER || !t || !t->data_nodes) return TL_ERR_SAVE_MEMORY_SIZE;
    unsigned char *p = buffer;
    int off = append ? tl_stream_size(p, size) : 0;
    if (off < 0 || size-off <= TL_HEADER) return TL_ERR_SAVE_MEMORY_SIZE;
    unsigned count = tl_count(t, 0);
    unsigned stride = t->info_size + TL_PREFIX;
    if (count > (size - off - TL_HEADER - 1) / stride) return TL_ERR_SAVE_MEMORY_SIZE;
    p += off;
    memcpy(p, "tree", 4);
    tl_put16(p+4, t->info_size);
    tl_put32(p+6, count);
    tl_put32(p+10, t->style);
    tl_put32(p+14, t->cur_pos);
    tl_put16(p+18, t->info_capt_offs);
    tl_put16(p+20, t->info_capt_len);
    tl_put32(p+22, tl_first(t));
    p += TL_HEADER;
    for (unsigned i = tl_after(t, 0, 0); i > 1; i = tl_after(t, i, 0)) {
        treelist_node *n = t->data_nodes+i;
        tl_put32(p, i);
        tl_put16(p+4, n->type);
        p[6] = n->lev;
        p[7] = n->clo;
        memcpy(p+TL_PREFIX, tl_bytes(t, i), t->info_size);
        p += stride;
    }
    *p = 0;
    return 0;
}

int tl_load_mem(treelist *t, int options, const void *buffer, int size)
{
    if (!buffer || size < TL_HEADER) return TL_ERR_LOAD_CAPTION;
    if (!t || !t->data_nodes) return TL_ERR_SAVE_MEMORY_SIZE;
    const unsigned char *p = buffer;
    for (unsigned index = options & 65535; ; --index) {
        unsigned length = tl_block_size(p, size);
        if (!length) return TL_ERR_LOAD_CAPTION;
        if (!index) break;
        size -= length;
        p += length;
    }
    if (tl_u16(p+4) != t->info_size) return TL_ERR_LOAD_INFO_SIZE;
    unsigned count = tl_u32(p+6);
    unsigned available = t->info_max_count - 2;
    int add = options & TL_LOAD_MODE_ADD;
    if (add) {
        unsigned now = t->ch_tim - t->tim_undo;
        for (unsigned i = 2; i < t->info_max_count; ++i) {
            unsigned born = t->data_nodes[i].tcreat;
            if (born && born <= now) --available;
        }
    }
    if (count > available) return TL_ERR_SAVE_MEMORY_SIZE;

    /* Insert directly in stream order, including folded descendants. Never
     * use a serialized slot number as an index into the destination. */
    if (add) tl_branch(t);
    else tl_info_clear(t);
    unsigned before = tl_at(t, t->cur_pos);
    unsigned slot = 2;
    const unsigned char *r = p + TL_HEADER;
    for (unsigned i = 0; i < count; ++i) {
        while (t->data_nodes[slot].tcreat) ++slot;
        unsigned opt = (tl_u16(r+4) << 16) | tl_u16(r+6);
        tl_insert(t, slot++, before, opt, r+TL_PREFIX);
        r += TL_PREFIX + t->info_size;
    }
    t->cur_pos = add ? t->cur_pos + count : tl_u32(p+14);
    if (!add && t->p_scroll) t->p_scroll->position = tl_u32(p+22);
    tl_resize(t);
    return 0;
}

static int tl_focused(treelist *t)
{
    return !t->el_focus || *(void **)t->el_focus == t;
}

/* The two optional image strips contain consecutive BGR24 cells. The system
 * strip uses the original indices (cursor 0/4, connector 1/3/6, +/- 9/10). */
static void tl_icon(treelist *t, unsigned x, unsigned y, unsigned h, void *strip,
                    unsigned index)
{
    if (x + t->img_cx > t->left + t->width) return;
    if (strip) {
        size_t offset = (size_t)index * t->img_cx * t->img_cy * 3;
        _ksys_draw_bitmap((unsigned char *)strip + offset, x, y, t->img_cx, h);
    } else {
        _ksys_draw_bar(x, y, t->img_cx, h, t->col_txt);
    }
}

static void tl_row(treelist *t, unsigned i, unsigned y, unsigned height)
{
    treelist_node *n = t->data_nodes+i;
    unsigned w = t->img_cx, x = t->left + w;
    if (!(t->style & TL_LISTBOX_MODE)) {
        x += n->lev * w;
        if (t->style & TL_DRAW_PAR_LINE) {
            unsigned j = tl_after(t, i, 1);
            unsigned level = j > 1 ? t->data_nodes[j].lev : 0;
            if (n->lev) {
                if (t->data_img_sys) {
                    tl_icon(t, x, y, height, t->data_img_sys, level == n->lev ? 3 : 6);
                } else if (x + w <= t->left + t->width) {
                    unsigned h = level >= n->lev ? height : height/2 + 1;
                    _ksys_draw_bar(x+w/2, y, 1, h, t->col_txt);
                    _ksys_draw_bar(x+w/2, y+height/2, w-w/2, 1, t->col_txt);
                }
            }
        }
        if (tl_is_parent(t, i) && x + w <= t->left + t->width) {
            if (t->data_img_sys) tl_icon(t, x, y, height, t->data_img_sys, n->clo ? 9 : 10);
            else if (height >= 5 && w >= 5) {
                _ksys_draw_bar(x+1, y+height/2, w-2, 1, t->col_txt);
                if (n->clo) _ksys_draw_bar(x+w/2, y+1, 1, height-2, t->col_txt);
            }
        }
        x += w;
    }
    tl_icon(t, x, y, height, t->data_img, n->type);
    x += w + 3;
    if (height < t->img_cy || x >= t->left + t->width || !tl_caption_size(t)) return;
    unsigned color = t->col_txt & 0x37ffffff;
    unsigned font = get_font_size(color & 0x20000000 ? color | 0x10000000 : color);
    unsigned h = font & 65535;
    if (height < h) return;
    unsigned columns = (t->left + t->width - x) / (font >> 16);
    char *s = (char *)tl_bytes(t, i) + t->info_capt_offs;
    unsigned len = strnlen(s, tl_caption_size(t));
    if (len && columns) _ksys_draw_text(s, x, y+height-h, len < columns ? len : columns, color);
}

void tl_draw(treelist *t)
{
    if (!t || !t->data_nodes || !t->width || !t->img_cx || !t->img_cy ||
        t->height <= t->capt_cy || t->left > 65535 || t->top > 65535 ||
        t->width > 65535 - t->left || t->height > 65535 - t->top) return;
    unsigned y = t->top + t->capt_cy, end = t->top + t->height;
    if (t->capt_cy) _ksys_draw_bar(t->left, t->top, t->width, t->capt_cy, t->col_zag);
    if (t->capt_cy >= 9 && t->width >= 65) {
        char buf[48];
        if (t->tim_undo) snprintf(buf, sizeof(buf), "Row %5u   Undo %5u", t->cur_pos+1, t->tim_undo);
        else snprintf(buf, sizeof(buf), "Row %5u", t->cur_pos+1);
        unsigned columns = (t->width - 5) / 6;
        _ksys_draw_text(buf, t->left+5, t->top+(t->capt_cy-9)/2, strnlen(buf, columns),
                        t->col_txt & 0xffffff);
    }
    _ksys_draw_bar(t->left, y, t->width, end-y, t->col_bkg);
    if (t->p_scroll) scrollbar_v_draw(t->p_scroll);
    unsigned row = tl_first(t), i = tl_at(t, row);
    while (y < end) {
        unsigned h = end-y < t->img_cy ? end-y : t->img_cy;
        if (row == t->cur_pos)
            tl_icon(t, t->left, y, h, t->data_img_sys, tl_focused(t) ? 0 : 4);
        if (i <= 1) break;
        tl_row(t, i, y, h);
        y += t->img_cy;
        ++row;
        i = tl_after(t, i, 1);
    }
}

void tl_key(treelist *t, unsigned value)
{
    ksys_oskey_t k;
    k.val = value;
    if (!t || !t->data_nodes || k.state || !tl_focused(t)) return;
    /* As in tree_list.asm, AH holds a scan byte in raw input mode and
       a character otherwise. K64 ASCII events can also supply a separate
       scan byte. Keep the E0 prefix and release bytes out of ASCII lookup. */
    unsigned scan = k.ctrl_key;
    if (!scan && _ksys_get_key_input_mode() == KSYS_KEY_INPUT_MODE_SCANC) {
        scan = k.code;
    } else if (!scan) {
        switch (k.code) {
        case 13: scan = 28; break;
        case 32: scan = 57; break;
        case 178: scan = 72; break;
        case 177: scan = 80; break;
        case 176: scan = 75; break;
        case 179: scan = 77; break;
        case 182: scan = 83; break;
        case 184: scan = 73; break;
        case 183: scan = 81; break;
        }
    }
    switch (scan) {
    case 28: if (t->on_press) t->on_press(); return;
    case 57: tl_node_close_open(t); return;
    case 72: tl_cur_perv(t); return;
    case 80: tl_cur_next(t); return;
    case 73: case 81: {
        if (!t->p_scroll) return;
        long step = tl_rows(t);
        if (scan == 73) step = -step;
        long start = tl_first(t) + step;
        t->p_scroll->position = start < 0 ? 0 : start;
        tl_resize(t);
        tl_select(t, t->cur_pos + step);
        return;
    }
    }
    if (t->style & TL_KEY_NO_EDIT) return;
    switch (scan) {
    case 75: tl_node_lev_dec(t); break;
    case 77: tl_node_lev_inc(t); break;
    case 83: tl_node_delete(t); break;
    default: return;
    }
    tl_draw(t);
}

void tl_mouse(treelist *t)
{
    if (!t || !t->data_nodes || !t->img_cx || !t->img_cy) return;
    ksys_pos_t pos = _ksys_get_mouse_pos(KSYS_MOUSE_WINDOW_POS);
    unsigned buttons = _ksys_get_mouse_eventstate();
    int x = pos.x - (int)t->left;
    int y = pos.y - (int)t->top;
    scrollbar *s = t->p_scroll;
    if (s && (s->delta2 || ((unsigned)x >= t->width && (unsigned)x < t->width+s->size_x &&
                           (unsigned)y < t->height))) {
        scrollbar_v_mouse(s);
        if (s->redraw) {
            s->redraw = 0;
            tl_draw(t);
        }
        return;
    }
    if ((unsigned)x >= t->width || (unsigned)y >= t->height || y < t->capt_cy) {
        if ((buttons & 7) && t->el_focus && tl_focused(t)) {
            *(void **)t->el_focus = NULL;
            tl_draw(t);
        }
        return;
    }
    unsigned wheels = _ksys_get_mouse_wheels();
    int delta = (short)wheels;
    if (!delta) delta = (short)(wheels >> 16);
    if (delta) tl_select(t, (long)t->cur_pos + delta);
    if ((buttons & 0x01000000) && t->on_press) {
        t->on_press();
        return;
    }
    if (!(buttons & 0x100)) return;
    if (t->el_focus) *(void **)t->el_focus = t;
    unsigned row = tl_first(t) + (y - t->capt_cy) / t->img_cy;
    unsigned last = tl_limit(t, tl_count(t, 1));
    t->cur_pos = row > last ? last : row;
    unsigned i = tl_at(t, t->cur_pos);
    if (i > 1 && x / t->img_cx == t->data_nodes[i].lev + 1 && tl_is_parent(t, i))
        tl_node_close_open(t);
    else tl_draw(t);
}
