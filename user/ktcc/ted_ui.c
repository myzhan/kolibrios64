/* SPDX-License-Identifier: GPL-2.0-only
 * BoxLib TextEditor UI, ported from t_edit.asm (IgorA, 2021).
 * Import the archive scrollbar wrappers. They share the BOXLIB.K64 handle
 * and the same pointer sample as the editor's main mouse handler. */
#define K64_BUILD_BOX_LIB
#define scrollbar_v_draw native_scrollbar_v_draw
#define scrollbar_h_draw native_scrollbar_h_draw
#define scrollbar_v_mouse native_scrollbar_v_mouse
#define scrollbar_h_mouse native_scrollbar_h_mouse
#include <clayer/t_edit.h>
#undef scrollbar_v_draw
#undef scrollbar_h_draw
#undef scrollbar_v_mouse
#undef scrollbar_h_mouse
#include <stdio.h>
#include <string.h>

extern void scrollbar_v_draw(scrollbar *);
extern void scrollbar_h_draw(scrollbar *);
extern void scrollbar_v_mouse(scrollbar *);
extern void scrollbar_h_mouse(scrollbar *);

static unsigned td_min(unsigned a, unsigned b) { return a < b ? a : b; }
static unsigned td_max(unsigned a, unsigned b) { return a > b ? a : b; }
static unsigned td_sat(unsigned a, unsigned b) { return a > b ? a-b : 0; }
static unsigned td_rows(tedit *t)
{
    return t->rec_h ? td_sat(t->wnd_h, t->rec_t) / t->rec_h : 0;
}

static unsigned td_columns(tedit *t)
{
    return t->rec_w ? td_sat(t->wnd_w, t->rec_l) / t->rec_w : 0;
}

static unsigned td_first(scrollbar *s) { return s ? s->position : 0; }

static void td_scroll(scrollbar *s, long pos)
{
    if (s) s->position = pos < 0 ? 0 : td_min(pos, td_sat(s->max_area, s->cur_area));
}

static int td_focus(tedit *t)
{
    return !t->el_focus || *t->el_focus == t;
}

static void td_scroll_colors(tedit *t, scrollbar *s)
{
    if (!s) return;
    s->bckg_col = t->color_wnd_work;
    s->frnt_col = t->color_wnd_capt;
    s->line_col = t->color_wnd_bord;
}

/* scr_w is vertical and scr_h horizontal, as in box_lib.mac.
 * Leave room at the right edge for a cursor immediately after the text. */
void ted_init_scroll_bars(tedit *t, unsigned opt)
{
    if (!t) return;
    scrollbar *v = t->scr_w, *h = t->scr_h;
    if (opt & 1) {
        td_scroll_colors(t, v);
        td_scroll_colors(t, h);
    }
    if (opt & 2) {
        if (v) {
            v->start_x = t->wnd_l + t->wnd_w;
            v->start_y = t->wnd_t;
            v->size_y = t->wnd_h;
            v->cur_area = td_max(td_rows(t), 3);
        }
        if (h) {
            h->start_x = t->wnd_l + t->rec_l;
            h->start_y = t->wnd_t + t->wnd_h;
            h->size_x = td_sat(t->wnd_w, t->rec_l);
            h->cur_area = td_max(td_columns(t), 3) - 1;
        }
    }
    if (opt & 4) {
        unsigned rows = 1, width = 0, current = 0;
        for (unsigned i = 0; i < t->length; ++i) {
            if (t->tex[i] == '\r') {
                ++rows;
                width = td_max(width, current);
                current = 0;
            } else ++current;
        }
        if (v) v->max_area = td_max(rows, 30);
        if (h) h->max_area = td_max(td_max(width, current), h->max_area);
    }
    if (opt & 6) {
        td_scroll(v, td_first(v));
        td_scroll(h, td_first(h));
    }
}

static void td_normalize(tedit *t)
{
    int reverse = t->sel_y0 > t->sel_y1 ||
                  (t->sel_y0 == t->sel_y1 && t->sel_x0 > t->sel_x1);
    t->seln_x0 = reverse ? t->sel_x1 : t->sel_x0;
    t->seln_y0 = reverse ? t->sel_y1 : t->sel_y0;
    t->seln_x1 = reverse ? t->sel_x0 : t->sel_x1;
    t->seln_y1 = reverse ? t->sel_y0 : t->sel_y1;
}

