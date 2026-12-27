/* Client-relative background buffer for temporary BoxLib controls.
 * The caller owns w*h BGRX pixels and keeps the client layout unchanged
 * until restore. The screen read excludes the live desktop pointer. */
#ifndef K64_BOX_BACKGROUND_H
#define K64_BOX_BACKGROUND_H

#include <sys/ksys.h>

static inline int box_background_save(void *bgrx, int x, int y, int w, int h)
{
    ksys_thread_t t;
    if (!bgrx || x < 0 || y < 0 || w <= 0 || w > 65535 || h <= 0 || h > 65535 ||
        _ksys_thread_info(&t, KSYS_THIS_SLOT) < 0 ||
        x >= t.clientwidth || y >= t.clientheight) return 0;

    int width = t.clientwidth - x, height = t.clientheight - y;
    if (width > w) width = w;
    if (height > h) height = h;
    x += t.winx_start + t.clientx;
    y += t.winy_start + t.clienty;
    /* SYSTEM_SCREEN_OWNER. Avoid saving a covering window as our own. */
    if (k64_call(13, 166, x, y, 0) != t.slot_num_window_stack ||
        k64_call(13, 166, x + width - 1, y + height - 1, 0) != t.slot_num_window_stack)
        return 0;

    /* SYSTEM_SCREEN_READ_CLEAN accepts at most 4096 pixels. Clipped
       rows keep the original pitch for SYSTEM_BLIT_BITMAP on restore. */
    unsigned *dst = bgrx;
    int batch = width == w && width <= 4096 ? 4096 / width : 1;
    for (int row = 0; row < height; ) {
        int rows = height - row;
        if (rows > batch) rows = batch;
        for (int col = 0; col < width; ) {
            int n = width - col;
            if (n > 4096) n = 4096;
            unsigned xy = ((unsigned)(y + row) << 16) | (x + col);
            unsigned size = ((unsigned)rows << 16) | n;
            if (k64_call(13, 112, (long)(dst + col), xy, size) != n * rows * 4)
                return 0;
            col += n;
        }
        row += rows;
        dst += rows * w;
    }
    return 1;
}

static inline void box_background_restore(void *bgrx, int x, int y, int w, int h)
{
    ksys_draw_bitmap_palette(bgrx, x, y, w, h, 32, NULL, 0);
}

#endif
