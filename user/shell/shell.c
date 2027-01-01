/* Native C port of programs/system/shell/shell.c, modules/module_command.c
 * and module_alias.c. The K64 console supplies an ordered byte stream.
 * Builtins and scripts share a line buffer. Each script owns its input
 * cursor and can replace this buffer once its arguments have been read. */
#include "path.c"

enum { COMMAND_BYTES = 4096 + 4096 + 8, ALIAS_COUNT = 256, HISTORY = 10 };
typedef void (*Handler)(char *args);
typedef struct { const char *name; Handler run; const char *help; } Builtin;
typedef struct { char *word, *rest; } Arguments;
typedef struct { char name[256], value[256]; } Alias;

#pragma GCC visibility push(hidden)
extern const Builtin commands[];
extern char command[COMMAND_BYTES], current_path[4096];
extern long shell_read(unsigned char *byte);
extern long shell_write_part(const char *text, unsigned count);
extern int shell_attached(void);
extern void shell_quit(unsigned long status) __attribute__((noreturn));
#pragma GCC visibility pop

static const char welcome[] = "KolibriOS64 Shell\nType help for commands.\n";
static const char usage[] = "Invalid or missing arguments. Type help.\n";
static const char long_command_error[] = "Command exceeds the input limit.\n";
static void (*classic_dispatch)(void);
static int shell_terminal(const char *args);
static void shell_named(char *name, char *args);
static void shell_profile(void);
static void shell_initial_directory(void);
static void shell_startup_directory(const char *args);
int shell_script(const char *path, int classic);

static Alias shortcuts[ALIAS_COUNT];
static unsigned shortcut_count;
static char saved_line[COMMAND_BYTES], history[HISTORY][COMMAND_BYTES];
static unsigned head, stored;

static int blank(char c) { return c == ' ' || c == '\t'; }

static unsigned length(const char *text)
{
    unsigned n = 0;
    while (text[n]) ++n;
    return n;
}

/* Console writes can be short when the frontend is busy. */
static void shell_write(const char *text, unsigned count)
{
    while (count) {
        long n = shell_write_part(text, count);
        if (n <= 0 || (unsigned long)n > count) shell_quit(0);
        text += n;
        count -= n;
    }
}

void print(const char *text) { shell_write(text, length(text)); }

static void copy(char *d, const char *s)
{
    do { *d++ = *s; } while (*s++);
}

static int equal(const char *a, const char *b)
{
    while (*a && *a == *b) { ++a; ++b; }
    return *a == *b;
}

/* iswhite and trim from upstream/shell.c. */
#include "stock-trim.h"

/* The console and CMD use the same in-place argument splitter. A missing
 * closing quote consumes the rest of the line and returns no argument. */
Arguments shell_argument(char *p)
{
    while (blank(*p)) ++p;
    if (!*p) return (Arguments){0, p};
    int quoted = *p == '"';
    char *word = p + quoted;
    for (p = word; *p; ++p) {
        if (quoted ? *p == '"' : blank(*p)) {
            *p++ = 0;
            while (blank(*p)) ++p;
            return (Arguments){word, p};
        }
    }
    return (Arguments){quoted ? 0 : word, p};
}

const Builtin *shell_builtin(const char *name)
{
    for (const Builtin *b = commands; b->name; ++b)
        if (equal(name, b->name)) return b;
    return 0;
}

static const char *alias_search(const char *name)
{
    for (unsigned i = 0; i < shortcut_count; ++i)
        if (equal(name, shortcuts[i].name)) return shortcuts[i].value;
    return 0;
}

void shell_alias(char *text)
{
    if (!*text) {
        for (unsigned i = 0; i < shortcut_count; ++i) {
            print(shortcuts[i].name);
            print("=");
            print(shortcuts[i].value);
            print("\n");
        }
        return;
    }
    char *value = text;
    while (*value && *value != '=') ++value;
    if (!*value) { print(usage); return; }
    *value++ = 0;
    trim(text);
    trim(value);
    char *name = text;
    if (!*name || !*value || length(name) >= sizeof(shortcuts[0].name) ||
        length(value) >= sizeof(shortcuts[0].value)) { print(usage); return; }
    if (shell_builtin(name) || alias_search(name)) {
        print("Alias name already in use.\n");
        return;
    }
    if (shortcut_count == ALIAS_COUNT) { print("Alias table is full.\n"); return; }
    Alias *entry = &shortcuts[shortcut_count++];
    copy(entry->name, name);
    copy(entry->value, value);
}