static void td_selection(tedit *t, unsigned row, unsigned left, unsigned x, unsigned y)
{
    if (row < t->seln_y0 || row > t->seln_y1) return;
    unsigned end = td_columns(t);
    unsigned a = row == t->seln_y0 ? td_sat(t->seln_x0, left) : 0;
    unsigned b = row == t->seln_y1 ? td_min(end, td_sat(t->seln_x1, left)) : end;
    if (a < b)
        _ksys_draw_bar(x+a*t->rec_w, y, (b-a)*t->rec_w, t->rec_h, t->color_select);
}

static void td_draw_scrollbars(tedit *t)
{
    scrollbar *v = t->scr_w, *h = t->scr_h;
    if (h) {
        h->all_redraw = 1;
        scrollbar_h_draw(h);
        h->redraw = 0;
        _ksys_draw_bar(t->wnd_l, h->start_y, t->rec_l, h->size_y, t->color_wnd_capt);
        if (v) _ksys_draw_bar(v->start_x, h->start_y, v->size_x, h->size_y, t->color_wnd_capt);
    }
    if (v) {
        v->all_redraw = 1;
        scrollbar_v_draw(v);
        v->redraw = 0;
    }
}

static void td_status_text(tedit *t, unsigned dx, unsigned dy, const char *s)
{
    unsigned space = td_sat(t->wnd_w, dx);
    if (!s || t->rec_t < dy+9 || space < 6) return;
    unsigned len = strnlen(s, space/6);
    if (len) _ksys_draw_text(s, t->wnd_l + dx, t->wnd_t + dy, len,
                             t->color_wnd_bord & 0xffffff);
}

static void td_status(tedit *t)
{
    if (!t->rec_t) return;
    _ksys_draw_bar(t->wnd_l, t->wnd_t, t->wnd_w, t->rec_t, t->color_wnd_capt);
    char label[64];
    unsigned x = t->rec_l;
    snprintf(label, sizeof(label), "Rows   %04u", td_first(t->scr_w) + t->cur_y + 1);
    td_status_text(t, x, 3, label);
    snprintf(label, sizeof(label), "Cols   %04u", td_first(t->scr_h) + t->cur_x + 1);
    td_status_text(t, x+80, 3, label);
    if (t->tim_undo) {
        snprintf(label, sizeof(label), "Undo   %04u", t->tim_undo);
        td_status_text(t, x+160, 3, label);
    }
    unsigned copied = 0;
    if (t->buffer && t->buffer_size > 12) memcpy(&copied, t->buffer, sizeof(copied));
    if (copied > 12) {
        unsigned n = 0;
        while (n < copied-12 && n < 20 && n+12 < t->buffer_size && t->buffer[n+12] >= 32) {
            label[n] = t->buffer[n+12];
            ++n;
        }
        label[n] = 0;
        td_status_text(t, x+250, 3, "Buffer:");
        td_status_text(t, x+300, 3, label);
    }
    if (t->rec_t >= 22) {
        const char *word = ted_help_word(t);
        if (word) {
            /* The F1 keyword uses the syntax palette over the working
             * background. Its description uses the panel colors. */
            unsigned len = strnlen(word, td_sat(t->wnd_w, x)/6);
            /* Last byte of the original 48-byte TexColViv record. */
            unsigned index = t->key_words_data[48*t->help_id + 47];
            unsigned ink = index < t->colors_text_count ? t->text_colors[index] : t->color_wnd_text;
            if (len) {
                _ksys_draw_bar(t->wnd_l+x, t->wnd_t+13, len*6, 9, t->color_wnd_work);
                _ksys_draw_text(word, t->wnd_l+x, t->wnd_t+13, len, ink & 0xffffff);
                td_status_text(t, x+6*(len+1), 13, ted_help_text(t));
            }
        }
    }
}

/* CP866 documents have a single cell per byte. Keep the editor's own
 * spacing even if the user selected wider cells than the bitmap font. */
static void td_glyph(tedit *t, unsigned x, unsigned y, unsigned char c, unsigned ink)
{
    if (c == '\r') c = t->mode_invis ? t->symbol_new_line : ' ';
    if (c == '\t') c = t->mode_invis ? 26 : ' ';
    if (!c || c == ' ') return;
    unsigned font = t->font_size & 0x37000000;
    unsigned zoom = 1 + ((font >> 24) & 7);
    unsigned w = (font & 0x30000000 ? 8 : 6) * zoom;
    unsigned h = (font & 0x30000000 ? 16 : 9) * zoom;
    if (w > t->rec_w || h > t->rec_h) return;
    _ksys_draw_text((char *)&c, x+(w < t->rec_w), y+(h < t->rec_h), 1,
                    (ink & 0xffffff) | font);
}

