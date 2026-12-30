/* Ghost Monitor display and native x86-64 stress workers. */
#include <stdint.h>

extern long native_call(long, long, long, long, long);
extern unsigned long clock_ticks(void);
extern unsigned key_event(void), click_event(void);
extern void draw_text(unsigned, unsigned, unsigned, const char *);
extern void present(int, int);
extern void cpu_id(unsigned leaf, unsigned registers[4]);
extern uint64_t memory_info(uint64_t *free_bytes);
extern uint64_t test_batch(unsigned profile);
extern void worker_entry(void) __attribute__((visibility("hidden")));
extern unsigned pixels[] __attribute__((visibility("hidden")));

struct Clock { uint64_t now, busy, cpus; };
extern void runtime_clock(struct Clock *);

enum { WIDTH = 310, HEIGHT = 460, HISTORY = 286, TOP = 88, GRAPH_H = 102,
       BACK = 0x5080d0, PANEL = 0x4070c0, INK = 0xffffff, GRID = 0x608cd0,
       CPU = 0xefff65, RAM = 0x92ffad, TEMP = 0xffaf6c, NO_DATA = 255 };
enum { WAIT_KEY = 1, WAIT_CLICK = 2, WAIT_CLOSE = 16 };
enum { STOPPED, RUNNING, STOPPING, PASSED, FAILED };
enum { INFO, TESTS, CONFIG, ABOUT, BOARD };
enum { BOARD_SENSORS = 114, TSC_FREQUENCY = 118, ID_UGURU = 0x10000 };

#define OS(n,a,b,c,d) native_call((n), (long)(a), (long)(b), (long)(c), (long)(d))

struct BoardSensors {
    uint32_t id, revision;
    int32_t temperature[3], fans[3], voltage[9], reserved;
    int32_t fans_extra[2], voltage_extra, extension_reserved;
    int32_t voltage_last, full_reserved;
};
_Static_assert(__builtin_offsetof(struct BoardSensors, fans_extra) == 72, "board fan extension ABI");
_Static_assert(__builtin_offsetof(struct BoardSensors, voltage_last) == 88, "board voltage extension ABI");
_Static_assert(sizeof(struct BoardSensors) == 96, "board sensor ABI");
static struct BoardSensors board;
static int board_available;
static const char *const tabs[] = {"Info", "Tests", "Config", "About", "Board"};
static const char *const profiles[] = {"Integer", "x87", "SSE2", "Memory"};
static unsigned tab, profile, interval;
static unsigned position, filled, cpu_percent, ram_percent;
static unsigned colors[3];
static const unsigned palette[] = {CPU, RAM, TEMP, 0xff7070, 0xe6a6ff, 0xffffff};
static uint64_t free_bytes, total_bytes, tsc_mhz;
static long temperature;
static struct Clock previous;
static uint8_t history[6][HISTORY];
static unsigned worker_state, continuous;
static uint64_t verified;
static volatile uint64_t memory_pattern[8192];
static unsigned family, model, mmx, mhz, cpu_count;
static char vendor[13], number[24];

static void box(unsigned x, unsigned y, unsigned w, unsigned h, unsigned color)
{
    for (unsigned row = y; row < y + h; ++row)
        for (unsigned col = x; col < x + w; ++col) pixels[row * WIDTH + col] = color;
}

static void text(unsigned x, unsigned y, unsigned color, const char *s)
{
    draw_text(x, y, color, s);
}

static void value(unsigned x, unsigned y, uint64_t n, char suffix, unsigned color)
{
    unsigned pos = sizeof(number);
    number[--pos] = 0;
    if (suffix) number[--pos] = suffix;
    do { number[--pos] = '0' + n % 10; n /= 10; } while (n);
    text(x, y, color, number + pos);
}

static void button(unsigned x, unsigned y, unsigned w, const char *label, int active)
{
    box(x, y, w, 24, active ? 0x28549e : PANEL);
    text(x + 6, y + 4, INK, label);
}

