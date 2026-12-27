/* SPDX-License-Identifier: GPL-2.0-only
 * Native port of IgorA's BoxLib t_edit.asm. Document offsets are stable
 * across allocation changes. Each edit stores only its removed and inserted
 * bytes, grouped by the original change-time flag.
 */
#define K64_BUILD_BOX_LIB
#include <clayer/t_edit.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

const unsigned version_text_edit = 6;
struct ted_change {
    struct ted_change *next;
    unsigned time, at, removed, added;
    unsigned row, col, new_row, new_col;
    char bytes[];
};

static void discard(struct ted_change **list)
{
    while (*list) {
        struct ted_change *c = *list;
        *list = c->next;
        free(c);
    }
}

static int reserve(tedit *t, unsigned length, int loading)
{
    unsigned long cap = t->max_chars;
    if (length <= cap && t->tex) return 1;
    if (length > cap) {
        if (t->increase_size) {
            unsigned long step = t->increase_size;
            cap += ((length - cap + step - 1) / step) * step;
        } else if (loading) cap = length;
        else return 0;
    }
    if (cap > 0x7fffffff) return 0;
    char *p = malloc(2 * (cap + 1));
    if (!p) return 0;
    if (t->tex) memcpy(p, t->tex, t->length);
    p[t->length] = 0;
    free(t->tex);
    t->tex = p;
    t->max_chars = cap;
    t->colors = (unsigned char *)p + cap + 1;
    return 1;
}

void ted_delete(tedit *t)
{
    if (!t) return;
    discard(&t->undo);
    discard(&t->redo);
    free(t->tex);
    free(t->arr_key_pos);
    if (t->buffer == t->own_buffer) t->buffer = NULL;
    free(t->own_buffer);
    t->own_buffer = t->syntax_file = t->colors = t->key_words_data = NULL;
    t->arr_key_pos = t->text_colors = NULL;
    t->tex = t->help_text_f1 = NULL;
    t->length = t->key_words_count = t->colors_text_count = 0;
    if (t->el_focus && *t->el_focus == t) *t->el_focus = NULL;
}

void ted_unselect(tedit *t)
{
    t->sel_x0 = t->sel_x1 = t->sel_y0 = t->sel_y1 = 0;
    t->drag_m = t->drag_k = 0;
}

void ted_clear(tedit *t, unsigned wipe)
{
    discard(&t->undo);
    discard(&t->redo);
    t->cur_x = t->cur_y = t->length = 0;
    t->tim_ch = t->tim_undo = t->tim_ls = t->tim_co = 0;
    t->help_id = ~0u;
    t->err_save = 0;
    ted_unselect(t);
    t->scr_w->position = t->scr_h->position = 0;
    t->scr_w->max_area = t->scr_h->max_area = 100;
    t->scr_w->redraw = t->scr_h->redraw = 1;
    if (wipe) memset(t->tex, 0, 2UL * (t->max_chars + 1));
    t->tex[0] = 0;
}

int ted_init(tedit *t)
{
    if (!t || t->tex || (t->buffer && t->buffer_size < 13)) return 0;
    if (!t->max_chars) {
        t->max_chars = 4096;
        if (!t->increase_size) t->increase_size = 4096;
    }
    if (!t->syntax_file_size) t->syntax_file_size = 4096;
    if (!t->buffer_size) t->buffer_size = 65536;
    if (t->buffer_size < 13) return 0;
    if (!t->scr_w) t->scr_w = &t->vertical;
    if (!t->scr_h) t->scr_h = &t->horizontal;
    if (!t->buffer_find) t->buffer_find = t->find_storage;
    if (!t->rec_w) t->rec_w = 8;
    if (!t->rec_h) t->rec_h = 16;
    if (!t->color_wnd_work && !t->color_wnd_text && !t->color_select) {
        t->color_wnd_work = 0xffffff;
        t->color_wnd_capt = 0xe4e4e4;
        t->color_wnd_bord = 0x555555;
        t->color_cur_text = 0xffffff;
        t->color_select = 0x90bbff;
    }
    t->syntax_capacity = t->syntax_file_size;
    t->arr_key_pos = calloc(1, 1024UL + t->syntax_capacity);
    if (!t->buffer) t->buffer = t->own_buffer = calloc(1, t->buffer_size);
    if (!t->buffer || !t->arr_key_pos || !reserve(t, 0, 0)) {
        ted_delete(t);
        return 0;
    }
    t->syntax_file = (unsigned char *)(t->arr_key_pos + 256);
    t->symbol_new_line = 13;
    ted_clear(t, 1);
    ted_init_scroll_bars(t, 3);
    return 1;
}

