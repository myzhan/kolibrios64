/* Native port of File Speed for KolibriOS.
 *
 * Copyright (c) 2014, Marat Zakiyanov aka Mario79, aka Mario
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *        * Redistributions of source code must retain the above copyright
 *          notice, this list of conditions and the following disclaimer.
 *        * Redistributions in binary form must reproduce the above copyright
 *          notice, this list of conditions and the following disclaimer in the
 *          documentation and/or other materials provided with the distribution.
 *        * Neither the name of the <organization> nor the
 *          names of its contributors may be used to endorse or promote products
 *          derived from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY Marat Zakiyanov ''AS IS'' AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL <copyright holder> BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */
extern long native_call(long, long, long, long, long);
extern unsigned long clock_ticks(void), media_generation(void);
extern long benchmark_write(const char *, const void *, unsigned long,
                            unsigned long, unsigned long);
extern int key_event(void), click_event(void), pick_pending(void);
extern const unsigned char *glyphs(void);
extern void present(int,int);
extern long open_file_dialog(void);
extern const char *pick_result(void);
extern void *memset(void *, int, unsigned long);
#define CALL(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))

enum {
    W = 420, H = 316, ROWS = 18, PATH_CAP = 4096, SAMPLE_TICKS = 1600,
    SYS_OPEN = 4, SYS_READ = 5, SYS_CLOSE = 6, SYS_SEEK = 7, SYS_STAT = 8,
    SYS_SYSTEM = 13, SYS_WAIT_EVENT = 15, SYSTEM_HEAP_RESIZE = 57,
    EVENT_KEY = 1, EVENT_POINTER = 2
};
enum Phase { IDLE, READING, WRITING };
enum ResultKind { UNTESTED, SKIPPED, MEASURED, FAILED };

struct FileStat {
    unsigned long bytes;
    unsigned attributes;
    unsigned char reserved[52];
};
struct Result {
    unsigned long rate;
    enum ResultKind kind;
};

static unsigned *const frame = (unsigned *)0x100600000UL;
static const char *const names[ROWS] = {
    "512 B", "1 KiB", "2 KiB", "4 KiB", "8 KiB", "16 KiB",
    "32 KiB", "64 KiB", "128 KiB", "256 KiB", "512 KiB", "1 MiB",
    "2 MiB", "4 MiB", "8 MiB", "16 MiB", "32 MiB", "64 MiB"
};
static struct Result results[ROWS][2];
static char path[PATH_CAP];
static const char *status;
static void *buffer;
static long descriptor;
static unsigned long file_bytes, offset, transferred, started, media;
static unsigned block;
static int row, write_enabled, quit;
static enum Phase phase;

static void box(int x, int y, int w, int h, unsigned rgb)
{
    for (int j = y; j < y+h; ++j)
        for (int i = x; i < x+w; ++i) frame[j*W+i] = rgb;
}
static void draw_label(int x, int y, const char *text, unsigned rgb)
{
    const unsigned char *font = glyphs();
    for (; *text && x+6 <= W; ++text, x+=6) {
        const unsigned char *glyph = font + 9*(unsigned char)*text;
        for (int j = 0; j < 9; ++j)
            for (int i = 0; i < 6; ++i)
                if (glyph[j] & (1u << i)) frame[(y+j)*W+x+i] = rgb;
    }
}
static void number(unsigned long value, char *text)
{
    int len = 0;
    do {
        text[len++] = (char)('0' + value%10);
        value /= 10;
    } while (value);
    text[len] = 0;
    for (int i = 0; i < len/2; ++i) {
        char tmp = text[i];
        text[i] = text[len-i-1];
        text[len-i-1] = tmp;
    }
}
static void result_at(int x, int y, const struct Result *result)
{
    char text[24];
    if (result->kind == MEASURED) {
        number(result->rate,text);
        draw_label(x,y,text,0x214a22);
    } else {
        const char *placeholder = result->kind == SKIPPED ? "-" :
                                  result->kind == FAILED ? "Error" : "";
        draw_label(x,y,placeholder,0x484848);
    }
}
static void paint(void)
{
    box(0,0,W,H,0xeeeeee);
    box(6,5,408,17,0xffffff);
    unsigned length = 0;
    while (path[length]) ++length;
    if (length > 66) draw_label(9,9,"...",0);
    draw_label(length > 66 ? 27 : 9,9,path+(length > 66 ? length-63 : 0),0);
    box(6,26,80,19,0xbbd5e6);
    box(348,26,66,19,0xbbd5e6);
    draw_label(14,31,"Select file",0);
    draw_label(362,31,phase == IDLE ? "Run" : "Stop",0);
    box(101,29,12,12,0x555555);
    box(102,30,10,10,write_enabled ? 0x2c7b9e : 0xffffff);
    if (write_enabled) draw_label(104,30,"x",0xffffff);
    draw_label(119,31,"Test write speed",0);
    draw_label(9,50,"WARNING: Write testing overwrites the selected file!",0x8c2525);
    box(6,64,408,14,0xbbd5e6);
    draw_label(9,66,"Block size",0);
    draw_label(124,66,"Read KiB/s",0);
    draw_label(252,66,"Write KiB/s",0);
    for (int i = 0; i < ROWS; ++i) {
        int y = 80+12*i;
        if (phase != IDLE && row == i) box(6,y-1,408,12,0xc0daeb);
        draw_label(9,y,names[i],0);
        result_at(124,y,&results[i][0]);
        result_at(252,y,&results[i][1]);
    }
    draw_label(9,300,status,0x111111);
    present(W,H);
}

