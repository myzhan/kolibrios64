/* Native System Monitor. System load includes BSP kernel work. Per-process usage counts app slices. */
#include <stdint.h>

extern long native_call(long, long, long, long, long);
extern long monitor_snapshot(void *, unsigned long, void *);
extern long monitor_volume(unsigned slot, uint64_t *free);
extern long monitor_memory(uint64_t *free);
extern long monitor_wheel(unsigned *point);
extern long monitor_origin(unsigned size);
extern unsigned monitor_pointer(unsigned *point);
extern long key_event(void);
extern unsigned long clock_ticks(void);
extern void draw_text(int, int, unsigned, const char *);
extern void present(int, int);
extern unsigned pixels[] __attribute__((visibility("hidden")));

enum { WIDE = 700, NARROW = 320, HEIGHT = 460, RIGHT = 322, PROCESSES = 11,
       PHYSICAL_DISKS = 6, DISKS = PHYSICAL_DISKS + 10,
       BAR = 348, HISTORY = 43, REFRESH = 50, RETRY = 12 };
enum { SYS_OPEN = 4, SYS_READ, SYS_CLOSE, SYS_PROCESS = 10, SYS_MUTATE, SYS_SYSTEM = 13, SYS_WAIT = 15 };
enum { SPAWN = 26, TERMINATE = 2, PLACE = 31, TITLE = 35, CLOSE_EVENTS = 72, TMPDISK = 73 };
enum { KEY = 1, CLICK = 2, AUX_CLICK = 4, WHEEL = 8, CLOSE = 16, BUSY = -12 };
enum { LEFT_PRESS = 1, AUX_PRESS = 6 };
enum { PAPER = 0xf0f0f0, INK = 0x121212, WHITE = 0xffffff, GREY = 0xe2e4e8,
       LINE = 0xa2a8b4, FOCUS = 0x67cceb, GOLD = 0xdfa13b, TEAL = 0x3e8294, RED = 0xb63a47 };
enum { CONFIG_MAGIC = 0x314d5353 };

#define OS(n,a,b,c,d) native_call((n), (long)(a), (long)(b), (long)(c), (long)(d))

struct Process {
    uint64_t pid;
    char name[32];
    uint32_t threads, mode;
    uint64_t kib, cycles;
};
struct Clock { uint64_t now, cycles, cpus, idle, budget; };
struct Disk { long total; uint64_t free; };
struct Config { uint32_t magic, x, y, flags; };
_Static_assert(sizeof(struct Process) == 64, "runtime record ABI");

static struct Process rows[PROCESSES], previous[PROCESSES];
static struct Clock clock_before;
static struct Disk disks[DISKS], memory;
static struct Config config;
static char text[64];
static uint8_t usage[PROCESSES], history_samples[HISTORY], visible[PROCESSES];
static unsigned count, old_count, visible_count, selected, history_slot, graph_load, disk_scroll;
static int sensors, system_processes, pending_disk, ready;
static uint64_t selected_pid, confirm_pid, self;
static unsigned long refresh_at, cpu_at;
static const char *notice;
static const char config_file[] = "/SETTINGS/SYSMON.DAT";

static char *append(char *out, const char *value)
{
    while (*value) *out++ = *value++;
    *out = 0;
    return out;
}

static char *number(char *out, uint64_t value)
{
    char digits[20];
    unsigned n = 0;
    do { digits[n++] = '0' + value % 10; value /= 10; } while (value);
    while (n) *out++ = digits[--n];
    *out = 0;
    return out;
}

static void box(unsigned x, unsigned y, unsigned w, unsigned h, unsigned color)
{
    for (unsigned row = y; row < y + h; ++row)
        for (unsigned col = x; col < x + w; ++col) pixels[row * WIDE + col] = color;
}

static void remember_position(void)
{
    if (!ready) return;
    long point = monitor_origin((sensors ? WIDE : NARROW) | HEIGHT << 16);
    if (point >= 0 && (point >> 16) >= 24) {
        config.x = point & 65535;
        config.y = (point >> 16) - 24;
    }
}