int ted_can_save(tedit *t) { return t->tim_ch - t->tim_undo != t->tim_ls; }

unsigned ted_offset(tedit *t, unsigned row, unsigned col)
{
    unsigned i = 0;
    while (i < t->length && row) if (t->tex[i++] == '\r') --row;
    while (i < t->length && col && t->tex[i] != '\r') { ++i; --col; }
    return i;
}

void ted_coords(tedit *t, unsigned offset, unsigned *row, unsigned *col)
{
    unsigned y = 0, start = 0;
    if (offset > t->length) offset = t->length;
    for (unsigned i = 0; i < offset; ++i)
        if (t->tex[i] == '\r') { ++y; start = i + 1; }
    *row = y;
    *col = offset - start;
}

static unsigned view(scrollbar *s, unsigned coord, unsigned margin)
{
    unsigned size = s->cur_area ? s->cur_area : 1;
    if (coord > 0x7fffffff) coord = 0x7fffffff;
    unsigned left = coord > margin ? coord - margin : 0;
    if (s->position > left) s->position = left;
    if (coord - s->position >= size) s->position = coord - size + 1;
    if (s->max_area < s->position + size) s->max_area = s->position + size;
    s->redraw = 1;
    return coord - s->position;
}

void ted_position(tedit *t, unsigned row, unsigned col)
{
    t->cur_x = view(t->scr_h, col, 5);
    t->cur_y = view(t->scr_w, row, 0);
}

static unsigned row_at(tedit *t) { return t->cur_y + t->scr_w->position; }
static unsigned col_at(tedit *t) { return t->cur_x + t->scr_h->position; }

static void redraw(tedit *t)
{
    if (t->wnd_w && t->wnd_h) ted_draw(t);
}

void ted_go_to_position(tedit *t, unsigned row, unsigned col)
{
    unsigned last, end;
    ted_coords(t, t->length, &last, &end);
    if (row) --row;
    ted_position(t, row > last ? last : row, col ? col - 1 : 0);
    redraw(t);
}

int ted_is_select(tedit *t)
{
    return t->drag_m != 1 && (t->sel_y0 != t->sel_y1 || t->sel_x0 != t->sel_x1);
}

static int selection(tedit *t, unsigned *start, unsigned *end)
{
    if (!ted_is_select(t)) return 0;
    int swap = t->sel_y0 > t->sel_y1 || (t->sel_y0 == t->sel_y1 && t->sel_x0 > t->sel_x1);
    t->seln_x0 = swap ? t->sel_x1 : t->sel_x0;
    t->seln_y0 = swap ? t->sel_y1 : t->sel_y0;
    t->seln_x1 = swap ? t->sel_x0 : t->sel_x1;
    t->seln_y1 = swap ? t->sel_y0 : t->sel_y1;
    *start = ted_offset(t, t->seln_y0, t->seln_x0);
    *end = ted_offset(t, t->seln_y1, t->seln_x1);
    return *start < *end;
}

static void select_bytes(tedit *t, unsigned start, unsigned end)
{
    ted_unselect(t);
    ted_coords(t, start, &t->sel_y0, &t->sel_x0);
    ted_coords(t, end, &t->sel_y1, &t->sel_x1);
}

void ted_select_all(tedit *t)
{
    select_bytes(t, 0, t->length);
    redraw(t);
    if (t->fun_draw_panel_buttons) t->fun_draw_panel_buttons(t);
}

static void splice(tedit *t, unsigned at, unsigned remove, const char *p, unsigned n)
{
    memmove(t->tex + at + n, t->tex + at + remove, t->length - at - remove + 1);
    if (n) memcpy(t->tex + at, p, n);
    t->length = t->length - remove + n;
}

static void changed(tedit *t, unsigned y, unsigned x)
{
    ted_unselect(t);
    t->help_id = ~0u;
    ted_init_scroll_bars(t, 4);
    ted_position(t, y, x);
    ted_text_colored(t);
}

