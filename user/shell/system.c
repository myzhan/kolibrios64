/* Native C port of programs/system/shell/cmd/cmd_{date,uptime,lsmod,
 * free,about,ver,kfetch,reboot,shutdown}.c. Values come from the K64
 * interfaces in common/system.inc, drivers.inc and display-mode.inc. */
typedef struct { long value; unsigned long extra; } ShellSystemResult;
typedef struct { const char *art; void (*format)(void); } ShellFetchRow;
typedef struct { unsigned kind, count; char name[32]; } ShellDriver;
typedef struct {
    unsigned char release[4], tag, minor;
    unsigned short major;
    unsigned commit;
    unsigned short reserved, offset;
} ShellVersion;

_Static_assert(sizeof(ShellFetchRow) == 16, "kfetch artwork row");
_Static_assert(sizeof(ShellDriver) == 40, "DRIVER_RECORD_SIZE");
_Static_assert(sizeof(ShellVersion) == 16, "KERNEL_VERSION_SIZE");

#pragma GCC visibility push(hidden)
extern ShellSystemResult shell_system_query(long op, long arg, unsigned long bytes);
extern ShellSystemResult shell_clock_sample(void);
extern void shell_cpuid_vendor(char *vendor);
#pragma GCC visibility pop

enum {
    SYS_DATE = 0, SYS_TIME = 3, SYS_POWER = 43, SYS_MEMORY = 85,
    SYS_DISPLAY_MODE = 94, SYS_NATIVE_ABI = 103, SYS_DRIVERS = 104,
    SYS_RAM_INFO = 142, SYS_SWITCHES = 143, SYS_KERNEL_VERSION = 173,
    SYS_GRAPHICS_INFO = 175, SYS_OUTPUT = 1, SYS_OFF = 2, SYS_RESTART = 3
};

static void sys_pair(unsigned n)
{
    char digits[2] = {'0' + n / 10, '0' + n % 10};
    shell_write(digits, 2);
}

static void sys_hms(unsigned hours, unsigned minutes, unsigned seconds)
{
    sys_pair(hours);
    print(":");
    sys_pair(minutes);
    print(":");
    sys_pair(seconds);
}

void shell_date(char *args)
{
    (void)args;
    long date = shell_system_query(SYS_DATE, 0, 0).value;
    long time = shell_system_query(SYS_TIME, 0, 0).value;
    if (date <= 0 || time < 0) { shell_error(); return; }
    /* K64 provides binary fields, including the full 16-bit year. */
    print("Date [dd.mm.yyyy]: ");
    sys_pair(date & 255);
    print(".");
    sys_pair((date >> 8) & 255);
    print(".");
    proc_decimal((unsigned)date >> 16);
    print("\nTime [hh:mm:ss]: ");
    sys_hms((time >> 16) & 255, (time >> 8) & 255, time & 255);
    print("\n");
}

static void sys_uptime(unsigned long ticks)
{
    unsigned long seconds = ticks / 100;
    proc_decimal(seconds / 86400);
    print(" day(s), ");
    sys_hms(seconds / 3600 % 24, seconds / 60 % 60, seconds % 60);
    print(".");
    sys_pair(ticks % 100);
}

void shell_uptime(char *args)
{
    (void)args;
    ShellSystemResult clock = shell_clock_sample();
    if (clock.value < 0) { shell_error(); return; }
    print("Uptime: ");
    sys_uptime(clock.extra);
    print("\n");
}

