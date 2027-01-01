#ifndef RW_CLAYER_H
#define RW_CLAYER_H
#include <stdlib.h>
#include "../../rasterworks.h"

// Keep the native client's import and layout checks around the calls made
// by the unmodified sample. countUTF8Z is its first call to the library.
static __typeof__(&drawText) rw_draw;

static long symbol(const char *name) {
    long address = PROC(29, rw_handle, name);
    if (address <= 0) exit(1);
    return address;
}

extern int x_size;

unsigned countUTF8Z(const char *text, int bytes) {
    rw_handle = PROC(23, "/LIB/RASTERWORKS.K64", 0);
    if (rw_handle <= 0) exit(1);
    rw_draw = (__typeof__(&drawText))symbol("drawText");
    __typeof__(&countUTF8Z) count = (__typeof__(&countUTF8Z))symbol("cntUTF-8");
    __typeof__(&charsFit) fit = (__typeof__(&charsFit))symbol("charsFit");
    __typeof__(&strWidth) width = (__typeof__(&strWidth))symbol("strWidth");
    if (symbol("countUTF8Z") != (long)count) exit(1);

    unsigned n = count(text, bytes);
    if (n != 14 || fit(x_size, 24) < n || width(n, 24) != 168) exit(1);
    return n;
}

__attribute__((noinline))
Layout drawText(Canvas *canvas, unsigned x, unsigned y, const void *text,
                unsigned n, unsigned argb, unsigned params) {
    Layout l = rw_draw(canvas, x, y, text, n, argb, params);
    if (l.start != x || l.width != ((params >> 8) & 255)) exit(1);
    return l;
}
#endif
