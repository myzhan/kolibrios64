typedef unsigned char Byte;
typedef unsigned int Pixel;

extern long native_call(long, long, long, long, long);
extern unsigned key_event(void);
extern int click_event(void), open_file_dialog(void), imgf_picker_pending(void);
extern const char *imgf_picker(void);
extern int decode_png(int, long, Pixel *, unsigned, unsigned);
extern int encode_png(const Pixel *, unsigned, unsigned);
extern void imgf_text(int, int, Pixel, const char *);
extern void imgf_box(int, int, int, int, Pixel);
extern void present(int, int);
extern void *memcpy(void *, const void *, unsigned long);
extern void *memset(void *, int, unsigned long);
extern __attribute__((visibility("hidden"))) Pixel frame[];

#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
enum { MAX_SIDE = 2048, MAX_AREA = 1024*1024, WIDTH = 640, HEIGHT = 320, PATH = 128 };
static unsigned min(unsigned a, unsigned b) { return a < b ? a : b; }

#include "raster-bmp.h"
#include "raster-image.h"
#include "filters.c"

static Pixel *arena;
static unsigned width, height, area, selected, chain, sequence;
static unsigned edit_mode, length;
static char filename[PATH], edit_path[PATH];
static const char *status;

enum { EDIT_OPEN = 1, EDIT_SAVE = 2 };
enum { BACK = 0x182532, PANEL = 0x263b4c, ACTIVE = 0x365672, TEXT = 0xe9edf2, TITLE = 0xade8f4 };
enum { VIEW_X = 8, VIEW_Y = 42, VIEW_W = 416, VIEW_H = 236,
       FILTER_X = 434, FILTER_Y = 43, FILTER_W = 98, ROW_H = 22, FILTER_ROWS = 8 };
static const char *const effects[] = {
    "Edge detect", "Invert", "Solarize", "Rotate RGB", "Max RGB", "Comics",
    "Grayscale", "Sepia", "Mirror", "Reflection", "Noise", "Wave",
    "Swirl", "Fish eye", "Inv fish eye", "Emboss"
};
_Static_assert(sizeof(effects) / sizeof(*effects) == EFFECT_COUNT, "filter labels");