void shell_lsmod(char *args)
{
    static ShellDriver drivers[40];
    static const char *const classes[] = {
        "Platform", "Display", "Input", "Storage", "Network", "Audio", "USB", "Serial"
    };
    if (*args) { shell_usage(); return; }
    long count = shell_system_query(SYS_DRIVERS, (long)drivers, sizeof(drivers)).value;
    if ((unsigned long)count > sizeof(drivers) / sizeof(drivers[0])) { shell_error(); return; }
    print("Name                             Class       Instances\n");
    for (long i = 0; i < count; ++i) {
        ShellDriver *driver = &drivers[i];
        unsigned k = driver->kind;
        const char *kind = k < sizeof(classes) / sizeof(classes[0]) ? classes[k] : "?";
        driver->name[sizeof(driver->name) - 1] = 0;
        print(driver->name);
        proc_pad(length(driver->name), 33);
        print(kind);
        proc_pad(length(kind), 12);
        proc_decimal(driver->count);
        print("\n");
    }
}

static void sys_memory_row(const char *title, unsigned long kib, unsigned pct)
{
    print(title);
    proc_decimal(kib);
    print(" / ");
    proc_decimal(kib / 1024);
    print(" / ");
    proc_decimal(pct);
    print("\n");
}

/* Managed and free memory are page-aligned. Calculating in KiB keeps
 * the multiplication by 100 in range even on a 64-bit byte counter. */
static void sys_memory_summary(unsigned long total, unsigned long available)
{
    unsigned percent = available * 100 / total;
    sys_memory_row("Total [KiB / MiB / %]: ", total, 100);
    sys_memory_row("Free  [KiB / MiB / %]: ", available, percent);
    sys_memory_row("Used  [KiB / MiB / %]: ", total - available, 100 - percent);
}

static int sys_memory(unsigned long *total, unsigned long *available)
{
    ShellSystemResult r = shell_system_query(SYS_MEMORY, 0, 0);
    if (r.value < 1024 || r.extra > (unsigned long)r.value) return 0;
    *total = (unsigned long)r.value / 1024;
    *available = r.extra / 1024;
    return 1;
}

void shell_free(char *args)
{
    if (!*args) {
        unsigned long total, available;
        if (!sys_memory(&total, &available)) { shell_error(); return; }
        sys_memory_summary(total, available);
        return;
    }
    Arguments a = shell_argument(args);
    if (!a.word || *a.rest || !equal(a.word, "-v")) { shell_usage(); return; }

    /* Snapshot the nine RAM_INFO words before any blocking console
     * output. Both the summary and the details use the same page counts. */
    static const char *const titles[] = {
        "Total pages: ", "Free pages: ", "User page faults: ", "Kernel heap bytes: ",
        "Free heap bytes: ", "Heap blocks: ", "Free heap blocks: ",
        "Largest free block (bytes): ", "Largest allocation (bytes): ", "Task switches: "
    };
    unsigned long fields[10];
    long pages = shell_system_query(SYS_RAM_INFO, (long)fields, 9 * sizeof(*fields)).value;
    if (pages <= 0 || fields[0] != (unsigned long)pages || fields[1] > fields[0] ||
        fields[0] > (~0UL >> 12)) { shell_error(); return; }
    long switches = shell_system_query(SYS_SWITCHES, 0, 0).value;
    if (switches < 0) { shell_error(); return; }
    fields[9] = switches;
    sys_memory_summary(fields[0] * 4, fields[1] * 4);
    for (unsigned i = 0; i < sizeof(fields) / sizeof(fields[0]); ++i) {
        print(titles[i]);
        proc_decimal(fields[i]);
        print("\n");
    }
}

void shell_about(char *args) { (void)args; print("KolibriOS64 Shell\n"); }

/* The six format functions are referenced by the artwork table. They
 * emit only the value. The caller supplies the row's trailing newline. */
void format_os(void)
{
    print("KolibriOS64");
    ShellVersion v;
    if (shell_system_query(SYS_KERNEL_VERSION, (long)&v, sizeof(v)).value < 0) return;
    /* Only kernels built with metadata have release, offset, commit or
     * debug tag fields. Keep the unversioned display for ordinary builds. */
    if (v.release[0] || v.release[1] || v.release[2] || v.release[3]) {
        print(" v");
        for (unsigned i = 0; i < 4; ++i) {
            if (i) print(".");
            proc_decimal(v.release[i]);
        }
    }
    if (v.offset) { print("+"); proc_decimal(v.offset); }
    if (v.commit) {
        char id[8];
        for (unsigned i = 0; i < 8; ++i)
            id[i] = "0123456789abcdef"[(v.commit >> (28 - 4 * i)) & 15];
        print("-g");
        shell_write(id, 8);
    }
    if (v.tag) { print("-"); shell_write((const char *)&v.tag, 1); }
}