static void place(void)
{
    unsigned client = sensors ? WIDE : NARROW;
    unsigned x = config.x > 1024 - client ? 1024 - client : config.x;
    unsigned y = config.y > 740 - HEIGHT - 24 ? 740 - HEIGHT - 24 : config.y;
    ready = !OS(SYS_SYSTEM, PLACE, client | HEIGHT << 16, x | y << 16, 0);
}

static void settings(int save)
{
    if (save) {
        remember_position();
        config.flags = sensors | (system_processes << 1);
        OS(SYS_MUTATE, 0, config_file, &config, sizeof(config));
        return;
    }
    long fd = OS(SYS_OPEN, config_file, 0, 0, 0);
    long size = 0;
    if (fd >= 0) {
        size = OS(SYS_READ, fd, &config, sizeof(config), 0);
        OS(SYS_CLOSE, fd, 0, 0, 0);
    }
    if (size != sizeof(config) || config.magic != CONFIG_MAGIC || config.flags > 3)
        config = (struct Config){CONFIG_MAGIC, 162, 100, 1};
    sensors = config.flags & 1;
    system_processes = config.flags >> 1;
}

static int same(const char *a, const char *b)
{
    while (*a && *a == *b) { ++a; ++b; }
    return *a == *b;
}

static void select_row(unsigned row)
{
    if (row >= visible_count) return;
    selected = row;
    selected_pid = rows[visible[row]].pid;
}

static void filter(void)
{
    visible_count = 0;
    unsigned keep = PROCESSES;
    for (unsigned i = 0; i < count; ++i) {
        const char *name = rows[i].name;
        if (!system_processes && (name[0] == '@' || same(name, "IDLE") || same(name, "OS"))) continue;
        if (rows[i].pid == selected_pid) keep = visible_count;
        visible[visible_count++] = i;
    }
    if (visible_count) select_row(keep < visible_count ? keep : selected < visible_count ? selected : visible_count - 1);
    else selected_pid = 0;
}

static unsigned percent(uint64_t used, uint64_t total)
{
    if (!total) return 0;
    if (used >= total) return 100;
    return used * 100 / total;
}

static void sample_cpu(void)
{
    struct Clock snapshot;
    long n = monitor_snapshot(rows, sizeof(rows), &snapshot);
    if (n < 0 || n > PROCESSES) return;
    count = n;
    uint64_t interval = snapshot.now - clock_before.now;
    uint64_t budget = snapshot.cpus && snapshot.cpus == clock_before.cpus ? interval * snapshot.cpus : 0;
    if (snapshot.budget)
        graph_load = percent(snapshot.budget - snapshot.idle, snapshot.budget);
    else
        graph_load = budget ? percent(snapshot.cycles - clock_before.cycles, budget) : 0;
    history_samples[history_slot++ % HISTORY] = graph_load;
    for (unsigned i = 0; i < count; ++i) {
        usage[i] = 0;
        for (unsigned j = 0; j < old_count; ++j) {
            if (rows[i].pid != previous[j].pid) continue;
            usage[i] = percent(rows[i].cycles - previous[j].cycles, budget);
            break;
        }
    }
    for (unsigned i = 0; i < count; ++i) previous[i] = rows[i];
    old_count = count;
    clock_before = snapshot;
    filter();
}

static void sample_disks(void)
{
    pending_disk = 0;
    if (!sensors) return;
    memory.total = monitor_memory(&memory.free);
    long tmp = OS(SYS_SYSTEM, TMPDISK, 0, 0, 0);
    for (unsigned i = 0; i < DISKS; ++i) {
        if (i >= PHYSICAL_DISKS && (tmp < 0 || !(tmp & (1U << (i - PHYSICAL_DISKS))))) {
            disks[i].total = 0;
            continue;
        }
        long total = monitor_volume(i, &disks[i].free);
        if (total == BUSY) pending_disk = 1;
        disks[i].total = total >= 0 || total == BUSY ? total : 0;
    }
}