static unsigned td_ink(tedit *t, unsigned offset)
{
    if (t->mode_color && t->colors && t->text_colors) {
        unsigned index = t->colors[offset];
        if (index && index < t->colors_text_count) return t->text_colors[index];
    }
    return t->color_wnd_text;
}

static int td_valid(tedit *t)
{
    return t && t->tex && t->wnd_l <= 65535 && t->wnd_t <= 65535 &&
           t->wnd_w <= 65535-t->wnd_l && t->wnd_h <= 65535-t->wnd_t &&
           td_rows(t) && td_columns(t);
}

void ted_draw(tedit *t)
{
    if (!td_valid(t)) return;
    unsigned top = td_first(t->scr_w), left = td_first(t->scr_h);
    unsigned x = t->wnd_l + t->rec_l, y = t->wnd_t + t->rec_t;
    unsigned cols = td_columns(t), rows = td_rows(t);
    unsigned offset = ted_offset(t, top, 0);
    td_normalize(t);
    td_status(t);
    _ksys_draw_bar(t->wnd_l, y, t->rec_l, t->wnd_h-t->rec_t, t->color_wnd_capt);
    _ksys_draw_bar(x, y, t->wnd_w-t->rec_l, t->wnd_h-t->rec_t, t->color_wnd_work);
    for (unsigned row = 0; row < rows; ++row, y += t->rec_h) {
        if (t->rec_l >= 27 && t->rec_h >= 9)
            _ksys_draw_number(top+row+1, t->wnd_l+3, y, 4, t->color_wnd_bord & 0xffffff);
        td_selection(t, top+row, left, x, y);
        unsigned start = offset;
        while (offset < t->length && t->tex[offset] != '\r') ++offset;
        if (offset < t->length) ++offset;
        unsigned count = td_min(cols, td_sat(offset-start, left));
        int cursor = row == t->cur_y && t->cur_x < cols;
        if (cursor) {
            unsigned width = t->cur_ins ? td_max(1, t->rec_w/4) : t->rec_w;
            _ksys_draw_bar(x+t->cur_x*t->rec_w, y, width, t->rec_h, t->color_cursor);
        }
        for (unsigned col = 0; col < count; ++col) {
            unsigned index = start + left + col;
            unsigned ink = cursor && col == t->cur_x ? t->color_cur_text : td_ink(t, index);
            td_glyph(t, x+col*t->rec_w, y, t->tex[index], ink);
        }
    }
    td_draw_scrollbars(t);
    if (t->fun_draw_panels) t->fun_draw_panels(t);
}

static void td_refresh(tedit *t)
{
    ted_draw(t);
    if (t->fun_draw_panel_buttons) t->fun_draw_panel_buttons(t);
}

static unsigned td_y(tedit *t) { return td_first(t->scr_w) + t->cur_y; }
static unsigned td_x(tedit *t) { return td_first(t->scr_h) + t->cur_x; }

static unsigned td_line_length(tedit *t, unsigned row)
{
    unsigned i = ted_offset(t, row, 0);
    unsigned end = i;
    while (end < t->length && t->tex[end] != '\r') ++end;
    return end-i;
}

/* The original cursor keys move one cell at a time. The five-cell left
 * margin of ted_go_to_pos only applies to explicit jumps and searches.
 * Horizontal cur_area is a last column, vertical cur_area a row count. */
static void td_move_cursor(tedit *t, unsigned row, unsigned col, int document_end)
{
    scrollbar *h = t->scr_h, *v = t->scr_w;
    unsigned right = h->cur_area, bottom = td_sat(v->cur_area, 1);
    if (col < h->position) h->position = col;
    else if (col-h->position > right) h->position = col-right;
    if (document_end) v->position = td_sat(row, bottom);
    else if (row < v->position) v->position = row;
    else if (row-v->position > bottom) v->position = row-bottom;
    h->max_area = td_max(h->max_area, h->position + right);
    t->cur_x = col - h->position;
    t->cur_y = row - v->position;
    h->redraw = v->redraw = 1;
}

