/* Mirror the native blitter-probe.asm cases through the original KTCC API. */
#include <sys/blitter.h>
#include <sys/ksys.h>
#include <stddef.h>

static uint32_t pixels[8][14];

static void odd_reverse(void)
{
    /* Match the assembly probe even when the linker moves this array.
       The low row's first BGRX pixel straddles a 4 KiB boundary. */
    static unsigned char storage[4096 + 3*137];
    unsigned char *rows = storage + ((4093u - (uintptr_t)storage) & 4095u);
    for (unsigned y = 0; y < 3; ++y)
        for (unsigned x = 0; x < 33; ++x) {
            uint32_t color = 0x8100f100u + (33*y+x)*0x10101u;
            for (unsigned i = 0; i < 4; ++i)
                rows[y*137+x*4+i] = (unsigned char)(color >> (8*i));
        }
    ksys_blitter_params_t p = {0};
    p.dst_x = 257;
    p.dst_y = 103;
    p.src_w = p.dst_w = 33;
    p.src_h = p.dst_h = 3;
    p.bitmap = rows + 2*137;
    p.pitch = (uint32_t)-137;
    _ksys_blitter(KSYS_BLIT_CLIENT_RELATIVE, &p);
    _ksys_blitter(KSYS_BLIT_CLIENT_RELATIVE, &p);
}

static void copy(uint32_t flags, int dx, int dy, unsigned w, unsigned h,
                 int sx, int sy, const void *data, int pitch)
{
    ksys_blitter_params_t p;
    p.dst_x = dx;
    p.dst_y = dy;
    p.dst_w = w;
    p.dst_h = h;
    p.src_x = sx;
    p.src_y = sy;
    p.src_w = 12;
    p.src_h = 8;
    if (pitch < 0) p.bitmap = data;
    else p.depth = (uintptr_t)data;
    p.pitch = pitch;
    _ksys_blitter(flags, &p);
}

int main(void)
{
    typedef char require_depth[offsetof(ksys_blitter_params_t, depth) == 32 ? 1 : -1];
    typedef char require_pitch[offsetof(ksys_blitter_params_t, pitch) == 40 ? 1 : -1];
    for (unsigned y = 0; y < 8; ++y)
        for (unsigned x = 0; x < 14; ++x)
            pixels[y][x] = 0x8100f100u + (14*y+x)*0x10101u;
    _ksys_start_draw();
    _ksys_create_window(110, 110, 320, 200, "Blitting", 0x294689, 0x34);
    const unsigned client = KSYS_BLIT_CLIENT_RELATIVE;
    copy(client, 8, 10, 7, 3, 2, 1, pixels, 56);
    copy(client | 0x30, -4, -1, 11, 6, -2, 2, pixels, 56);
    copy(client | 15, 20, 30, 10, 9, -3, -2, pixels, 56);
    copy(KSYS_BLIT_COPY, 100, 22, 6, 7, 3, 0, pixels, 56);
    copy(client, 317, 198, UINT32_MAX, UINT32_MAX, 1, 2, pixels, 56);
    copy(UINT32_MAX, 40, 50, 9, 6, 4, 5, pixels[7], -56);
    odd_reverse();

    /* Invalid inputs must leave every previously drawn pixel untouched. */
    _ksys_blitter(client, NULL);
    copy(client, INT32_MIN, INT32_MIN, 12, 8, 0, 0, NULL, 56);
    copy(client, 8, 10, 7, 3, 0, 0, pixels, 47);
    copy(client, 8, 10, 7, 3, 0, 0, pixels, -47);
    copy(client, 8, 10, 7, 3, 0, 0, (void *)UINTPTR_MAX, 56);
    copy(client, 8, 10, 0, 3, 0, 0, pixels, 56);
    _ksys_end_draw();
    _ksys_set_window_title((uintptr_t)pixels > UINT32_MAX ? "Blitter OK" : "Bad address");
    for (;;) {
        unsigned e = _ksys_wait_event();
        if (e == KSYS_EVENT_BUTTON || (e == KSYS_EVENT_KEY && _ksys_get_key().code == 'q'))
            return 0;
    }
}
