// SPDX-FileCopyrightText: 2025 iyzsong@envs.net
// SPDX-License-Identifier: MPL-2.0
#include <stdint.h>
#include <stddef.h>
#include "cpu.inc.c"

enum {
    PAGE = 65536, BANKS = 16, WIDTH = 512, HEIGHT = 320, MAX_W = 1024, MAX_H = 716,
    PIXELS = MAX_W * MAX_H, PATH_MAX = 4096, PCM_FRAMES = 480,
    SYS_OPEN = 4, SYS_READ = 5, SYS_CLOSE = 6, SYS_STAT = 8, SYS_MUTATE = 11,
    SYS_SYSTEM = 13, SYS_WAIT = 15,
    SYSTEM_DATE = 0, SYSTEM_TIME = 3, WINDOW_PLACE = 31, DEBUG_WRITE = 39,
    POINTER_SCROLL = 50, HEAP_RESIZE = 57, PCM_WRITE = 61, PCM_PENDING = 62,
    PCM_STOP = 81, WINDOW_CURSOR = 87
};

extern long native_call(long, long, long, long, long);
extern unsigned key_event(void);
extern uint64_t clock_ticks(void), uxn_pointer(void);
extern int open_file_dialog(void);
extern const char *uxn_picker(void);
extern void uxn_blit(const uint32_t *, unsigned, unsigned);
extern void draw_text(unsigned, unsigned, unsigned, const char *);
extern uint32_t frame[WIDTH * HEIGHT] __attribute__((visibility("hidden")));
extern void *memset(void *, int, size_t);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))

static uint8_t *layer[2];
static uint32_t *pixels;
static unsigned width, height, scale, applied_w, applied_h, dirty;
static int running;
static unsigned held[0x180];
static char base[PATH_MAX];
static const char *message;
static long file_offset[2];
static const uint32_t invisible_cursor;

struct voice {
    float position, increment, level, sustain, attack, decay, release;
    unsigned addr, length, volume, loop, stage, remaining, notify;
};
static struct voice voices[4];
static int16_t audio[PCM_FRAMES * 2];
static uint8_t log_line[128];
static unsigned log_length;

static unsigned min(unsigned a, unsigned b) { return a < b ? a : b; }

static void window(unsigned w, unsigned h) {
    if (w == applied_w && h == applied_h) return;
    unsigned x = (MAX_W - w) / 2, y = (MAX_H - h) / 2;
    if (!OS(SYS_SYSTEM, WINDOW_PLACE, w | h << 16, x | y << 16, 0)) {
        applied_w = w;
        applied_h = h;
    }
}

static void prompt(void) {
    window(WIDTH, HEIGHT);
    for (unsigned i = 0; i < WIDTH * HEIGHT; ++i) frame[i] = 0x182532;
    draw_text(16, 16, 0xe9edf2, message);
    draw_text(16, 42, 0xacbccd, "Enter or F2 to open a .ROM file");
    draw_text(16, 64, 0xacbccd, "F1 scale    Esc close");
    uxn_blit(frame, WIDTH, HEIGHT);
}

static void pixel(uint8_t *plane, unsigned x, unsigned y, unsigned color) {
    if (x < width && y < height) plane[y * width + x] = color;
}

static void screen_resize(unsigned port) {
    unsigned w = port == 0x23 ? port16(0x22) : width;
    unsigned h = port == 0x25 ? port16(0x24) : height;
    if (w && h && w <= MAX_W && h <= MAX_H && (width != w || height != h)) {
        width = w; height = h;
        memset(layer[0], 0, w * h);
        memset(layer[1], 0, w * h);
        dirty = 1;
    }
    put16(0x22, width);
    put16(0x24, height);
}