static void cpu_info(void)
{
    long hz = OS(13, TSC_FREQUENCY, 0, 0, 0);
    if (hz > 0) tsc_mhz = (hz + 500000) / 1000000;
    unsigned registers[4];
    cpu_id(0, registers);
    unsigned max_leaf = registers[0];
    unsigned order[] = {1, 3, 2};
    for (unsigned i = 0; i < 12; ++i) vendor[i] = registers[order[i / 4]] >> ((i % 4) * 8);
    cpu_id(1, registers);
    unsigned signature = registers[0];
    family = (signature >> 8) & 15;
    model = (signature >> 4) & 15;
    if (family == 6 || family == 15) model |= (signature >> 12) & 0xf0;
    if (family == 15) family += (signature >> 20) & 255;
    mmx = (registers[3] >> 23) & 1;
    if (max_leaf >= 0x16) {
        cpu_id(0x16, registers);
        mhz = registers[0] & 65535;
    }
}

static unsigned temperature_point(long n)
{
    return n < 0 ? NO_DATA : n > 100000 ? 100 : n / 1000;
}

static void sample(void)
{
    struct Clock current;
    runtime_clock(&current);
    board_available = OS(13, BOARD_SENSORS, &board, sizeof(board), 0) == 0;
    if (tab == BOARD && !board_available) tab = INFO;
    cpu_count = current.cpus;
    if (previous.now && current.now > previous.now && current.busy >= previous.busy && current.cpus) {
        uint64_t available = (current.now - previous.now) * current.cpus;
        uint64_t busy = current.busy - previous.busy;
        cpu_percent = busy >= available ? 100 : busy * 100 / available;
    }
    previous = current;
    total_bytes = memory_info(&free_bytes);
    if (total_bytes && free_bytes <= total_bytes)
        ram_percent = (total_bytes - free_bytes) * 100 / total_bytes;
    temperature = OS(13, 65, 0, 0, 0);
    if (temperature < 0) temperature = OS(13, 64, 0, 0, 0);
    history[0][position] = cpu_percent;
    history[1][position] = ram_percent;
    history[2][position] = temperature_point(temperature);
    for (unsigned i = 0; i < 3; ++i)
        history[3+i][position] = board_available ? temperature_point(board.temperature[i]) : NO_DATA;
    position = (position + 1) % HISTORY;
    if (filled < HISTORY) ++filled;
}

static void plot(unsigned series, unsigned color)
{
    unsigned prior = NO_DATA;
    for (unsigned i = 0; i < filled; ++i) {
        unsigned y = history[series][(position + HISTORY - filled + i) % HISTORY];
        if (y != NO_DATA) {
            unsigned lo = prior == NO_DATA || y < prior ? y : prior;
            unsigned hi = prior == NO_DATA || y > prior ? y : prior;
            box(12 + HISTORY - filled + i, TOP + 100 - hi, 1, hi - lo + 1, color);
        }
        prior = y;
    }
}

static unsigned state_now(void)
{
    return __atomic_load_n(&worker_state, __ATOMIC_ACQUIRE);
}

static void set_state(unsigned state)
{
    __atomic_store_n(&worker_state, state, __ATOMIC_RELEASE);
}

static void reset_test(void)
{
    __atomic_store_n(&verified, 0, __ATOMIC_RELAXED);
    set_state(STOPPED);
}

/* Pass the run mode with the thread argument so it is fixed for this job.
   Each counter increment represents a fully checked batch, even when the
   user requests a stop midway through it. */
