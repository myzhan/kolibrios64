#ifndef RW_KSYS_H
#define RW_KSYS_H
#include <stdlib.h>

enum { KSYS_EVENT_REDRAW = 1, KSYS_EVENT_BUTTON = 3 };
enum { KEY = 1, CLOSE = 16, REDRAW = 2048 };
extern unsigned read_key_scan(void);
extern long put_image24(const void *pixels, unsigned size, unsigned position);
static int placed;

__attribute__((noinline))
static int _ksys_get_event(void) {
    if (!placed) {
        // All six styles are already rendered into the private canvas.
        // The redraw loop only needs its pixels, not a library reference.
        unload_rasterworks();
        return KSYS_EVENT_REDRAW;
    }
    long events = native_call(15, REDRAW | KEY | CLOSE, -1, 0, 0);
    if (events < 0) exit(1);
    if (events & CLOSE) return KSYS_EVENT_BUTTON;
    if (events & REDRAW) return KSYS_EVENT_REDRAW;
    if ((events & KEY) && read_key_scan() == 1) return KSYS_EVENT_BUTTON;
    return 0;
}

// Close and Escape are the sole button sources in this sample. Native
// draws update the window backing store directly, with no button list.
static int _ksys_get_button(void) { return 1; }
static void _ksys_start_draw(void) {}
static void _ksys_end_draw(void) {}

__attribute__((noinline))
static void _ksys_create_window(unsigned x, unsigned y, unsigned w, unsigned h,
                                const char *title, unsigned bg, unsigned style) {
    // A redraw after moving the window must retain its new coordinates.
    if (!placed) {
        if (style & 0x10) {
            unsigned length = 0;
            while (title[length]) ++length;
            native_call(13, 35, (long)title, length, 0);
        }
        native_call(13, 72, 1, 0, 0);
        if (native_call(13, 31, w | h << 16, x | y << 16, 0) < 0) exit(1);
        placed = 1;
    }
    native_call(13, 157, w, h, bg);
}

static void _ksys_draw_bitmap(const void *pixels, unsigned x, unsigned y,
                               unsigned w, unsigned h) {
    if (put_image24(pixels, w << 16 | h, x << 16 | y) < 0) exit(1);
}
#endif
