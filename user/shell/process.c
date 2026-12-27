/* Native C port of programs/system/shell/cmd/cmd_{ps,kill,pkill,waitfor,sleep}.c.
 * K64 identifies tasks by 64-bit PID. A scheduler slot is never a PID. */
typedef struct {
    unsigned long pid;
    char name[32];
    unsigned threads, mode;
    unsigned long private_kib, cycles;
} ShellProcess;
typedef struct { unsigned long now, cpus; } ShellProcClock;

_Static_assert(sizeof(ShellProcess) == 64, "SYSTEM_PROCESS_RUNTIME record");
_Static_assert(sizeof(ShellProcClock) == 16, "runtime clock sample");

#pragma GCC visibility push(hidden)
extern long shell_proc_snapshot(ShellProcess *rows, unsigned long size, ShellProcClock *clock);
extern long shell_proc_terminate(unsigned long pid);
extern unsigned long shell_proc_self(void);
extern long shell_proc_pause(unsigned long ticks);
extern void shell_proc_reap(unsigned long pid);
extern long shell_proc_spawn(const char *path, const char *args);
extern void shell_usage(void), shell_error(void);
#pragma GCC visibility pop

enum { PROC_LIMIT = 11 }; /* SYSTEM_MAX_PROCESSES */
static ShellProcess proc_rows[PROC_LIMIT], proc_before[PROC_LIMIT];
static unsigned long proc_last_pid;

static int proc_snapshot(ShellProcess *rows, ShellProcClock *clock)
{
    long n = shell_proc_snapshot(rows, sizeof(proc_rows), clock);
    return n >= 0 && n <= PROC_LIMIT ? (int)n : -1;
}

/* sleep accepts zero, while PID zero is reserved. Reject trailing bytes
 * and overflowing numbers before issuing a syscall. */
static int proc_number(const char *s, unsigned long limit, unsigned long *result)
{
    if (!s || !*s) return 0;
    unsigned long value = 0;
    do {
        unsigned digit = *s++ - '0';
        if (digit > 9 || value > limit / 10 ||
            (value == limit / 10 && digit > limit % 10)) return 0;
        value = value * 10 + digit;
    } while (*s);
    *result = value;
    return 1;
}

static unsigned proc_decimal(unsigned long value)
{
    char digits[20], *p = digits + sizeof(digits);
    do {
        *--p = '0' + value % 10;
        value /= 10;
    } while (value);
    unsigned count = digits + sizeof(digits) - p;
    shell_write(p, count);
    return count;
}

static void proc_message(const char *text, unsigned long pid)
{
    print(text);
    proc_decimal(pid);
    print("\n");
}

static int proc_matches(const char *a, const char *b)
{
    /* Only fold ASCII letters. Compare the entire native process name. */
    for (; *a; ++a, ++b) {
        if (*a == *b) continue;
        int c = *a | 32;
        if (c < 'a' || c > 'z' || c != (*b | 32)) return 0;
    }
    return !*b;
}

void shell_proc_background(const char *path, const char *args)
{
    long pid = shell_proc_spawn(path, args);
    if (pid < 0) { shell_error(); return; }
    proc_last_pid = pid;
    proc_message("Started PID: ", proc_last_pid);
}

static void proc_terminate_matches(const char *name)
{
    ShellProcClock clock;
    int count = proc_snapshot(proc_rows, &clock);
    if (count < 0) { shell_error(); return; }
    unsigned long self = name ? 0 : shell_proc_self();
    int matched = 0;
    for (int i = 0; i < count; ++i) {
        unsigned long pid = proc_rows[i].pid;
        if (name ? !proc_matches(name, proc_rows[i].name) : pid == self) continue;
        matched = 1;
        long status = shell_proc_terminate(pid);
        if (name) proc_message(status < 0 ? "Cannot terminate PID: " :
                               "Termination requested for PID: ", pid);
    }
    if (name && !matched) print("No matching process.\n");
}