static void screen_draw(unsigned port, unsigned flags) {
    uint8_t *plane = layer[(flags >> 6) & 1];
    unsigned x = port16(0x28), y = port16(0x2a), inc = dev[0x26];
    if (port == 0x2e) {
        if (flags & 128) {
            unsigned x0 = flags & 16 ? 0 : min(x, width), x1 = flags & 16 ? min(x, width) : width;
            unsigned y0 = flags & 32 ? 0 : min(y, height), y1 = flags & 32 ? min(y, height) : height;
            for (unsigned row = y0; row < y1; ++row)
                memset(plane + row * width + x0, flags & 3, x1 - x0);
        } else {
            pixel(plane, x, y, flags & 3);
            put16(0x28, x + (inc & 1));
            put16(0x2a, y + ((inc >> 1) & 1));
        }
    } else {
        static const uint8_t blend[4][16] = {
            {0,0,0,0,1,0,1,1,2,2,0,2,3,3,3,0},
            {0,1,2,3,0,1,2,3,0,1,2,3,0,1,2,3},
            {1,2,3,1,1,2,3,1,1,2,3,1,1,2,3,1},
            {2,3,1,2,2,3,1,2,2,3,1,2,2,3,1,2}
        };
        int flip_x = flags & 16, flip_y = flags & 32, two = flags & 128;
        int dx = inc & 1 ? (flip_x ? -8 : 8) : 0;
        int dy = inc & 2 ? (flip_y ? -8 : 8) : 0;
        unsigned mode = flags & 15, addr = port16(0x2c);
        for (unsigned n = 0; n <= (inc >> 4); ++n) {
            unsigned px = (uint16_t)(x + n * (dy ? (flip_x ? -8 : 8) : 0));
            unsigned py = (uint16_t)(y + n * (dx ? (flip_y ? -8 : 8) : 0));
            for (unsigned row = 0; row < 8; ++row) {
                unsigned lo = ram[(uint16_t)(addr + row)];
                unsigned hi = two ? ram[(uint16_t)(addr + row + 8)] : 0;
                for (unsigned col = 0; col < 8; ++col) {
                    unsigned bit = flip_x ? col : 7 - col;
                    unsigned source = ((lo >> bit) & 1) | (((hi >> bit) & 1) << 1);
                    if (source || mode % 5)
                        pixel(plane, (uint16_t)(px + col), (uint16_t)(py + (flip_y ? 7 - row : row)),
                              blend[source][mode]);
                }
            }
            if (inc & 4) addr += two ? 16 : 8;
        }
        put16(0x28, x + dx);
        put16(0x2a, y + dy);
        put16(0x2c, addr);
    }
    dirty = 1;
}

static unsigned current_scale(void) {
    return min(scale, min(MAX_W / width, MAX_H / height));
}

static void screen_present(void) {
    if (!dirty) return;
    unsigned zoom = current_scale(), w = width * zoom, h = height * zoom;
    window(w, h);
    if (w != applied_w || h != applied_h) return;
    uint32_t colors[4];
    for (unsigned i = 0; i < 4; ++i) {
        unsigned shift = 12 - 4 * i;
        colors[i] = (((port16(8) >> shift) & 15) * 0x110000) |
                    (((port16(10) >> shift) & 15) * 0x1100) |
                    (((port16(12) >> shift) & 15) * 0x11);
    }
    for (unsigned y = 0; y < h; ++y)
        for (unsigned x = 0; x < w; ++x) {
            unsigned index = (y / zoom) * width + x / zoom;
            unsigned fg = layer[1][index];
            pixels[y * w + x] = colors[fg ? fg : layer[0][index]];
        }
    uxn_blit(pixels, w, h);
    dirty = 0;
}

static void expand(void) {
    unsigned addr = port16(2), op = ram[addr], count = load16(addr + 1);
    unsigned bank = load16(addr + 3), offset = load16(addr + 5);
    if (bank >= BANKS || op > 2) return;
    uint8_t *src = ram + bank * PAGE + offset;
    count = min(count, PAGE - offset);
    if (!op) {
        memset(src, ram[(uint16_t)(addr + 7)], count);
        return;
    }
    bank = load16(addr + 7); offset = load16(addr + 9);
    if (bank >= BANKS) return;
    uint8_t *dst = ram + bank * PAGE + offset;
    count = min(count, PAGE - offset);
    if (op == 1) {
        for (unsigned i = 0; i < count; ++i) dst[i] = src[i];
    } else {
        while (count) { --count; dst[count] = src[count]; }
    }
}

static int file_path(unsigned addr, char path[PATH_MAX]) {
    unsigned n = 0;
    int absolute = ram[addr] == '/' || (addr + 2 < PAGE && ram[addr + 1] == ':' && ram[addr + 2] == '/');
    if (!absolute)
        while (base[n]) { path[n] = base[n]; ++n; }
    if (!ram[addr]) return 0;
    for (; n < PATH_MAX && addr < PAGE; ++n, ++addr) {
        path[n] = ram[addr];
        if (!path[n]) return 1;
    }
    return 0;
}

static unsigned regular_stat(const char *path, uint8_t *out, unsigned length) {
    struct { uint64_t size; uint8_t attrs; uint8_t other[23]; } stat;
    if (OS(SYS_STAT, path, &stat, 0, 0) < 0 || length < 4) return 0;
    const char *digits = "0123456789abcdef";
    for (unsigned i = 0; i < 4; ++i)
        out[i] = stat.attrs & 16 ? '-' : stat.size > 0xffff ? '?' : digits[(stat.size >> (12 - i * 4)) & 15];
    return 4;
}

