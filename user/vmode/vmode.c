#include <stdint.h>
#include <stddef.h>

extern long native_call(long, long, long, long, long);
extern unsigned key_event(void), click_event(void);
extern void present(unsigned, unsigned);
extern void draw_text(unsigned, unsigned, unsigned, const char *);
extern unsigned pixels[] __attribute__((visibility("hidden")));

struct Display { uint64_t flags, host, ticks; };
extern long query_display(struct Display *);
struct DpLink { uint64_t path, clock_khz, status; };
extern long query_dp_link(struct DpLink *);

enum { WIDTH = 570, HEIGHT = 342, SYS_SYSTEM = 13, SYS_WAIT = 15,
       KEY = 1, CLICK = 2, CLOSE = 16, SCREEN_INFO = 9, SCREEN_POINTER = 11, PLACE = 31, TITLE = 35, CLOSE_EVENTS = 72, DISPLAY_MODE = 94, HDA_DP = 220 };
enum { PREVIEW = 1, KEEP = 2, REVERT = 3, LIMIT_GET = 4, LIMIT_SET = 5, LOGICAL_SET = 6, LOGICAL_FOLLOW = 7, VIRTIO = 1, GOP = 2, MANUAL = 0x100,
       PENDING = 0x200, OWN_PREVIEW = 0x400, FOLLOWING = 0x800, INTEL_DP = 0x1000,
       VIEWPORT = 0x2000, VIEWPORT_SHIFT = 14, VIEWPORT_SET = 10, BOTTOM = 17,
       INSET_SUPPORTED = 0x10000, INTEL_CURSOR = 0x20000, GOP_WC = 0x40000,
       FLIP_SET = 12, FLIP_WANTED = 0x80000, FLIP_LIVE = 0x100000, FLIP_FAULT = 0x200000,
       BLT_SET = 13, BLT_WANTED = 0x400000, BLT_LIVE = 0x800000, BLT_FAULT = 0x1000000,
       BLT_PAIR = 0x2000000, CPU_FLIP_ONLY = 0x4000000 };
enum { FIT = 0, FILL = 1, SAFE = 2, INSET = 3,
       VIEW_X = 336, VIEW_Y = 40, VIEW_W = 216, INSET_Y = 134 };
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

/* Submit short blocks through the regular mixer. Keep the master gain,
   mute setting and any other process's queued audio untouched. */
enum { PCM_WRITE = 61, PCM_PENDING = 62, PCM_VOLUME = 80, PCM_STOP = 81,
       UPTIME = 164, DP_ON = 3, SIDE = 24, SOUND = 20, FRAMES = 1024 };
static int16_t samples[FRAMES*2];
static unsigned sent;
static long test_deadline;
static const char *test_label;

static void stop_test(const char *message)
{
    if (test_deadline && sent) OS(SYS_SYSTEM, PCM_STOP, 0, 0, 0);
    test_deadline = 0;
    test_label = message;
}

/* Read before STOP can reset the descriptor. Keep errors from older
   kernels useful even when the extended controller report is missing. */
static void playback_failure(long result, unsigned block)
{
    static const char *const stage[] = {
        "PCM", "Stop timeout", "Reset assert", "Reset release",
        "Run timeout", "FIFO error", "BDL error", "FIFO timeout",
        "DP changed", "Sample copy", "Queue busy"
    };
    static const char hex[] = "0123456789ABCDEF";
    static char message[64];
    long report = OS(SYS_SYSTEM, HDA_DP, 5, 0, 0);
    unsigned code = report > 0 ? report & 255 : 0;
    char *out = append(message, "F8  ");
    out = append(out, stage[code < sizeof stage/sizeof *stage ? code : 0]);
    out = number(append(out, " #"), block);
    out = append(out, result < 0 ? " -" : " ");
    out = number(out, result < 0 ? 0u - (unsigned)result : (unsigned)result);
    if (code && code <= 7) {
        *out++ = ' ';
        for (int shift = 20; shift >= 8; shift -= 4)
            *out++ = hex[(report >> shift) & 15];
        *out = 0;
    }
    stop_test(message);
}

static void start_test(void)
{
    if (test_deadline) {
        stop_test(0);
        return;
    }
    long volume = OS(SYS_SYSTEM, PCM_VOLUME, 0, 0, 0);
    if (volume <= 0 || volume >> 32) {
        test_label = "F8  Unmute or raise volume first";
        return;
    }
    long state = OS(SYS_SYSTEM, HDA_DP, 0, 0, 0);
    if (state > DP_ON) OS(SYS_SYSTEM, HDA_DP, 2, 0, 0);
    if (state != DP_ON && OS(SYS_SYSTEM, HDA_DP, 1, 0, 0) < 0) {
        test_label = "F8  DP unavailable";
        return;
    }
    sent = 0;
    test_deadline = OS(SYS_SYSTEM, UPTIME, 0, 0, 0) + 6000000000L;
    test_label = "F8  Waiting for DP (cancel)";
}

