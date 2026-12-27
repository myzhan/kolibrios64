/* programs/demos/gears/fps.c. The native event wait returns elapsed
 * centiseconds since boot. Keep the previous second's count visible when
 * repainting the complete framebuffer, including in fullscreen mode. */
static unsigned fps_value;

static unsigned Fps(unsigned long now)
{
    static unsigned long time2, timerend;
    static unsigned fps1;
    if (!timerend) time2 = timerend = now;
    unsigned elapsed = now - timerend;
    if (now - time2 < 100) ++fps1;
    else {
        fps_value = fps1;
        fps1 = 0;
        time2 = now;
    }
    timerend = now;
    return elapsed;
}

static void glyph(unsigned x, unsigned ch, unsigned fg, unsigned bg)
{
    for (unsigned row = 0; row < 9; ++row) {
        unsigned mask = font6[9 * ch + row];
        unsigned *dst = pixels + render_width * (8 + row) + x;
        for (unsigned i = 0; i < 6; ++i)
            dst[i] = (mask & (1u << i)) ? fg : bg;
    }
}

static void draw_fps(void)
{
    if (render_width < 354) return;
    for (unsigned i = 0; i < 4; ++i)
        glyph(300 + i * 6, "FPS:"[i], 0xffffff, 0);
    unsigned n = fps_value;
    for (unsigned i = 0; i < 4; ++i) {
        glyph(348 - i * 6, '0' + n % 10, 0xfafafa, 0x555555);
        n /= 10;
    }
}
