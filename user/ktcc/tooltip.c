/* C port of Siemargl's BoxLib tooltip.asm (2016). A tooltip is drawn
 * directly on the client's canvas, with a saved copy of the covered area. */
#include <clayer/tooltip.h>
#include <clayer/box_background.h>
#include <stdlib.h>

static unsigned tip_char(const unsigned char *p, unsigned encoding)
{
    return encoding == 2 ? p[0] | ((unsigned)p[1] << 8) : *p;
}

/* Count CP866 bytes, UTF-16 words or UTF-8 scalars to match draw_text.
 * Keep empty lines, including a final blank line. */
static int tip_lines(tooltip *t, int draw)
{
    const unsigned char *line = t->txt, *p = line;
    unsigned encoding = (t->col_txt >> 28) & 3;
    unsigned step = encoding == 2 ? 2 : 1;
    unsigned width = t->font_sz >> 16, height = t->font_sz & 65535;
    unsigned count = 0, longest = 0, y = 0;
    if (!p) return 0;
    for (;;) {
        unsigned c = tip_char(p, encoding);
        if (c && c != '\r' && c != '\n') {
            if (encoding != 3 || (c & 0xc0) != 0x80) ++count;
            if (count > 2048) return 0; /* DRAW_TEXT_MAX_GLYPHS */
            p += step;
            continue;
        }
        if (count > longest) longest = count;
        if (draw && count && t->video_y + y < 32768)
            _ksys_draw_text((const char *)line, t->video_x, t->video_y + y,
                            count, t->col_txt & 0x37ffffff);
        y += height;
        if (y > 65535) return 0;
        if (!c) break;
        p += step;
        if (c == '\r' && tip_char(p, encoding) == '\n') p += step;
        line = p;
        count = 0;
    }
    if (!longest || longest * width > 65535) return 0;
    if (!draw) {
        t->video_w = longest * width;
        t->video_h = y;
    }
    return 1;
}

static void tip_hide(tooltip *t)
{
    t->tm_strt = 0;
    if (t->video_y && t->video)
        box_background_restore(t->video, t->video_x, t->video_y, t->video_w, t->video_h);
    t->video_y = 0;
}

void tooltip_delete(tooltip *first)
{
    for (tooltip *t = first; t; t = t->next) {
        tip_hide(t);
        free(t->video);
        t->video = NULL;
    }
}

int tooltip_init(tooltip *first)
{
    tooltip *slow = first, *fast = first;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return 0;
    }
    for (tooltip *t = first; t; t = t->next) {
        t->video = NULL;
        t->video_x = t->video_y = t->video_w = t->video_h = 0;
        t->mouse = t->tm_strt = 0;
    }
    for (tooltip *t = first; t; t = t->next) {
        unsigned color = t->col_txt;
        if (color & 0x20000000) color |= 0x10000000;
        t->font_sz = get_font_size(color);
        if (!tip_lines(t, 0) ||
            !(t->video = malloc((size_t)t->video_w * t->video_h * 4))) {
            tooltip_delete(first);
            return 0;
        }
    }
    return 1;
}

static int tip_inside(tooltip *t, ksys_pos_t p)
{
    return (unsigned)(p.x - t->zone_x) < t->zone_w &&
           (unsigned)(p.y - t->zone_y) < t->zone_h;
}

void tooltip_mouse(tooltip *first)
{
    ksys_pos_t p = _ksys_get_mouse_pos(KSYS_MOUSE_WINDOW_POS);
    unsigned blocked = (_ksys_get_mouse_eventstate() & 0x7ff) | _ksys_get_mouse_buttons();
    for (tooltip *t = first; t; t = t->next) {
        if (!blocked && t->video && tip_inside(t, p)) {
            t->mouse = p.val;
            if (!t->tm_strt) {
                unsigned now = _ksys_get_tick_count();
                t->tm_strt = now ? now : 1;
            }
            /* The list order decides which overlapping zone is active. */
            blocked = 1;
        } else {
            tip_hide(t);
        }
    }
}

void tooltip_test_show(tooltip *first)
{
    for (tooltip *t = first; t; t = t->next) {
        if (!t->tm_strt || !t->video) continue;
        /* A filtered mouse event can omit the move outside the client. */
        ksys_pos_t p = _ksys_get_mouse_pos(KSYS_MOUSE_WINDOW_POS);
        if (!tip_inside(t, p) || _ksys_get_mouse_buttons()) {
            tip_hide(t);
            return;
        }
        unsigned now = _ksys_get_tick_count();
        if (t->video_y || (int)(now - t->tm_strt) < t->tm_wait) return;

        int x = p.x, y = p.y + 20;
        if (!box_background_save(t->video, x, y, t->video_w, t->video_h)) return;
        t->video_x = x;
        t->video_y = y;
        _ksys_draw_bar(x, y, t->video_w, t->video_h, t->col_bkg);
        tip_lines(t, 1);
        return;
    }
}
