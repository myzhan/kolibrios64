/* Appended to the KTCC GUI runtime. K64 stores BGRX, while the original
 * mapping API exposes three bytes per pixel with no row padding. */
#include <sys/background.h>

static struct {
    unsigned char *pixels, *original;
    unsigned shape, bytes;
    long owner;
} bg;
static volatile int bg_busy;

static void bg_release(void)
{
    k64_call(10, 49, (long)bg.pixels, 0, 0);
    bg.pixels = bg.original = 0;
    bg.owner = 0;
}

/* Serialize metadata updates between the GUI threads. The lock is never
 * held by a caller editing pixels outside the runtime. */
static void bg_enter(void)
{
    for (;;) {
        int old = 0;
        __asm__ volatile("lock cmpxchgl %2,%1"
                         : "+a"(old), "+m"(bg_busy) : "r"(1) : "memory","cc");
        if (!old) break;
        _ksys_thread_yield();
    }
    if (bg.owner && !_ksys_get_thread_slot(bg.owner)) bg_release();
}

static void bg_leave(void)
{
    __asm__ volatile("" : : : "memory");
    bg_busy = 0;
}

/* The default and gradient source for 39.3 is the logical 1024x768
 * wallpaper cache, even on a display using a different video mode. */
static unsigned bg_shape(long info)
{
    return info ? (unsigned)info : (1024 | 768 << 16);
}

static int bg_read(unsigned char *dst, unsigned shape)
{
    long rect = ((shape & 65535) << 16) | (shape >> 16);
    if (SYS(169, dst, 0, rect).value) return 0;
    unsigned n = (shape & 65535) * (shape >> 16);
    for (unsigned i = 0; i < n; ++i) {
        dst[i*3] = dst[i*4];
        dst[i*3+1] = dst[i*4+1];
        dst[i*3+2] = dst[i*4+2];
    }
    return 1;
}

static void bg_sync(void)
{
    for (unsigned i = 0; i < bg.bytes; ++i)
        bg.pixels[i] = bg.original[i];
}

ksys_bitmap_t *_ksys_bg_get_map(void)
{
    bg_enter();
    if (!bg.pixels) {
        long info = SYS(126, 0, -1, 0).value;
        if (info >= 0) {
            bg.shape = bg_shape(info);
            unsigned n = (bg.shape & 65535) * (bg.shape >> 16);
            bg.bytes = n*3;
            long addr = k64_call(10, 48, n*7, 0, 0).value;
            if (addr > 0) {
                bg.pixels = (unsigned char *)addr;
                bg.original = bg.pixels + bg.bytes;
                if (bg_read(bg.original, bg.shape)) {
                    bg_sync();
                    bg.owner = _ksys_get_tid();
                    bg_leave();
                    return (ksys_bitmap_t *)addr;
                }
                bg_release();
            }
        }
    }
    bg_leave();
    return 0;
}

/* Fold only modified channels into the latest source. A read-only mapping
 * never replaces an independent update from another program. A resize by
 * an external publisher invalidates the map instead of reverting the size. */
static int bg_flush(void)
{
    if (!bg.pixels) return 1;
    long info = SYS(126, 0, -1, 0).value;
    if (info < 0 || bg_shape(info) != bg.shape) return 0;
    unsigned i = 0;
    while (i < bg.bytes && bg.pixels[i] == bg.original[i]) ++i;
    if (i == bg.bytes) return 1;

    long addr = k64_call(10, 48, bg.bytes / 3 * 4, 0, 0).value;
    if (addr <= 0) return 0;
    unsigned char *latest = (unsigned char *)addr;
    int ok = bg_read(latest, bg.shape);
    if (ok) {
        for (; i < bg.bytes; ++i)
            if (bg.pixels[i] != bg.original[i]) latest[i] = bg.pixels[i];
        if (info) ok = SYS(171, latest, 0, bg.bytes).value == 0;
        else ok = SYS(34, latest, bg.shape, 0x201).value == 0;
        if (ok) {
            for (i = 0; i < bg.bytes; ++i)
                bg.pixels[i] = bg.original[i] = latest[i];
        }
    }
    k64_call(10, 49, addr, 0, 0);
    return ok;
}

