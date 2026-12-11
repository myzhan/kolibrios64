// SPDX-License-Identifier: GPL-2.0-or-later
#include <stdint.h>
#include <stddef.h>
#include "z80/z80.h"

enum {
    WIDTH = 536, HEIGHT = 428, ROM_BYTES = 16384, RAM_BYTES = 3 * ROM_BYTES,
    SNA_HEADER = 27, SNA_BYTES = SNA_HEADER + RAM_BYTES, SCREEN_BYTES = 6912,
    FRAME_CYCLES = 69888, FRAME_TICKS = 2,
    SYS_OPEN = 4, SYS_READ = 5, SYS_CLOSE = 6, SYS_MUTATE = 11, SYS_WAIT = 15,
    EVENT_KEY = 1, IDLE_LIMIT = 4
};

__attribute__((visibility("hidden"))) extern const uint8_t e80_rom[ROM_BYTES];
__attribute__((visibility("hidden"))) extern uint32_t frame[WIDTH * HEIGHT];
extern long native_call(long, long, long, long, long);
extern unsigned key_event(void);
extern void present(unsigned, unsigned);
extern uint64_t clock_ticks(void);
extern int open_file_dialog(void);
extern const char *e80_picker(void);
extern void e80_text(unsigned, unsigned, unsigned, const char *);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))

static Z80Regs cpu;
static byte keyboard_rows[8];
static uint8_t memory[ROM_BYTES + RAM_BYTES];
static uint8_t snapshot[SNA_BYTES + 1];
static uint8_t last_screen[SCREEN_BYTES];
static uint8_t pressed[0x180];
static unsigned frame_phase, rendered_phase, last_border;
static unsigned prompt;
static const char *status;
static const char *rendered_status;
static const char backup[] = "/BACKUP.SNA";
static const char screen_file[] = "/SCREEN.SCR";
static const char help[] = "F1 Open SNA    F2 Save    F3 Restore    F4 SCR    F12 Reset";

#include "z80/z80.c"

static const uint32_t palette[16] = {
    0x000000,0x0000b0,0xb00000,0xb000b0,0x00b000,0x00b0b0,0xb0b000,0xb0b0b0,
    0x000000,0x0000ff,0xff0000,0xff00ff,0x00ff00,0x00ffff,0xffff00,0xffffff
};

static void reset_keys(void) {
    for (unsigned i = 0; i < sizeof pressed; ++i) pressed[i] = 0;
    for (unsigned i = 0; i < 8; ++i) keyboard_rows[i] = 0xff;
}

static void reset_machine(void) {
    for (unsigned i = 0; i < ROM_BYTES; ++i) memory[i] = e80_rom[i];
    for (unsigned i = ROM_BYTES; i < sizeof memory; ++i) memory[i] = 0;
    cpu.RAM = memory;
    Z80Reset(&cpu, FRAME_CYCLES);
    frame_phase = 0;
    reset_keys();
}

static word get16(const uint8_t *p) { return p[0] | p[1] << 8; }
static void put16(uint8_t *p, word w) { p[0] = w; p[1] = w >> 8; }

static void sna_registers(eword *pairs[9]) {
    pairs[0] = &cpu.HLs;
    pairs[1] = &cpu.DEs;
    pairs[2] = &cpu.BCs;
    pairs[3] = &cpu.AFs;
    pairs[4] = &cpu.HL;
    pairs[5] = &cpu.DE;
    pairs[6] = &cpu.BC;
    pairs[7] = &cpu.IY;
    pairs[8] = &cpu.IX;
}