static void test_step(void)
{
    if (!test_deadline) return;
    long state = OS(SYS_SYSTEM, HDA_DP, 0, 0, 0);
    if (state <= 0 || state > DP_ON || (sent && state != DP_ON) ||
        OS(SYS_SYSTEM, UPTIME, 0, 0, 0) >= test_deadline) {
        stop_test("F8  Check DP audio and retry");
        return;
    }
    if (state != DP_ON) return;
    long pending = OS(SYS_SYSTEM, PCM_PENDING, 0, 0, 0);
    if (pending < 0 && pending != -12) {
        playback_failure(pending, sent ? sent : 1);
        return;
    }
    if (pending < 0 || (!sent && pending)) {
        stop_test("F8  Audio busy or unavailable");
        return;
    }
    if (sent == SIDE*2 && !pending) {
        test_deadline = 0;
        test_label = "F8  Repeat left / right test";
        return;
    }
    while (pending < 4 && sent < SIDE*2) {
        /* 750 Hz, peak 1/8 full scale. Fade each end over 256 frames. */
        static const int16_t wave[] = {
            0,799,1567,2276,2896,3406,3784,4017,4096,4017,3784,3406,2896,2276,1567,799,
            0,-799,-1567,-2276,-2896,-3406,-3784,-4017,-4096,-4017,-3784,-3406,-2896,-2276,-1567,-799
        };
        unsigned right = sent >= SIDE, block = sent - right*SIDE;
        for (unsigned i = 0; i < FRAMES; i++) {
            int gain = block < SOUND ? 256 : 0;
            if (!block && i < 256) gain = i;
            if (block == SOUND-1 && i >= FRAMES-256) gain = FRAMES-1-i;
            samples[2*i+right] = wave[(i>>1)&31]*gain/256;
            samples[2*i+1-right] = 0;
        }
        long written = OS(SYS_SYSTEM, PCM_WRITE, samples, sizeof samples, 2);
        if (written != sizeof samples) {
            playback_failure(written, sent + 1);
            return;
        }
        ++pending;
        ++sent;
    }
    test_label = sent - pending < SIDE ? "F8  Left (cancel)" : "F8  Right (cancel)";
}

static void draw_dp_link(void)
{
    struct DpLink link;
    long refresh_millihz = query_dp_link(&link);
    if (refresh_millihz < 0) return;
    unsigned port = link.path & 255, lanes = (link.path >> 8) & 255;
    unsigned bpc = (link.path >> 16) & 255, pipe = (link.path >> 24) & 255;
    char text[48], *p = append(text, "Intel DP-");
    *p++ = port >= 1 && port <= 3 ? 'A' + port : '?';
    p = append(p, "   Pipe ");
    *p++ = pipe < 26 ? 'A' + pipe : '?';
    p = append(number(append(p, "   "), bpc), " bpc");
    unsigned aux = (link.path >> 32) & 255;
    unsigned fault = (link.path >> 40) & 255;
    unsigned retries = (link.path >> 48) & 255;
    int diagnostics = (link.path >> 56) == 1;
    if (diagnostics) {
        p = append(p, "   AUX ");
        *p++ = aux >= 1 && aux <= 3 ? 'A' + aux : '?';
        *p = 0;
    }
    draw_text(16, 138, ACCENT, text);

    p = number(append(text, "Refresh: "), refresh_millihz / 1000);
    *p++ = '.';
    *p++ = '0' + refresh_millihz / 100 % 10;
    *p++ = '0' + refresh_millihz / 10 % 10;
    *p++ = '0' + refresh_millihz % 10;
    append(p, " Hz");
    draw_text(16, 164, INK, text);

    p = number(append(text, "Link: "), link.clock_khz / 1000);
    p = number(append(p, " MHz x"), lanes);
    if (diagnostics && retries) number(append(p, "   Retry "), retries);
    draw_text(16, 190, INK, text);

    unsigned state = link.status & 7, phase = (link.status >> 3) & 7;
    static const char *const faults[] = {
        0, "No AUX route", "AUX busy", "AUX timeout", "AUX receive error",
        "AUX defer limit", "AUX request rejected", "Invalid DPCD response",
        "AUX controller stalled"
    };
    const char *message = phase == 1 ? "DisplayPort disconnected" :
                          diagnostics && fault && fault < sizeof faults / sizeof *faults ?
                              faults[fault] :
                          phase == 2 ? "Checking receiver" :
                          phase == 3 ? "Recovering link clock" :
                          phase == 4 ? "Equalizing lanes" :
                          phase == 5 ? "Verifying link" :
                          phase == 6 ? "Link recovery failed" :
                          !(state & 1) ? "Receiver not responding" :
                          !(state & 2) ? "Link configuration mismatch" :
                          !(state & 4) ? "Lanes unlocked or misaligned" :
                          link.status & 64 ? "Link retrained and locked" :
                                             "Link matched and locked";
    draw_text(16, 216, !phase && state == 7 ? ACCENT : phase > 1 && phase < 6 ? INK : RED, message);
    number(append(text, "Frame counter: "), link.status >> 32);
    draw_text(16, 242, INK, text);
}

