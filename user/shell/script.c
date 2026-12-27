/* Native streaming port of programs/system/shell/modules/module_script.c.
 * Each invocation owns its descriptor and unread bytes. A nested command
 * may replace command[] once its parent has dispatched the complete line. */
#pragma GCC visibility push(hidden)
extern long shell_open(const char *path);
extern long shell_read_file(long fd, void *out, long size);
extern void shell_close(long fd);
extern int shell_utf8(const char *line, unsigned long count);
#pragma GCC visibility pop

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

/* A missing signature leaves the candidate available to the native loader.
 * After a complete #SHS, even a malformed script is handled by the shell. */
static int script_run(ScriptInput *input, int classic)
{
    if (classic) {
        classic_stop = 0;
    } else {
        int c = script_byte(input);
        if (c == 0xef) {
            if (script_byte(input) != 0xbb || script_byte(input) != 0xbf) return 0;
            c = script_byte(input);
        }
        if (c != '#' || script_byte(input) != 'S' ||
            script_byte(input) != 'H' || script_byte(input) != 'S') return 0;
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
            if (shell_utf8(command, n)) break;
            shell_invoke(execute_line, 0, command);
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

int shell_script(const char *path, int classic)
{
    ScriptInput input;
    input.fd = shell_open(path);
    if (input.fd < 0) return 0;
    input.pos = input.end = 0;
    int handled = script_run(&input, classic);
    shell_close(input.fd);
    return handled;
}