static void file_operation(unsigned port) {
    unsigned unit = (port >> 4) - 10, io = port & ~15u, op = port & 15;
    if (op == 9) { file_offset[unit] = 0; put16(io + 2, 1); return; }
    if (op != 5 && op != 6 && op != 13 && op != 15) return;
    unsigned addr = op == 5 ? port16(io + 4) : port16(port - 1);
    unsigned length = min(port16(io + 10), PAGE - addr);
    long result = 0;
    char path[PATH_MAX];
    if (file_path(port16(io + 8), path)) {
        if (op == 5) result = regular_stat(path, ram + addr, length);
        else if (op == 6) OS(SYS_MUTATE, 2, path, 0, 0);
        else if (op == 15) {
            if (!OS(SYS_MUTATE, dev[io + 7] & 1 ? 14 : 0, path, ram + addr, length))
                result = length;
        } else {
            long fd = OS(SYS_OPEN, path, 0, 0, 0);
            if (fd >= 0) {
                long offset = file_offset[unit];
                if (!offset || OS(7, fd, offset, 0, 0) == offset) {
                    result = OS(SYS_READ, fd, ram + addr, length, 0);
                    if (result > 0) file_offset[unit] += result;
                }
                OS(SYS_CLOSE, fd, 0, 0, 0);
            }
        }
    }
    put16(io + 2, result > 0 ? result : 0);
}

static void flush_log(void) {
    if (log_length) OS(SYS_SYSTEM, DEBUG_WRITE, log_line, log_length, 0);
    log_length = 0;
}

static float envelope_step(unsigned nibble) {
    unsigned ms = nibble ? nibble * 64 : 10;
    return 1.0f / (48 * ms);
}

static void start_voice(unsigned port, unsigned value) {
    struct voice *v = &voices[(port >> 4) - 3];
    unsigned io = port & ~15u, pitch = value & 127, length = port16(io + 10);
    unsigned addr = port16(io + 12), adsr = port16(io + 8);
    unsigned duration = port16(io + 5);
    if (pitch == 0) { v->stage = 3; if (duration) v->remaining = duration * 48; return; }
    static const float note[12] = {8.175799f,8.661957f,9.177024f,9.722718f,10.300861f,10.913382f,
                                   11.562326f,12.249857f,12.978272f,13.75f,14.567618f,15.433853f};
    if (pitch < 20) pitch = 20;
    length = min(length, PAGE - addr);
    if (!length) return;
    float frequency = note[pitch % 12] * (1u << (pitch / 12));
    v->position = 0;
    v->increment = frequency * length / 48000.0f;
    if (length > 256) v->increment /= 44.1f;
    v->addr = addr;
    v->length = length;
    v->volume = dev[io + 14];
    v->loop = !(value & 128);
    v->remaining = duration ? duration * 48 : (unsigned)(length / v->increment);
    v->notify = 1;
    v->attack = envelope_step(adsr >> 12);
    v->decay = envelope_step((adsr >> 8) & 15);
    v->sustain = ((adsr >> 4) & 15) / 16.0f;
    v->release = envelope_step(adsr & 15);
    v->stage = adsr >> 12 ? 0 : 1;
    v->level = v->stage ? 1.0f : 0;
}

static void mix_voice(struct voice *v, int *left, int *right) {
    if (!v->length) return;
    if (v->position >= v->length) {
        if (!v->loop) { v->length = 0; return; }
        unsigned loops = (unsigned)(v->position / v->length);
        v->position -= loops * v->length;
    }
    int sample = (int)((ram[v->addr + (unsigned)v->position] - 128) * v->level);
    *left += sample * (int)(v->volume >> 4) * 4;
    *right += sample * (int)(v->volume & 15) * 4;
    v->position += v->increment;
    if (v->stage == 0) {
        v->level += v->attack;
        if (v->level >= 1) { v->level = 1; v->stage = 1; }
    } else if (v->stage == 1) {
        v->level -= v->decay;
        if (v->level <= v->sustain) { v->level = v->sustain; v->stage = 2; }
    } else if (v->stage == 3) {
        v->level -= v->release;
        if (v->level <= 0) { v->level = 0; v->length = 0; }
    }
}

static int16_t saturate(int sample) {
    return sample < -32768 ? -32768 : sample > 32767 ? 32767 : sample;
}

