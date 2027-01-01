/* Native streaming port of programs/system/shell/modules/module_script.c.
 * Each invocation owns its descriptor and unread bytes. A nested command
 * may replace command[] once its parent has dispatched the complete line. */
#pragma GCC visibility push(hidden)
extern long shell_open(const char *path);
extern long shell_read_file(long fd, void *out, long size);
extern void shell_close(long fd);
#pragma GCC visibility pop

/* Reject truncated sequences, overlong scalars and surrogate code points
 * before interpreting a line. Embedded NULs are not script terminators. */
static int invalid_utf8(const char *text, unsigned n)
{
    const unsigned char *p = (const unsigned char *)text;
    const unsigned char *end = p+n;
    while (p < end) {
        unsigned c = *p++;
        if (!c) return 1;
        if (c < 0x80) continue;
        if (c < 0xc2 || c > 0xf4) return 1;
        unsigned count = c < 0xe0 ? 1 : c < 0xf0 ? 2 : 3;
        if ((unsigned)(end-p) < count) return 1;
        if ((c == 0xe0 && *p < 0xa0) || (c == 0xed && *p >= 0xa0) ||
            (c == 0xf0 && *p < 0x90) || (c == 0xf4 && *p >= 0x90)) return 1;
        while (count--) if (!continuation(*p++)) return 1;
    }
    return 0;
}

unsigned active_scripts;
unsigned char classic_stop;

enum { SCRIPT_LIMIT = 6, SCRIPT_EOF = -1, SCRIPT_IO_ERROR = -2 };

typedef struct {
    long fd;
    unsigned pos, end;
    unsigned char bytes[512];
} ScriptInput;

static int script_byte(ScriptInput *input)
{
    if (input->pos == input->end) {
        long n = shell_read_file(input->fd, input->bytes, sizeof(input->bytes));
        if (!n) return SCRIPT_EOF;
        if (n < 0 || n > (long)sizeof(input->bytes)) return SCRIPT_IO_ERROR;
        input->pos = 0;
        input->end = n;
    }
    return input->bytes[input->pos++];
}

enum { SCRIPT_DEFAULT, SCRIPT_PROGRAM, SCRIPT_C_ONLY };
enum { NOT_SCRIPT, HANDLED, RUN_TCC };

/* Interpreter options are compiler inputs, never another program name,
 * a response file, or a request to write an object over a user file.
 * Match KTCC's double quotes even inside a word such as -I"my dir".
 * Keep the original spelling for the compiler, not the parsed tokens. */
static char compiler_flags[256];
static const char ktcc_path[] = "/kolibrios/develop/tcc/tcc";
static const char ktcc_legacy[] = "/programs/tcc.bin";

static int compiler_name(const char *name, const char *lower)
{
    const char *end = path_prefix(name, lower);
    return end && !*end;
}

static int compiler_options(const char *text)
{
    int operand = 0;
    while (*text) {
        char word[sizeof(compiler_flags)];
        unsigned n = 0;
        int quoted = 0;
        while (*text && (quoted || !blank(*text))) {
            if (*text == '"') quoted ^= 1;
            else word[n++] = *text;
            ++text;
        }
        word[n] = 0;
        while (blank(*text)) ++text;
        if (quoted || !n || word[0] == '@') return 0;
        if (operand) { operand = 0; continue; }
        if (word[0] != '-' || !word[1]) return 0;
        char opt = word[1];
        if (opt == 'I' || opt == 'D' || opt == 'U' || opt == 'L' || opt == 'l' || opt == 'B') {
            operand = !word[2];
        } else if (equal(word, "-isystem") || equal(word, "-iwithprefix")) {
            operand = 1;
        } else if (!(equal(word, "-std=c99") || equal(word, "-std=gnu99") ||
                     equal(word, "-Werror") || equal(word, "-Wall") || equal(word, "-w") ||
                     equal(word, "-nostdinc") || equal(word, "-static") || opt == 'O')) {
            return 0;
        }
    }
    return !operand;
}

static int compiler_header(ScriptInput *input)
{
    char line[256];
    unsigned n = 0;
    for (;;) {
        int c = script_byte(input);
        if (c == SCRIPT_EOF || c == '\n' || c == '\r') break;
        if ((c < 32 && c != '\t') || c == 127 || n == sizeof(line)-1) return NOT_SCRIPT;
        line[n++] = (char)c;
    }
    line[n] = 0;
    Arguments exe = shell_argument(line);
    if (!exe.word) return NOT_SCRIPT;
    if (equal(exe.word, "/usr/bin/env")) exe = shell_argument(exe.rest);
    if (!exe.word || !(compiler_name(exe.word, "tcc") || equal(exe.word, "/usr/local/bin/tcc") ||
                      equal(exe.word, "/usr/bin/tcc") || compiler_name(exe.word, ktcc_legacy) ||
                      compiler_name(exe.word, ktcc_path))) return NOT_SCRIPT;
    Arguments flag = shell_argument(exe.rest);
    if (!flag.word || !equal(flag.word, "-run") || !compiler_options(flag.rest)) {
        print("Expected tcc -run in script header.\n");
        return HANDLED;
    }
    copy(compiler_flags, flag.rest);
    return RUN_TCC;
}

/* A missing signature leaves the candidate available to the native loader.
 * After a complete #SHS, even a malformed script is handled by the shell. */
static int script_run(ScriptInput *input, int classic, int mode)
{
    if (classic) {
        classic_stop = 0;
    } else {
        int c = script_byte(input);
        if (c == 0xef) {
            if (script_byte(input) != 0xbb || script_byte(input) != 0xbf) return 0;
            c = script_byte(input);
        }
        if (c != '#') return NOT_SCRIPT;
        c = script_byte(input);
        if (c == '!' && mode != SCRIPT_DEFAULT) return compiler_header(input);
        if (mode == SCRIPT_C_ONLY || c != 'S' ||
            script_byte(input) != 'H' || script_byte(input) != 'S') return NOT_SCRIPT;
        do c = script_byte(input); while (c == ' ' || c == '\t');
        if (c == SCRIPT_EOF) return 1;
        if (c != '\r' && c != '\n') {
            print("Invalid #SHS header.\n");
            return 1;
        }
    }

    /* Probe the signature before counting a level: a binary launched by
     * the deepest script must remain executable. */
    if (active_scripts >= SCRIPT_LIMIT) {
        print("Shell script nesting limit reached.\n");
        return 1;
    }
    ++active_scripts;
    unsigned n = 0;
    for (;;) {
        int c = script_byte(input);
        if (c == SCRIPT_EOF || c == '\r' || c == '\n') {
            command[n] = 0;
            if (invalid_utf8(command, n)) break;
            if (classic || (n && command[0] != '#')) execute_line();
            if (c == SCRIPT_EOF || (classic && classic_stop)) {
                --active_scripts;
                return 1;
            }
            n = 0;
        } else {
            if ((c < 32 && c != '\t') || c == 127 || n == COMMAND_BYTES - 1) break;
            command[n++] = (char)c;
        }
    }
    --active_scripts;
    print("Cannot read script line. Check its length and UTF-8 encoding.\n");
    return 1;
}

static int script_check(const char *path, int classic, int mode)
{
    ScriptInput input;
    input.fd = shell_open(path);
    if (input.fd < 0) return 0;
    input.pos = input.end = 0;
    int handled = script_run(&input, classic, mode);
    shell_close(input.fd);
    return handled;
}

int shell_script(const char *path, int classic)
{
    return script_check(path, classic, SCRIPT_DEFAULT);
}
