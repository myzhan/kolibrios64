// One freestanding C++17 unit. Both original translation units are staged
// intact apart from the source encoding. The host supplies no C++ runtime.
#include "main.cpp"
#include "fps.cpp"

extern "C" {
long native_call(long, long, long, long, long), clock_ticks(), acquire_screen();
long upload_band(void *, int, int);
int key_event(), click_event();
void present(int, int), clear_pixels(void *, unsigned long);
void angle_sincos(float, float *, float *);
extern __attribute__((visibility("hidden"))) unsigned frame[], window_depth[];
extern __attribute__((visibility("hidden"))) const unsigned char font[], small_font[];
}

[[noreturn]] static void fail() {
    native_call(0, 1, 0, 0, 0);
    __builtin_unreachable();
}

// Cubeline has exactly one C++ allocation, for the packed process table.
// Keep it outside the resizable fullscreen heap.
static_assert(sizeof(process_table_entry_) == 1024);
alignas(16) static unsigned char process_slot[sizeof(process_table_entry_)];
static bool allocated;
void *operator new(__SIZE_TYPE__ n) {
    if (allocated || n > sizeof(process_slot)) fail();
    allocated = true;
    return process_slot;
}
void operator delete(void *p) noexcept {
    if (p == process_slot) allocated = false;
}

namespace {
constexpr int WINDOW = 400, BAND = 512;
int width, height, top, bottom;
bool fullscreen, use_scans;
unsigned *pixels, *depth;
struct Label {
    int x, y, length;
    unsigned color;
    const char *text;
};
Label labels[4];
int label_count;
char digits[5] = "0000";
Label counter = {330, 8, 4, 0xffffff, nullptr};
int bar_x, bar_y, bar_w, bar_h;
unsigned bar_color;

void restore() {
    if (fullscreen) {
        native_call(13, 28, 3, 0, 0);
        native_call(13, 57, 0, 0, 0);
    }
    fullscreen = false;
    width = win.dx;
    height = win.dy;
    pixels = frame;
    depth = window_depth;
}

void place(int x, int y, int w, int h) {
    restore();
    if (w != WINDOW || h != WINDOW ||
        native_call(13, 31, w | (h << 16), x | (y << 16), 0) < 0) fail();
}

bool enter_fullscreen() {
    long size = acquire_screen();
    if (size < 0) return false;
    int w = size & 65535, h = size >> 16;
    // One reusable color/depth band, 16 MiB at 4096 pixels wide.
    long count = w * (h < BAND ? h : BAND);
    long p = native_call(13, 57, count * 2 * sizeof(unsigned), 0, 0);
    if (p <= 0) {
        native_call(13, 28, 3, 0, 0);
        return false;
    }
    pixels = reinterpret_cast<unsigned *>(p);
    depth = pixels + count;
    width = w;
    height = h;
    fullscreen = true;
    return true;
}

void caption(const Label &label) {
    bool large = label.color & 0x10000000;
    int w = large ? 8 : 6, h = large ? 16 : 9;
    int x = label.x;
    for (int n = 0; n < label.length && x + w <= width; ++n, x += w) {
        unsigned c = static_cast<unsigned char>(label.text[n]);
        const unsigned char *glyph = (large ? font : small_font) + c * h;
        for (int j = 0; j < h && label.y + j < bottom; ++j)
            for (int i = 0; i < w; ++i)
                if (glyph[j] & (large ? (128 >> i) : (1 << i)))
                    pixels[(label.y + j) * width + x + i] = label.color & 0xffffff;
    }
}

void overlay() {
    for (int i = 0; i < label_count; ++i) caption(labels[i]);
    for (int y = bar_y; y < bar_y + bar_h && y < bottom; ++y)
        for (int x = bar_x; x < bar_x + bar_w && x < width; ++x)
            pixels[y * width + x] = bar_color;
    counter.text = digits;
    caption(counter);
}
} // namespace

static void __menuet__get_process_table(process_table_entry *p, int slot) {
    if (slot != -1) fail();
    p->winx_size = width;
    p->winy_size = height;
}

static void __menuet__window_redraw(int stage) {
    if (stage == 1) label_count = 0;
}
static void __menuet__define_window(int x, int y, int w, int h, unsigned, int, int) {
    if (!pixels) {
        place(x, y, w, h);
        native_call(13, 72, 1, 0, 0); // deliver close via the original button event
    }
}
static void __menuet__write_text(int x, int y, unsigned color, const char *s, int n) {
    if (label_count < 4) labels[label_count++] = {x, y, n, color, s};
}

static int __menuet__check_for_event() {
    // K64 can deny an exclusive display or revoke it between bands.
    if (FullScreen && !fullscreen) {
        FullScreen = 0;
        skin = 3;
        return 1;
    }
    long events = native_call(15, 2048 | 16 | 2 | 1, 2, 0, 0);
    if (events < 0 || (events & 16)) return 3;
    if (events & 2) click_event();
    if (events & 1) return 2;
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
static int SysCall(int op, int xw, int yh, int color) {
    if (op != 13) fail();
    bar_x = xw >> 16;
    bar_y = yh >> 16;
    bar_w = xw & 65535;
    bar_h = yh & 65535;
    bar_color = color;
    return 0;
}
static int SysCall(int op, int a, int b, int c, int d) {
    if (op == 67) {
        if (!skin) return enter_fullscreen() ? 0 : -1;
        place(a, b, c, d);
    } else if (op == 47 && a == (4 << 16)) {
        for (int i = 3; i >= 0; --i) {
            digits[i] = '0' + b % 10;
            b /= 10;
        }
        counter.x = c >> 16;
        counter.y = c & 65535;
        counter.color = d;
    } else fail();
    return 0;
}

#include "lines.hpp"
