/*
 * Native port of Color Dialog for KolibriOS.
 * Original palette and tone algorithms copyright (c) 2013
 * Marat Zakiyanov aka Mario79, aka Mario. All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *   Redistributions of source code must retain the above copyright notice,
 *   this list of conditions and the following disclaimer.
 *   Redistributions in binary form must reproduce the above copyright notice,
 *   this list of conditions and the following disclaimer in the documentation
 *   and/or other materials provided with the distribution.
 *   Neither the name of the organization nor the names of its contributors
 *   may be used to endorse or promote products derived from this software
 *   without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY MARAT ZAKIYANOV "AS IS" AND ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
 * OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
 * IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED
 * AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR
 * TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */
#include "color-dialog.h"

enum {
    W = 510, H = 304, PL_X = 10, PL_Y = 10, PL_WIDTH = 20,
    TONE_X = 40, TONE_SIZE = 256, SLIDER_X = 316, SLIDER_Y = 40,
    SLIDER_STEP = 25, SLIDER_WIDTH = 15, SLIDER_HEIGHT = 226,
    HISTORY_X = 403, HISTORY_Y = 25, HISTORY_STEP = 24,
    HEX_X = 351, HEX_WIDTH = 53,
    SYS_PROCESS = 10, SYS_SYSTEM = 13, SYS_WAIT_EVENT = 15,
    EVENT_KEY = 1, EVENT_POINTER = 2, EVENT_WINDOW_CLOSE = 16,
    PROCESS_SHARED_OPEN = 14, PROCESS_NAMED_REGION_OPEN = 41,
    PROCESS_NAMED_REGION_WRITE = 1, PROCESS_THREAD_SLOT = 69,
    SYSTEM_WINDOW_PLACE = 31, SYSTEM_WINDOW_GEOMETRY = 40,
    SYSTEM_WINDOW_CLOSE_EVENTS = 72, TITLE_HEIGHT = 24,
    POINTER_PRESSED = 0x100, POINTER_HELD = 1
};

typedef struct { long status; unsigned long value; } Reply;
extern Reply native_call(long, long, long, long, long);
extern int key_event(void);
extern unsigned long pointer_state(void);
extern void present(int, int);
extern const unsigned char *glyphs(void);

static unsigned *const frame = (unsigned *)0x100600000UL;
static unsigned hue[TONE_SIZE];
static unsigned tone[TONE_SIZE * TONE_SIZE];
static unsigned selected, base;
static struct ColorDialogState *state, standalone;
/* Original colrdial.mac communication area. No pointers cross the ABI. */
struct ClassicDialog {
    unsigned short status, type;
    unsigned short width, x, height, y;
    unsigned slot, color_type, color, initialized;
    unsigned recent[COLOR_DIALOG_HISTORY];
};
_Static_assert(sizeof(struct ClassicDialog) == 68, "ColorDialog shared layout");
static volatile struct ClassicDialog *classic;
static char hex[7];
static int used, editing, replace_hex, drag;

static const char digits[] = "0123456789ABCDEF";

static int hex_digit(int byte)
{
    if (byte >= '0' && byte <= '9') return byte - '0';
    int letter = byte | 32;
    return letter >= 'a' && letter <= 'f' ? letter - 'a' + 10 : -1;
}

static void choose(unsigned rgb)
{
    selected = rgb & 0xffffff;
    for (int i = 0; i < 6; ++i) hex[i] = digits[(selected >> (20 - 4*i)) & 15];
    hex[6] = 0;
    used = 6;
}

/* PROC_LIB emits eight PID nibbles with '0' added even for 10..15.
 * Its templates and other callers also use the ordinary A..F spellings. */
static int classic_name(const char *name)
{
    static const char suffix[] = "_color_dialog";
    for (int i = 0; i < 8; ++i) {
        unsigned c = (unsigned char)name[i];
        if (!(c >= '0' && c <= '?') && hex_digit(c) < 0) return 0;
    }
    for (unsigned i = 0; i < sizeof suffix; ++i)
        if (name[8+i] != suffix[i]) return 0;
    return 1;
}

