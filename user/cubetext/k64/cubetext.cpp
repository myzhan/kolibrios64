// C++17 K64 backend for iadn's Cubetext. Only the target adapter knows
// about native events, the dynamically allocated display and @ss.
extern "C" {
long native_call(long, long, long, long, long);
long acquire(), show_full(int, unsigned *), clock_ticks();
void present(int, int), draw_text(int, int, unsigned, const char *);
int key_event(), click_event();
extern unsigned *frame;
extern int frame_w;
void tgl_open(unsigned *, int, int, void *, __SIZE_TYPE__);
}

[[noreturn]] static void fail() {
    native_call(0, 1, 0, 0, 0);
    __builtin_unreachable();
}

#include "resource.hpp"
#include "bmp.cpp"
#include "fps.cpp"
// File and pixel storage live outside the resizable frame and GL arena.
// Reuse the decoded RGB data while the application changes display modes.
static unsigned char *logo_pixels;
static int logo_width, logo_height;
#define main cube_application
#include "main.cpp"
#undef main

static_assert(sizeof(process_table_entry_) == sizeof(process_slot));
static_assert(sizeof(BITMAPFILEHEADER) == 14 && sizeof(BITMAPINFOHEADER) == 40);

struct Display {
    GLuint id;
    int height;
    bool active, full, saver;
    long activity;
};
static Display display;
static bool use_scans, placed;
static int header_height() { return display.saver ? 0 : 20; }

static void release() {
    if (display.full) native_call(13, 28, 3, 0, 0);
    display.full = false;
}

// TinyGL owns one context. Its color plane precedes the private arena
// containing the depth plane, generated texture and GL state.
static bool activate(int w, int h) {
    if (w < 8 || h <= 20 || w > 8192 || h > 8192) return false;
    size_t words = (size_t(w) * h + 3) & ~size_t(3);
    size_t arena = words * 2 + (1 << 20);
    if (display.active) {
        glClose();
        display.active = false;
    }
    long address = native_call(13, 57, words * 4 + arena, 0, 0);
    if (address <= 0) return false;
    frame = reinterpret_cast<unsigned *>(address);
    frame_w = w;
    display.height = h;
    int top = header_height();
    tgl_open(frame + top * w, w, h - top, frame + words, arena);
    display.active = true;
    return true;
}

static bool fullscreen() {
    long size = acquire();
    if (size < 0) return false;
    display.full = true;
    if (activate(size & 65535, size >> 16)) return true;
    release();
    return false;
}

static void window() {
    release();
    if (!activate(win.dx, win.dy)) fail();
}

static KOSGLContext kosglCreateContext(int, int) {
    // The original declares a pointer but does not allocate its GLuint.
    TexObj = &display.id;
    return &display;
}
static void kosglMakeCurrent(int x, int y, int w, int h, KOSGLContext ctx) {
    if (ctx != &display || x != 0) fail();
    if (ctx->saver) {
        if (!fullscreen()) fail();
    } else if (!activate(w, h + y)) fail();
}
static void kosglDestroyContext(KOSGLContext ctx) {
    if (ctx->active) glClose();
    ctx->active = false;
    release();
    native_call(13, 57, 0, 0, 0);
    frame = nullptr;
}

static void __menuet__get_process_table(process_table_entry *p, int slot) {
    if (slot != -1) fail();
    p->winx_size = frame_w;
    p->winy_size = display.height;
}

struct Label {
    int x, y, n;
    unsigned color;
    const char *text;
};
static Label labels[4];
static int label_count;
static char digits[] = "0000";
static Label counter = {334, 2, 4, 0xffffff, nullptr};
static unsigned bar_color;
static void __menuet__window_redraw(int stage) {
    if (stage == 1) label_count = 0;
}
static void __menuet__define_window(int x, int y, int w, int h, unsigned, int, int) {
    if (placed) return;
    if (native_call(13, 31, w | (h << 16), x | (y << 16), 0) < 0) fail();
    native_call(13, 72, 1, 0, 0);
    placed = true;
}
static void __menuet__write_text(int x, int y, unsigned color, const char *text, int n) {
    // Center K64's 8x16 font in the original 20-pixel title strip.
    if (label_count < 4) labels[label_count++] = {x, y - 6, n, color & 0xffffff, text};
}