void run_test(unsigned argument)
{
    unsigned test = argument & 3;
    int sustained = argument & 4;
    const uint64_t expected[] = {0x7ab9e2debb47a000ULL, 4096, 8192};
    for (uint64_t batch = 0; (sustained || batch < 8192) && state_now() == RUNNING; ++batch) {
        int good = 1;
        if (test == 3) {
            uint64_t seed = 0xa5a5a5a5a5a5a5a5ULL ^ batch;
            for (unsigned i = 0; i < 8192; ++i) memory_pattern[i] = seed ^ i;
            for (unsigned i = 0; i < 8192; ++i)
                if (memory_pattern[i] != (seed ^ i)) { good = 0; break; }
        } else {
            good = test_batch(test) == expected[test];
        }
        if (!good) {
            set_state(FAILED);
            return;
        }
        __atomic_store_n(&verified, batch + 1, __ATOMIC_RELAXED);
    }
    unsigned state = RUNNING;
    if (!__atomic_compare_exchange_n(&worker_state, &state, PASSED, 0,
                                      __ATOMIC_RELEASE, __ATOMIC_RELAXED))
        set_state(STOPPED);
}

static void stop_test(void)
{
    unsigned state = RUNNING;
    __atomic_compare_exchange_n(&worker_state, &state, STOPPING, 0,
                                 __ATOMIC_RELEASE, __ATOMIC_RELAXED);
}

static void toggle_test(unsigned state)
{
    if (state == RUNNING) {
        stop_test();
    } else if (state != STOPPING) {
        __atomic_store_n(&verified, 0, __ATOMIC_RELAXED);
        set_state(RUNNING);
        if (OS(10, 2, worker_entry, profile | (continuous << 2), 0) < 0) set_state(FAILED);
    }
}

static void toggle_mode(void)
{
    unsigned state = state_now();
    if (state != RUNNING && state != STOPPING) {
        continuous ^= 1;
        reset_test();
    }
}

static void sensor_value(unsigned x, unsigned y, int n, char suffix)
{
    if (n == INT32_MIN) {
        text(x, y, INK, "N/A");
    } else if (n < 0) {
        text(x, y, INK, "-");
        value(x + 8, y, -n, suffix, INK);
    } else {
        value(x, y, n, suffix, INK);
    }
}

static const char *board_name(uint32_t id)
{
    switch (id) {
    case ID_UGURU: return "Abit uGuru";
    case 0x8705: return "IT8705F / SiS950";
    case 0x8712: return "IT8712F";
    case 0x8716: return "IT8716F";
    case 0x5200: return "W83627HF";
    case 0x6000: return "W83697HF";
    case 0x7000: return "W83637HF";
    case 0x8200: return "W83627THF";
    case 0x821a: return "W83627THF-A";
    case 0x8500: return "W83687THF";
    case 0x8850: return "W83627EHF";
    case 0x8860: return "W83627EHG";
    case 0xa020: return "W83627DHG";
    case 0xb070: return "W83627DHG-P";
    }
    return "Board monitor";
}

static void board_temperature(unsigned y, int n)
{
    if (n == INT32_MIN) {
        text(52, y, INK, "N/A");
        return;
    }
    unsigned x = 52;
    if (n < 0) {
        text(x, y, INK, "-");
        x += 8;
        n = -n;
    }
    unsigned whole = n / 1000;
    if (n % 1000) {
        value(x, y, whole, 0, INK);
        x += whole >= 100 ? 24 : whole >= 10 ? 16 : 8;
        text(x, y, INK, ".5C");
    } else {
        value(x, y, whole, 'C', INK);
    }
}

