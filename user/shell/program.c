/* Native C counterparts of module_executable.c and module_program.c.
 * Keep the caller's argument tail intact until the loader copies it.
 * Scripts can use the shared command buffer after accepting the header. */
typedef struct { long error, status; } Child;
#pragma GCC visibility push(hidden)
extern long shell_stat(const char *path, void *info);
extern Child shell_spawn_wait(const char *path, const char *args, int console);
extern void shell_quit(unsigned long status);
extern const char notify_path[];
extern const unsigned int shell_visible_count;
#pragma GCC visibility pop

static void shell_profile(void)
{
    if (shell_script("/k/PROGRAMS/.shell", 0)) return;
    if (shell_script("/PROGRAMS/.shell", 0)) return;
    if (shell_script("/k/SETTINGS/.shell", 0)) return;
    shell_script("/SETTINGS/.shell", 0);
}

/* SYS_STAT places the directory flag after the 64-bit size. */
static int program_exists(void)
{
    unsigned long info[8];
    return !shell_stat(first_path, info) && !(info[1] & 0x10);
}

/* The original Shell searches the working directory and /sys. Native
 * images also install standalone programs in /PROGRAMS. Only classic
 * CMD tries an implicit .bin extension. */
int shell_find_program(const char *name, int classic)
{
    if (!shell_path(first_path, name, current_path)) return 0;
    if (program_exists()) return 1;
    if (*name == '/' || name[1] == ':') return 0;

    if (shell_path(first_path, name, "/sys") && program_exists()) return 1;
    for (const char *p = name; *p; ++p)
        if (*p == '/' || *p == ':') return 0;
    if (shell_path(first_path, name, "k:/PROGRAMS") && program_exists()) return 1;
    char *end = shell_path(first_path, name, "/PROGRAMS");
    if (!end) return 0;
    if (program_exists()) return 1;
    if (!classic || end - first_path > PATH_BYTES - 5) return 0;
    copy(end, ".bin");
    return program_exists();
}

static void run_child(const char *path, const char *args, int console, int notify)
{
    Child child = shell_spawn_wait(path, args, console);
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
    static const char compiler[] = "/PROGRAMS/TCC.BIN";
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
    if (!run_script(args, 0, 0)) shell_proc_background(first_path, args);
}

void shell_run(char *args)
{
    Arguments a = shell_argument(args);
    if (!a.word) { shell_usage(); return; }
    int console = equal(a.word, "-c");
    int background = equal(a.word, "-b");
    if (console || background) a = shell_argument(a.rest);
    if (!a.word || !shell_path(first_path, a.word, current_path)) {
        shell_usage();
        return;
    }
    if (run_script(a.rest, console, background)) return;
    if (background) shell_proc_background(first_path, a.rest);
    else run_child(first_path, a.rest, console, 0);
}

void shell_notify(char *args) { run_child(notify_path, args, 0, 1); }
void shell_pwd(void) { print(current_path); print("\n"); }
void shell_clear(void) { print("\f"); }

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
