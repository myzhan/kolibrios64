/* SPDX-License-Identifier: BSD-3-Clause
 * MenuBar Macro for KolibriOS
 * Copyright (c) 2009, Marat Zakiyanov aka Mario79, aka Mario
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *     * Redistributions of source code must retain the above copyright
 *       notice, this list of conditions and the following disclaimer.
 *     * Redistributions in binary form must reproduce the above copyright
 *       notice, this list of conditions and the following disclaimer in the
 *       documentation and/or other materials provided with the distribution.
 *     * Neither the name of the <organization> nor the
 *       names of its contributors may be used to endorse or promote products
 *       derived from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY Marat Zakiyanov ''AS IS'' AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL <copyright holder> BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 * C port of programs/develop/libraries/box_lib/menubar.asm.
 */
#include <clayer/menubar.h>
#include <clayer/box_background.h>
#include <stdlib.h>
#include <string.h>

const unsigned version_menu_bar = 0x00010002;

static unsigned mb_start(unsigned pair) { return pair >> 16; }
static unsigned mb_size(unsigned pair) { return pair & 65535; }

menubar *kolibri_menubar(menubar *m, unsigned x_w, unsigned y_h,
                         unsigned short sub_w, unsigned short sub_h, char **items,
                         unsigned sel_font, unsigned unsel_font, unsigned top_bg,
                         unsigned top_select, unsigned sub_bg, unsigned sub_select)
{
    if (!m || !items || !items[0] || mb_start(y_h) + mb_size(y_h) > 65535) return NULL;
    size_t bytes = 0;
    for (char **it = items; *it; ++it) {
        size_t length = strlen(*it);
        if (length >= INT_MAX - bytes) return NULL;
        bytes += length + 1;
    }
    char *text = malloc(bytes + 1);
    if (!text) return NULL;
    char *tail = text;
    for (char **it = items; *it; ++it) {
        size_t length = strlen(*it) + 1;
        memcpy(tail, *it, length);
        tail += length;
    }
    *tail = 0;
    memset(m, 0, sizeof(*m));
    m->text_pointer = text;
    m->pos_pointer = text + strlen(text) + 1;
    m->text_end = tail;
    m->type = m->pos_pointer == tail;
    m->x_w = x_w;
    m->y_h = y_h;
    m->x_w1 = (x_w & 0xffff0000) | sub_w;
    m->y_h1 = ((mb_start(y_h) + mb_size(y_h)) << 16) | sub_h;
    m->interval = 16;
    m->font_height = 8;
    m->bckg_col = top_bg;
    m->frnt_col = top_select;
    m->menu_col = sub_bg;
    m->menu_sel_col = sub_select;
    m->bckg_text_col = unsel_font;
    m->frnt_text_col = sel_font;
    return m;
}

menubar *kolibri_new_menubar(unsigned x_w, unsigned y_h,
                             unsigned short sub_w, unsigned short sub_h, char **items,
                             unsigned sel_font, unsigned unsel_font, unsigned top_bg,
                             unsigned top_select, unsigned sub_bg, unsigned sub_select)
{
    menubar *m = malloc(sizeof(*m));
    if (kolibri_menubar(m, x_w, y_h, sub_w, sub_h, items, sel_font, unsel_font,
                        top_bg, top_select, sub_bg, sub_select)) return m;
    free(m);
    return NULL;
}

menubar *kolibri_menubar_def(menubar *m, unsigned x_w, unsigned y_h,
                             unsigned short sub_w, unsigned short sub_h, char **items)
{
    ksys_colors_table_t c;
    _ksys_get_system_colors(&c);
    return kolibri_menubar(m, x_w, y_h, sub_w, sub_h, items, c.work_button_text,
                           c.work_text, c.work_area, c.work_button,
                           c.grab_bar_button, c.work_button);
}