static void stop(const char *message)
{
    if (phase == READING && descriptor >= 0) CALL(SYS_CLOSE,descriptor,0,0,0);
    CALL(SYS_SYSTEM,SYSTEM_HEAP_RESIZE,0,0,0);
    phase = IDLE;
    status = message;
}

static int begin_phase(enum Phase next)
{
    phase = next;
    block = 512u << row;
    offset = transferred = 0;
    if (next == READING) {
        descriptor = CALL(SYS_OPEN,path,0,0,0);
        if (descriptor < 0) return 0;
    } else {
        /* Use a deterministic pattern instead of stale read-buffer contents. */
        memset(buffer,0,block);
    }
    started = clock_ticks();
    status = next == READING ? "Measuring read..." : "Measuring write...";
    return 1;
}

static void finish_phase(void)
{
    unsigned long ticks = clock_ticks()-started;
    struct Result *result = &results[row][phase == WRITING];
    result->rate = transferred * 100 / (ticks * 1024);
    result->kind = MEASURED;
    if (phase == READING) {
        CALL(SYS_CLOSE,descriptor,0,0,0);
        descriptor = -1;
        if (write_enabled) {
            begin_phase(WRITING);
            return;
        }
    }
    if (++row == ROWS || (512u << row) >= file_bytes) {
        stop("Done");
    } else if (!begin_phase(READING)) {
        results[row][0].kind = FAILED;
        stop("Could not reopen the selected file.");
    }
}

static void benchmark_step(void)
{
    long transferred_now;
    if (phase == READING) {
        long seek = CALL(SYS_SEEK,descriptor,offset,0,0);
        transferred_now = seek < 0 ? seek : CALL(SYS_READ,descriptor,buffer,block,0);
    } else {
        transferred_now = benchmark_write(path,buffer,block,offset,media);
    }
    if (transferred_now != block) {
        results[row][phase == WRITING].kind = FAILED;
        stop(phase == READING ? "Read failed or the file changed." : "Write failed or the volume changed.");
        return;
    }
    transferred += block;
    offset += block;
    if (offset > file_bytes-block) offset = 0;
    if (clock_ticks()-started >= SAMPLE_TICKS) finish_phase();
}

static void start(void)
{
    struct FileStat stat;
    media = media_generation();
    if (!*path || CALL(SYS_STAT,path,&stat,0,0) < 0 || (stat.attributes & 16)) {
        status = "Select a regular file.";
        return;
    }
    if (write_enabled && (stat.attributes & 1)) {
        status = "The selected file is read-only.";
        return;
    }
    file_bytes = stat.bytes;
    unsigned capacity = 0;
    for (int i = 0; i < ROWS; ++i) {
        unsigned size = 512u << i;
        enum ResultKind kind = size < file_bytes ? UNTESTED : SKIPPED;
        results[i][0] = (struct Result){0,kind};
        results[i][1] = (struct Result){0,write_enabled ? kind : SKIPPED};
        if (kind == UNTESTED) capacity = size;
    }
    if (!capacity) {
        status = "The file must be larger than 512 bytes.";
        return;
    }
    long address = CALL(SYS_SYSTEM,SYSTEM_HEAP_RESIZE,capacity,0,0);
    if (address <= 0) {
        status = "Could not allocate the transfer buffer.";
        return;
    }
    buffer = (void *)address;
    row = 0;
    if (!begin_phase(READING)) {
        results[row][0].kind = FAILED;
        stop("Could not open the selected file.");
    }
}

static void select_path(const char *choice)
{
    unsigned len = 0;
    while (len < PATH_CAP-1 && choice[len]) {
        path[len] = choice[len];
        ++len;
    }
    path[len] = 0;
    memset(results,0,sizeof results);
    status = "Ready";
}

static void toggle_run(void)
{
    if (phase == IDLE) start();
    else stop("Stopped");
}

void file_speed(const char *argument)
{
    select_path(argument);
    if (!*path) status = "Select a file to benchmark.";
    paint();
    while (!quit) {
        int redraw = 0;
        long event = CALL(SYS_WAIT_EVENT,EVENT_KEY | EVENT_POINTER,
                          phase != IDLE ? 0 : pick_pending() ? 5 : -1,0,0);
        if (event < 0) break;
        if (pick_pending()) {
            const char *choice = pick_result();
            if (choice) {
                select_path(choice);
                redraw = 1;
            }
        }
        if (event & EVENT_KEY) {
            int scan = key_event() >> 8;
            if (scan == 1) {
                if (phase == IDLE) quit = 1;
                else stop("Stopped");
                redraw = 1;
            } else if (scan == 28 && !pick_pending()) {
                toggle_run();
                redraw = 1;
            }
        }
        if (event & EVENT_POINTER) {
            int xy = click_event(), x = xy & 65535, y = xy >> 16;
            if (y >= 26 && y < 45 && !pick_pending()) {
                if (x >= 348 && x < 414) toggle_run();
                else if (phase == IDLE && x >= 6 && x < 86) open_file_dialog();
                else if (phase == IDLE && x >= 101 && x < 243) write_enabled = !write_enabled;
                redraw = 1;
            }
        }
        if (phase != IDLE) {
            int old_phase = phase, old_row = row;
            benchmark_step();
            if (old_phase != phase || old_row != row) redraw = 1;
        }
        if (redraw) paint();
    }
    if (phase != IDLE) stop("Stopped");
}
