#include <stdint.h>

extern long native_call(long, long, long, long, long);
extern unsigned key_event(void), click_event(void);
extern void present(unsigned, unsigned);
extern void draw_text(unsigned, unsigned, unsigned, const char *);
extern unsigned pixels[] __attribute__((visibility("hidden")));

struct Display { uint64_t flags, host, ticks; };
extern long query_display(struct Display *);

enum { WIDTH = 570, HEIGHT = 342, SYS_SYSTEM = 13, SYS_WAIT = 15,
       KEY = 1, CLICK = 2, CLOSE = 16, PLACE = 31, TITLE = 35, CLOSE_EVENTS = 72, DISPLAY_MODE = 94 };
enum { PREVIEW = 1, KEEP = 2, REVERT = 3, VIRTIO = 1, GOP = 2, MANUAL = 0x100,
       PENDING = 0x200, OWN_PREVIEW = 0x400 };
enum { PAPER = 0xf0f0f0, INK = 0x121212, GREY = 0xe2e4e8, WHITE = 0xffffff,
       BLUE = 0xdaeefa, ACCENT = 0x326684, RED = 0xb63a47 };

#define OS(n,a,b,c,d) native_call((n), (long)(a), (long)(b), (long)(c), (long)(d))

static struct Display display_info;
static long scanout, outcome;
static unsigned dimensions[2], focus_axis, replace_field;
static const unsigned presets[][2] = {
    {800,600}, {1024,768}, {1280,800}, {1600,900}, {1920,1080}, {2048,1536},
    {2560,1440}, {3840,2160}, {4096,3072},
};

static void box(unsigned x, unsigned y, unsigned w, unsigned h, unsigned color)
{
    for (unsigned row = y; row < y+h; ++row)
        for (unsigned col = x; col < x+w; ++col) pixels[row*WIDTH+col] = color;
}

static char *append(char *out, const char *value)
{
    while (*value) *out++ = *value++;
    *out = 0;
    return out;
}

static char *number(char *out, unsigned value)
{
    char reversed[10];
    unsigned n = 0;
    do { reversed[n++] = '0' + value%10; value /= 10; } while (value);
    while (n) *out++ = reversed[--n];
    *out = 0;
    return out;
}

static void size_text(char *out, unsigned width, unsigned height)
{
    number(append(number(out, width), " x "), height);
}

static void button(unsigned x, unsigned y, unsigned width, unsigned color, const char *text)
{
    box(x, y, width, 24, color);
    draw_text(x+8, y+4, INK, text);
}

static void draw(void)
{
    char text[48];
    box(0, 0, WIDTH, HEIGHT, PAPER);
    unsigned backend = display_info.flags & 255;
    if (scanout <= 0) draw_text(16, 16, RED, "No active display surface.");
    else {
        draw_text(16, 16, INK, backend == VIRTIO ? "VirtIO GPU" : "UEFI GOP");
        size_text(append(text, "Current: "), scanout & 65535, (unsigned)scanout >> 16);
        draw_text(16, 44, INK, text);
    }
    if (backend == GOP && scanout > 0) {
        draw_text(16, 78, INK, "Firmware selects the output mode at boot.");
        draw_text(16, 104, INK, "Ctrl+Alt+F9 cycles Fit, Fill and Safe Area.");
    } else if (backend == VIRTIO && scanout > 0) {
        draw_text(296, 16, ACCENT, display_info.flags & MANUAL ? "Manual size" : "Follow host");
        if (display_info.host) {
            size_text(append(text, "Host: "), display_info.host & 65535, display_info.host >> 16);
            draw_text(296, 44, INK, text);
        }
        for (unsigned i = 0; i < sizeof(presets)/sizeof(presets[0]); ++i) {
            unsigned w = presets[i][0], h = presets[i][1];
            size_text(text, w, h);
            button(16+183*(i%3), 84+38*(i/3), 171,
                   dimensions[0] == w && dimensions[1] == h ? BLUE : GREY, text);
        }
        draw_text(16, 210, INK, "Width");
        draw_text(170, 210, INK, "Height");
        number(text, dimensions[0]);
        button(70, 206, 84, focus_axis == 0 ? BLUE : WHITE, text);
        number(text, dimensions[1]);
        button(232, 206, 84, focus_axis == 1 ? BLUE : WHITE, text);
        if (display_info.flags & OWN_PREVIEW) {
            button(16, 250, 128, BLUE, "Keep");
            button(158, 250, 128, GREY, "Revert");
            append(number(append(text, "Reverting in "), (display_info.ticks+99)/100), " s");
            draw_text(16, 298, ACCENT, text);
        } else if (display_info.flags & PENDING) {
            draw_text(16, 254, INK, "Another window is previewing a mode.");
        } else {
            button(16, 250, 128, GREY, "Preview");
            button(158, 250, 128, GREY, "Follow host");
            const char *status = "F2 Preview   F3 Follow host";
            if (outcome == -1) status = "Enter a size from 320 x 240 to 4096 x 3072.";
            else if (outcome < 0) status = "The display could not switch modes.";
            draw_text(16, 298, outcome < 0 ? RED : INK, status);
        }
    }
    present(WIDTH, HEIGHT);
}