menubar *kolibri_new_menubar_def(unsigned x_w, unsigned y_h,
                                 unsigned short sub_w, unsigned short sub_h, char **items)
{
    menubar *m = malloc(sizeof(*m));
    if (kolibri_menubar_def(m, x_w, y_h, sub_w, sub_h, items)) return m;
    free(m);
    return NULL;
}

/* Validate the complete caption range before starting a modal event loop.
 * The title and item array may live in separate allocations. */
static int mb_layout(menubar *m)
{
    m->cursor_max = 0;
    m->y_h1 &= 0xffff0000;
    if (!m->text_pointer) return 0;
    if (m->type == 1) return 1;
    if (!m->pos_pointer || !m->text_end || !m->interval || !mb_size(m->x_w1)) return 0;
    unsigned count = 0;
    char *p = m->pos_pointer;
    while (p < m->text_end) {
        char *end = memchr(p, 0, m->text_end - p);
        if (!end || ++count > 65535 / m->interval) return 0;
        p = end + 1;
    }
    if (!count) return 0;
    m->cursor_max = count;
    if (m->cursor >= count) m->cursor = 0;
    m->y_h1 |= count * m->interval;
    return 1;
}

static void mb_row(menubar *m, unsigned x_w, unsigned y, unsigned height,
                   const char *s, unsigned bg, int active)
{
    unsigned x = mb_start(x_w), width = mb_size(x_w);
    unsigned color = (active ? m->frnt_text_col : m->bckg_text_col) & 0x37ffffff;
    unsigned scale = ((color >> 24) & 7) + 1;
    unsigned cell = (color & 0x30000000 ? 8 : 6) * scale;
    unsigned font = (color & 0x30000000 ? 16 : 9) * scale;
    if (!width || !height) return;
    _ksys_draw_bar(x, y, width, height, bg);
    if (width < 4 + cell || height < font || !s) return;
    unsigned top = m->font_height;
    if (top < font) top = font;
    if (top > height) top = height;
    unsigned len = strnlen(s, (width-4)/cell);
    if (len) _ksys_draw_text(s, x+4, y+(height-top)/2, len, color);
}

static void mb_title(menubar *m)
{
    mb_row(m, m->x_w, mb_start(m->y_h), mb_size(m->y_h), m->text_pointer,
           m->select ? m->frnt_col : m->bckg_col, m->select);
}

void menu_bar_draw(menubar *m)
{
    if (!m) return;
    mb_layout(m);
    mb_title(m);
}

static char *mb_item(menubar *m, unsigned index)
{
    char *p = m->pos_pointer;
    while (index--) p += strlen(p) + 1;
    return p;
}

static void mb_option(menubar *m, unsigned i, const char *s)
{
    int active = i == m->cursor;
    mb_row(m, m->x_w1, mb_start(m->y_h1)+i*m->interval, m->interval,
           s, active ? m->menu_sel_col : m->menu_col, active);
}

static void mb_highlight(menubar *m, unsigned next)
{
    if (next == m->cursor || next >= m->cursor_max) return;
    m->cursor_old = m->cursor;
    m->cursor = next;
    mb_option(m, m->cursor_old, mb_item(m, m->cursor_old));
    mb_option(m, next, mb_item(m, next));
}

/* Return 0 to continue tracking, 1 to accept or -1 to dismiss. */
static int mb_key(menubar *m)
{
    ksys_oskey_t key = _ksys_get_key();
    if (key.state) return 0;
    unsigned scan = key.ctrl_key;
    if (!scan) {
        if (key.code == 0xe0) { m->extended_key = 1; return 0; }
        scan = m->extended_key ? key.code : key.code == 13 ? 28 : key.code == 27 ? 1 : 0;
    }
    m->extended_key = 0;
    switch (scan) {
    case 72: if (m->cursor) mb_highlight(m, m->cursor-1); break;
    case 80: mb_highlight(m, m->cursor+1); break;
    case 71: case 73: mb_highlight(m, 0); break;
    case 79: case 81: mb_highlight(m, m->cursor_max-1); break;
    case 75: m->ret_key = 1; return -1;
    case 77: m->ret_key = 2; return -1;
    case 28: return 1;
    case 1: return -1;
    default: return (scan & 128) || scan == 42 || scan == 54 ? 0 : -1;
    }
    return 0;
}