static int snapshot_load(const char *path) {
    long fd = OS(SYS_OPEN, path, 0, 0, 0);
    if (fd < 0) return 0;
    unsigned count = 0;
    while (count < sizeof snapshot) {
        long got = OS(SYS_READ, fd, snapshot + count, sizeof snapshot - count, 0);
        if (got <= 0) break;
        count += got;
    }
    OS(SYS_CLOSE, fd, 0, 0, 0);
    word sp = get16(snapshot + 23);
    if (count != SNA_BYTES || sp < ROM_BYTES || sp == 0xffff || snapshot[25] > 2)
        return 0;
    reset_machine();
    for (unsigned i = 0; i < RAM_BYTES; ++i) memory[ROM_BYTES + i] = snapshot[SNA_HEADER + i];
    eword *regs[9];
    sna_registers(regs);
    for (unsigned i = 0; i < 9; ++i) regs[i]->W = get16(snapshot + 1 + 2 * i);
    cpu.I = snapshot[0];
    cpu.IFF1 = cpu.IFF2 = (snapshot[19] >> 2) & 1;
    cpu.R.W = snapshot[20];
    cpu.AF.W = get16(snapshot + 21);
    cpu.PC.W = get16(memory + sp);
    cpu.SP.W = sp + 2;
    cpu.IM = snapshot[25];
    cpu.BorderColor = snapshot[26] & 7;
    return 1;
}

static int snapshot_save(void) {
    word sp = cpu.SP.W - 2;
    if (sp < ROM_BYTES || sp == 0xffff) return 0;
    snapshot[0] = cpu.I;
    eword *regs[9];
    sna_registers(regs);
    for (unsigned i = 0; i < 9; ++i) put16(snapshot + 1 + 2 * i, regs[i]->W);
    snapshot[19] = cpu.IFF2 << 2;
    snapshot[20] = cpu.R.W;
    put16(snapshot + 21, cpu.AF.W);
    put16(snapshot + 23, sp);
    snapshot[25] = cpu.IM;
    snapshot[26] = cpu.BorderColor;
    for (unsigned i = 0; i < RAM_BYTES; ++i) snapshot[SNA_HEADER + i] = memory[ROM_BYTES + i];
    put16(snapshot + SNA_HEADER + sp - ROM_BYTES, cpu.PC.W);
    return OS(SYS_MUTATE, 0, backup, snapshot, SNA_BYTES) == 0;
}

static void refresh_keys(void) {
    /* The five switch positions in each of the eight ULA keyboard rows. */
    static const uint16_t scans[8][5] = {
        {0x2a,0x2c,0x2d,0x2e,0x2f}, {0x1e,0x1f,0x20,0x21,0x22},
        {0x10,0x11,0x12,0x13,0x14}, {0x02,0x03,0x04,0x05,0x06},
        {0x0b,0x0a,0x09,0x08,0x07}, {0x19,0x18,0x17,0x16,0x15},
        {0x1c,0x26,0x25,0x24,0x23}, {0x39,0x1d,0x32,0x31,0x30}
    };
    for (unsigned row = 0; row < 8; ++row) {
        keyboard_rows[row] = 0xff;
        for (unsigned col = 0; col < 5; ++col)
            if (pressed[scans[row][col]]) keyboard_rows[row] &= ~(1u << col);
    }
    if (pressed[0x36] || pressed[0x38] || pressed[0x138] || pressed[0x0e] ||
        pressed[0x14b] || pressed[0x150] || pressed[0x148] || pressed[0x14d])
        keyboard_rows[0] &= ~1u;
    if (pressed[0x11d] || pressed[0x38] || pressed[0x138]) keyboard_rows[7] &= ~2u;
    if (pressed[0x11c]) keyboard_rows[6] &= ~1u;
    if (pressed[0x0e]) keyboard_rows[4] &= ~1u;
    if (pressed[0x14b]) keyboard_rows[3] &= ~16u;
    if (pressed[0x150]) keyboard_rows[4] &= ~16u;
    if (pressed[0x148]) keyboard_rows[4] &= ~8u;
    if (pressed[0x14d]) keyboard_rows[4] &= ~4u;
}