int ted_replace_range(tedit *t, unsigned start, unsigned end, const char *p,
                      unsigned n, unsigned opt)
{
    if (start > end || end > t->length || (!p && n) ||
        n > 0x7fffffff - (t->length - (end - start))) return 0;
    if (start == end && !n) return 1;
    unsigned removed = end - start, now = t->tim_ch - t->tim_undo;
    struct ted_change *c = malloc(sizeof(*c) + removed + (size_t)n);
    if (!c) return 0;
    c->row = row_at(t);
    c->col = col_at(t);
    c->at = start;
    c->removed = removed;
    c->added = n;
    if (removed) memcpy(c->bytes, t->tex + start, removed);
    if (n) memcpy(c->bytes + removed, p, n);
    if (!reserve(t, t->length - removed + n, 0)) { free(c); return 0; }
    /* Dropping a saved redo branch must not mark an unrelated edit clean. */
    if (t->tim_ls > now || (now && now == t->tim_ls && !(opt & TED_CHANGE_TIME)))
        t->tim_ls = ~0u;
    discard(&t->redo);
    t->tim_undo = 0;
    c->time = t->tim_ch = now + !!(opt & TED_CHANGE_TIME);
    splice(t, start, removed, c->bytes + removed, n);
    c->new_row = c->row;
    c->new_col = c->col;
    if (opt & TED_MOVE_CURSOR) ted_coords(t, start + n, &c->new_row, &c->new_col);
    unsigned y = c->new_row, x = c->new_col;
    if (c->time) { c->next = t->undo; t->undo = c; }
    else free(c);
    changed(t, y, x);
    return 1;
}

int ted_text_add(tedit *t, const char *p, unsigned len, unsigned opt)
{
    if (!p || !len) return 0;
    unsigned y = row_at(t), x = col_at(t), row, col;
    unsigned at = ted_offset(t, y, x);
    ted_coords(t, at, &row, &col);
    unsigned lines = y - row, spaces = lines ? x : x - col;
    if (!lines && !spaces) return ted_replace_range(t, at, at, p, len, opt);
    size_t size = (size_t)len + lines + spaces;
    if (size > 0x7fffffff || (!t->increase_size && size > t->max_chars - t->length)) return 0;
    char *s = malloc(size);
    if (!s) return 0;
    memset(s, '\r', lines);
    memset(s + lines, ' ', spaces);
    memcpy(s + lines + spaces, p, len);
    int ok = ted_replace_range(t, at, at, s, size, opt);
    free(s);
    return ok;
}

static int history(tedit *t, int redo)
{
    struct ted_change **src = redo ? &t->redo : &t->undo;
    struct ted_change **dst = redo ? &t->undo : &t->redo;
    struct ted_change *c = *src;
    if (!c) return 0;
    unsigned time = c->time;
    do {
        c = *src;
        *src = c->next;
        if (redo) splice(t, c->at, c->removed, c->bytes + c->removed, c->added);
        else splice(t, c->at, c->added, c->bytes, c->removed);
        c->next = *dst;
        *dst = c;
    } while (*src && (*src)->time == time);
    if (redo) --t->tim_undo;
    else ++t->tim_undo;
    changed(t, redo ? c->new_row : c->row, redo ? c->new_col : c->col);
    redraw(t);
    if (t->fun_draw_panel_buttons) t->fun_draw_panel_buttons(t);
    return 1;
}

int ted_but_undo(tedit *t) { return history(t, 0); }
int ted_but_redo(tedit *t) { return history(t, 1); }

static unsigned upper(unsigned c)
{
    if ((c >= 'a' && c <= 'z') || (c >= 0xa0 && c <= 0xaf)) return c - 32;
    if (c >= 0xe0 && c <= 0xef) return c - 80;
    if (c >= 0xf0 && c <= 0xf7) return c & ~1u;
    return c;
}

static unsigned lower(unsigned c)
{
    if ((c >= 'A' && c <= 'Z') || (c >= 0x80 && c <= 0x8f)) return c + 32;
    if (c >= 0x90 && c <= 0x9f) return c + 80;
    if (c >= 0xf0 && c <= 0xf7) return c | 1;
    return c;
}

static int word_char(unsigned char c)
{
    return (c >= '0' && c <= '9') || upper(c) != lower(c) || c == '_';
}

void ted_but_select_word(tedit *t)
{
    unsigned at = ted_offset(t, row_at(t), col_at(t));
    if (at >= t->length) return;
    unsigned a = at, b = at + 1, color = t->colors[at];
    if (color) {
        while (a && t->colors[a-1] == color) --a;
        while (b < t->length && t->colors[b] == color) ++b;
    } else if (word_char(t->tex[at])) {
        while (a && word_char(t->tex[a-1])) --a;
        while (b < t->length && word_char(t->tex[b])) ++b;
    }
    select_bytes(t, a, b);
    redraw(t);
    if (t->fun_draw_panel_buttons) t->fun_draw_panel_buttons(t);
}