static int mb_inside(ksys_pos_t pos, unsigned x_w, unsigned y_h)
{
    return pos.x - mb_start(x_w) < mb_size(x_w) && pos.y - mb_start(y_h) < mb_size(y_h);
}

/* The held mask is repeated while dragging. Only an edge should open or
 * commit a menu, otherwise a held click on the title immediately closes it. */
static int mb_pressed(menubar *m)
{
    unsigned event = _ksys_get_mouse_eventstate();
    m->mouse_keys_old = m->mouse_keys;
    m->mouse_keys = event & 31;
    return (event & 0x100) || (m->mouse_keys & ~m->mouse_keys_old & 1);
}

static int mb_popup_mouse(menubar *m)
{
    ksys_pos_t pos = _ksys_get_mouse_pos(KSYS_MOUSE_WINDOW_POS);
    int pressed = mb_pressed(m);
    if (!mb_inside(pos, m->x_w1, m->y_h1)) return pressed ? -1 : 0;
    mb_highlight(m, (pos.y - mb_start(m->y_h1)) / m->interval);
    return pressed;
}

static int mb_track(menubar *m)
{
    int status = 0;
    unsigned mask = _ksys_set_event_mask(KSYS_EVM_KEY | KSYS_EVM_MOUSE |
                                         KSYS_EVM_MOUSE_FILTER | KSYS_EVM_REDRAW);
    while (!status) {
        switch (_ksys_wait_event()) {
        case KSYS_EVENT_KEY: status = mb_key(m); break;
        case KSYS_EVENT_MOUSE: status = mb_popup_mouse(m); break;
        case KSYS_EVENT_BUTTON: case KSYS_EVENT_REDRAW: status = -1; break;
        }
    }
    _ksys_set_event_mask(mask);
    return status > 0;
}

void menu_bar_activate(menubar *m)
{
    if (!m || m->buf_adress) return;
    m->click = m->cursor_out = m->ret_key = m->extended_key = 0;
    m->out_select = NULL;
    if (!mb_layout(m)) return;
    if (m->type == 1) {
        m->click = m->cursor_out = 1;
        m->out_select = m->text_pointer;
        return;
    }
    unsigned x = mb_start(m->x_w1), y = mb_start(m->y_h1);
    unsigned w = mb_size(m->x_w1), h = mb_size(m->y_h1);
    if (w > INT_MAX / 4 / h || x+w > 65536 || y+h > 65536) return;
    m->buf_adress = malloc(w*h*4);
    if (!m->buf_adress) return;
    if (box_background_save(m->buf_adress, x, y, w, h)) {
        m->select = 1;
        mb_title(m);
        char *p = m->pos_pointer;
        for (unsigned i = 0; i < m->cursor_max; ++i) {
            mb_option(m, i, p);
            p += strlen(p) + 1;
        }
        if (mb_track(m)) {
            m->out_select = mb_item(m, m->cursor);
            m->cursor_out = m->cursor + 1;
        }
        box_background_restore(m->buf_adress, x, y, w, h);
        m->click = 1;
    }
    free(m->buf_adress);
    m->buf_adress = NULL;
    m->select = 0;
    mb_title(m);
}

void menu_bar_mouse(menubar *m)
{
    if (!m || m->buf_adress) return;
    m->click = 0;
    ksys_pos_t pos = _ksys_get_mouse_pos(KSYS_MOUSE_WINDOW_POS);
    int in = mb_inside(pos, m->x_w, m->y_h);
    int pressed = mb_pressed(m);
    if (in && (m->mouse_keys & 1) && m->get_mouse_flag) pressed = 1;
    if (in && pressed) {
        m->get_mouse_flag = 0;
        menu_bar_activate(m);
    } else if (in != m->select) {
        m->select = in;
        menu_bar_draw(m);
    }
}