static int handle_key(unsigned key) {
    unsigned raw = key >> 8;
    unsigned scan = raw & 0x17f;
    int down = !(raw & 128), first = down && !pressed[scan];
    pressed[scan] = down;
    if (prompt && down) {
        if (scan == 1) {
            prompt = 0;
            status = help;
        } else if (scan == 0x1c || scan == 0x11c) {
            switch (prompt) {
            case 0x3c: status = snapshot_save() ? "Saved /BACKUP.SNA" : "Unable to save snapshot"; break;
            case 0x3d: status = snapshot_load(backup) ? "Loaded /BACKUP.SNA" : "Unable to load /BACKUP.SNA"; break;
            case 0x3e:
                status = OS(SYS_MUTATE, 0, screen_file, memory + ROM_BYTES, SCREEN_BYTES) == 0
                    ? "Saved /SCREEN.SCR" : "Unable to save screen";
                break;
            case 0x58: reset_machine(); status = help; break;
            }
            prompt = 0;
            reset_keys();
        }
        return 1;
    }
    if (first) {
        switch (scan) {
        case 0x3b:
            status = open_file_dialog() == 0 ? "Choose a 48K SNA snapshot" : "Unable to open file dialog";
            reset_keys();
            return 1;
        case 0x3c: status = "Save /BACKUP.SNA? Enter / Esc"; break;
        case 0x3d: status = "Load /BACKUP.SNA? Enter / Esc"; break;
        case 0x3e: status = "Save /SCREEN.SCR? Enter / Esc"; break;
        case 0x58: status = "Reset the Spectrum? Enter / Esc"; break;
        case 1: return 0;
        default: refresh_keys(); return 1;
        }
        prompt = scan;
        reset_keys();
    } else if (!prompt) refresh_keys();
    return 1;
}

static void render(void) {
    unsigned flash = (frame_phase >> 4) & 1;
    unsigned border = cpu.BorderColor & 7;
    int changed = flash != rendered_phase || border != last_border || rendered_status != status;
    for (unsigned i = 0; i < SCREEN_BYTES; ++i) {
        uint8_t value = memory[ROM_BYTES + i];
        changed |= value != last_screen[i];
        last_screen[i] = value;
    }
    if (!changed) return;
    rendered_phase = flash;
    last_border = border;
    rendered_status = status;
    for (unsigned i = 0; i < WIDTH * HEIGHT; ++i) frame[i] = 0xb0b0b0;
    for (unsigned y = 6; y < 402; ++y)
        for (unsigned x = 6; x < WIDTH - 6; ++x) frame[y * WIDTH + x] = palette[border];

    for (unsigned y = 0; y < 192; ++y) {
        unsigned bitmap = ((y & 0xc0) << 5) | ((y & 7) << 8) | ((y & 0x38) << 2);
        unsigned attributes = 6144 + (y / 8) * 32;
        uint32_t *out = frame + (12 + y * 2) * WIDTH + 12;
        for (unsigned col = 0; col < 32; ++col) {
            unsigned bits = last_screen[bitmap + col], a = last_screen[attributes + col];
            unsigned bright = (a >> 3) & 8, invert = (a >> 7) & flash;
            uint32_t colors[2];
            colors[invert] = palette[bright | ((a >> 3) & 7)];
            colors[invert ^ 1] = palette[bright | (a & 7)];
            for (unsigned bit = 0; bit < 8; ++bit, out += 2) {
                uint32_t rgb = colors[(bits >> (7 - bit)) & 1];
                out[0] = out[1] = out[WIDTH] = out[WIDTH + 1] = rgb;
            }
        }
    }
    e80_text(12, 410, 0x202020, status);
    present(WIDTH, HEIGHT);
}

int e80_main(const char *path) {
    reset_machine();
    Z80FlagTables();
    status = help;
    if (path && *path)
        status = snapshot_load(path) ? "48K SNA snapshot loaded" : "Unable to load 48K SNA snapshot";
    uint64_t next_frame = clock_ticks();
    for (;;) {
        const char *selection = e80_picker();
        if (selection)
            status = snapshot_load(selection) ? "48K SNA snapshot loaded" : "Unable to load 48K SNA snapshot";
        for (unsigned key; (key = key_event()) != 0;)
            if (!handle_key(key)) return 0;
        uint64_t now = clock_ticks();
        unsigned frames = 0;
        while (now >= next_frame && frames < IDLE_LIMIT) {
            next_frame += FRAME_TICKS;
            ++frames;
            if (!prompt) {
                Z80Frame(&cpu);
                ++frame_phase;
            }
        }
        if (now >= next_frame) next_frame = now + FRAME_TICKS;
        render();
        if (OS(SYS_WAIT, EVENT_KEY, next_frame - now, 0, 0) < 0) return 1;
    }
}