void shell_execute(void)
{
    /* Match aliases against the entire line before tokenization. A chain
     * longer than the number of aliases must have revisited a definition. */
    for (unsigned hops = 0;; ++hops) {
        if (shortcut_count) copy(saved_line, command);
        Arguments a = shell_argument(command);
        if (!a.word || !*a.word || a.word[0] == '#') return;
        const Builtin *b = shell_builtin(a.word);
        const char *expansion = 0;
        if (!b && shortcut_count) {
            trim(saved_line);
            expansion = alias_search(saved_line);
        }
        if (!expansion) {
            if (b) b->run(a.rest);
            else shell_named(a.word, a.rest);
            return;
        }
        if (hops >= shortcut_count) { print("Alias expansion loop.\n"); return; }
        copy(command, expansion);
    }
}

/* Only programs/other/outdated/cmd uses the classic assembler grammar.
 * Interactive and nested #SHS commands otherwise enter the C interpreter. */
static void execute_line(void)
{
    if (classic_dispatch) classic_dispatch();
    else shell_execute();
}

static char *previous(unsigned age)
{
    return history[(head + HISTORY - 1 - age) % HISTORY];
}

static void remember(void)
{
    const char *p = command;
    while (blank(*p)) ++p;
    if (!*p) return;
    for (unsigned i = 0; i < stored; ++i)
        if (equal(command, history[i])) return;
    copy(history[head], command);
    head = (head + 1) % HISTORY;
    if (stored < HISTORY) ++stored;
}

void shell_history(char *args)
{
    (void)args;
    for (unsigned n = stored; n; --n) {
        print(previous(n - 1));
        print("\n");
    }
}

static int continuation(unsigned char ch) { return (ch & 0xc0) == 0x80; }

/* modules/module_command.c edits by character. Native Terminal uses a
 * destructive backspace, including across soft wraps. Keep its output at
 * the tail, redraw just the changed suffix and mark the insertion point
 * with inverse video. Offsets are bytes, every edit spans whole scalars. */
static unsigned edit_prev(unsigned pos)
{
    if (pos) do { --pos; } while (pos && continuation(command[pos]));
    return pos;
}

static unsigned edit_next(unsigned pos)
{
    if (command[pos]) do { ++pos; } while (continuation(command[pos]));
    return pos;
}

static void edit_erase(unsigned start, unsigned end)
{
    char backspaces[128];
    unsigned used = 0;
    for (unsigned i = start; i < end; ++i) {
        if (continuation(command[i])) continue;
        backspaces[used++] = '\b';
        if (used == sizeof(backspaces)) {
            shell_write(backspaces, used);
            used = 0;
        }
    }
    if (used) shell_write(backspaces, used);
}

static void edit_draw(unsigned start, unsigned pos, unsigned end)
{
    if (start < pos) shell_write(command + start, pos - start);
    if (pos == end) return;
    unsigned next = edit_next(pos);
    print("\033[7m");
    shell_write(command + pos, next - pos);
    print("\033[27m");
    if (next < end) shell_write(command + next, end - next);
}

/* Allow Esc to clear a partially typed line. On an empty prompt it
 * retains the Terminal shortcut to close the window. */
static void edit_prompt(unsigned before, unsigned after)
{
    if (!before && after) print("\033[4;2z");
    if (before && !after) print("\033[4;1z");
}

