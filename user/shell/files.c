/* File commands from programs/system/shell/cmd. K64 performs copies,
 * moves and tree deletion inside the filesystem. Shell resolves paths
 * and checks the command syntax before requesting any change. */
typedef struct { long status; unsigned long count; } LinkResult;

#pragma GCC visibility push(hidden)
extern char second_path[PATH_BYTES];
extern unsigned char file_info[64];
extern long shell_stat(const char *path, void *info);
extern long shell_set_cwd(const char *path);
extern long shell_get_cwd(char *path, unsigned long capacity);
extern long shell_file_clock(long op);
extern LinkResult shell_read_symlink(const char *path, char *out, unsigned long capacity);
#pragma GCC visibility pop

enum {
    FILE_DIRECTORY = 0x10, FILE_MISSING = -3, FILE_EXISTS = -4,
    FILE_MKDIR = 1, FILE_UNLINK = 2, FILE_REMOVE_TREE = 10, FILE_RMDIR = 15,
    FILE_TOUCH = 16, FILE_SYMLINK = 20, FILE_HARDLINK = 21,
    FILE_COPY_REPLACE = 22, FILE_MOVE_REPLACE = 23, FILE_RENAME = 37,
    FILE_DATE = 0, FILE_TIME = 3
};

static char *file_last_arg(char *args)
{
    Arguments a = shell_argument(args);
    return a.word && *a.word && !*a.rest ? a.word : 0;
}

static int file_single_path(char *args)
{
    if (shell_path(first_path, file_last_arg(args), current_path)) return 1;
    shell_usage();
    return 0;
}

/* Check the original leaf before normalization so "dir/." and "dir/../"
 * cannot become a request to remove or rename their resolved directories. */
static int file_entry(const char *word)
{
    if (!word) return 0;
    const char *end = word + length(word);
    while (end > word && end[-1] == '/') --end;
    const char *leaf = end;
    while (leaf > word && leaf[-1] != '/') --leaf;
    if (leaf == end || (leaf[0] == '.' &&
        (end - leaf == 1 || (end - leaf == 2 && leaf[1] == '.')))) return 0;
    char *resolved = shell_path(first_path, word, current_path);
    return resolved && resolved != first_path + (first_path[1] == ':' ? 3 : 1);
}

static void file_apply(long op, const void *argument)
{
    if (shell_mutate(op, first_path, argument, 0)) shell_error();
}

/* Startup follows the caller's directory, including volume-qualified paths.
 * GET_CWD reports the byte count including the UTF-8 terminator. */
static void shell_initial_directory(void)
{
    long n = shell_get_cwd(current_path, PATH_BYTES);
    if (n < 2 || n > PATH_BYTES || current_path[n-1]) copy(current_path, "/");
}

/* Original Shell starts an absolute script in its containing directory.
 * Parse argv[0] separately: quoted file names can have spaces, and the
 * remaining arguments may themselves contain slashes. Keep K64 device
 * and distribution aliases in the caller's volume context. */
static void shell_startup_directory(const char *args)
{
    copy(command, args);
    Arguments a = shell_argument(command);
    if (!shell_volume_zero(a.word)) return;
    char *end = shell_path(first_path, a.word, current_path);
    if (!end || !program_exists(first_path)) return;
    while (end > first_path && end[-1] != '/') --end;
    if (end == first_path) return;
    *end = 0;
    if (!shell_set_cwd(first_path)) shell_initial_directory();
}

void shell_cd(char *args)
{
    if (!file_single_path(args)) return;
    /* SET_CWD verifies the directory and makes it inheritable by children.
     * Keep the spelling entered through a distribution alias for pwd. */
    if (shell_set_cwd(first_path)) { shell_error(); return; }
    copy(current_path, first_path);
}

void shell_cat(char *args)
{
    if (!file_single_path(args)) return;
    long fd = shell_open(first_path);
    if (fd < 0) { shell_error(); return; }
    /* Reuse the unused destination path as one page of binary-safe data.
     * shell_write drains short writes before the next read. */
    long n;
    while ((n = shell_read_file(fd, second_path, PATH_BYTES)) > 0) {
        if (n > PATH_BYTES) break;
        shell_write(second_path, n);
    }
    shell_close(fd);
    if (n) shell_error();
    else print("\n");
}

void shell_readlink(char *args)
{
    if (!file_single_path(args)) return;
    LinkResult link = shell_read_symlink(first_path, second_path, PATH_BYTES);
    /* 70.12 counts the terminating NUL even if the target was truncated. */
    if (link.status || !link.count || link.count > PATH_BYTES || second_path[link.count-1]) {
        shell_error();
        return;
    }
    shell_write(second_path, link.count - 1);
    print("\n");
}