void format_native_abi(void)
{
    ShellVersion v;
    ShellSystemResult r = shell_system_query(SYS_KERNEL_VERSION, (long)&v, sizeof(v));
    if (r.value < 0) {
        long magic = shell_system_query(SYS_NATIVE_ABI, 0, 0).value;
        if (magic < 0) print("?");
        else shell_write((const char *)&magic, 8);
        return;
    }
    shell_write((const char *)&r.extra, 8);
    print(" v");
    proc_decimal(v.major);
    print(".");
    proc_decimal(v.minor);
}

void format_fetch_uptime(void)
{
    ShellSystemResult clock = shell_clock_sample();
    if (clock.value < 0) print("?");
    else sys_uptime(clock.extra);
}

void format_resolution(void)
{
    ShellSystemResult g = shell_system_query(SYS_GRAPHICS_INFO, SYS_OUTPUT, 0);
    unsigned width, height, bpp = 0;
    if (g.value < 0) {
        /* Legacy DISPLAY_QUERY packs the physical dimensions in reverse. */
        long mode = shell_system_query(SYS_DISPLAY_MODE, 0, 0).value;
        if (mode <= 0) { print("?"); return; }
        width = mode & 65535;
        height = (unsigned)mode >> 16;
    } else {
        width = (unsigned)g.value >> 16;
        height = g.value & 65535;
        bpp = g.extra;
    }
    proc_decimal(width);
    print("x");
    proc_decimal(height);
    if (bpp) { print(" "); proc_decimal(bpp); print("bpp"); }
}

void format_cpu_vendor(void)
{
    char vendor[12];
    shell_cpuid_vendor(vendor);
    shell_write(vendor, sizeof(vendor));
}

void format_fetch_memory(void)
{
    unsigned long total, available;
    if (!sys_memory(&total, &available)) { print("?"); return; }
    proc_decimal((total - available) / 1024);
    print(" MiB / ");
    proc_decimal(total / 1024);
    print(" MiB");
}

void shell_ver(char *args)
{
    if (!*args) { print(welcome); return; }
    Arguments a = shell_argument(args);
    if (!a.word || *a.rest) { shell_usage(); return; }
    if (equal(a.word, "cpu")) {
        format_cpu_vendor();
    } else if (equal(a.word, "kernel")) {
        format_os();
        print(", native ABI ");
        format_native_abi();
    } else { shell_usage(); return; }
    print("\n");
}

/* Original printf artwork with six native 64-bit formatting callbacks. */
#include "stock-kfetch.h"

void shell_kfetch(char *args)
{
    if (*args) { shell_usage(); return; }
    for (unsigned i = 0; i < sizeof(fetch_rows) / sizeof(fetch_rows[0]); ++i) {
        print(fetch_rows[i].art);
        if (fetch_rows[i].format) {
            fetch_rows[i].format();
            print("\n");
        }
    }
}

void shell_shutdown(char *args)
{
    if (*args) { shell_usage(); return; }
    if (shell_system_query(SYS_POWER, SYS_OFF, 0).value < 0) shell_error();
}

void shell_reboot(char *args)
{
    if (*args) {
        Arguments a = shell_argument(args);
        if (!a.word || *a.rest || !equal(a.word, "kernel")) { shell_usage(); return; }
        print("Kernel-only restart is unavailable.\n");
        return;
    }
    if (shell_system_query(SYS_POWER, SYS_RESTART, 0).value < 0) shell_error();
}