static void meter(const char *label, struct Disk *disk, unsigned y)
{
    char *p = append(text, label);
    if (disk->total > 0) {
        p = number(p, disk->free >> 20);
        p = append(p, " MB free of ");
        p = number(p, (uint64_t)disk->total >> 20);
        append(p, " MB");
    } else append(p, disk->total == BUSY ? "Counting free space" : "Unavailable");
    draw_text(RIGHT, y, INK, text);
    box(RIGHT, y+22, BAR, 12, GREY);
    if (disk->total > 0) {
        unsigned fill = percent(disk->free, (uint64_t)disk->total) * BAR / 100;
        box(RIGHT, y+22, fill, 12, TEAL);
    }
}

static void paint_sensors(void)
{
    char *p = number(append(text, "CPU load "), graph_load);
    p = number(append(p, "%   Logical CPUs "), clock_before.cpus);
    *p = 0;
    draw_text(RIGHT, 28, INK, text);
    box(RIGHT, 50, BAR, 100, GREY);
    for (unsigned bar = 0; bar < HISTORY; ++bar) {
        unsigned h = history_samples[(history_slot + bar) % HISTORY];
        box(RIGHT + bar * 8, 150 - h, 7, h, GOLD);
    }
    meter("RAM: ", &memory, 170);
    meter("System disk: ", &disks[0], 231);
    unsigned skipped = 0, displayed = 0;
    for (unsigned i = 1; i < DISKS && displayed < 3; ++i) {
        if (!disks[i].total || skipped++ < disk_scroll) continue;
        char label[10];
        char *p = append(label, i < PHYSICAL_DISKS ? "Disk " : "TMP");
        p = number(p, i < PHYSICAL_DISKS ? i : i - PHYSICAL_DISKS);
        append(p, ": ");
        meter(label, &disks[i], 290 + 49 * displayed++);
    }
}

static void paint(void)
{
    unsigned client = sensors ? WIDE : NARROW;
    box(0, 0, client, HEIGHT, PAPER);
    draw_text(18, 12, INK, "Process        RAM KB   CPU %");
    box(284, 8, 24, 24, GREY);
    draw_text(292, 12, INK, sensors ? "<" : ">");
    box(15, 42, 290, 361, LINE);
    box(16, 43, 288, 359, WHITE);
    for (unsigned i = 0; i < visible_count; ++i) {
        const struct Process *r = &rows[visible[i]];
        unsigned y = 44 + i * 25;
        box(16, y, 288, 25, i == selected ? FOCUS : i % 2 ? WHITE : PAPER);
        char name[16];
        unsigned j = 0;
        while (j < sizeof(name) - 1 && r->name[j]) { name[j] = r->name[j]; ++j; }
        name[j] = 0;
        draw_text(20, y + 4, INK, name);
        number(text, r->kib);
        draw_text(145, y + 4, INK, text);
        append(number(text, usage[visible[i]]), "%");
        draw_text(222, y + 4, INK, text);
    }
    box(15, 416, 105, 28, GREY);
    draw_text(22, 422, INK, system_processes ? "[x] System" : "[ ] System");
    box(132, 416, 54, 28, GREY);
    draw_text(142, 422, INK, "Info");
    box(194, 416, 110, 28, RED);
    draw_text(211, 422, WHITE, "Terminate");
    if (sensors) paint_sensors();
    if (confirm_pid) {
        box(25, 316, 274, 60, GREY);
        append(number(append(text, "Terminate PID "), confirm_pid), "?");
        draw_text(37, 327, INK, text);
        draw_text(37, 349, RED, "Enter to confirm / Esc");
    } else if (notice) draw_text(18, 383, INK, notice);
    /* Pack compact rows after drawing on the shared 700-pixel font stride. */
    if (!sensors)
        for (unsigned y = 1; y < HEIGHT; ++y)
            for (unsigned x = 0; x < NARROW; ++x) pixels[y*NARROW+x] = pixels[y*WIDE+x];
    present(client, HEIGHT);
}

static void request_stop(void)
{
    if (selected_pid && selected_pid != self) confirm_pid = selected_pid;
}