static void label(const Label &l) {
    if (l.x >= 0 && l.x + 8 * l.n <= frame_w)
        draw_text(l.x, l.y, l.color, l.text);
}
static void overlay() {
    for (int i = 0; i < frame_w * header_height(); ++i) frame[i] = 0;
    for (int i = 0; i < label_count; ++i) label(labels[i]);
    if (counter.x + 32 <= frame_w) {
        for (int y = counter.y; y < counter.y + 16; ++y)
            for (int x = counter.x; x < counter.x + 32; ++x)
                frame[y * frame_w + x] = bar_color;
        counter.text = digits;
        label(counter);
    }
}

static long activity() { return native_call(13, 41, 0, 0, 0); }
static void kosglSwapBuffers() {
    if (!display.saver) overlay();
    else if (display.activity < 0) display.activity = activity();
    if (display.full) {
        if (show_full(display.height, frame) < 0) {
            if (display.saver) fail();
            window();
            init_texture();
        }
    } else present(frame_w, display.height);
}

static int __menuet__check_for_event() {
    if (FullScreen && !display.full) {
        FullScreen = 0;
        skin = 3;
        return 1;
    }
    long events = native_call(15, 2048 | 16 | 2 | 1, 1, 0, 0);
    if (events < 0 || (events & 16)) return 3;
    if (events & 2) click_event();
    if (display.saver) {
        if (events & 1) {
            unsigned scan = (key_event() >> 8) & 255;
            if (!(scan & 128)) return 3;
            // A Run-dialog Enter release can follow the first frame.
            if (scan == 0x9c) display.activity = activity();
        }
        if (activity() != display.activity) return 3;
    } else if (events & 1) return 2;
    return events & 2048 ? 1 : 0;
}
static int __menuet__getkey() {
    unsigned key = key_event();
    return use_scans ? (key >> 8) & 255 : key & 255;
}

static int SysCall(int op) {
    if (op != 14) fail();
    unsigned size = native_call(13, 9, 0, 0, 0);
    return ((size & 65535) - 1) << 16 | ((size >> 16) - 1);
}
static int SysCall(int op, int sub) {
    if (op != 26 || sub != 9) fail();
    return static_cast<int>(clock_ticks());
}
static int SysCall(int op, int sub, int mode) {
    if (op != 66 || sub != 1) fail();
    use_scans = mode == 1;
    return 0;
}
static int SysCall(int op, int, int, int color) {
    if (op != 13) fail();
    bar_color = color;
    return 0;
}
static int SysCall(int op, int a, int b, int c, int d) {
    if (op == 67) {
        if (skin) {
            window();
            if (native_call(13, 31, c | (d << 16), a | (b << 16), 0) < 0) fail();
        } else if (!fullscreen()) {
            if (display.active) return -1;
            window();
        }
        init_texture();
    } else if (op == 47 && a == (4 << 16)) {
        for (int i = 3; i >= 0; --i) {
            digits[i] = '0' + b % 10;
            b /= 10;
        }
        counter.x = (c >> 16) + 4;
        counter.y = (c & 65535) - 6;
        counter.color = d;
    } else fail();
    return 0;
}

extern "C" int cube_main(const char *args, const unsigned char *logo, unsigned size) {
    if (size + 1 != sizeof(file_buffer)) return 1;
    image.data = logo;
    image.size = size;
    display.saver = args && args[0] == '@' && (args[1] | 32) == 's' &&
                    (args[2] | 32) == 's' && !args[3];
    display.activity = -1;
    if (LoadFileBMP("./logio.bmp", &logo_pixels, &logo_width, &logo_height, false) != 1 ||
        logo_width != 256 || logo_height != 256) return 1;
    to_rgb(logo_pixels);
    int status = cube_application();
    delete[] logo_pixels;
    return status;
}