static int command_get(void)
{
    int age = -1, escape = 0, overflow = 0;
    unsigned n = 0, pos = 0, have = 0, need = 0;
    unsigned char ch, scalar[4];
    command[0] = 0;
    while (shell_read(&ch) == 1) {
        /* Collect the rest of a UTF-8 key before printing any suffix.
         * Never consume a control key as part of a broken character. */
        if (have && !continuation(ch)) {
            have = 0;
            overflow = 1;
        }
        if (ch == 27) { escape = 1; continue; }
        if (escape == 1 && ch == '[') { escape = 2; continue; }
        if (escape == 2) {
            if (ch == 'A') ch = 16;
            if (ch == 'B') ch = 14;
            if (ch == 'C') ch = 6;
            if (ch == 'D') ch = 2;
            if (ch == 'H') ch = 1;
            if (ch == 'F') ch = 5;
        }
        escape = 0;
        if (ch == 16 || ch == 14 || ch == 21) {
            int next = age + (ch == 16 ? 1 : -1);
            if (ch != 21 && (next < 0 || (unsigned)next >= stored)) continue;
            edit_erase(0, n);
            age = ch == 21 ? -1 : next;
            if (age < 0) command[0] = 0;
            else copy(command, previous(age));
            overflow = 0;
            pos = length(command);
            edit_prompt(n, pos);
            n = pos;
            edit_draw(0, n, n);
            continue;
        }
        if (ch == '\n') {
            if (pos < n) {
                edit_erase(pos, n);
                edit_draw(pos, n, n);
            }
            print("\n");
            if (overflow) { print(long_command_error); return 0; }
            remember();
            return 1;
        }
        if (ch == 1 || ch == 2 || ch == 5 || ch == 6) {
            unsigned to = ch == 1 ? 0 : ch == 2 ? edit_prev(pos) :
                          ch == 5 ? n : edit_next(pos);
            if (pos == to) continue;
            unsigned start = to < pos ? to : pos;
            edit_erase(start, n);
            pos = to;
            edit_draw(start, pos, n);
            continue;
        }
        if (ch == '\b' || ch == 127) {
            unsigned start = ch == '\b' ? edit_prev(pos) : pos;
            unsigned end = ch == '\b' ? pos : edit_next(pos);
            if (start == end) continue;
            edit_erase(start, n);
            copy(command + start, command + end);
            edit_prompt(n, n - (end - start));
            n -= end - start;
            pos = start;
            edit_draw(start, pos, n);
            continue;
        }
        if (ch < 32 && ch != '\t') continue;
        if (!have) {
            if (ch >= 128 && (ch < 0xc2 || ch > 0xf4)) {
                overflow = 1;
                continue;
            }
            need = ch < 128 ? 1 : ch < 0xe0 ? 2 : ch < 0xf0 ? 3 : 4;
        }
        scalar[have++] = ch;
        if (have < need) continue;
        have = 0;
        if (need > COMMAND_BYTES - 1 - n) { overflow = 1; continue; }
        edit_erase(pos, n);
        for (unsigned i = n + 1; i > pos; --i)
            command[i - 1 + need] = command[i - 1];
        for (unsigned i = 0; i < need; ++i) command[pos + i] = scalar[i];
        edit_prompt(n, n + need);
        n += need;
        pos += need;
        edit_draw(pos - need, pos, n);
    }
    return -1;
}

int shell_main(char *args, void (*classic)(void))
{
    if (!classic && !shell_attached()) return shell_terminal(args);
    classic_dispatch = classic;
    shell_initial_directory();
    if (!classic) print(welcome);
    if (*args) {
        if (!classic) shell_startup_directory(args);
        copy(command, args);
        execute_line();
    } else if (classic) {
        shell_script("/AUTOEXEC.CMD", 1);
    } else {
        shell_profile();
    }
    for (;;) {
        /* Terminal only forwards editing keys while reading a prompt.
         * Disable them before any foreground program sees the channel. */
        print("\033[4;1z");
        if (classic) print("CMD>>");
        else {
            if (shell_volume_zero(current_path)) print("0:");
            print(current_path);
            print("> ");
        }
        int status = command_get();
        if (status < 0) return 0;
        print("\033[4;0z");
        if (status > 0) execute_line();
    }
}

#include "echo.c"

#include "script.c"

void shell_usage(void)
{
    if (classic_dispatch) classic_stop = 1;
    print(usage);
}

void shell_error(void)
{
    if (classic_dispatch) classic_stop = 1;
    print("Operation failed.\n");
}

#include "process.c"

#include "list.c"

#include "program.c"

#include "files.c"

#include "system.c"

#include "commands.c"
