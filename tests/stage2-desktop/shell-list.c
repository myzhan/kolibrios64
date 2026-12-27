/* Compile with -O2 -ffunction-sections -fdata-sections and -Wl,-dead_strip
 * (Darwin) or -Wl,--gc-sections (ELF) to omit unrelated Shell entry points. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../user/shell/shell.c"

char current_path[4096] = "/parent/sub", first_path[4096];
static char output[600000], opened[4096];
static unsigned opens, closes, reads, bytes_out, errors, bad_args, grows;
static unsigned entries, pos, max_batch, fail_grow;
static long eof;
static void *block;
enum Source { NAMES, DIGITS, WIDE, INVALID };
static enum Source source;

static void reset(enum Source mode, unsigned count)
{
    assert(!block);
    opens = closes = reads = bytes_out = errors = bad_args = grows = 0;
    pos = fail_grow = 0;
    output[0] = opened[0] = 0;
    entries = count;
    source = mode;
    max_batch = 16;
    eof = 0;
}

long shell_open(const char *path)
{
    ++opens;
    strcpy(opened, path);
    return !strcmp(path, "/missing") ? -1 : 42;
}

void shell_close(long fd) { assert(fd == 42); ++closes; }
void shell_usage(void) { ++bad_args; }
void shell_error(void) { ++errors; }

long shell_list_resize(void *base, unsigned long size)
{
    assert(base == block);
    if (!size) {
        assert(base);
        free(base);
        block = NULL;
        return 0;
    }
    if (++grows == fail_grow) return -1;
    block = realloc(base, size);
    assert(block);
    return (long)block;
}

void shell_write(const char *text, unsigned count)
{
    assert(count && count <= 1024 && bytes_out + count < sizeof(output));
    memcpy(output + bytes_out, text, count);
    bytes_out += count;
    output[bytes_out] = 0;
}

long shell_readdir(long fd, void *out, unsigned long size)
{
    assert(fd == 42 && size == 16 * 1024);
    ++reads;
    if (pos == entries) return eof;
    unsigned n = 0;
    for (; n < max_batch && pos < entries; ++n, ++pos) {
        char *record = (char *)out + n * 1024;
        char *name = record + 32;
        memset(record, 0, 1024);
        if (source == DIGITS) snprintf(name, 16, "%05u", pos);
        else if (source == INVALID) memset(name, 'x', 1016 - 32);
        else if (source == WIDE && pos == 1) {
            record[0] = 0x10;
            memset(name, 'w', 1016 - 32 - 1);
        } else if (!pos) memcpy(record + 16, "A       TXT", 11);
        else if (pos == 1) strcpy(name, "BETA.TXT");
        else if (pos == 2) { record[0] = 0x10; strcpy(name, "Папка"); }
        else { record[0] = 8; memcpy(record + 16, "VOL        ", 11); }
    }
    return n * 1024;
}

static void many(unsigned fail)
{
    reset(DIGITS, 70000);
    fail_grow = fail;
    shell_list_path("/from-cmd", 0);
    assert(!strcmp(opened, "/from-cmd") && opens == 1 && closes == 1 && !errors);
    assert(!block && reads == 1 + (entries + 15) / 16);
    assert(grows == (fail ? fail : 8));
    const char *p = output;
    for (unsigned i = 0; i < entries; ++i) {
        char expected[16];
        int n = snprintf(expected, sizeof(expected), "%05u%s", i,
                         fail || i % 10 == 9 ? "\n" : "  ");
        assert(!strncmp(p, expected, n));
        p += n;
    }
    assert(!*p);
}

int main(void)
{
    reset(NAMES, 4);
    max_batch = 2;
    shell_list((char[]){"  "});
    assert(!strcmp(opened, current_path) && opens == 1 && closes == 1 && reads == 3);
    assert(!strcmp(output, "A.TXT     BETA.TXT  \033[0;36mПапка/\033[0m    \033[0;36mVOL/\033[0m\n"));
    reset(NAMES, 4);
    shell_list((char[]){" -1\t\"../my dir\" "});
    assert(!strcmp(opened, "/parent/my dir") && !grows && !errors);
    assert(!strcmp(output, "A.TXT\nBETA.TXT\nПапка/\nVOL/\n"));
    reset(NAMES, 0);
    shell_list((char[]){"-1"});
    assert(!strcmp(opened, current_path) && !bytes_out && !errors && closes == 1);
    reset(NAMES, 0);
    shell_list((char[]){"-1more"});
    assert(!strcmp(opened, "/parent/sub/-1more") && !bad_args);
    reset(NAMES, 0);
    shell_list((char[]){"-1 \"missing"});
    shell_list((char[]){"\"\""});
    shell_list((char[]){"a b"});
    assert(bad_args == 3 && !opens);
    shell_list((char[]){"/missing"});
    assert(opens == 1 && !closes && errors == 1);
    reset(WIDE, 3);
    shell_list_path("/", 0);
    assert(!strncmp(output, "A.TXT\n", 6) && strspn(output + 6, "w") == 983);
    assert(!strcmp(output + 6 + 983, "/\nПапка/\n"));
    reset(INVALID, 1);
    shell_list_path("/", 0);
    assert(!bytes_out && closes == 1 && errors == 1);
    for (long status = -1; status <= 1; status += 2) {
        reset(NAMES, 1);
        eof = status;
        shell_list_path("/", 0);
        assert(errors == 1 && closes == 1 && !block && !strcmp(output, "A.TXT\n"));
    }
    many(0);
    many(2);
    puts("Shell ls: UTF-8, aliases, errors, 70000 entries and memory fallback passed");
}
