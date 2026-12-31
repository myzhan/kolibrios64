/* GPL-2.0. Native bindings for the unmodified programs/other/PasswordGen.
 * KTCC users can also compile passwordgen.c alone against its regular SDK.
 * The installed build uses the kernel generator, never a time-seeded PRNG. */
#include <sys/ksys.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define K64_BOX_CLAYER
#include "box.h"
typedef unsigned color_t;

extern void draw_text(unsigned, unsigned, unsigned, const char *);
extern void fill_box(unsigned, unsigned, unsigned, unsigned color, unsigned height);
extern void present_canvas(void);
extern unsigned key_event(void);
extern unsigned click_event(void);

static void field_draw(edit_box *);
static void field_set(edit_box *, const char *);
static void field_mouse(edit_box *);
static void field_key(edit_box *, ksys_oskey_t);
static void check_draw(check_box *);
static void check_mouse(check_box *);
static void notice(const char *);
static void clip_set(unsigned, char *);
static int sample_index(void);

/* Bind the upstream BoxLib calls to this standalone client's canvas. */
#define KOLIBRI_BOXLIB_H
#undef _ksys_create_window
_Noreturn void exit(int code);
#define edit_box_draw field_draw
#define edit_box_set_text field_set
#define edit_box_mouse field_mouse
#define edit_box_key_safe field_key
#define init_checkbox2(b) ((b)->size_of_str = strlen((b)->text))
#define check_box_draw2 check_draw
#define check_box_mouse2 check_mouse
#define _ksys_exec(path, args) notice(args)
#define _ksys_clip_set(n, data) clip_set(n, data)
#define srand(seed) ((void)0)
#define rand() sample_index()
#include "passwordgen.c"
#undef _ksys_clip_set

static const char *message;
static int failed, copied;
static unsigned short entropy[128];
static unsigned remaining, refills;

/* Reject the remainder before the original modulo. Errors invalidate the
 * whole edit, including any characters generated before a failed refill. */
static int sample_index(void) {
    unsigned n = strlen(resulting_char_set);
    unsigned limit = 65536u - 65536u % n;
    while (!failed) {
        if (!remaining) {
            if (++refills > 4 || k64_random_bytes(entropy, sizeof entropy) != sizeof entropy) {
                failed = 1;
                break;
            }
            remaining = 128;
        }
        unsigned value = entropy[--remaining];
        entropy[remaining] = 0;
        if (value < limit) return value;
    }
    return 0;
}

static void clip_set(unsigned n, char *data) {
    copied = _ksys_clip_set(n, data) == 0;
}

static void notice(const char *args) {
    if (args[1] == 'C') message = copied ? "Copied to clipboard." : "Could not copy to clipboard.";
    else if (args[1] == 'I') message = "Enter a length from 1 to 253.";
    else if (args[1] == 'Y') message = "Choose at least one character set.";
    else message = "Memory allocation error!";
}

/* Two edit boxes and four check boxes live for the process lifetime.
 * Only the last allocation, the clipboard packet, is released by the app. */
static union { unsigned long align; unsigned char data[1024]; } pool;
static size_t used;
void *malloc(size_t n) {
    if (n > sizeof pool.data - used) return NULL;
    n = (n + 7) & ~(size_t)7;
    void *p = pool.data + used;
    used += n;
    return p;
}
void free(void *p) {
    if (p) {
        size_t start = (unsigned char *)p - pool.data;
        while (used > start) ((volatile unsigned char *)pool.data)[--used] = 0;
    }
}
void exit(int code) { k64_call(0, code, 0, 0, 0); __builtin_unreachable(); }
size_t strlen(const char *p) { size_t i = 0; while (p[i]) ++i; return i; }
char *strcat(char *d, const char *s) {
    char *out = d + strlen(d);
    while ((*out++ = *s++)) {}
    return d;
}
char *strncpy(char *d, const char *s, size_t n) {
    for (size_t i = 0; i < n; ++i) { d[i] = *s; if (*s) ++s; }
    return d;
}
void *memset(void *p, int c, size_t n) {
    for (size_t i = 0; i < n; ++i) ((unsigned char *)p)[i] = c;
    return p;
}
void *memcpy(void *d, const void *s, size_t n) {
    for (size_t i = 0; i < n; ++i) ((char *)d)[i] = ((const char *)s)[i];
    return d;
}
int atoi(const char *p) {
    int n = 0;
    while (*p >= '0' && *p <= '9' && n < 1000) n = n*10 + *p++ - '0';
    return n;
}

enum { PAPER = 0xf0f0f0, CONTROL = 0xd8dce3, INK = 0x202020, FOCUS = 0x376493 };
static edit_box *focus;
static unsigned select_all, ctrl, redraw, button, mx, my;
static ksys_oskey_t key;
static struct button { unsigned x, y, w, h, id; } buttons[2];
static unsigned count;