/* Page movement changes the viewport and keeps the same screen row. */
static int td_move(tedit *t, unsigned scan, int ctrl, int shift)
{
    unsigned col = td_x(t), row = td_y(t);
    unsigned last = t->scr_w ? td_sat(t->scr_w->max_area, 1) : td_rows(t)-1;
    unsigned page = td_rows(t);
    switch (scan) {
    case 71:
        col = 0;
        if (ctrl) row = 0;
        break;
    case 79:
        if (ctrl) ted_coords(t, t->length, &row, &col);
        else col = td_line_length(t, row);
        break;
    case 72: if (row) --row; break;
    case 80: if (row < last) ++row; break;
    case 75:
        if (col) --col;
        else if (row) col = td_line_length(t, --row);
        break;
    case 77: if (col < INT_MAX) ++col; break;
    case 73: case 81: break;
    default: return 0;
    }
    if (shift && !t->drag_k) {
        t->sel_x0 = td_x(t);
        t->sel_y0 = td_y(t);
    }
    if (scan == 73 || scan == 81) {
        long delta = scan == 73 ? -(long)page : (long)page;
        td_scroll(t->scr_w, td_first(t->scr_w) + delta);
    } else {
        td_move_cursor(t, row, col, ctrl && scan == 79);
    }
    if (shift) {
        t->drag_k = 1;
        t->sel_x1 = td_x(t);
        t->sel_y1 = td_y(t);
    } else ted_unselect(t);
    td_refresh(t);
    return 1;
}

static int td_command(tedit *t, unsigned scan, int shift)
{
    unsigned command = 0;
    switch (scan) {
    case 24: command = 'O'; break;
    case 31: command = 'S'; break;
    case 33: command = 'F'; break;
    case 34: command = 'G'; break;
    case 35: command = 'H'; break;
    case 49: command = 'N'; break;
    case 30: ted_select_all(t); break;
    case 44:
        if (shift) ted_but_redo(t);
        else ted_but_undo(t);
        break;
    case 21: ted_but_redo(t); break;
    case 45: ted_but_cut(t); break;
    case 46: if (ted_but_copy(t)) ted_draw(t); break;
    case 47: ted_but_paste(t); break;
    default: return 0;
    }
    if (command) {
        if (t->fun_on_key_ctrl_all) t->fun_on_key_ctrl_all(t, command | (shift ? 256 : 0));
    }
    return 1;
}

static void td_edit(tedit *t, unsigned c, int back, int del)
{
    unsigned opt = TED_MOVE_CURSOR | TED_CHANGE_TIME;
    unsigned row = td_y(t), col = td_x(t);
    unsigned start = ted_offset(t, row, col), end = start;
    t->key_new = c;
    if (ted_is_select(t)) {
        td_normalize(t);
        start = ted_offset(t, t->seln_y0, t->seln_x0);
        end = ted_offset(t, t->seln_y1, t->seln_x1);
    }
    if (start == end) {
        unsigned line, column;
        ted_coords(t, start, &line, &column);
        int actual = line == row && column == col;
        if (back) {
            if (!actual) {
                td_move(t, 75, 0, 0);
                return;
            }
            if (!start) return;
            --start;
        } else if (del) {
            if (!actual || end >= t->length) return;
            ++end;
        } else if (actual && !t->cur_ins && end < t->length) {
            ++end;
        } else {
            /* The document layer inserts missing lines and spaces when
             * typing in a cell beyond the current end of the text. */
            ted_text_add(t, (const char *)&t->key_new, 1, opt);
            td_refresh(t);
            return;
        }
    }
    ted_replace_range(t, start, end, (const char *)&t->key_new, back || del ? 0 : 1, opt);
    td_refresh(t);
}