void shell_ln(char *args)
{
    Arguments target = shell_argument(args);
    int symbolic = target.word && equal(target.word, "-s");
    if (symbolic) target = shell_argument(target.rest);
    char *link = file_last_arg(target.rest);
    if (!target.word || !*target.word || !link) { shell_usage(); return; }
    if (symbolic) {
        /* The target is relative to the link's parent when dereferenced.
         * It need not exist yet. Store its spelling verbatim. */
        if (!path_fits(target.word) || !shell_path(first_path, link, current_path)) {
            shell_usage();
            return;
        }
        file_apply(FILE_SYMLINK, target.word);
    } else {
        if (!shell_path(first_path, target.word, current_path) ||
            !shell_path(second_path, link, current_path)) {
            shell_usage();
            return;
        }
        file_apply(FILE_HARDLINK, second_path);
    }
}

void shell_rm(char *args)
{
    Arguments a = shell_argument(args);
    int recursive = a.word && equal(a.word, "-r");
    if (recursive) a = shell_argument(a.rest);
    if (*a.rest || !file_entry(a.word)) { shell_usage(); return; }
    file_apply(recursive ? FILE_REMOVE_TREE : FILE_UNLINK, 0);
}

/* Shell CP/MV replace writable files. Classic CMD passes its create-only
 * CP/RN operations through the same destination handling. */
void shell_transfer(long op, char *args)
{
    Arguments source = shell_argument(args);
    char *dest = file_last_arg(source.rest);
    if (!shell_path(first_path, source.word, current_path)) { shell_usage(); return; }
    char *end = shell_path(second_path, dest, current_path);
    if (!end) { shell_usage(); return; }
    long status = shell_stat(second_path, file_info);
    if (status && status != FILE_MISSING) { shell_error(); return; }
    if (!status && (file_info[8] & FILE_DIRECTORY)) {
        const char *name = first_path;
        for (const char *p = first_path; *p; ++p)
            if (*p == '/') name = p + 1;
        unsigned slash = end[-1] != '/';
        if (!*name || length(name) + slash >= PATH_BYTES - (end - second_path)) {
            shell_error();
            return;
        }
        if (slash) *end++ = '/';
        copy(end, name);
    }
    file_apply(op, second_path);
}

static int file_ensure_directory(void)
{
    long status = shell_stat(first_path, file_info);
    if (status == FILE_MISSING) {
        status = shell_mutate(FILE_MKDIR, first_path, 0, 0);
        if (!status) return 1;
        /* Another process may have created this component after STAT. */
        if (status == FILE_EXISTS) status = shell_stat(first_path, file_info);
    }
    return !status && (file_info[8] & FILE_DIRECTORY);
}

void shell_mkdir(char *args)
{
    char *word = file_last_arg(args);
    if (!word) { shell_usage(); return; }
    for (char *p = word; *p; ++p)
        if (*p == '\\') *p = '/';
    if (!shell_path(first_path, word, current_path)) { shell_usage(); return; }
    char *p = first_path + (first_path[1] == ':' ? 3 : 1);
    while (*p) {
        while (*p && *p != '/') ++p;
        char separator = *p;
        *p = 0;
        int ok = file_ensure_directory();
        *p = separator;
        if (!ok) { shell_error(); return; }
        if (!separator) break;
        ++p;
    }
}

void shell_touch(char *args)
{
    if (!file_entry(file_last_arg(args))) { shell_usage(); return; }
    long date = shell_file_clock(FILE_DATE);
    if (date < 0 || (date >> 16) < 1980 || (date >> 16) > 2107) { shell_error(); return; }
    long time = shell_file_clock(FILE_TIME);
    if (time < 0) { shell_error(); return; }
    /* Binary clock fields to FAT: year offset/month/day in the high
     * word, hour/minute/two-second ticks in the low word. */
    unsigned day = ((date >> 16) - 1980) << 9 | ((date >> 8) & 255) << 5 | (date & 255);
    unsigned ticks = (time >> 16) << 11 | ((time >> 8) & 255) << 5 | (time & 255) >> 1;
    file_apply(FILE_TOUCH, (const void *)(unsigned long)(day << 16 | ticks));
}

void shell_rmdir(char *args)
{
    if (!file_entry(file_last_arg(args))) { shell_usage(); return; }
    file_apply(FILE_RMDIR, 0);
}

void shell_ren(char *args)
{
    Arguments source = shell_argument(args);
    char *name = file_last_arg(source.rest);
    if (!file_entry(source.word) || !name || equal(name, ".") || equal(name, "..")) {
        shell_usage();
        return;
    }
    /* 70.10 binds a bare name to the source parent on its own volume. */
    for (const char *p = name; *p; ++p)
        if (*p == '/' || *p == '\\' || *p == ':') { shell_usage(); return; }
    file_apply(FILE_RENAME, name);
}
