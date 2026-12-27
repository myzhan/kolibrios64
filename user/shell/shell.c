/* Native C port of programs/system/shell/shell.c, modules/module_command.c
 * and module_alias.c. The K64 console supplies an ordered byte stream.
 * Builtins and scripts share a line buffer. Each script owns its input
 * cursor and can replace this buffer once its arguments have been read. */
#include "path.c"

enum { COMMAND_BYTES = 4096 + 4096 + 8, ALIAS_COUNT = 256, HISTORY = 10 };
typedef void (*Handler)(void);
typedef struct { const char *name; Handler run; const char *help; } Builtin;
typedef struct { char *word, *rest; } Arguments;
typedef struct { char name[256], value[256]; } Alias;

#pragma GCC visibility push(hidden)
extern const Builtin commands[];
extern char command[COMMAND_BYTES], current_path[4096];
extern const char welcome[], prompt_text[], long_command_error[], usage[];
extern void execute_line(void);
extern void shell_invoke(Handler target, char *name, char *args);
extern long shell_read(unsigned char *byte);
extern void shell_write(const char *text, unsigned count);
#pragma GCC visibility pop

static void shell_named(char *name, char *args);
static void shell_profile(void);
static void shell_initial_directory(void);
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

static void print(const char *text) { shell_write(text, length(text)); }

static void copy(char *d, const char *s)
{
    do { *d++ = *s; } while (*s++);
}

static int equal(const char *a, const char *b)
{
    while (*a && *a == *b) { ++a; ++b; }
    return *a == *b;
}

static char *trim(char *text)
{
    while (blank(*text)) ++text;
    unsigned n = length(text);
    while (n && blank(text[n-1])) --n;
    text[n] = 0;
    return text;
}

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
    char *name = trim(text);
    value = trim(value);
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
        const char *expansion = !b && shortcut_count ? alias_search(trim(saved_line)) : 0;
        if (!expansion) {
            if (b) shell_invoke(b->run, a.word, a.rest);
            else shell_named(a.word, a.rest);
            return;
        }
        if (hops >= shortcut_count) { print("Alias expansion loop.\n"); return; }
        copy(command, expansion);
    }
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

void shell_history(void)
{
    for (unsigned n = stored; n; --n) {
        print(previous(n - 1));
        print("\n");
    }
}

static int continuation(unsigned char ch) { return (ch & 0xc0) == 0x80; }

static void erase_line(unsigned n)
{
    char backspaces[128];
    unsigned used = 0;
    for (unsigned i = 0; i < n; ++i) {
        if (continuation(command[i])) continue;
        backspaces[used++] = '\b';
        if (used == sizeof(backspaces)) {
            shell_write(backspaces, used);
            used = 0;
        }
    }
    if (used) shell_write(backspaces, used);
}

static int command_get(void)
{
    int age = -1, escape = 0, overflow = 0;
    unsigned n = 0;
    unsigned char ch;
    command[0] = 0;
    while (shell_read(&ch) == 1) {
        if (ch == 27) { escape = 1; continue; }
        if (escape == 1 && ch == '[') { escape = 2; continue; }
        if (escape == 2 && (ch == 'A' || ch == 'B')) {
            escape = 0;
            int next = age + (ch == 'A' ? 1 : -1);
            if (next < 0 || (unsigned)next >= stored) continue;
            erase_line(n);
            age = next;
            copy(command, previous(age));
            overflow = 0;
            n = length(command);
            shell_write(command, n);
            continue;
        }
        escape = 0;
        if (ch == '\n') {
            print("\n");
            if (overflow) { print(long_command_error); return 0; }
            remember();
            return 1;
        }
        if (ch == '\b') {
            if (n) {
                do { --n; } while (n && continuation(command[n]));
                command[n] = 0;
                print("\b");
            }
            continue;
        }
        if ((ch < 32 && ch != '\t') || ch == 127) continue;
        if (n == COMMAND_BYTES - 1) { overflow = 1; continue; }
        command[n++] = ch;
        command[n] = 0;
        shell_write((const char *)&ch, 1);
    }
    return -1;
}

void shell_main(char *args, int classic)
{
    shell_initial_directory();
    if (!classic) print(welcome);
    if (*args) {
        copy(command, args);
        shell_invoke(execute_line, 0, command);
    } else if (classic) {
        shell_script("/AUTOEXEC.CMD", 1);
    } else {
        shell_profile();
    }
    for (;;) {
        if (classic) print("CMD>>");
        else {
            if (shell_volume_zero(current_path)) print("0:");
            print(current_path);
            print(prompt_text);
        }
        int status = command_get();
        if (status < 0) return;
        if (status > 0) shell_invoke(execute_line, 0, command);
    }
}

#include "echo.c"

#include "script.c"

#include "process.c"

#include "list.c"

#include "program.c"

#include "files.c"

#include "system.c"
