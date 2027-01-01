/* Native C counterparts of module_executable.c and module_program.c.
 * Keep the caller's argument tail intact until the loader copies it.
 * Scripts can use the shared command buffer after accepting the header. */
typedef struct { long error, status; } Child;
#pragma GCC visibility push(hidden)
extern long shell_stat(const char *path, void *info);
extern long shell_exec_path(char *path);
extern long shell_child_start(unsigned op, const char *path, const char *args);
extern Child shell_child_wait(long pid);
extern const unsigned int shell_visible_count;
#pragma GCC visibility pop

static const char notify_path[] = "/sys/@notify";

/* Preserve the entire argument page, even when a command occupies it.
 * Bare /SYS/TERMINAL starts the serial UI. Old disks only have TERM.BIN. */
static int shell_terminal(const char *args)
{
    unsigned long info[8];
    const char *path = "/SYS/TERMINAL";
    if (shell_stat(path, info) == -3) path = "/PROGRAMS/TERM.BIN";
    else if (!*args) args = "--shell";
    return shell_proc_spawn(path, args) < 0;
}

static void shell_profile(void)
{
    /* programs/system/shell/shell.c looks beside argv[0] first. A .shell
     * in the directory inherited from the caller is not a startup file. */
    long n = shell_exec_path(first_path);
    if (n > 0 && n < PATH_BYTES) {
        while (n && first_path[n-1] != '/') --n;
        if (n && n <= PATH_BYTES - (long)sizeof(".shell")) {
            copy(first_path + n, ".shell");
            if (shell_script(first_path, 0)) return;
        }
    }
    if (shell_script("/sys/settings/.shell", 0)) return;
    if (shell_script("/k/PROGRAMS/.shell", 0)) return;
    if (shell_script("/PROGRAMS/.shell", 0)) return;
    if (shell_script("/k/SETTINGS/.shell", 0)) return;
    shell_script("/SETTINGS/.shell", 0);
}

/* SYS_STAT places the directory flag after the 64-bit size. */
static int program_exists(const char *path)
{
    unsigned long info[8];
    return !shell_stat(path, info) && !(info[1] & 0x10);
}

/* An interpreter specified in a script must not pick up a file named
 * tcc in the script directory. Only probe the two installation paths. */
static const char *installed_compiler(void)
{
    if (program_exists(ktcc_path)) return ktcc_path;
    return program_exists(ktcc_legacy) ? ktcc_legacy : 0;
}

/* The original Shell searches the working directory and /sys. Native
 * images also install standalone programs in /PROGRAMS. Only classic
 * CMD tries an implicit .bin extension. */
int shell_find_program(const char *name, int classic)
{
    if (!shell_path(first_path, name, current_path)) return 0;
    if (program_exists(first_path)) return 1;
    if (*name == '/' || name[1] == ':') return 0;

    if (shell_path(first_path, name, "/sys") && program_exists(first_path)) return 1;
    for (const char *p = name; *p; ++p)
        if (*p == '/' || *p == ':') return 0;
    if (!classic && compiler_name(name, "tcc")) {
        const char *compiler = installed_compiler();
        if (compiler) { copy(first_path, compiler); return 1; }
    }
    if (shell_path(first_path, name, "k:/PROGRAMS") && program_exists(first_path)) return 1;
    char *end = shell_path(first_path, name, "/PROGRAMS");
    if (!end) return 0;
    if (program_exists(first_path)) return 1;
    if (!classic || end - first_path > PATH_BYTES - 5) return 0;
    copy(end, ".bin");
    return program_exists(first_path);
}

static void run_child(const char *path, const char *args, int console, int notify)
{
    enum { SPAWN = 0, FOREGROUND = 30 };
    long pid = shell_child_start(console ? FOREGROUND : SPAWN, path, args);
    if (pid < 0) { shell_error(); return; }
    Child child = shell_child_wait(pid);
    if (child.error) { shell_error(); return; }
    print(notify && child.status > 0 ? "Notification ID: " : "Exit status: ");
    unsigned long value = child.status;
    if (child.status < 0) {
        print("-");
        value = 0UL - value;
    }
    proc_decimal(value);
    print("\n");
}