void ted_key(tedit *t, const unsigned char *table, unsigned control, unsigned key_value)
{
    if (!t || !t->tex || !td_focus(t)) return;
    ksys_oskey_t key;
    key.val = key_value;
    if (key.state) return;
    /* In native events the scan code is in ctrl_key. The original scan
     * input mode places it in AH and supplies a translation table. */
    int ctrl = !!(control & (TED_CTRL | KSYS_CONTROL_LCTRL | KSYS_CONTROL_RCTRL));
    unsigned scan = key.ctrl_key;
    if (!scan && (table || ctrl)) scan = key.code;
    if (scan == 199 || scan == 207) scan -= 128; /* legacy Ctrl+Home/End */
    if (scan >= 128 || scan == 42 || scan == 54 || scan == 58 || scan == 69 ||
        scan == 120) return;
    int shift = !!(control & (TED_SHIFT | KSYS_CONTROL_LSHIFT | KSYS_CONTROL_RSHIFT));
    if (scan == 59) {
        ted_show_help_f1(t);
        td_refresh(t);
        return;
    }
    if (scan == 61) {
        ted_but_find(t, TED_FIND_NEXT);
        if (t->fun_draw_panel_buttons) t->fun_draw_panel_buttons(t);
        return;
    }
    if (ctrl && td_command(t, scan, shift)) return;
    if (ctrl && scan != 71 && scan != 79) return;
    if (control & (TED_ALT | KSYS_CONTROL_LALT | KSYS_CONTROL_RALT)) return;
    if (td_move(t, scan, ctrl, shift)) return;
    unsigned c = table ? table[scan] : key.code;
    if (scan == 82 || (!scan && c == 185)) {
        t->cur_ins ^= 1;
        td_refresh(t);
        return;
    }
    int back = scan == 14 || c == 8;
    int del = scan == 83 || (!scan && c == 182);
    if (scan == 28) c = '\r';
    if (scan == 15) c = '\t';
    if (!back && !del && c != '\t' && c != '\r' && (c < 32 || c == 127)) return;
    td_edit(t, c, back, del);
}

static int td_on_bar(scrollbar *s, ksys_pos_t p)
{
    return s && ((unsigned)(p.x - s->start_x) < s->size_x &&
                 (unsigned)(p.y - s->start_y) < s->size_y);
}

static int td_bar_mouse(tedit *t, ksys_pos_t p)
{
    scrollbar *v = t->scr_w, *h = t->scr_h;
    scrollbar *s = NULL;
    if (v && v->delta2) s = v;
    else if (h && h->delta2) s = h;
    else if (td_on_bar(v, p)) s = v;
    else if (td_on_bar(h, p)) s = h;
    if (!s) return 0;
    if (s->max_area > s->cur_area) {
        if (s == v) scrollbar_v_mouse(s);
        else scrollbar_h_mouse(s);
        if (s->redraw) {
            s->redraw = 0;
            ted_draw(t);
        }
    }
    return 1;
}

/* Keep the absolute cursor position during wheel motion until a viewport
 * edge catches it. The original wheel step is three text rows. */
static void td_wheel(tedit *t, unsigned wheels)
{
    unsigned row = td_y(t), col = td_x(t);
    td_scroll(t->scr_w, (long)td_first(t->scr_w) + 3*(short)wheels);
    td_scroll(t->scr_h, (long)td_first(t->scr_h) + 3*(short)(wheels >> 16));
    t->cur_y = td_min(td_sat(row, td_first(t->scr_w)), td_rows(t)-1);
    t->cur_x = td_min(td_sat(col, td_first(t->scr_h)), td_columns(t)-1);
    ted_draw(t);
}

void ted_mouse(tedit *t)
{
    if (!td_valid(t)) return;
    ksys_pos_t p = _ksys_get_mouse_pos(KSYS_MOUSE_WINDOW_POS);
    unsigned buttons = _ksys_get_mouse_eventstate();
    if (!t->drag_m && td_bar_mouse(t, p)) return;
    if (t->drag_m && !(buttons & 1)) {
        t->drag_m = 0;
        td_refresh(t);
    }
    unsigned x = p.x - t->wnd_l - t->rec_l;
    unsigned y = p.y - t->wnd_t - t->rec_t;
    int inside = x < t->wnd_w - t->rec_l && y < t->wnd_h - t->rec_t;
    if (inside && (buttons & 0x101)) {
        if (t->el_focus) *t->el_focus = t;
        unsigned col = td_min(x/t->rec_w, td_columns(t)-1);
        unsigned row = td_min(y/t->rec_h, td_rows(t)-1);
        if (t->drag_m && col == t->cur_x && row == t->cur_y) return;
        t->cur_x = col;
        t->cur_y = row;
        if (!t->drag_m) {
            t->drag_k = 0;
            t->drag_m = 1;
            t->sel_x0 = td_x(t);
            t->sel_y0 = td_y(t);
        }
        t->sel_x1 = td_x(t);
        t->sel_y1 = td_y(t);
        ted_draw(t);
        return;
    }
    if (td_focus(t)) {
        unsigned wheels = _ksys_get_mouse_wheels();
        if (wheels) td_wheel(t, wheels);
    }
}
