/* Native port of programs/system/shell/cmd/cmd_echo.c.
 * Shell owns the writable command line and parses redirects only for echo. */
#pragma GCC visibility push(hidden)
extern char first_path[4096];
extern long shell_mutate(long op, const char *path, const void *data, unsigned long size);
extern void shell_usage(void), shell_error(void);
#pragma GCC visibility pop

void shell_echo(char *args)
{
    enum { SCREEN = -1, WRITE_FILE = 0, APPEND_FILE = 14 };
    int quoted = 0, op = SCREEN;
    char *end = args;
    for (; *end; ++end) {
        if (*end == '"') quoted = !quoted;
        if (*end == '>' && !quoted) break;
    }
    if (quoted) { shell_usage(); return; }
    if (*end) {
        op = end[1] == '>' ? APPEND_FILE : WRITE_FILE;
        Arguments dest = shell_argument(end + (op == APPEND_FILE ? 2 : 1));
        if (!dest.word || *dest.rest || *dest.word == '>' ||
            !shell_path(first_path, dest.word, current_path)) {
            shell_usage();
            return;
        }
    }

    while (end > args && blank(end[-1])) --end;
    if (end - args >= 2 && *args == '"' && end[-1] == '"') {
        ++args;
        --end;
    }
    if (op == SCREEN) {
        shell_write(args, end - args);
        print("\n");
        return;
    }

    /* The validated path is now in first_path. The operator and nonempty
     * filename leave room for the original Shell LF-CR file line ending. */
    *end++ = '\n';
    *end++ = '\r';
    if (shell_mutate(op, first_path, args, end - args)) shell_error();
}