static void draw_board(void)
{
    static const char *const volts[] = {"IN0", "IN1", "IN2", "IN3", "IN4",
                                        "IN5", "IN6", "IN7", "IN8", "IN9"};
    unsigned fans = board.fans_extra[0] != INT32_MIN || board.fans_extra[1] != INT32_MIN ? 5 : 3;
    unsigned voltage_count = board.voltage_last != INT32_MIN ? 11 :
                             board.voltage_extra != INT32_MIN ? 10 : 9;
    static const char *const uguru_volts[] = {"Vcor", "DDR", "VTT", "NB", "SB", "HT",
                                             "AGP", "+5V", "3.3V", "5VSB", "3VD"};
    text(12, 236, INK, board_name(board.id));
    text(12, 256, INK, "Temperature");
    text(166, 256, INK, "Fan RPM");
    for (unsigned i = 0; i < fans; ++i) {
        unsigned y = 276 + i * 16;
        if (i < 3) {
            value(12, y, i + 1, 0, INK);
            board_temperature(y, board.temperature[i]);
        }
        value(166, y, i + 1, 0, INK);
        sensor_value(206, y, i < 3 ? board.fans[i] : board.fans_extra[i - 3], 0);
    }
    text(12, 360, INK, "ADC inputs (mV)");
    for (unsigned i = 0; i < voltage_count; ++i) {
        unsigned rows = voltage_count > 9 ? 4 : 3;
        unsigned x = 12 + (i / rows) * 96, y = 382 + (i % rows) * 16;
        const char *label = board.id == ID_UGURU ? uguru_volts[i] :
                            i == 8 && (board.id & 0xff00) == 0x8700 ? "VBAT" : volts[i];
        text(x, y, INK, label);
        sensor_value(x + 40, y, i < 9 ? board.voltage[i] :
                     i == 9 ? board.voltage_extra : board.voltage_last, 0);
    }
}

static void draw(void)
{
    box(0, 0, WIDTH, HEIGHT, BACK);
    if (tab == BOARD) {
        static const char *const channels[] = {"Temperature 1", "Temperature 2", "Temperature 3"};
        for (unsigned i = 0; i < 3; ++i) {
            unsigned y = 10 + 24 * i;
            text(12, y, colors[i], channels[i]);
            if (board.temperature[i] == INT32_MIN) text(142, y, colors[i], "N/A");
            else sensor_value(142, y, board.temperature[i] / 1000, 'C');
        }
    } else {
        text(12, 10, colors[0], "CPU load");
        value(142, 10, cpu_percent, '%', colors[0]);
        text(12, 34, colors[1], "Memory used");
        value(142, 34, ram_percent, '%', colors[1]);
        text(12, 58, colors[2], "CPU temperature");
        if (temperature < 0) text(142, 58, colors[2], "N/A");
        else value(142, 58, temperature / 1000, 'C', colors[2]);
    }
    for (unsigned i = 0; i < 3; ++i) box(280, 12 + i * 24, 16, 12, colors[i]);
    box(12, TOP, HISTORY, GRAPH_H, PANEL);
    for (unsigned i = 0; i <= 100; i += 10) box(12, TOP + i, HISTORY, 1, GRID);
    for (unsigned i = 0; i < 3; ++i) plot((tab == BOARD ? 3 : 0) + i, colors[i]);
    unsigned tab_width = board_available ? 57 : 72;
    for (unsigned i = 0; i < (board_available ? 5u : 4u); ++i)
        button(12 + tab_width * i, 202, tab_width - 2, tabs[i], tab == i);
    switch (tab) {
    case INFO:
        text(12, 242, INK, "CPU vendor");
        text(150, 242, INK, vendor);
        text(12, 264, INK, "Family / model");
        value(150, 264, family, 0, INK);
        value(196, 264, model, 0, INK);
        text(12, 286, INK, "Online CPUs");
        value(150, 286, cpu_count, 0, INK);
        text(12, 308, INK, "Base MHz");
        if (mhz) value(150, 308, mhz, 0, INK);
        else text(150, 308, INK, "N/A");
        text(12, 330, INK, "MMX");
        text(150, 330, INK, mmx ? "Yes" : "N/A");
        text(12, 352, INK, "Free memory KiB");
        value(150, 352, free_bytes >> 10, 0, INK);
        text(12, 374, INK, "Total memory KiB");
        value(150, 374, total_bytes >> 10, 0, INK);
        text(12, 396, INK, "TSC MHz");
        if (tsc_mhz) value(150, 396, tsc_mhz, 0, INK);
        else text(150, 396, INK, "N/A");
        text(12, 418, INK, "Monitor chip");
        text(150, 418, INK, board_available ? board_name(board.id) : "N/A");
        break;
    case TESTS:
        for (unsigned i = 0; i < 4; ++i) button(12 + 72 * i, 242, 70, profiles[i], profile == i);
        unsigned state = state_now();
        button(12, 280, 102, state == RUNNING ? "Stop" : "Start", state == RUNNING);
        static const char *const states[] = {"Ready", "Running", "Stopping", "Passed", "Failed"};
        text(126, 284, INK, states[state]);
        button(12, 320, 134, "Continuous (C)", continuous);
        text(12, 360, INK, "Batches");
        value(126, 360, __atomic_load_n(&verified, __ATOMIC_RELAXED), 0, INK);
        text(12, 396, INK, continuous ? "Click a test to start or stop." : "Single run: 8192 checked batches.");
        break;
    case CONFIG:
        text(12, 242, INK, "Update interval (10 ms)");
        value(12, 275, interval, 0, INK);
        button(104, 270, 34, "-", 0);
        button(146, 270, 34, "+", 0);
        break;
    case BOARD:
        draw_board();
        break;
    case ABOUT:
        text(12, 242, INK, "Ghost Monitor");
        text(12, 264, INK, "Original by Ilia Mihailov");
        text(12, 286, INK, "Native x86-64 port");
        break;
    }
    present(WIDTH, HEIGHT);
}