static int open_classic(const char *name)
{
    Reply region = native_call(SYS_PROCESS, PROCESS_NAMED_REGION_OPEN, (long)name,
                               PROCESS_NAMED_REGION_WRITE, 0);
    if (region.status <= 0 || region.value < sizeof *classic) return 0;
    classic = (volatile struct ClassicDialog *)region.status;
    if (classic->type || (classic->status != 2 && classic->status != 0)) return 0;
    long slot = native_call(SYS_PROCESS, PROCESS_THREAD_SLOT, -1, 0, 0).status;
    if (slot <= 0) return 0;
    unsigned position = (unsigned)classic->x | ((unsigned)classic->y << 16);
    if (native_call(SYS_SYSTEM, SYSTEM_WINDOW_PLACE, W | (H << 16), position, 0).status < 0 ||
        native_call(SYS_SYSTEM, SYSTEM_WINDOW_CLOSE_EVENTS, 1, 0, 0).status < 0) return 0;

    state = &standalone;
    state->count = COLOR_DIALOG_HISTORY;
    if (classic->initialized != 1) {
        for (int i = 0; i < COLOR_DIALOG_HISTORY; ++i) classic->recent[i] = 0x06beee;
        classic->initialized = 1;
    }
    for (int i = 0; i < COLOR_DIALOG_HISTORY; ++i)
        state->recent[i] = classic->recent[i] & 0xffffff;
    choose(state->recent[0]);
    classic->slot = (unsigned)slot;
    return 1;
}

static int finish(int result)
{
    if (!classic) return result;
    Reply window = native_call(SYS_SYSTEM, SYSTEM_WINDOW_GEOMETRY, 0, 0, 0);
    if (window.status >= 0) {
        classic->x = (unsigned short)window.status;
        classic->y = (unsigned short)((window.status >> 16) - TITLE_HEIGHT);
        classic->width = (unsigned short)window.value;
        classic->height = (unsigned short)((window.value >> 16) + TITLE_HEIGHT);
    }
    if (result) {
        classic->color_type = 0;
        classic->color = selected;
        for (int i = 0; i < COLOR_DIALOG_HISTORY; ++i)
            classic->recent[i] = state->recent[i];
    }
    /* PROC_LIB polls the flag without waiting for process termination.
     * Publish it after the geometry, history and result are all visible. */
    classic->status = result ? 1 : 3;
    return result;
}

static int initial_color(const char *argument)
{
    if (!*argument) {
        choose(0x06beee);
        return 1;
    }
    if (classic_name(argument)) return open_classic(argument);
    if (*argument == '@') {
        unsigned long key = 0;
        for (int i = 1; i <= 16; ++i) {
            int digit = hex_digit(argument[i]);
            if (digit < 0) return 0;
            key = (key << 4) | (unsigned)digit;
        }
        if (argument[17] || !key) return 0;
        long page = native_call(SYS_PROCESS, PROCESS_SHARED_OPEN, key, 0, 0).status;
        if (page <= 0) return 0;
        state = (struct ColorDialogState *)page;
        choose(state->initial_rgb);
        return 1;
    }
    if (*argument == '#') ++argument;
    unsigned rgb = 0;
    for (int i = 0; i < 6; ++i) {
        int digit = hex_digit(argument[i]);
        if (digit < 0) return 0;
        rgb = (rgb << 4) | (unsigned)digit;
    }
    if (argument[6]) return 0;
    choose(rgb);
    return 1;
}

static void make_palette(void)
{
    static const int channel[] = {0,16,8,0,16,8};
    unsigned rgb = 0xff0000;
    int row = 0;
    for (int segment = 0; segment < 6; ++segment) {
        int shift = channel[segment];
        for (int step = 0; step < 42; ++step) {
            int position = segment % 2 ? 42-step : step;
            hue[row++] = rgb;
            unsigned value = ((unsigned)position * ((255u << 24) / 42)) >> 24;
            rgb = (rgb & ~(255u << shift)) | (value << shift);
        }
    }
    while (row < TONE_SIZE) hue[row++] = rgb;
}

static void enter_tone(unsigned color)
{
    base = color;
    for (unsigned y = 0; y < TONE_SIZE; ++y) {
        unsigned r = base >> 16, g = (base >> 8) & 255, b = base & 255;
        r += ((255-r)*y) >> 8;
        g += ((255-g)*y) >> 8;
        b += ((255-b)*y) >> 8;
        for (unsigned x = 0; x < TONE_SIZE; ++x)
            tone[y*TONE_SIZE+x] = ((r*x >> 8) << 16) | ((g*x >> 8) << 8) | (b*x >> 8);
    }
}