static void show_info(void)
{
    if (!selected_pid) return;
    number(text, selected_pid);
    if (OS(SYS_PROCESS, SPAWN, "/PROGRAMS/TINFO.BIN", text, 0) < 0)
        notice = "Could not open Thread Info";
}

static int key(unsigned scan)
{
    if (scan & 0x80) return 1;
    if (confirm_pid) {
        if (scan == 1) confirm_pid = 0;
        else if (scan == 0x1c) {
            notice = OS(SYS_SYSTEM, TERMINATE, confirm_pid, 0, 0) == 0 ?
                     "Termination requested" : "Process is no longer available";
            confirm_pid = 0;
        }
        return 1;
    }
    switch (scan) {
    case 1: return 0;
    case 0x39: remember_position(); sensors = !sensors; place(); sample_disks(); break;
    case 0x0f: system_processes = !system_processes; filter(); break;
    case 0x1c: show_info(); break;
    case 0x153: request_stop(); break;
    case 0x148: if (selected) select_row(selected - 1); break;
    case 0x150: select_row(selected + 1); break;
    case 0x147: select_row(0); break;
    case 0x14f: if (visible_count) select_row(visible_count - 1); break;
    }
    return 1;
}

static void click(void)
{
    unsigned xy;
    unsigned pressed = monitor_pointer(&xy);
    unsigned x = xy & 65535, y = xy >> 16;
    if (confirm_pid || x >= (sensors ? WIDE : NARROW)) return;
    if ((pressed & AUX_PRESS) && x >= 16 && x < 304 && y >= 44 && y < 403) {
        unsigned row = (y - 44) / 25;
        if (row < visible_count) { select_row(row); show_info(); }
    }
    if (!(pressed & LEFT_PRESS)) return;
    if (x >= 284 && x < 308 && y >= 8 && y < 32) key(0x39);
    else if (x >= 16 && x < 304 && y >= 44 && y < 403) select_row((y - 44) / 25);
    else if (y >= 416 && y < 444) {
        if (x >= 15 && x < 120) key(0x0f);
        else if (x >= 132 && x < 186) show_info();
        else if (x >= 194 && x < 304) request_stop();
    }
}

static void wheel(void)
{
    unsigned point = 0;
    long steps = monitor_wheel(&point);
    if (!steps || confirm_pid) return;
    if (sensors && (point & 65535) >= RIGHT) {
        unsigned listed = 0;
        for (unsigned i = 1; i < DISKS; ++i) if (disks[i].total) ++listed;
        unsigned limit = listed > 3 ? listed - 3 : 0;
        long value = (long)disk_scroll - steps;
        disk_scroll = value < 0 ? 0 : value > limit ? limit : (unsigned)value;
    } else if (visible_count) {
        long row = (long)selected - steps;
        select_row(row < 0 ? 0 : row >= visible_count ? visible_count - 1 : (unsigned)row);
    }
}

int sysmon_main(void)
{
    self = OS(SYS_PROCESS, 1, 0, 0, 0);
    settings(0);
    OS(SYS_SYSTEM, TITLE, "System Monitor 1.42", 19, 0);
    OS(SYS_SYSTEM, CLOSE_EVENTS, 1, 0, 0);
    place();
    for (;;) {
        unsigned long now = clock_ticks();
        if (now >= cpu_at) { sample_cpu(); cpu_at = now + REFRESH; }
        if (now >= refresh_at) { sample_disks(); refresh_at = now + (pending_disk ? RETRY : REFRESH); }
        paint();
        unsigned long next = refresh_at < cpu_at ? refresh_at : cpu_at;
        long delay = (long)(next - clock_ticks());
        long events = OS(SYS_WAIT, KEY | CLICK | AUX_CLICK | WHEEL | CLOSE, delay > 0 ? delay : 0, 0, 0);
        if (events < 0 || (events & CLOSE)) break;
        if ((events & KEY) && !key(key_event() >> 8)) break;
        if (events & (CLICK | AUX_CLICK)) click();
        if (events & WHEEL) wheel();
    }
    settings(1);
    return 0;
}