/* Operation 4 adds a five-bit reason to the read-only HDA snapshot.
   A power loss can remove INTEL_DP before the next panel refresh. */
static void draw_dp_audio(int linked)
{
    static const char *const reasons[] = {
        0, "display path inactive", "power well off", "registers unavailable",
        "link training", "HPD low", "DPCD unavailable", "link config mismatch",
        "lanes not locked", "link changed", "reading EDID", "EDID read failed",
        "frame counter stuck", "no display codec", "unsupported codec ID",
        "codec power failed", "codec route failed", "audio clock failed",
        "pin enable failed", "codec state lost", "wake cleanup", "codec not responding"
    };
    long report = OS(SYS_SYSTEM, HDA_DP, 4, 0, 0);
    unsigned why = report < 0 ? 0 : (report >> 11) & 31;
    if (!linked && !why) return;
    long audio = report < 0 ? OS(SYS_SYSTEM, HDA_DP, 0, 0, 0) : report & 255;
    const char *route = audio == 0 ? "F7 DP audio: off" :
                        audio == 1 ? "F7 DP audio: waiting for link" :
                        audio == 2 ? "F7 DP audio: syncing" :
                        audio == 3 ? "F7 DP audio: stereo 48 kHz" :
                        audio == 4 ? "F7 DP audio: no PCM in EDID" :
                                     "F7 DP audio: HDA unavailable";
    char text[48];
    if (why && why < sizeof(reasons)/sizeof(reasons[0])) {
        append(append(text, "F7 DP audio: "), reasons[why]);
        route = text;
    }
    draw_text(16, 268, audio == DP_ON ? ACCENT : !linked || audio >= 4 ? RED : INK, route);
    if (!linked) return;
    button(16, 289, 320, test_deadline ? BLUE : GREY,
           test_label ? test_label : "F8  Test speakers: left then right");
}

/* Ctrl+Alt+F9 can change the policy outside VMODE. Use the live query
   rather than a local toggle, including while the audio test is playing. */
static int viewport(void)
{
    unsigned flags = display_info.flags;
    unsigned mode = (flags >> VIEWPORT_SHIFT) & 3;
    if (scanout <= 0 || (flags & 255) != GOP || !(flags & VIEWPORT) ||
        (mode == INSET && !(flags & INSET_SUPPORTED)))
        return -1;
    return mode;
}

static void draw_viewport(void)
{
    int mode = viewport();
    if (mode < 0) return;
    draw_text(VIEW_X, 16, ACCENT, mode == INSET ? "View: Inset panel" :
              mode == SAFE ? "View: Safe Area" :
              mode == FILL ? "View: Fill" : "View: Fit");
    button(VIEW_X, VIEW_Y, VIEW_W, mode == SAFE ? BLUE : GREY,
           mode == SAFE ? "F9  Restore Fit" : "F9  Show Safe Area");
    if (display_info.flags & INSET_SUPPORTED) {
        button(VIEW_X, INSET_Y, VIEW_W, mode == INSET ? BLUE : GREY,
               mode == INSET ? "F10  Restore Fit" : "F10  Inset panel");
        draw_text(VIEW_X, 164, INK, "Only the taskbar moves.");
        if (display_info.flags & INTEL_DP) {
            unsigned flags = display_info.flags;
            button(VIEW_X, 184, VIEW_W, flags & FLIP_WANTED ? BLUE : GREY,
                   flags & FLIP_FAULT ? "F12  Flip unavailable" :
                   flags & FLIP_LIVE ? "F12  Flip live / Off" :
                   flags & FLIP_WANTED ? "F12  Flip armed / Off" : "F12  Try page flips");
            if ((flags & CPU_FLIP_ONLY) && (flags & FLIP_WANTED))
                draw_text(VIEW_X, 210, ACCENT, "CPU copy only");
            else if (flags & (FLIP_WANTED | BLT_FAULT))
                draw_text(VIEW_X, 210, flags & BLT_FAULT ? RED : ACCENT,
                          flags & BLT_FAULT ? "GPU copy unavailable" :
                          flags & BLT_PAIR ? "B  Dual GPU copy / Off" :
                          flags & BLT_LIVE ? "B  GPU copy live / Off" :
                          flags & BLT_WANTED ? "B  Testing GPU copy" : "B  Try GPU copy");
            draw_text(VIEW_X, 256, ACCENT, display_info.flags & GOP_WC ?
                      "Framebuffer: PAT WC" : "Framebuffer: default");
            draw_text(VIEW_X, 230, ACCENT, display_info.flags & INTEL_CURSOR ?
                      "Cursor: Intel hardware" : "Cursor: software");
        } else draw_text(VIEW_X, 188, INK, "No black borders.");
    } else if (mode == SAFE) {
        draw_text(VIEW_X, 138, INK, "5% margin on each edge");
    } else {
        draw_text(VIEW_X, 138, INK, "Taskbar off screen?");
        draw_text(VIEW_X, 164, INK, "Press F9 for Safe Area.");
    }
}

