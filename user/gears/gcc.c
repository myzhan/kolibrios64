/*
 * 3-D gear wheels. This program is in the public domain.
 * Brian Paul, Mesa example. KolibriOS port by iadn, newlib by maxcodehack.
 *
 * Native C adaptation of programs/demos/gears/main.c. The shared renderer
 * consumes the three precomputed display lists in mesh.bin and provides
 * the original material palettes, point lighting and 1..60 depth clipping.
 */
typedef struct { long value, extra; } Result;
extern Result native_call(long, long, long, long, long, long);
#define OS(n,a,b,c,d,e) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d),(long)(e))
#define SYSTEM(op,b,c,d,e) OS(13,op,b,c,d,e)
enum {
    WINDOW_PLACE=31, WINDOW_TITLE=35, CLOSE_EVENTS=72, HEAP_RESIZE=57,
    FULLSCREEN=28, ACQUIRE=0, UPLOAD=1, PRESENT=2, RELEASE=3, ACQUIRE_NATIVE=6,
    EVENT_KEY=1, EVENT_CLOSE=16, EVENT_REDRAW=2048,
    KEY_ESC=1, KEY_F=33, WINDOW_W=400, WINDOW_H=400,
    CLIENT_X=192, CLIENT_Y=224, HEADER=20
};
static const char title[] = "Gears (F - full screen, ESC - exit)";

/* Renderer inputs. draw_gear advances mesh_ptr to the next display list. */
#pragma GCC visibility push(hidden)
extern const unsigned char mesh[], font6[], *mesh_ptr;
extern const unsigned palette[3][256], *color_table;
extern float scale, cos_x, sin_x, cos_y, sin_y, cos_w, sin_w;
extern float offset_x, offset_y, window_depth[];
extern void draw_mesh(unsigned *pixels, float *depth);
extern void clear_words(void *p, unsigned n);
extern void native_sincos(float radians, float *cosine, float *sine);
#pragma GCC visibility pop
unsigned render_width, band_rows;
int mid_x, mid_y;
float focal_x, focal_y;

static unsigned render_height, rows;
static unsigned window_frame[WINDOW_W * WINDOW_H], *pixels;
static float *depth;
static int fullscreen;
static float angle;

#include "gcc-fps.c"

static void rotate(float degrees, float *cosine, float *sine)
{
    native_sincos(degrees * 0.017453292519943295f, cosine, sine);
}

static void gear(unsigned material, float x, float y, float degrees)
{
    offset_x = x;
    offset_y = y;
    color_table = palette[material];
    rotate(degrees, &cos_w, &sin_w);
    draw_mesh(pixels, depth);
}

static void reshape(unsigned width, unsigned height)
{
    render_width = width;
    render_height = height;
    /* gluPerspective(45, width/height, 1, 60) and a viewport shortened
     * by 20 pixels at the top. Model view -40 plus projection shift +20
     * leaves the camera 20 units from the center of the gear assembly. */
    const float half_cot = 1.2071067811865475f;
    mid_x = width / 2;
    focal_x = height * half_cot;
    focal_y = (height - HEADER) * half_cot;
}

static void window_buffers(void)
{
    pixels = window_frame;
    depth = window_depth;
    rows = WINDOW_H;
    reshape(WINDOW_W, WINDOW_H);
}

static void leave_screen(void)
{
    SYSTEM(FULLSCREEN, RELEASE, 0, 0, 0);
    if (pixels != window_frame) SYSTEM(HEAP_RESIZE, 0, 0, 0, 0);
    fullscreen = 0;
    window_buffers();
}

static void enter_screen(void)
{
    Result screen = SYSTEM(FULLSCREEN, ACQUIRE_NATIVE, 0, 0, 0);
    if (screen.value == -2) {
        screen = SYSTEM(FULLSCREEN, ACQUIRE, 0, 0, 0);
        screen.extra = 1024 | (768 << 16);
    }
    if (screen.value) return;
    unsigned width = screen.extra & 65535, height = (screen.extra >> 16) & 65535;
    if (!width || height <= HEADER || width > WINDOW_W * WINDOW_H / HEADER) {
        leave_screen();
        return;
    }
    fullscreen = 1;
    reshape(width, height);

    /* Allocate BGRX and float depth together, normally one render pass
     * even at native 4K. Failed heap growth rolls back. Try half as many
     * rows at a time, retaining the window buffers as the final fallback. */
    unsigned fallback = WINDOW_W * WINDOW_H / width;
    for (rows = height; rows > fallback; rows /= 2) {
        unsigned long count = (unsigned long)width * rows;
        long base = SYSTEM(HEAP_RESIZE, count * 8, 0, 0, 0).value;
        if (base > 0) {
            pixels = (unsigned *)base;
            depth = (float *)(pixels + count);
            return;
        }
    }
    rows = fallback;
}

static int draw_scene(void)
{
    for (unsigned y = 0; y < render_height; y += band_rows) {
        band_rows = render_height - y;
        if (band_rows > rows) band_rows = rows;
        mid_y = (int)((render_height + HEADER) / 2) - (int)y;
        unsigned count = render_width * band_rows;
        clear_words(pixels, count);
        clear_words(depth, count);

        mesh_ptr = mesh;
        gear(0, -2.0f, -2.0f, angle);
        gear(1,  4.1f, -2.0f, -2.0f * angle - 9.0f);
        gear(2, -2.1f,  4.2f, -2.0f * angle - 25.0f);

        if (!y) {
            clear_words(pixels, render_width * HEADER);
            draw_fps();
        }
        if (!fullscreen)
            return OS(1, pixels, CLIENT_X, CLIENT_Y, WINDOW_W, WINDOW_H).value == 0;
        if (SYSTEM(FULLSCREEN, UPLOAD, pixels, y, band_rows).value) return 0;
    }
    return SYSTEM(FULLSCREEN, PRESENT, 1, 0, 0).value == 0;
}

int gears_main(void)
{
    if (SYSTEM(WINDOW_PLACE, WINDOW_W | (WINDOW_H << 16), 100 | (100 << 16), 0, 0).value)
        return 1;
    SYSTEM(WINDOW_TITLE, title, sizeof(title)-1, 0, 0);
    SYSTEM(CLOSE_EVENTS, 1, 0, 0, 0);
    window_buffers();
    rotate(20, &cos_x, &sin_x);
    rotate(30, &cos_y, &sin_y);
    scale = 1.0f;

    for (;;) {
        if (!draw_scene()) {
            if (!fullscreen) return 1;
            leave_screen();
            continue;
        }
        Result event = OS(15, EVENT_KEY | EVENT_CLOSE | EVENT_REDRAW, 1, 0, 0, 0);
        if (event.value < 0 || (event.value & EVENT_CLOSE)) break;
        angle += 0.01f + 0.3f * Fps(event.extra);
        while (angle >= 360.0f) angle -= 360.0f;
        if (event.value & EVENT_REDRAW) reshape(render_width, render_height);
        if (event.value & EVENT_KEY) {
            unsigned scan = OS(2, 0, 0, 0, 0, 0).extra;
            if (scan == KEY_ESC) break;
            if (scan == KEY_F) {
                if (fullscreen) leave_screen();
                else enter_screen();
            }
        }
    }
    if (fullscreen) leave_screen();
    return 0;
}