static void copy_path(char *dst, const char *src) {
    unsigned i = 0;
    while (i < PATH - 1 && src[i]) { dst[i] = src[i]; ++i; }
    dst[i] = 0;
}
static void load_image_file(const char *name) {
    int fd = OS(4, name, 0, 0, 0);
    if (fd < 0) { status = "Cannot open image."; return; }
    long size = OS(7, fd, 0, 2, 0);
    Byte header[54];
    status = "Unsupported or damaged image.";
    if (size < (long)sizeof(header) || OS(7, fd, 0, 0, 0) != 0 ||
        !read_exact(fd, header, sizeof(header))) goto close;
    if (get16(header) == 0xd8ff) {
        struct k64_decoded_image jpeg;
        unsigned long preserve = 3UL * area * sizeof(Pixel);
        if (!k64_jpeg_file(fd, size, preserve, &jpeg, MAX_SIDE, MAX_AREA) &&
            !k64_install_image(&jpeg, 3UL * jpeg.width * jpeg.height * sizeof(Pixel), preserve)) {
            width = jpeg.width;
            height = jpeg.height;
            area = width * height;
            arena = (Pixel *)jpeg.heap;
            memcpy(arena + area, arena, area * sizeof(Pixel));
            copy_path(filename, name);
            status = "Image loaded.";
        }
        goto close;
    }
    int png = get32(header) == 0x474e5089 && get32(header + 4) == 0x0a1a0a0d;
    if (!png && get16(header) != 0x4d42) goto close;
    unsigned w = png ? __builtin_bswap32(get32(header + 16)) : get32(header + 18);
    unsigned h = png ? __builtin_bswap32(get32(header + 20)) : get32(header + 22);
    if (!png && (int)h < 0) h = 0u - h;
    if (!w || !h || w > MAX_SIDE || h > MAX_SIDE || w*h > MAX_AREA) {
        status = "Image exceeds 2048 pixels per side or one megapixel.";
        goto close;
    }
    unsigned n = w*h;
    unsigned temporary = 3 * (area > n ? area : n);
    long storage = OS(13, 57, (temporary + n) * sizeof(Pixel), 0, 0);
    if (storage < 0) { status = "Not enough image memory."; goto close; }
    arena = (Pixel *)storage;
    Pixel *decoded = arena + temporary;
    int ok = png ? decode_png(fd, size, decoded, w, h) == 0 :
                   read_bmp(fd, header, w, h, decoded, size);
    if (ok) {
        width = w;
        height = h;
        area = n;
        memcpy(arena, decoded, area * sizeof(Pixel));
        memcpy(arena + area, decoded, area * sizeof(Pixel));
        copy_path(filename, name);
        status = "Image loaded.";
    }
    OS(13, 57, 3 * area * sizeof(Pixel), 0, 0);
close:
    OS(6, fd, 0, 0, 0);
}
static int has_extension(const char *name, const char *extension) {
    unsigned n = 0;
    while (name[n]) ++n;
    if (n < 4) return 0;
    for (unsigned i = 0; i < 4; ++i)
        if ((name[n - 4 + i] | 32) != extension[i]) return 0;
    return 1;
}
static void save(const char *name) {
    if (!area) return;
    int png = has_extension(name, ".png");
    if (!png && !has_extension(name, ".bmp")) {
        status = "Choose a .bmp or .png output path.";
        return;
    }
    status = "Cannot save image.";
    if (OS(11, 6, name, 0, 0) < 0) return;
    int ok = png ? encode_png(arena + area, width, height) == 0 :
                   write_bmp(arena + area, width, height);
    if (ok && OS(11, 8, 0, 0, 0) == 0) status = "Image saved.";
    else OS(11, 9, 0, 0, 0);
}
static void apply(void) {
    if (!area) return;
    Pixel *current = arena + area, *next = current + area;
    apply_pixels(next, chain ? current : arena, width, height, selected, ++sequence);
    memcpy(current, next, area * sizeof(Pixel));
    status = effects[selected];
}
static void reset(void) {
    if (!area) return;
    memcpy(arena + area, arena, area * sizeof(Pixel));
    status = "Original image restored.";
}
static void paint_image(void) {
    if (!area) {
        imgf_text(106, 143, TITLE, "Open a BMP or PNG image.");
        return;
    }
    unsigned w = min(width, VIEW_W), h = min(height, VIEW_H);
    if (width > VIEW_W || height > VIEW_H) {
        if (width * VIEW_H > height * VIEW_W) {
            w = VIEW_W;
            h = w * height / width;
            if (!h) h = 1;
        } else {
            h = VIEW_H;
            w = h * width / height;
            if (!w) w = 1;
        }
    } else {
        unsigned scale = min(VIEW_W / width, VIEW_H / height);
        w *= scale;
        h *= scale;
    }
    unsigned left = VIEW_X + (VIEW_W - w) / 2, top = VIEW_Y + (VIEW_H - h) / 2;
    for (unsigned y = 0; y < h; ++y) {
        const Pixel *src = arena + area + (y*height/h)*width;
        Pixel *dst = frame + (top+y)*WIDTH + left;
        for (unsigned x = 0; x < w; ++x) dst[x] = src[x*width/w];
    }
}
static void button(int x, const char *label) {
    imgf_box(x, 8, 88, 24, PANEL);
    imgf_text(x + 6, 12, TEXT, label);
}
static const char *path_tail(const char *path, unsigned count) {
    unsigned n = 0;
    while (path[n]) ++n;
    return path + (n > count ? n - count : 0);
}
static void paint(void) {
    imgf_box(0, 0, WIDTH, HEIGHT, BACK);
    imgf_box(VIEW_X, VIEW_Y, VIEW_W, VIEW_H, 0x0f1922);
    button(8, "Open F3");
    button(102, "Save F2");
    button(196, "Filter");
    button(290, "Reset");
    imgf_box(400, 13, 14, 14, chain ? PANEL : TITLE);
    imgf_text(421, 12, TEXT, "Reset before filtering");
    paint_image();
    for (unsigned i = 0; i < EFFECT_COUNT; ++i) {
        int x = FILTER_X + i / FILTER_ROWS * FILTER_W, y = FILTER_Y + i % FILTER_ROWS * ROW_H;
        imgf_box(x, y, FILTER_W - 3, ROW_H - 3, i == selected ? ACTIVE : PANEL);
        imgf_text(x + 3, y + 1, TEXT, effects[i]);
    }
    if (edit_mode) {
        imgf_text(8, 281, TITLE, edit_mode == EDIT_OPEN ? "Open path:" : "Save path:");
        imgf_text(97, 281, TEXT, path_tail(edit_path, 66));
        imgf_text(8, 301, TITLE, "Enter to confirm. Esc to cancel.");
    } else {
        imgf_text(8, 281, TEXT, path_tail(filename, 77));
        if (status) imgf_text(8, 301, TITLE, status);
    }
    present(WIDTH, HEIGHT);
}
static void edit(unsigned mode) {
    if (mode == EDIT_SAVE && !area) return;
    edit_mode = mode;
    length = 0;
    edit_path[0] = 0;
}
static void browse(void) {
    if (open_file_dialog() < 0) edit(EDIT_OPEN);
}
static int key(unsigned event) {
    unsigned scan = event >> 8, ascii = event & 255;
    if (!scan || (scan & 128)) return 0;
    if (edit_mode) {
        if (scan == 1) edit_mode = 0;
        else if (scan == 0x1c && length) {
            if (edit_mode == EDIT_OPEN) load_image_file(edit_path);
            else save(edit_path);
            edit_mode = 0;
        } else if (scan == 0xe && length) edit_path[--length] = 0;
        else if (ascii >= 32 && ascii < 127 && length < PATH - 1) {
            edit_path[length++] = ascii;
            edit_path[length] = 0;
        }
        return 1;
    }
    switch (scan) {
    case 1: return -1;
    case 0x3c: edit(EDIT_SAVE); break;
    case 0x3d: browse(); break;
    case 0x3e: edit(EDIT_OPEN); break;
    case 0xf: chain = !chain; break;
    case 0x148: selected = (selected + EFFECT_COUNT - 1) % EFFECT_COUNT; break;
    case 0x150: selected = (selected + 1) % EFFECT_COUNT; break;
    case 0x39: case 0x1c: apply(); break;
    default: return 0;
    }
    return 1;
}
static int click(unsigned point) {
    if (edit_mode) return 0;
    unsigned x = point & 65535, y = point >> 16;
    if (y >= 8 && y < 32) {
        if (x >= 8 && x < 96) browse();
        else if (x >= 102 && x < 190) edit(EDIT_SAVE);
        else if (x >= 196 && x < 284) apply();
        else if (x >= 290 && x < 378) reset();
        else if (x >= 400 && x < 600) chain = !chain;
        else return 0;
        return 1;
    }
    if (x >= FILTER_X && x < FILTER_X + 2 * FILTER_W &&
        y >= FILTER_Y && y < FILTER_Y + ROW_H * FILTER_ROWS) {
        selected = (x - FILTER_X) / FILTER_W * FILTER_ROWS + (y - FILTER_Y) / ROW_H;
        return 1;
    }
    return 0;
}
void imgf_main(const char *argument) {
    if (*argument) load_image_file(argument);
    paint();
    for (;;) {
        int pending = imgf_picker_pending();
        long events = OS(15, 1 | 2 | (pending ? 64 : 0), pending ? 10 : -1, 0, 0);
        int redraw = 0;
        if (events & 1) {
            redraw = key(key_event());
            if (redraw < 0) return;
        }
        if (events & 2) {
            int point = click_event();
            if (point >= 0) redraw |= click(point);
        }
        if (pending) {
            const char *name = imgf_picker();
            if (name) { load_image_file(name); redraw = 1; }
        }
        if (redraw) paint();
    }
}