/* Snapshot on demand. Periodic panel redraws would become measurements
 * themselves, biasing idle intervals and evicting the drag being studied. */
struct Sample {
    uint64_t end, compose, submit, motion, compared, flags;
};
struct Drag {
    uint64_t paints, reused, candidates, skipped;
};
struct Upload {
    uint64_t end, validate, copy, damage, next_frame;
    uint32_t input, written, dense_kib, helpers;
};
struct Samples {
    uint64_t count, period, deferred, hz;
    struct Sample ring[64];
    struct Drag drag;
    uint64_t uploads;
    struct Upload upload[64];
    uint64_t avx2_frames;
};
enum { FRAME_STATS = 11, DRAG_STATS = 14, UPLOAD_STATS = 15, VECTOR_STATS = 16,
       FRAME_BYTES = 3104, DRAG_BYTES = 3136 };
_Static_assert(offsetof(struct Samples, drag)==FRAME_BYTES, "DISPLAY_FRAME_STATS");
_Static_assert(offsetof(struct Samples, uploads)==DRAG_BYTES, "DISPLAY_DRAG_STATS");
_Static_assert(offsetof(struct Samples, avx2_frames)==6728, "DISPLAY_UPLOAD_STATS");
_Static_assert(sizeof(struct Samples)==6736, "DISPLAY_VECTOR_STATS");
static struct Samples stats;
static unsigned timing, paths, sampled, have_uploads, have_vectors;

static void next_page(void)
{
    if (++paths == (have_uploads ? 3u : 2u)) paths = 0;
}

static unsigned tenths(uint64_t cycles)
{
    if (cycles > UINT64_MAX/10000) return 999999;
    uint64_t scaled = cycles * 10000;
    uint64_t t = scaled/stats.hz + (scaled%stats.hz >= (stats.hz+1)/2);
    return t > 999999 ? 999999 : (unsigned)t;
}

static char *millis(char *p, unsigned t)
{
    p = number(p, t/10);
    *p++ = '.';
    *p++ = '0' + t%10;
    return append(p, " ms");
}

static unsigned sorted_p95(unsigned values[], unsigned count)
{
    for (unsigned i = 1; i < count; ++i) {
        unsigned j = i, v = values[i];
        while (j && values[j-1] > v) {
            values[j] = values[j-1];
            --j;
        }
        values[j] = v;
    }
    return values[(count*95-1)/100];
}

static void percentile(unsigned y, const char *name, unsigned values[], unsigned count, unsigned frames)
{
    char text[40];
    draw_text(16, y, INK, name);
    if (!count) {
        draw_text(262, y, INK, "No samples");
        return;
    }
    unsigned p95 = sorted_p95(values, count);
    millis(text, values[(count-1)/2]);
    draw_text(262, y, INK, text);
    millis(text, p95);
    draw_text(412, y, p95 > tenths(stats.period*frames) ? RED : ACCENT, text);
}

/* Match the drag, submission and live-address observation in the SAME
   ring entry. A pair of marginal percentiles would overstate latency.
   Keep unconfirmed flips visible in the totals without timing them. */
static void draw_paths(unsigned first, unsigned n)
{
    struct Path {
        unsigned attempts, count, drags, latch[64], drag[64];
    } path[2];
    for (unsigned i = 0; i < 2; ++i)
        path[i].attempts = path[i].count = path[i].drags = 0;
    unsigned gaps[64], pairs = 0;
    uint64_t previous = 0;
    for (unsigned i = 0; i < n; ++i) {
        const struct Sample *s = &stats.ring[(first+i)&63];
        uint64_t delay = s->flags >> 16, current = 0;
        if (s->flags & 8) {
            struct Path *p = &path[!!(s->flags & 16)];
            ++p->attempts;
            if (delay) {
                p->latch[p->count++] = tenths(delay);
                if (s->motion && delay <= UINT64_MAX-s->motion) {
                    p->drag[p->drags++] = tenths(s->motion+delay);
                    if (delay <= UINT64_MAX-s->end) current = s->end+delay;
                }
            }
        }
        /* Never bridge a missing latch, a non-drag or a direct frame. */
        if (previous && current > previous) gaps[pairs++] = tenths(current-previous);
        previous = current;
    }
    char text[68], *out = append(text, "Confirmed / submitted    CPU ");
    for (unsigned i = 0; i < 2; ++i) {
        if (i) out = append(out, "    GPU ");
        out = number(append(number(out, path[i].count), "/"), path[i].attempts);
    }
    draw_text(16, 46, INK, text);
    box(12, 76, 546, 24, BLUE);
    draw_text(16, 80, ACCENT, "Flip observed");
    draw_text(262, 80, ACCENT, "Median");
    draw_text(412, 80, ACCENT, "95th pct");
    percentile(108, "CPU submit to flip", path[0].latch, path[0].count, 1);
    percentile(134, "GPU submit to flip", path[1].latch, path[1].count, 1);
    percentile(160, "CPU drag sample to flip", path[0].drag, path[0].drags, 2);
    percentile(186, "GPU drag sample to flip", path[1].drag, path[1].drags, 2);
    percentile(212, "Drag flip interval", gaps, pairs, 1);
    out = number(append(text, "Confirmed drags    CPU "), path[0].drags);
    out = number(append(out, "    GPU "), path[1].drags);
    number(append(out, "    Intervals "), pairs);
    draw_text(16, 242, INK, text);
    const struct Drag *d = &stats.drag;
    if (d->paints && d->paints <= UINT32_MAX && d->reused <= d->paints &&
        d->candidates && d->skipped <= d->candidates) {
        uint64_t total = d->candidates, saved = d->skipped;
        while (total > UINT64_MAX / 1000) { total >>= 1; saved >>= 1; }
        unsigned permille = saved * 1000 / total;
        out = number(append(text, "Last drag   Reuse "), d->reused);
        out = number(append(out, "/"), d->paints);
        out = number(append(out, "   Skipped "), permille/10);
        append(number(append(out, "."), permille%10), "% of bytes");
        draw_text(16, 266, ACCENT, text);
    } else {
        draw_text(16, 266, INK, "Last drag   No tiled client data");
    }
    draw_text(16, 287, INK, "Red >2 frames drag, >1 other. Includes polling, excludes panel.");
    draw_text(16, 310, INK, have_uploads ?
              "Space to sample    Tab for uploads    F12 for flips in VMODE" :
              "Space to sample    Tab for summary    F12 for flips in VMODE");
}