static void input(unsigned x, unsigned y)
{
    if (x < 12 || x >= 298) return;
    if (x >= 280 && y >= 12 && y < 72 && (y - 12) % 24 < 12) {
        unsigned *color = &colors[(y - 12) / 24];
        unsigned count = sizeof(palette) / sizeof(palette[0]);
        for (unsigned i = 0; i < count; ++i) {
            if (palette[i] == *color) {
                *color = palette[(i + 1) % count];
                break;
            }
        }
    }
    if (y >= 202 && y < 226 && (!board_available || x < 297))
        tab = (x - 12) / (board_available ? 57 : 72);
    if (tab == TESTS) {
        if (y >= 242 && y < 266 && (x - 12) % 72 < 70) {
            unsigned selected = (x - 12) / 72;
            unsigned state = state_now();
            if (state == RUNNING) {
                if (selected == profile) stop_test();
            } else if (state != STOPPING) {
                profile = selected;
                reset_test();
                if (continuous) toggle_test(STOPPED);
            }
        }
        if (y >= 320 && y < 344 && x < 146) toggle_mode();
        if (y >= 280 && y < 304 && x < 114) toggle_test(state_now());
    }
    if (tab == CONFIG && y >= 270 && y < 294) {
        if (x >= 104 && x < 138 && interval > 10) interval -= 10;
        if (x >= 146 && x < 180 && interval < 3000) interval += 10;
    }
}

int gmon_main(void)
{
    if (OS(13, 35, "Ghost Monitor", 13, 0) ||
        OS(13, 31, WIDTH | HEIGHT << 16, 300 | 150 << 16, 0) ||
        OS(13, 72, 1, 0, 0)) return 1;
    interval = 300;
    colors[0] = CPU;
    colors[1] = RAM;
    colors[2] = TEMP;
    cpu_info();
    unsigned long due = clock_ticks();
    for (;;) {
        unsigned long now = clock_ticks();
        if (now >= due) {
            sample();
            due = now + interval;
        }
        draw();
        unsigned timeout = due > now ? due - now : 1;
        if (tab == TESTS && timeout > 10) timeout = 10;
        long event = OS(15, WAIT_KEY | WAIT_CLICK | WAIT_CLOSE, timeout, 0, 0);
        if (event < 0 || event & WAIT_CLOSE) break;
        if (event & WAIT_KEY) {
            unsigned key = key_event() >> 8;
            if (key == 1) break;
            if (key >= 0x3b && key <= 0x3e + board_available) tab = key - 0x3b;
            if (tab == TESTS && key == 0x1c) toggle_test(state_now());
            if (tab == TESTS && key == 0x2e) toggle_mode();
        }
        unsigned before = interval;
        if (event & WAIT_CLICK) {
            unsigned point = click_event();
            input(point & 65535, point >> 16);
        }
        if (interval != before) due = clock_ticks() + interval;
    }
    stop_test();
    return 0;
}