static void render_audio(void) {
    unsigned active = 0;
    for (unsigned i = 0; i < 4; ++i) {
        struct voice *v = voices + i;
        active |= v->length;
    }
    if (active) {
        long pending = OS(SYS_SYSTEM, PCM_PENDING, 0, 0, 0);
        for (unsigned i = 0; i < PCM_FRAMES; ++i) {
            int left = 0, right = 0;
            for (unsigned j = 0; j < 4; ++j) mix_voice(voices + j, &left, &right);
            audio[i * 2] = saturate(left);
            audio[i * 2 + 1] = saturate(right);
        }
        if (pending >= 0 && pending < 4)
            OS(SYS_SYSTEM, PCM_WRITE, audio, sizeof audio, 2);
    }
    for (unsigned i = 0; i < 4; ++i) {
        struct voice *v = voices + i;
        if (v->notify && v->remaining <= PCM_FRAMES) {
            v->remaining = v->notify = 0;
            evaluate(port16(0x30 + i * 16));
        } else if (v->notify) v->remaining -= PCM_FRAMES;
    }
}

static unsigned input(unsigned port) {
    if (port == 4) return work.depth;
    if (port == 5) return return_stack.depth;
    if ((port >> 4) == 12) {
        unsigned d = OS(SYS_SYSTEM, SYSTEM_DATE, 0, 0, 0);
        unsigned t = OS(SYS_SYSTEM, SYSTEM_TIME, 0, 0, 0);
        put16(0xc0, d >> 16);
        dev[0xc2] = (d >> 8 & 255) - 1;
        dev[0xc3] = d;
        dev[0xc4] = t >> 16;
        dev[0xc5] = t >> 8;
        dev[0xc6] = t;
    } else if (port >= 0x30 && port < 0x70) {
        struct voice *v = &voices[(port >> 4) - 3];
        unsigned io = port & ~15u;
        put16(io + 2, (unsigned)v->position);
        dev[io + 4] = v->length ? (unsigned)(v->level * 15) * 17 : 0;
    }
    return dev[port];
}

static void output(unsigned port, unsigned value) {
    dev[port] = value;
    if (port == 3) expand();
    else if (port == 4) work.depth = value;
    else if (port == 5) return_stack.depth = value;
    else if (port >= 8 && port <= 13) dirty = 1;
    else if (port == 15) exit_state = value;
    else if (port == 0x18 || port == 0x19) {
        log_line[log_length++] = value;
        if (value == '\n' || log_length == sizeof log_line) flush_log();
    } else if (port == 0x23 || port == 0x25) screen_resize(port);
    else if (port == 0x2e || port == 0x2f) screen_draw(port, value);
    else if (port >= 0x3f && port <= 0x6f && (port & 15) == 15) start_voice(port, value);
    else if (port >= 0xa0 && port <= 0xbf) file_operation(port);
}

static void controller(unsigned key) {
    unsigned raw = key >> 8, scan = raw & 0x17f, down = !(raw & 128);
    unsigned flag = 0;
    switch (scan) {
    case 0x1d: case 0x11d: flag = 1; break;
    case 0x2a: case 0x36: flag = 2; break;
    case 0x38: case 0x138: flag = 4; break;
    case 0x147: flag = 8; break;
    case 0x148: flag = 16; break;
    case 0x150: flag = 32; break;
    case 0x14b: flag = 64; break;
    case 0x14d: flag = 128; break;
    case 0x3b: if (down) { scale = scale % 3 + 1; dirty = 1; } return;
    default: break;
    }
    if (flag) {
        held[scan] = down ? flag : 0;
        unsigned state = 0;
        for (unsigned i = 0; i < sizeof held / sizeof *held; ++i) state |= held[i];
        if (state != dev[0x82]) { dev[0x82] = state; evaluate(port16(0x80)); }
    } else if (down && (key & 255)) {
        dev[0x83] = key;
        evaluate(port16(0x80));
        dev[0x83] = 0;
        if (port16(0x10)) {
            dev[0x12] = key;
            dev[0x17] = 1;
            evaluate(port16(0x10));
        }
    }
}

static void pointer(void) {
    uint64_t input_state = uxn_pointer();
    unsigned position = input_state, state = input_state >> 32 & 7;
    if (position == UINT32_MAX) {
        if (dev[0x96]) { dev[0x96] = 0; evaluate(port16(0x90)); }
        return;
    }
    unsigned zoom = current_scale();
    unsigned x = (position & 0xffff) / zoom, y = (position >> 16) / zoom;
    unsigned buttons = (state & 1) | ((state & 2) << 1) | ((state & 4) >> 1);
    if (port16(0x92) != x || port16(0x94) != y || dev[0x96] != buttons) {
        put16(0x92, x); put16(0x94, y); dev[0x96] = buttons;
        evaluate(port16(0x90));
    }
    long scroll = OS(SYS_SYSTEM, POINTER_SCROLL, 0, 0, 0);
    if (scroll && scroll >= -127 && scroll <= 127) {
        put16(0x9c, -scroll);
        evaluate(port16(0x90));
        put16(0x9c, 0);
    }
}