static void box(int x, int y, int w, int h, unsigned rgb)
{
    for (int j = y; j < y+h; ++j)
        for (int i = x; i < x+w; ++i) frame[j*W+i] = rgb;
}

static void draw_label(int x, int y, const char *text, unsigned rgb)
{
    const unsigned char *font = glyphs();
    for (; *text; ++text, x += 6) {
        const unsigned char *glyph = font+9*(unsigned char)*text;
        for (int j = 0; j < 9; ++j)
            for (int i = 0; i < 6; ++i)
                if (glyph[j] & (1u << i)) frame[(y+j)*W+x+i] = rgb;
    }
}

static void button(int x, const char *name)
{
    box(x,280,80,22,0x2c7b9e);
    box(x+1,281,78,20,0x37a4d4);
    draw_label(x+22,287,name,0xffffff);
}

static void paint(void)
{
    static const unsigned tracks[] = {0xffdbdb,0xdbffdb,0xdbdbff};
    static const unsigned sliders[] = {0xff7777,0x77ff77,0x7777ff};
    static const char *const names[] = {"R","G","B"};
    box(0,0,W,H,0xeeeeee);
    for (int y = 0; y < TONE_SIZE; ++y) {
        box(PL_X,PL_Y+y,PL_WIDTH,1,hue[y]);
        for (int x = 0; x < TONE_SIZE; ++x)
            frame[(PL_Y+y)*W + TONE_X+x] = tone[y*TONE_SIZE+x];
    }
    box(306,10,27,20,selected);
    box(HEX_X,9,HEX_WIDTH,22,editing ? 0x2c7b9e : 0x686868);
    box(HEX_X+1,10,HEX_WIDTH-2,20,0xffffff);
    draw_label(HEX_X+8,16,hex,0);
    if (editing) box(HEX_X+8+6*used,14,1,13,0x2c7b9e);
    for (int i = 0; i < 3; ++i) {
        int x = SLIDER_X + SLIDER_STEP*i;
        unsigned value = (selected >> (16-8*i)) & 255;
        box(x,SLIDER_Y,SLIDER_WIDTH,SLIDER_HEIGHT,tracks[i]);
        int y = SLIDER_Y + (255-value)*(SLIDER_HEIGHT-12)/255;
        box(x,y,SLIDER_WIDTH,12,sliders[i]);
        draw_label(x+5,268,names[i],0);
    }
    draw_label(HISTORY_X,10,"History",0);
    unsigned count = state ? state->count : 0;
    for (unsigned i = 0; i < COLOR_DIALOG_HISTORY; ++i) {
        int y = HISTORY_Y + HISTORY_STEP*i;
        box(HISTORY_X,y,16,16,0xa0a0a0);
        if (i < count) {
            unsigned rgb = state->recent[i] & 0xffffff;
            box(HISTORY_X+1,y+1,14,14,rgb);
            char name[7];
            for (int j = 0; j < 6; ++j) name[j] = digits[(rgb >> (20-4*j)) & 15];
            name[6] = 0;
            draw_label(HISTORY_X+23,y+4,name,0);
        }
    }
    button(296,"OK");
    button(402,"Cancel");
    present(W,H);
}

static int accept(void)
{
    if (!used) return 0;
    if (state) {
        unsigned count = state->count;
        if (count > COLOR_DIALOG_HISTORY) count = COLOR_DIALOG_HISTORY;
        if (!count || state->recent[0] != selected) {
            if (count < COLOR_DIALOG_HISTORY) ++count;
            for (unsigned i = count-1; i > 0; --i) state->recent[i] = state->recent[i-1];
            state->recent[0] = selected;
            state->count = count;
        }
    }
    return COLOR_DIALOG_ACCEPTED | selected;
}

static void set_channel(int y)
{
    int offset = y - SLIDER_Y;
    if (offset < 0) offset = 0;
    if (offset >= SLIDER_HEIGHT) offset = SLIDER_HEIGHT-1;
    unsigned value = 255 - (unsigned)offset*255/(SLIDER_HEIGHT-1);
    int shift = 16 - 8*drag;
    choose((selected & ~(255u << shift)) | (value << shift));
}