static void change(unsigned operation, unsigned size)
{
    outcome = OS(SYS_SYSTEM, DISPLAY_MODE, operation, size, 0);
    scanout = query_display(&display_info);
}

static void primary(void)
{
    if (display_info.flags & OWN_PREVIEW) change(KEEP, 0);
    else if (!(display_info.flags & PENDING)) {
        if (dimensions[0] == 0 || dimensions[1] == 0) outcome = -1;
        else change(PREVIEW, dimensions[0] | dimensions[1]<<16);
    }
}

static void secondary(void)
{
    if (display_info.flags & OWN_PREVIEW) change(REVERT, 0);
    else if (!(display_info.flags & PENDING)) change(PREVIEW, 0);
}

static void click(unsigned xy)
{
    unsigned x = xy & 65535, y = xy >> 16;
    if (y >= 250 && y < 274) {
        if (x >= 16 && x < 144) primary();
        if (x >= 158 && x < 286) secondary();
        return;
    }
    if ((display_info.flags & PENDING) || x < 16) return;
    if (y >= 84 && y < 184 && x < 553 && (y-84)%38 < 24 && (x-16)%183 < 171) {
        unsigned index = ((y-84)/38)*3+(x-16)/183;
        dimensions[0] = presets[index][0];
        dimensions[1] = presets[index][1];
        outcome = 0;
    } else if (y >= 206 && y < 230 && ((x >= 70 && x < 154) || (x >= 232 && x < 316))) {
        focus_axis = x >= 232;
        replace_field = 1;
    }
}

static int key(unsigned event, unsigned backend)
{
    unsigned scan = event >> 8, ch = event & 255;
    if (scan & 128) return 1;
    if (scan == 1) {
        if (!(display_info.flags & OWN_PREVIEW)) return 0;
        change(REVERT, 0);
        return 1;
    }
    if (backend != VIRTIO) return 1;
    if (scan == 0x1c || scan == 0x3c) primary();
    else if (scan == 0x3d) secondary();
    else if (!(display_info.flags & PENDING)) {
        if (scan == 15) { focus_axis ^= 1; replace_field = 1; }
        else if (scan == 14) { dimensions[focus_axis] /= 10; replace_field = 0; }
        else if (ch >= '0' && ch <= '9') {
            unsigned cur = replace_field ? 0 : dimensions[focus_axis];
            if (cur < 1000) dimensions[focus_axis] = cur*10 + ch-'0';
            replace_field = 0;
            outcome = 0;
        }
    }
    return 1;
}

int vmode_main(void)
{
    if (OS(SYS_SYSTEM, PLACE, WIDTH | HEIGHT<<16, 180 | 108<<16, 0) < 0) return 1;
    OS(SYS_SYSTEM, TITLE, "Video Mode", 10, 0);
    OS(SYS_SYSTEM, CLOSE_EVENTS, 1, 0, 0);
    scanout = query_display(&display_info);
    dimensions[0] = scanout > 0 ? scanout & 65535 : 1024;
    dimensions[1] = scanout > 0 ? (unsigned)scanout >> 16 : 768;
    replace_field = 1;
    for (;;) {
        draw();
        long events = OS(SYS_WAIT, KEY | CLICK | CLOSE, 40, 0, 0);
        scanout = query_display(&display_info);
        if (events < 0 || (events & CLOSE)) break;
        unsigned backend = display_info.flags & 255;
        if (events & KEY) { if (!key(key_event(), backend)) break; }
        if ((events & CLICK) && backend == VIRTIO) click(click_event());
    }
    if (display_info.flags & OWN_PREVIEW) change(REVERT, 0);
    return 0;
}