static int load_rom(const char *path) {
    long fd = OS(SYS_OPEN, path, 0, 0, 0);
    if (fd < 0) return 0;
    unsigned total = 0;
    memset(ram, 0, BANKS * PAGE);
    while (total < BANKS * PAGE - 0x100) {
        long n = OS(SYS_READ, fd, ram + 0x100 + total, BANKS * PAGE - 0x100 - total, 0);
        if (n < 0) { total = 0; break; }
        if (!n) break;
        total += n;
    }
    if (total == BANKS * PAGE - 0x100) {
        uint8_t tail;
        if (OS(SYS_READ, fd, &tail, 1, 0) != 0) total = 0;
    }
    OS(SYS_CLOSE, fd, 0, 0, 0);
    if (!total) return 0;
    unsigned prefix = 0;
    for (unsigned i = 0; path[i] && i + 1 < sizeof base; ++i)
        if (path[i] == '/') prefix = i + 1;
    for (unsigned i = 0; i < prefix; ++i) base[i] = path[i];
    base[prefix] = 0;
    if (!prefix) { base[0] = '/'; base[1] = 0; }
    memset(dev, 0, sizeof dev);
    memset(voices, 0, sizeof voices);
    memset(held, 0, sizeof held);
    work.depth = return_stack.depth = fault = exit_state = 0;
    put16(0x22, WIDTH); put16(0x24, HEIGHT);
    screen_resize(0x23);
    screen_resize(0x25);
    memset(layer[0], 0, width * height);
    memset(layer[1], 0, width * height);
    put16(8, 0x0fff); put16(10, 0x0fff); put16(12, 0x0fff);
    file_offset[0] = file_offset[1] = 0;
    OS(SYS_SYSTEM, PCM_STOP, 0, 0, 0);
    dirty = 1;
    cycles_remaining = 200000;
    evaluate(0x100);
    OS(SYS_SYSTEM, WINDOW_CURSOR, &invisible_cursor, 1 | 1 << 16, 0);
    return 1;
}

int uxn_main(const char *path) {
    long heap = OS(SYS_SYSTEM, HEAP_RESIZE, BANKS * PAGE + 6 * PIXELS, 0, 0);
    if (heap <= 0) return 1;
    ram = (uint8_t *)heap;
    layer[0] = ram + BANKS * PAGE;
    layer[1] = layer[0] + PIXELS;
    pixels = (uint32_t *)(layer[1] + PIXELS);
    width = WIDTH; height = HEIGHT; scale = 1;
    message = "Uxn / Varvara";
    running = path && *path && load_rom(path);
    if (!running) {
        if (path && *path) message = "Unable to open Uxn ROM";
        prompt();
    }
    uint64_t last = clock_ticks();
    unsigned frame_phase = 0;
    for (;;) {
        const char *selection = uxn_picker();
        if (selection) {
            running = load_rom(selection);
            if (!running) {
                message = "Unable to open Uxn ROM";
                OS(SYS_SYSTEM, WINDOW_CURSOR, 0, 0, 0);
                prompt();
            }
        }
        if (exit_state) { flush_log(); return exit_state & 127; }
        if (fault) {
            message = fault == 4 ? "Uxn vector exceeded its execution budget" : "Uxn stack or arithmetic fault";
            running = fault = 0;
            OS(SYS_SYSTEM, WINDOW_CURSOR, 0, 0, 0);
            prompt();
        }
        cycles_remaining = 200000;
        for (unsigned key; (key = key_event()) != 0;) {
            unsigned scan = key >> 8;
            if (scan == 1) { flush_log(); return 0; }
            if (scan == 0x3c || (!running && scan == 0x1c)) open_file_dialog();
            else if (running) controller(key);
        }
        uint64_t now = clock_ticks();
        unsigned elapsed = now - last > 4 ? 4 : (unsigned)(now - last);
        last = now;
        if (running) {
            pointer();
            while (elapsed-- && !fault && !exit_state) {
                render_audio();
                frame_phase += 3;
                if (frame_phase >= 5) { frame_phase -= 5; evaluate(port16(0x20)); }
            }
            screen_present();
        }
        if (OS(SYS_WAIT, 1, running ? 1 : 5, 0, 0) < 0) return 1;
    }
}