static int click(int x, int y)
{
    editing = 0;
    if (y >= 280 && y < 302) {
        if (x >= 296 && x < 376) return accept();
        if (x >= 402 && x < 482) return -1;
    }
    if (y >= 9 && y < 31 && x >= HEX_X && x < HEX_X+HEX_WIDTH) {
        editing = replace_hex = 1;
    } else if (y >= PL_Y && y < PL_Y+TONE_SIZE && x >= PL_X && x < PL_X+PL_WIDTH) {
        choose(hue[y-PL_Y]);
        enter_tone(selected);
    } else if (y >= PL_Y && y < PL_Y+TONE_SIZE && x >= TONE_X && x < TONE_X+TONE_SIZE) {
        choose(tone[(y-PL_Y)*TONE_SIZE+x-TONE_X]);
    } else if (y >= SLIDER_Y && y < SLIDER_Y+SLIDER_HEIGHT &&
               x >= SLIDER_X && x < SLIDER_X+3*SLIDER_STEP) {
        if ((x-SLIDER_X)%SLIDER_STEP < SLIDER_WIDTH) {
            drag = (x-SLIDER_X)/SLIDER_STEP;
            set_channel(y);
        }
    } else if (state && x >= HISTORY_X && x < HISTORY_X+65 && y >= HISTORY_Y) {
        unsigned row = (y-HISTORY_Y)/HISTORY_STEP;
        if ((y-HISTORY_Y)%HISTORY_STEP < 16 && row < COLOR_DIALOG_HISTORY && row < state->count)
            choose(state->recent[row]);
    }
    return 0;
}

static void edit_hex(int scan, int byte)
{
    if (scan == 0x153 || (scan == 14 && replace_hex)) used = 0;
    else if (scan == 14 && used) --used;
    else {
        int digit = hex_digit(byte);
        if (digit < 0) return;
        if (replace_hex) used = 0;
        if (used < 6) hex[used++] = digits[digit];
    }
    replace_hex = 0;
    hex[used] = 0;
    if (!used) return;
    selected = 0;
    for (int i = 0; i < used; ++i) selected = (selected << 4) | (unsigned)hex_digit(hex[i]);
}

int color_dialog_main(const char *argument)
{
    if (!initial_color(argument)) return 0;
    if (!state) state = &standalone;
    if (!state->count) {
        for (unsigned i = 0; i < COLOR_DIALOG_HISTORY; ++i) state->recent[i] = 0x06beee;
        state->count = COLOR_DIALOG_HISTORY;
    }
    make_palette();
    enter_tone(selected);
    drag = -1;
    paint();
    for (;;) {
        long event = native_call(SYS_WAIT_EVENT, EVENT_KEY | EVENT_POINTER | EVENT_WINDOW_CLOSE,
                                 drag >= 0 ? 2 : -1, 0, 0).status;
        if (event < 0 || (event & EVENT_WINDOW_CLOSE)) return finish(0);
        if (event & EVENT_KEY) {
            int key = key_event(), scan = key >> 8;
            if (scan & 0x80) continue;
            if (scan == 1) return finish(0);
            if (scan == 28 || scan == 0x11c) {
                int result = accept();
                if (result) return finish(result);
            } else if (scan == 15) {
                editing = replace_hex = 1;
            } else if (editing) {
                edit_hex(scan, key & 255);
            }
            paint();
        }
        if (event & EVENT_POINTER || drag >= 0) {
            unsigned long pointer = pointer_state();
            int xy = (int)pointer, buttons = (int)(pointer >> 32);
            if (xy < 0 || !(buttons & POINTER_HELD)) drag = -1;
            if (xy < 0) continue;
            int x = xy & 65535, y = xy >> 16;
            int result = buttons & POINTER_PRESSED ? click(x,y) : 0;
            if (result) return finish(result < 0 ? 0 : result);
            if (drag >= 0 && (buttons & POINTER_HELD)) set_channel(y);
            if ((buttons & POINTER_PRESSED) || drag >= 0) paint();
        }
    }
}