/* A write may be occluded, coalesced with other updates or superseded.
   Pair it only to the next actual submission, never to a later occupant
   of the same ring slot. Multiple writes can precede one submission. */
static void draw_uploads(void)
{
    unsigned checks[64], copies[64], damage[64], total[64], gaps[64];
    unsigned n = stats.uploads > 64 ? 64 : (unsigned)stats.uploads;
    unsigned unchanged = 0, parallel = 0, peak = 0, pairs = 0;
    uint64_t input = 0, written = 0, dense = 0;
    for (unsigned i = 0; i < n; ++i) {
        const struct Upload *u = &stats.upload[(stats.uploads-n+i)&63];
        checks[i] = tenths(u->validate);
        copies[i] = tenths(u->copy);
        damage[i] = tenths(u->damage);
        total[i] = tenths(u->validate + u->copy + u->damage);
        input += u->input;
        written += u->written;
        dense += u->dense_kib;
        parallel += u->helpers != 0;
        if (u->helpers > peak) peak = u->helpers;
        if (!u->written) {
            ++unchanged;
        } else if (u->next_frame < stats.count && stats.count-u->next_frame <= 64) {
            uint64_t end = stats.ring[u->next_frame&63].end;
            if (end >= u->end) gaps[pairs++] = tenths(end-u->end);
        }
    }
    char text[80], *p = number(append(text, "Calls "), n);
    p = number(append(p, "    No writes "), unchanged);
    p = number(append(p, "    Parallel "), parallel);
    number(append(p, "    Peak helpers "), peak);
    draw_text(16, 46, INK, text);
    box(12, 76, 546, 24, BLUE);
    draw_text(16, 80, ACCENT, "Window uploads");
    draw_text(262, 80, ACCENT, "Median");
    draw_text(412, 80, ACCENT, "95th pct");
    percentile(108, "Page validation", checks, n, 1);
    percentile(134, "Compare and copy", copies, n, 1);
    percentile(160, "Damage tracking", damage, n, 1);
    percentile(186, "Total upload", total, n, 1);
    percentile(212, "Write to next submit", gaps, pairs, 1);
    p = number(append(text, "Input "), (unsigned)((input+1023)/1024));
    p = number(append(p, " KiB   Wrote "), (unsigned)((written+1023)/1024));
    append(number(append(p, " KiB   Bulk "), (unsigned)dense), " KiB");
    draw_text(16, 242, INK, text);
    p = number(append(text, "Next submit pairs "), pairs);
    number(append(p, "/"), n-unchanged);
    draw_text(16, 266, INK, text);
    draw_text(16, 287, INK, "Next submit may include other windows or skip hidden pixels.");
    draw_text(16, 310, INK, "Space to sample    Tab for summary    Red exceeds one frame.");
}