void shell_proc_kill(char *args)
{
    Arguments a = shell_argument(args);
    if (!a.word || *a.rest) { shell_usage(); return; }
    if (equal(a.word, "all")) { proc_terminate_matches(0); return; }
    unsigned long pid;
    if (!proc_number(a.word, ~0UL, &pid) || !pid) { shell_usage(); return; }
    if (shell_proc_terminate(pid) < 0) shell_error();
}

void shell_proc_pkill(char *args)
{
    Arguments a = shell_argument(args);
    if (!a.word || !*a.word || *a.rest) { shell_usage(); return; }
    proc_terminate_matches(a.word);
}

void shell_proc_waitfor(char *args)
{
    unsigned long pid = proc_last_pid;
    if (*args) {
        Arguments a = shell_argument(args);
        if (*a.rest || !proc_number(a.word, ~0UL, &pid)) { shell_usage(); return; }
    }
    if (!pid) { shell_usage(); return; }
    if (pid == shell_proc_self()) { shell_error(); return; }
    proc_message("Waiting for PID: ", pid);
    for (;;) {
        ShellProcClock clock;
        int count = proc_snapshot(proc_rows, &clock);
        if (count < 0) { shell_error(); return; }
        int i = 0;
        while (i < count && proc_rows[i].pid != pid) ++i;
        if (i == count) break;
        if (shell_proc_pause(10) < 0) { shell_error(); return; }
    }
    /* A non-child may also be observed. Only direct children can be reaped. */
    shell_proc_reap(pid);
}

void shell_proc_sleep(char *args)
{
    Arguments a = shell_argument(args);
    unsigned long ticks;
    if (*a.rest || !proc_number(a.word, 0x7fffffff, &ticks)) { shell_usage(); return; }
    if (shell_proc_pause(ticks) < 0) shell_error();
}

static void proc_pad(unsigned used, unsigned column)
{
    static const char spaces[] = "                                  ";
    shell_write(spaces, used < column ? column - used : 1);
}

/* Use Sysmon's share of elapsed cycles across all online CPUs. */
static unsigned proc_load(const ShellProcess *row, int count, unsigned long budget)
{
    if (!budget) return 0;
    for (int i = 0; i < count; ++i) {
        if (proc_before[i].pid != row->pid) continue;
        if (row->cycles < proc_before[i].cycles) return 0;
        unsigned long used = row->cycles - proc_before[i].cycles;
        return used >= budget ? 100 : used * 100 / budget;
    }
    return 0;
}

void shell_proc_ps(char *args)
{
    Arguments a = shell_argument(args);
    if (*a.rest || (*args && !a.word)) { shell_usage(); return; }
    ShellProcClock before, now;
    int previous_count = 0;
    if (a.word) {
        previous_count = proc_snapshot(proc_before, &before);
        if (previous_count < 0 || shell_proc_pause(10) < 0) { shell_error(); return; }
    }
    int count = proc_snapshot(proc_rows, &now);
    if (count < 0) { shell_error(); return; }
    unsigned long budget = 0;
    if (a.word && now.cpus == before.cpus && now.now > before.now)
        budget = (now.now - before.now) * now.cpus;

    print("PID       NAME                              RAM KiB\n");
    for (int i = 0; i < count; ++i) {
        const ShellProcess *row = &proc_rows[i];
        if (a.word && !proc_matches(a.word, row->name)) continue;
        unsigned n = proc_decimal(row->pid);
        proc_pad(n, 10);
        print(row->name);
        proc_pad((n < 10 ? 10 : n + 1) + length(row->name), 44);
        proc_decimal(row->private_kib);
        print("\n");
        if (a.word) {
            proc_last_pid = row->pid;
            print("  CPU ");
            proc_decimal(proc_load(row, previous_count, budget));
            print("% RAM ");
            proc_decimal(row->private_kib * 1024);
            print("\n");
        }
    }
}