void _ksys_get_system_colors(ksys_colors_table_t *c) {
    c->work_area = PAPER;
    c->work_button = CONTROL;
    c->work_button_text = c->work_text = INK;
}
ksys_pos_t _ksys_get_mouse_pos(int mode) { return (ksys_pos_t){0}; }
unsigned _ksys_set_event_mask(unsigned mask) { redraw = 1; return mask; }
void _ksys_start_draw(void) { count = 0; }
void _ksys_create_window(unsigned x, unsigned y, unsigned w, unsigned h,
                         const char *title, unsigned color, unsigned style) {
    fill_box(0, 0, w, color, h);
}
void _ksys_draw_text(const char *s, unsigned x, unsigned y, unsigned n, unsigned color) {
    draw_text(x, y, color & 0xffffff, s);
}
void _ksys_define_button(unsigned x, unsigned y, unsigned w, unsigned h, unsigned id, unsigned color) {
    if (count < 2) buttons[count++] = (struct button){x,y,w,h,id};
    fill_box(x, y, w, color, h);
}
void _ksys_end_draw(void) {
    if (message) {
        /* The inline status line replaces the last two button rows. */
        fill_box(0, WINDOW_HEIGHT-16, WINDOW_WIDTH, PAPER, 16);
        draw_text(15, WINDOW_HEIGHT-16, INK, message);
    }
    present_canvas();
}
static void check_draw(check_box *b) {
    unsigned x = b->left_s >> 16, y = b->top_s >> 16;
    fill_box(x, y, 15, FOCUS, 15);
    fill_box(x+1, y+1, 13, WHITE, 13);
    if (b->flags & CHECKBOX_ENABLED) fill_box(x+3, y+3, 9, FOCUS, 9);
    draw_text(x+21, y, INK, b->text);
}
static void check_mouse(check_box *b) {
    if (mx - (b->left_s >> 16) < 21 + 8*b->size_of_str && my - (b->top_s >> 16) < 17)
        b->flags ^= CHECKBOX_ENABLED;
}
static void select_field(edit_box *e) { focus = e; e->pos = e->size; select_all = 1; }
static void field_set(edit_box *e, const char *s) {
    if (s == password_generated) {
        if (failed) {
            memset(password_generated, 0, sizeof password_generated);
            message = "CPU random source unavailable.";
        }
        remaining = 0;
        memset(entropy, 0, sizeof entropy);
    }
    e->size = strlen(s);
    memcpy(e->text, s, e->size + 1);
    e->pos = 0;
    if (!focus) select_field(e);
    else if (focus == e) select_all = 0;
}
static void field_draw(edit_box *e) {
    unsigned cols = (e->width - 8)/8;
    unsigned start = e == focus && e->pos >= cols ? e->pos - cols + 1 : 0;
    char visible[25];
    strncpy(visible, e->text+start, cols);
    visible[cols] = 0;
    fill_box(e->left, e->top, e->width, CONTROL, 24);
    draw_text(e->left+4, e->top+5, INK, visible);
    if (e == focus) fill_box(e->left+4+8*(e->pos-start), e->top+21, 7, FOCUS, 2);
}
static void field_mouse(edit_box *e) {
    if (mx - e->left < e->width && my - e->top < 24) select_field(e);
}
static void field_key(edit_box *e, ksys_oskey_t k) {
    if (focus != e) return;
    unsigned scan = k.ctrl_key, c = k.code;
    if (scan == 0x47) e->pos = 0;
    else if (scan == 0x4f) e->pos = e->size;
    else if (scan == 0x4b) e->pos -= e->pos != 0;
    else if (scan == 0x4d) e->pos += e->pos < e->size;
    else {
        int remove = c == 8 || scan == 0x53;
        if (!remove && (c < 32 || c > 126 ||
            (e == edit_box_password_len && (c < '0' || c > '9')))) return;
        if (select_all) e->text[0] = e->pos = e->size = 0;
        if (remove) {
            if (c == 8 && e->pos) --e->pos;
            else if (c == 8) return;
            if (e->pos < e->size) {
                for (unsigned i = e->pos; i < e->size; ++i) e->text[i] = e->text[i+1];
                --e->size;
            }
        } else if (e->size < (e == edit_box_password_len ? 3 : 253)) {
            for (unsigned i = ++e->size; i > e->pos; --i) e->text[i] = e->text[i-1];
            e->text[e->pos++] = c;
        }
    }
    select_all = 0;
}
ksys_oskey_t _ksys_get_key(void) { return key; }
unsigned _ksys_get_button(void) {
    if (button == BTN_GENERATE) { failed = refills = 0; message = NULL; }
    return button;
}
unsigned _ksys_wait_event(void) {
    if (redraw) { redraw = 0; return KSYS_EVENT_REDRAW; }
    for (;;) {
        long events = k64_call(15, 3, -1, 0, 0);
        if (events < 0) return KSYS_EVENT_NONE;
        if (events & 1) {
            unsigned v = key_event(), scan = (v >> 8) & 255;
            if ((scan & 127) == 0x1d) { ctrl = !(scan & 128); continue; }
            if (!scan || (scan & 128)) continue;
            if (scan == 1) button = BTN_QUIT;
            else if (scan == 0x1c) button = BTN_GENERATE;
            else if (ctrl && scan == 0x2e) button = BTN_COPY;
            else {
                if (scan == 15) select_field(focus == edit_box_password_len ?
                    edit_box_password_generated : edit_box_password_len);
                else if (ctrl && scan == 0x1e) select_all = 1;
                else if (!ctrl) {
                    key.code = v;
                    key.ctrl_key = scan;
                    redraw = 1;
                    return KSYS_EVENT_KEY;
                }
                return KSYS_EVENT_REDRAW;
            }
            return KSYS_EVENT_BUTTON;
        }
        unsigned xy = click_event();
        if (xy == ~0u) continue;
        mx = xy & 65535;
        my = xy >> 16;
        for (unsigned i = 0; i < count; ++i) {
            struct button *b = buttons + i;
            if (mx - b->x < b->w && my - b->y < b->h) {
                button = b->id;
                return KSYS_EVENT_BUTTON;
            }
        }
        redraw = 1;
        return KSYS_EVENT_MOUSE;
    }
}
