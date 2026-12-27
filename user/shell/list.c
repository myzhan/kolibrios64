/* Native C port of programs/system/shell/cmd/cmd_ls.c. Read long UTF-8
 * records once in filesystem order. Only the names need to survive until
 * the widest column is known, even on volumes with very large directories. */
#pragma GCC visibility push(hidden)
extern long shell_readdir(long fd, void *out, unsigned long bytes);
extern long shell_list_resize(void *base, unsigned long bytes);
#pragma GCC visibility pop

enum {
    LIST_COLUMNS = 74, LIST_RECORD = 1024, LIST_NAME = 32, LIST_NAME_END = 1016,
    LIST_ALIAS = 16, LIST_DIRECTORY = 0x10, LIST_VOLUME = 8
};

static char list_records[16][LIST_RECORD], list_output[1024];

typedef struct {
    char *names;
    unsigned long used, capacity;
    unsigned stride, written;
} Listing;

/* Reuse the record's name field, with room for '/' and NUL in the unused
 * timestamp tail. Devices without a long name still supply an 8.3 alias. */
static unsigned list_name(char *record)
{
    char *name = record + LIST_NAME;
    unsigned n = 0;
    if (*name) {
        while (n < LIST_NAME_END - LIST_NAME && name[n]) ++n;
        if (n == LIST_NAME_END - LIST_NAME) return 0;
    } else {
        const char *alias = record + LIST_ALIAS;
        for (unsigned i = 0; i < 8 && alias[i]; ++i)
            if (alias[i] != ' ') name[n++] = alias[i];
        if (!n) return 0;
        if (alias[8] && alias[8] != ' ') {
            name[n++] = '.';
            for (unsigned i = 8; i < 11 && alias[i] && alias[i] != ' '; ++i)
                name[n++] = alias[i];
        }
    }
    if (*record & (LIST_DIRECTORY | LIST_VOLUME)) name[n++] = '/';
    name[n] = 0;
    return n;
}

static void list_flush(Listing *ls)
{
    if (ls->written) shell_write(list_output, ls->written);
    ls->written = 0;
}

/* Each piece fits the console queue, including a complete long name. */
static void list_put(Listing *ls, const char *text, unsigned size)
{
    if (ls->written + size > sizeof(list_output)) list_flush(ls);
    for (unsigned i = 0; i < size; ++i) list_output[ls->written++] = text[i];
}

static unsigned list_width(const char *name, unsigned n)
{
    unsigned cells = 0;
    for (unsigned i = 0; i < n; ++i)
        if (!continuation(name[i])) ++cells;
    return cells;
}

static int list_keep(Listing *ls, const char *name, unsigned n)
{
    /* As in cmd_ls, the slash uses one of the two separator cells. */
    unsigned stride = list_width(name, n) + 2 - (name[n - 1] == '/');
    if (stride > LIST_COLUMNS / 2) return 0;
    if (stride > ls->stride) ls->stride = stride;
    if (ls->capacity - ls->used <= n) {
        unsigned long capacity = ls->capacity ? ls->capacity * 2 : 4096;
        if (capacity <= ls->capacity) return 0;
        long base = shell_list_resize(ls->names, capacity);
        if (base <= 0) return 0;
        ls->names = (char *)base;
        ls->capacity = capacity;
    }
    for (unsigned i = 0; i <= n; ++i) ls->names[ls->used++] = name[i];
    return 1;
}

static void list_drain(Listing *ls, int single)
{
    if (!ls->names) return;
    unsigned columns = single ? 1 : LIST_COLUMNS / ls->stride;
    unsigned column = 0;
    for (unsigned long pos = 0; pos < ls->used;) {
        const char *name = ls->names + pos;
        unsigned n = length(name);
        pos += n + 1;
        int cyan = !single && name[n - 1] == '/';
        if (cyan) list_put(ls, "\033[0;36m", 7);
        list_put(ls, name, n);
        if (cyan) list_put(ls, "\033[0m", 4);
        if (++column == columns || pos == ls->used) {
            list_put(ls, "\n", 1);
            column = 0;
        } else {
            unsigned pad = ls->stride - list_width(name, n);
            if (ls->written + pad > sizeof(list_output)) list_flush(ls);
            while (pad--) list_output[ls->written++] = ' ';
        }
    }
    shell_list_resize(ls->names, 0);
    ls->names = 0;
}

/* CMD's classic_ls has already resolved and stat'ed the requested path. */
void shell_list_path(const char *path, int single)
{
    long fd = shell_open(path);
    if (fd < 0) { shell_error(); return; }
    Listing ls = {0};
    int error = 0;
    while (!error) {
        long bytes = shell_readdir(fd, list_records, sizeof(list_records));
        if (!bytes) break;
        if (bytes < 0 || bytes > (long)sizeof(list_records) || bytes % LIST_RECORD) {
            error = 1;
            break;
        }
        for (long i = 0; i < bytes / LIST_RECORD; ++i) {
            char *name = list_records[i] + LIST_NAME;
            unsigned n = list_name(list_records[i]);
            if (!n) { error = 1; break; }
            if (!single) {
                if (list_keep(&ls, name, n)) continue;
                /* A wide entry or exhausted memory means one column.
                 * Emit earlier rows first, then stream with bounded space. */
                single = 1;
                list_drain(&ls, single);
            }
            list_put(&ls, name, n);
            list_put(&ls, "\n", 1);
        }
    }
    shell_close(fd);
    list_drain(&ls, single);
    list_flush(&ls);
    if (error) shell_error();
}

void shell_list(char *args)
{
    int single = 0;
    while (blank(*args)) ++args;
    while (*args) {
        Arguments a = shell_argument(args);
        if (!a.word || !*a.word) { shell_usage(); return; }
        if (!single && equal(a.word, "-1")) {
            single = 1;
            args = a.rest;
            continue;
        }
        if (*a.rest || !shell_path(first_path, a.word, current_path)) {
            shell_usage();
            return;
        }
        shell_list_path(first_path, single);
        return;
    }
    shell_list_path(current_path, single);
}