enum { UP, DOWN, REVERSE, CONVERT };
static int transform(tedit *t, unsigned op, const unsigned char *table)
{
    unsigned a = 0, b = t->length, count = 0;
    if (op != CONVERT && !selection(t, &a, &b)) return 0;
    if (a == b) return 0;
    char *p = malloc(b - a);
    if (!p) return 0;
    for (unsigned i = a; i < b; ++i) {
        unsigned char c = t->tex[i], v = c;
        if (op == UP) v = upper(c);
        if (op == DOWN) v = lower(c);
        if (op == REVERSE) v = t->tex[b - 1 - (i - a)];
        if (op == CONVERT && table[c]) v = table[c];
        p[i - a] = v;
        count += v != c;
    }
    if (count) {
        if (!ted_replace_range(t, a, b, p, b - a, TED_CHANGE_TIME)) count = 0;
        else if (op != CONVERT) select_bytes(t, a, b);
    }
    free(p);
    redraw(t);
    return count;
}

int ted_but_sumb_upper(tedit *t) { return transform(t, UP, NULL); }
int ted_but_sumb_lover(tedit *t) { return transform(t, DOWN, NULL); }
int ted_but_reverse(tedit *t) { return transform(t, REVERSE, NULL); }
int ted_but_convert_by_table(tedit *t, const unsigned char *table)
{
    return table ? transform(t, CONVERT, table) : 0;
}

int ted_but_find(tedit *t, unsigned opt)
{
    const unsigned char *key = (const unsigned char *)t->buffer_find;
    size_t n = key ? strlen(t->buffer_find) : 0;
    unsigned a, b, dir = opt & 255;
    unsigned at = ted_offset(t, row_at(t), col_at(t));
    if (!n || n > t->length || dir > TED_FIND_FIRST) goto failed;
    if (dir == TED_FIND_FIRST) at = selection(t, &a, &b) ? b : 0;
    if (dir == TED_FIND_PREV) {
        if (selection(t, &a, &b)) {
            if (!a) goto failed;
            at = a - 1;
        }
        if (at > t->length - n) at = t->length - n;
    }
    while (at <= t->length - n) {
        unsigned i = 0;
        for (; i < n; ++i) {
            unsigned c = (unsigned char)t->tex[at + i], k = key[i];
            if (opt & TED_FIND_NOCASE) { c = upper(c); k = upper(k); }
            if (c != k) break;
        }
        if (i == n) {
            select_bytes(t, at, at + n);
            ted_position(t, t->sel_y1, t->sel_x1);
            if (!(opt & TED_FIND_SILENT)) redraw(t);
            return 1;
        }
        if (dir == TED_FIND_PREV) {
            if (!at) break;
            --at;
        } else ++at;
    }
failed:
    if (!(opt & TED_FIND_SILENT) && t->fun_find_err) t->fun_find_err(t);
    return 0;
}

int ted_but_replace(tedit *t, const char *text, unsigned opt, unsigned new_time)
{
    unsigned a, b;
    if (!text || !ted_but_find(t, opt | TED_FIND_SILENT) || !selection(t, &a, &b)) return 0;
    size_t len = strlen(text);
    if (len > 0x7fffffff) return 0;
    return ted_replace_range(t, a, b, text, len, TED_MOVE_CURSOR | (new_time ? TED_CHANGE_TIME : 0));
}

/* Collapse CRLF and LF to one editor cell. Clipboard text and ordinary
 * files share this path, including empty lines and a trailing newline. */
static unsigned normalize(char *p, unsigned length)
{
    unsigned n = 0;
    for (unsigned i = 0; i < length; ++i) {
        char c = p[i];
        if (c == '\r' && i + 1 < length && p[i+1] == '\n') ++i;
        p[n++] = c == '\n' ? '\r' : c;
    }
    p[n] = 0;
    return n;
}

static void clip_header(tedit *t, unsigned bytes)
{
    unsigned h[3] = {12 + bytes, 0, 1};
    memcpy(t->buffer, h, 12);
    t->buffer[12 + bytes] = 0;
}