static void draw_timing(void)
{
    char text[68];
    unsigned compose[64], submit[64], motion[64], intervals[64];
    unsigned avx2 = 0, streamed = 0, gpu = 0, latch[64], confirmed = 0;
    unsigned work[64], measured = 0, late = 0;
    unsigned compose_peak = 0, have_compose_peak = 0;
    unsigned drags = 0, pairs = 0, pipe = 0, partial = 0, watchdog = 0, helpers = 0;
    draw_text(16, 14, ACCENT, "GOP frame timing");
    button(378, 10, 174, GREY, "F11 / Esc   Back");
    /* Reuse the same snapshot across pages, including key-up events. */
    if (!sampled) {
        long rc = OS(SYS_SYSTEM, DISPLAY_MODE, VECTOR_STATS, &stats, sizeof(stats));
        have_vectors = !rc;
        if (rc)
            rc = OS(SYS_SYSTEM, DISPLAY_MODE, UPLOAD_STATS, &stats,
                    offsetof(struct Samples, avx2_frames));
        have_uploads = !rc;
        if (rc) {
            if (paths == 2) paths = 0;
            rc = OS(SYS_SYSTEM, DISPLAY_MODE, DRAG_STATS, &stats, DRAG_BYTES);
        }
        if (rc) {
            /* Older kernels only know the original frame ring. */
            stats.drag = (struct Drag){0};
            rc = OS(SYS_SYSTEM, DISPLAY_MODE, FRAME_STATS, &stats, FRAME_BYTES);
        }
        sampled = !rc && stats.count && stats.hz && stats.period &&
                  stats.period <= UINT64_MAX/2 ? 1 : 2;
    }
    button(186, 10, 176, BLUE, !paths ? "Tab  Flip paths" :
           paths == 1 && have_uploads ? "Tab  Uploads" : "Tab  Summary");
    if (sampled != 1) {
        draw_text(16, 52, INK, "No calibrated GOP samples available.");
        return;
    }
    unsigned n = stats.count > 64 ? 64 : (unsigned)stats.count;
    unsigned first = (unsigned)stats.count - n;
    if (paths == 2) {
        draw_uploads();
        return;
    }
    if (paths) {
        draw_paths(first, n);
        return;
    }
    for (unsigned i = 0; i < n; ++i) {
        const struct Sample *s = &stats.ring[(first+i)&63];
        if (have_vectors) avx2 += (stats.avx2_frames >> ((first+i)&63)) & 1;
        compose[i] = tenths(s->compose);
        submit[i] = tenths(s->submit);
        pipe += (s->flags&3) == 1;
        watchdog += (s->flags&3) == 2;
        partial += (s->flags&4) != 0;
        if (s->flags&8) {
            if (s->flags&16) ++gpu;
            else ++streamed;
            if (s->flags >> 16) latch[confirmed++] = tenths(s->flags >> 16);
        }
        if (s->flags & 128) {
            unsigned workers = (s->flags >> 5) & 3;
            if (workers > compose_peak) compose_peak = workers;
            have_compose_peak = 1;
        }
        unsigned active = (s->flags >> 8) & 255;
        if (active > helpers) helpers = active;
        if (s->motion) {
            motion[drags++] = tenths(s->motion);
            const struct Sample *prev = &stats.ring[(first+i-1)&63];
            /* Zero means that the path supplied no work counter. */
            if (s->compared) work[measured++] = (unsigned)((s->compared+1023)/1024);
            if (i && prev->motion && s->end > prev->end) {
                uint64_t delta = s->end-prev->end;
                intervals[pairs++] = tenths(delta);
                if (delta > stats.period && delta-stats.period > stats.period/2) ++late;
            }
        }
    }
    char *p = millis(append(text, "Budget "), tenths(stats.period));
    p = number(append(p, "     Frames "), n);
    number(append(p, "     Drag samples "), drags);
    draw_text(16, 46, INK, text);
    if (have_vectors) {
        p = number(append(text, "AVX2 "), avx2);
        number(append(p, "/"), n);
        draw_text(456, 46, avx2 ? ACCENT : INK, text);
    }
    box(12, 76, 546, 24, BLUE);
    draw_text(16, 80, ACCENT, "CPU timings");
    draw_text(262, 80, ACCENT, "Median");
    draw_text(412, 80, ACCENT, "95th pct");
    percentile(108, "Composition", compose, n, 1);
    percentile(134, "Framebuffer submit", submit, n, 1);
    percentile(160, "Drag sample to submit", motion, drags, 2);
    percentile(186, "Drag frame interval", intervals, pairs, 1);
    percentile(212, "Submit to flip observed", latch, confirmed, 1);
    p = number(append(text, "Partial "), partial);
    p = number(append(p, "     Pipe paced "), pipe);
    p = number(append(p, "     Watchdog "), watchdog);
    p = number(append(p, "   CPU copy "), streamed);
    number(append(p, "   GPU "), gpu);
    draw_text(16, 236, INK, text);
    p = number(append(text, "Deferred "), (unsigned)stats.deferred);
    p = append(p, "    Peak helpers   Compose ");
    p = have_compose_peak ? number(p, compose_peak) : append(p, "--");
    number(append(p, "   Output "), helpers);
    draw_text(16, 258, INK, text);
    /* percentile() sorted the adjacent drag intervals above. */
    p = number(append(text, "Drag >1.5x "), late);
    p = number(append(p, "/"), pairs);
    p = append(p, "   Max ");
    p = pairs ? millis(p, intervals[pairs-1]) : append(p, "--");
    p = append(p, "   Work P95 ");
    if (measured) append(number(p, sorted_p95(work, measured)), " KiB");
    else append(p, "--");
    draw_text(16, 284, late ? RED : INK, text);
    draw_text(16, 310, INK, "Space: sample    Flip includes polling, excludes panel response.");
}