int _ksys_bg_close_map(ksys_bitmap_t *bitmap)
{
    int ok = 0;
    bg_enter();
    if (bitmap && (unsigned char *)bitmap == bg.pixels && bg.owner == _ksys_get_tid()) {
        ok = bg_flush();
        bg_release();
    }
    bg_leave();
    return ok;
}

void _ksys_bg_set_size(unsigned w, unsigned h)
{
    if (!w || !h || w > 4096 || h > 768 || (w > 1024 && h > 16)) return;
    bg_enter();
    if (!bg.pixels) {
        long info = SYS(126, 0, -1, 0).value;
        long addr = k64_call(10, 48, w*h*3, 0, 0).value;
        if (addr > 0) {
            /* Fresh anonymous pages are zeroed. Preserve the draw mode. */
            SYS(34, addr, w | (h << 16), (info >> 32) == 3 ? 0x203 : 0x201);
            k64_call(10, 49, addr, 0, 0);
        }
    }
    bg_leave();
}

void _ksys_bg_set_mode(unsigned mode)
{
    if (mode != KSYS_BG_MODE_PAVE && mode != KSYS_BG_MODE_STRETCH) return;
    bg_enter();
    SYS(170, mode == KSYS_BG_MODE_PAVE ? 1 : 3, 0, 0);
    bg_leave();
}

/* Function 15.2/5 uses linear BGR byte offsets. Preserve row crossings,
 * rejecting arithmetic overflow before narrowing to the native range. */
static unsigned long bg_offset(unsigned x, unsigned y, unsigned w)
{
    unsigned long index = x + (unsigned long)y * w;
    return index < 1024*768 ? index*3 : 1024*768*3;
}

void _ksys_bg_put_pixel(unsigned x, unsigned y, unsigned w, ksys_color_t color)
{
    unsigned long pos = bg_offset(x, y, w);
    bg_enter();
    if (bg.pixels) {
        if (pos < bg.bytes) {
            bg.pixels[pos] = color;
            bg.pixels[pos+1] = color >> 8;
            bg.pixels[pos+2] = color >> 16;
        }
    } else {
        SYS(172, pos, color, 0);
    }
    bg_leave();
}

void _ksys_bg_put_bitmap(ksys_bitmap_t *bitmap, unsigned long bytes,
                         unsigned x, unsigned y, unsigned w)
{
    unsigned long pos = bg_offset(x, y, w);
    if (!bitmap || !bytes || bytes > 1024*768*3 - pos) return;
    bg_enter();
    /* Have the kernel validate the entire caller buffer, including when
     * the source is part of the mapping itself. */
    if (bg_flush() && !SYS(171, bitmap, pos, bytes).value && bg.pixels &&
        bg_read(bg.original, bg.shape))
        bg_sync();
    bg_leave();
}

int _ksys_bg_get_damage(ksys_pos_t *first, ksys_pos_t *last)
{
    unsigned x, y, ready;
    if (!first || !last) return -1;
    /* Original 15.8. Native R8 distinguishes an empty accumulator from a
     * one-pixel update at the origin. Encode mov %r8d,%ecx as in read_key. */
    __asm__ volatile("mov $13, %%eax; mov $184, %%edi; syscall; .byte 0x44,0x89,0xc1"
                     : "=a"(x), "=d"(y), "=c"(ready) : : "edi","memory");
    current_window()->pending_events &= ~K64_EV_BACKGROUND;
    if (!ready) return 0;
    first->x = x >> 16;
    first->y = y >> 16;
    last->x = x;
    last->y = y;
    return 1;
}

void _ksys_bg_redraw_bar(ksys_pos_t a, ksys_pos_t b)
{
    if (a.x < 0 || a.y < 0 || a.x > b.x || a.y > b.y) return;
    ksys_pos_t last = _ksys_screen_size();
    if (b.x > last.x || b.y > last.y) return;
    bg_enter();
    if (bg_flush()) SYS(185, (a.x << 16) | b.x, (a.y << 16) | b.y, 0);
    bg_leave();
}

void _ksys_bg_redraw(void)
{
    ksys_pos_t first;
    first.val = 0;
    _ksys_bg_redraw_bar(first, _ksys_screen_size());
}