int ted_but_copy(tedit *t)
{
    unsigned a, b;
    if (!selection(t, &a, &b)) return 0;
    unsigned bytes = b - a;
    for (unsigned i = a; i < b; ++i) bytes += t->tex[i] == '\r';
    if (bytes > t->buffer_size - 13) return 0;
    unsigned char *p = t->buffer + 12;
    for (unsigned i = a; i < b; ++i) {
        *p++ = t->tex[i];
        if (t->tex[i] == '\r') *p++ = '\n';
    }
    clip_header(t, bytes);
    k64_call(13, 131, (long)(t->buffer + 12), bytes, 1);
    if (t->fun_draw_panel_buttons) t->fun_draw_panel_buttons(t);
    return 1;
}

int ted_but_cut(tedit *t)
{
    unsigned a, b;
    if (!selection(t, &a, &b) || !ted_but_copy(t)) return 0;
    if (!ted_replace_range(t, a, b, NULL, 0, TED_MOVE_CURSOR | TED_CHANGE_TIME)) return 0;
    redraw(t);
    return 1;
}

int ted_but_paste(tedit *t)
{
    unsigned meta[2], n = 0, a, b;
    unsigned long revision;
    char *p = malloc(t->buffer_size - 12);
    if (!p) return 0;
    long count = k64_clip_count(&revision);
    while (count > 0) {
        long r = k64_clip_read(--count, p, t->buffer_size - 13, revision, meta);
        if (r == -12) break;
        if (r > 0 && meta[0] == 0 && meta[1] == 1) {
            n = r;
            if (!p[n-1]) --n;
            if (!n) continue;
            memcpy(t->buffer + 12, p, n);
            clip_header(t, n);
            break;
        }
    }
    if (!n) {
        unsigned h[3];
        memcpy(h, t->buffer, 12);
        if (h[0] > 12 && h[0] < t->buffer_size && !h[1] && h[2] == 1) {
            n = h[0] - 12;
            memcpy(p, t->buffer + 12, n);
        }
    }
    n = normalize(p, n);
    unsigned flags = TED_MOVE_CURSOR | TED_CHANGE_TIME;
    int ok = n && (selection(t, &a, &b) ? ted_replace_range(t, a, b, p, n, flags)
                                         : ted_text_add(t, p, n, flags));
    free(p);
    if (ok) {
        redraw(t);
        if (t->fun_draw_panel_buttons) t->fun_draw_panel_buttons(t);
    }
    return ok;
}

extern char *ted_unpack(unsigned char *src, unsigned bytes, unsigned *size);

int ted_open_file(tedit *t, void *request, const char *name)
{
    (void)request;
    FILE *f = fopen(name, "rb");
    if (!f) return 1;
    long size = fseek(f, 0, SEEK_END) ? -1 : ftell(f);
    if (size < 0 || size > 0x7fffffff || fseek(f, 0, SEEK_SET)) { fclose(f); return 1; }
    char *p = malloc(size + 1);
    int ok = p && fread(p, 1, size, f) == (size_t)size;
    fclose(f);
    if (!ok) { free(p); return 1; }
    unsigned n = size;
    if (n >= 4 && !memcmp(p, "KPCK", 4)) {
        char *out = ted_unpack((unsigned char *)p, n, &n);
        free(p);
        if (!out) return 1;
        p = out;
    }
    n = normalize(p, n);
    if (!reserve(t, n, 1)) { free(p); return 1; }
    ted_clear(t, 0);
    memcpy(t->tex, p, n + 1);
    free(p);
    t->length = n;
    changed(t, 0, 0);
    redraw(t);
    return 0;
}

int ted_save_file(tedit *t, void *request, const char *name)
{
    (void)request;
    /* SYS_MUTATE stages all chunks before replacing the destination. */
    long rc = name && *name ? k64_call(11, 6, (long)name, 0, 0) : -1;
    if (!rc) {
        for (unsigned i = 0; i < t->length; ) {
            unsigned n = t->length - i;
            if (n > 32768) n = 32768;
            rc = k64_call(11, 7, (long)(t->tex + i), n, 0);
            if (rc < 0) break;
            i += n;
        }
        if (rc >= 0) rc = k64_call(11, 8, 0, 0, 0);
        if (rc) k64_call(11, 9, 0, 0, 0);
    }
    t->err_save = rc < 0 ? -rc : rc;
    if (rc) {
        if (t->fun_save_err) t->fun_save_err(t);
        return 1;
    }
    t->tim_ls = t->tim_ch - t->tim_undo;
    return 0;
}