static void draw(void)
{
    char text[48];
    box(0, 0, WIDTH, HEIGHT, PAPER);
    if (timing) {
        draw_timing();
        present(WIDTH, HEIGHT);
        return;
    }
    unsigned backend = display_info.flags & 255;
    if (scanout <= 0) draw_text(16, 16, RED, "No active display surface.");
    else {
        draw_text(16, 16, INK, backend == VIRTIO ? "VirtIO GPU" : "UEFI GOP");
        size_text(append(text, "Current: "), scanout & 65535, (unsigned)scanout >> 16);
        draw_text(16, 44, INK, text);
    }
    if (backend == GOP && scanout > 0) {
        if (viewport() == FIT && OS(SYS_SYSTEM, SCREEN_INFO, 0, 0, 0) == scanout) {
            draw_text(16, 78, INK, "End: use pointer   Home: reset");
            long bottom = OS(SYS_SYSTEM, DISPLAY_MODE, BOTTOM, 0xffff, 0);
            if (bottom > 0) {
                char *end = number(append(text, "Bottom "), bottom);
                append(end, "  PgUp/Dn: 32px  Up/Down: 1px");
                draw_text(16, 104, ACCENT, text);
            }
        } else {
            draw_text(16, 78, INK, "Firmware selects the output mode at boot.");
            draw_text(16, 104, INK, "Ctrl+Alt+F9 cycles Fit, Fill and Safe Area.");
        }
        button(176, 12, 144, GREY, "F11  Timing");
        draw_viewport();
        if (display_info.flags & INTEL_DP) draw_dp_link();
        draw_dp_audio(display_info.flags & INTEL_DP);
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
    if (scanout > 0) {
        long bounds = OS(SYS_SYSTEM, DISPLAY_MODE, LIMIT_GET, 0, 0);
        if (!(display_info.flags & PENDING)) {
            unsigned desktop = OS(SYS_SYSTEM, SCREEN_INFO, 0, 0, 0);
            size_text(append(text, "F5 Desktop: "), desktop & 65535, desktop >> 16);
            button(368, 294, 194, GREY, text);
            button(16, 316, 320, display_info.flags & FOLLOWING ? BLUE : GREY,
                   display_info.flags & FOLLOWING ? "F6 Restore 1024 x 768 desktop" : "F6 Match desktop to output");
            if (outcome == -2) draw_text(346, 320, RED, "Not enough memory");
        }
        if (bounds > 0 && bounds != scanout) {
            size_text(append(text, "Area: "), bounds & 65535, (unsigned)bounds >> 16);
            draw_text(336, 210, ACCENT, text);
            if (!(display_info.flags & PENDING))
                button(336, 250, 216, GREY, "F4 Clear screen limits");
        }
    }
    present(WIDTH, HEIGHT);
}

static void change(unsigned operation, unsigned size)
{
    outcome = OS(SYS_SYSTEM, DISPLAY_MODE, operation, size, 0);
    scanout = query_display(&display_info);
}

static void cycle_desktop(void)
{
    unsigned current = OS(SYS_SYSTEM, SCREEN_INFO, 0, 0, 0);
    unsigned next = 0;
    if (current == (1024 | 768<<16)) next = 800 | 600<<16;
    else if (current == (800 | 600<<16)) next = 800 | 480<<16;
    change(LOGICAL_SET, next);
}

static void match_output(void)
{
    change(display_info.flags & FOLLOWING ? LOGICAL_SET : LOGICAL_FOLLOW, 0);
}

static void toggle_viewport(int requested)
{
    int mode = viewport();
    if (requested == INSET && !(display_info.flags & INSET_SUPPORTED)) return;
    if (mode >= 0) change(VIEWPORT_SET, mode == requested ? FIT : requested);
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
    if (timing) {
        if (x >= 378 && x < 552 && y >= 10 && y < 34) timing = 0;
        if (x >= 186 && x < 362 && y >= 10 && y < 34) next_page();
        return;
    }
    if ((display_info.flags & 255) == GOP && x >= 176 && x < 320 && y >= 12 && y < 36) {
        paths = sampled = 0;
        timing = 1;
        return;
    }
    if (x >= VIEW_X && x < VIEW_X+VIEW_W && viewport() >= 0) {
        if (y >= VIEW_Y && y < VIEW_Y+24) {
            toggle_viewport(SAFE);
            return;
        }
        if ((display_info.flags & INTEL_DP) && y >= 184 && y < 208) {
            change(FLIP_SET, !(display_info.flags & FLIP_WANTED));
            return;
        }
        if ((display_info.flags & (FLIP_WANTED | CPU_FLIP_ONLY)) == FLIP_WANTED && y >= 208 && y < 228) {
            change(BLT_SET, !(display_info.flags & BLT_WANTED));
            return;
        }
        if (y >= INSET_Y && y < INSET_Y+24) {
            toggle_viewport(INSET);
            return;
        }
    }
    if ((display_info.flags & INTEL_DP) && x >= 16 && x < 336 && y >= 289 && y < 313) {
        start_test();
        return;
    }
    if (y >= 316 && y < 340 && x >= 16 && x < 336 && !(display_info.flags & PENDING)) {
        match_output();
        return;
    }
    if (y >= 294 && y < 318 && x >= 368 && x < 562 && !(display_info.flags & PENDING)) {
        cycle_desktop();
        return;
    }
    if (y >= 250 && y < 274 && x >= 336 && x < 552 && !(display_info.flags & PENDING)) {
        long bounds = OS(SYS_SYSTEM, DISPLAY_MODE, LIMIT_GET, 0, 0);
        if (bounds > 0 && bounds != scanout) change(LIMIT_SET, 0);
        return;
    }
    if ((display_info.flags & 255) != VIRTIO) return;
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
    if (scan == 0x57 && backend == GOP) {
        paths = sampled = 0;
        timing ^= 1;
        return 1;
    }
    if (timing) {
        if (scan == 1) timing = 0;
        if (scan == 15) next_page();
        if (scan == 0x39 || ch == ' ') sampled = 0;
        return 1;
    }
    if (scan == 1) {
        if (!(display_info.flags & OWN_PREVIEW)) return 0;
        change(REVERT, 0);
        return 1;
    }
    if (scan == 0x30 && (display_info.flags & (FLIP_WANTED | CPU_FLIP_ONLY)) == FLIP_WANTED) {
        change(BLT_SET, !(display_info.flags & BLT_WANTED));
        return 1;
    }
    if (scan == 0x58 && (display_info.flags & INTEL_DP)) {
        change(FLIP_SET, !(display_info.flags & FLIP_WANTED));
        return 1;
    }
    /* A monitor can crop the bottom rows without reporting the loss
       to the GPU. Allow adjustment even with the pointer out of view. */
    if (backend == GOP && viewport() == FIT && scanout > 0 &&
        (scan == 0x14f || scan == 0x147 || scan == 0x149 || scan == 0x151 ||
         scan == 0x148 || scan == 0x150) &&
        OS(SYS_SYSTEM, SCREEN_INFO, 0, 0, 0) == scanout) {
        long height = 0;
        if (scan == 0x14f) {
            long point = OS(SYS_SYSTEM, SCREEN_POINTER, 0, 0, 0);
            if (point < 0) return 1;
            height = ((unsigned)point >> 16) + 1;
        } else if (scan != 0x147) {
            long current = OS(SYS_SYSTEM, DISPLAY_MODE, BOTTOM, 0xffff, 0);
            if (current <= 0) return 1;
            long full = (unsigned)scanout >> 16;
            long min = full - full/4;
            if (min < 480) min = 480;
            height = current + (scan == 0x149 ? -32 : scan == 0x151 ? 32 :
                                scan == 0x148 ? -1 : 1);
            if (height < min) height = min;
            if (height > full) height = full;
            if (height == current) return 1;
        }
        change(BOTTOM, height);
        return 1;
    }
    if (scan == 0x43 || scan == 0x44) {
        toggle_viewport(scan == 0x43 ? SAFE : INSET);
        return 1;
    }
    if (scan == 0x42 && (display_info.flags & INTEL_DP)) {
        start_test();
        return 1;
    }
    if (scan == 0x41 && (display_info.flags & INTEL_DP)) {
        stop_test(0);
        long state = OS(SYS_SYSTEM, HDA_DP, 0, 0, 0);
        OS(SYS_SYSTEM, HDA_DP, state ? 2 : 1, 0, 0);
        return 1;
    }
    if (scan == 0x40 && !(display_info.flags & PENDING)) {
        match_output();
        return 1;
    }
    if (scan == 0x3f && !(display_info.flags & PENDING)) {
        cycle_desktop();
        return 1;
    }
    if (scan == 0x3e && !(display_info.flags & PENDING)) {
        change(LIMIT_SET, 0);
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
    int redraw = 1;
    for (;;) {
        const char *previous = test_label;
        test_step();
        if (redraw || previous != test_label) draw();
        long events = OS(SYS_WAIT, KEY | CLICK | CLOSE, test_deadline ? 1 : 40, 0, 0);
        uint64_t previous_flags = display_info.flags;
        scanout = query_display(&display_info);
        redraw = events || (!timing && (!test_deadline || previous_flags != display_info.flags));
        if (events < 0 || (events & CLOSE)) break;
        unsigned backend = display_info.flags & 255;
        if (events & KEY) { if (!key(key_event(), backend)) break; }
        if (events & CLICK) click(click_event());
    }
    stop_test(0);
    if (display_info.flags & OWN_PREVIEW) change(REVERT, 0);
    return 0;
}