static int run_script(const char *args, int console, int background)
{
    int kind = script_check(first_path, 0, console || background ? SCRIPT_C_ONLY : SCRIPT_PROGRAM);
    if (kind != RUN_TCC) return kind;

    /* The file descriptor used for probing has been closed. Preserve the
     * caller's quotes, empty arguments and literal @names after argv[0]. */
    static char tail[PATH_BYTES];
    const char *compiler = installed_compiler();
    if (!compiler) { print("Cannot find the TCC compiler.\n"); return HANDLED; }
    unsigned n = length(first_path);
    unsigned flags = length(compiler_flags);
    unsigned start = flags ? 7 + flags : 6;
    if (start + n + length(args) + 3 > sizeof(tail)) {
        print(long_command_error);
        return HANDLED;
    }
    for (unsigned i = 0; i < n; ++i)
        if (first_path[i] == '"') { shell_usage(); return HANDLED; }
    copy(tail, "-run ");
    if (flags) {
        copy(tail+5, compiler_flags);
        tail[start-2] = ' ';
    }
    tail[start-1] = '"';
    copy(tail+start, first_path);
    copy(tail+start+n, "\" ");
    copy(tail+start+n+2, args);
    if (background) shell_proc_background(compiler, tail);
    else run_child(compiler, tail, 1, 0);
    return HANDLED;
}

static void shell_named(char *name, char *args)
{
    if (!shell_find_program(name, 0)) {
        print("Unknown command. Type help.\n");
        return;
    }
    if (run_script(args, 0, 0)) return;
    /* Build scripts consume compiler diagnostics and use the output on
     * the very next line. As with run -c, wait on the shared console. */
    if (compiler_name(first_path, ktcc_path) || compiler_name(first_path, ktcc_legacy))
        run_child(first_path, args, 1, 0);
    else shell_proc_background(first_path, args);
}

void shell_run(char *args)
{
    Arguments a = shell_argument(args);
    if (!a.word) { shell_usage(); return; }
    int console = equal(a.word, "-c");
    int background = equal(a.word, "-b");
    if (console || background) a = shell_argument(a.rest);
    if (!a.word || !*a.word) {
        shell_usage();
        return;
    }
    if (!shell_find_program(a.word, 0)) { shell_error(); return; }
    if (run_script(a.rest, console, background)) return;
    if (background) shell_proc_background(first_path, a.rest);
    else run_child(first_path, a.rest, console, 0);
}

void shell_notify(char *args) { run_child(notify_path, args, 0, 1); }
void shell_pwd(char *args) { (void)args; print(current_path); print("\n"); }
void shell_clear(char *args) { (void)args; print("\f"); }

void shell_exit_command(char *args)
{
    Arguments a = shell_argument(args);
    unsigned long status = 0;
    if (*a.rest || (*args && !a.word) || (a.word && !proc_number(a.word, 255, &status))) {
        shell_usage();
        return;
    }
    shell_quit(status);
}

void shell_help(char *args)
{
    Arguments a = shell_argument(args);
    if (*a.rest || (*args && !a.word)) { shell_usage(); return; }
    if (a.word) {
        const Builtin *b = shell_builtin(a.word);
        if (b) print(b->help);
        else {
            print("Command '");
            print(a.word);
            print("' not found.\n");
        }
        return;
    }
    unsigned count = shell_visible_count;
    proc_decimal(count);
    print(" commands available:\n");
    for (unsigned i = 0; i < count; ++i) {
        print(commands[i].name);
        if (i + 1 == count || i % 3 == 2) print("\n");
        else proc_pad(length(commands[i].name), 16);
    }
}
