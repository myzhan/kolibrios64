/* Link like shell-list.c. The real Shell parser and path resolver call
 * simulated filesystem services, including short reads and mkdir races. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../../user/shell/shell.c"

char current_path[4096] = "/cwd", first_path[4096], second_path[4096];
unsigned char file_info[64];
static int errors, bad_args, calls, op, closed, reads, read_error, link_error;
static char source[4096], target[4096], output[8192], inherited[4096];
static unsigned bytes, timestamp;
static long date = 2107L << 16 | 12 << 8 | 31;

void shell_usage(void) { ++bad_args; }
void shell_error(void) { ++errors; }
long shell_stat(const char *path, void *info)
{
    unsigned char *result = info;
    if (!strcmp(path, "/denied")) return -5;
    int plain = !strcmp(path, "/plain");
    if (!plain && strcmp(path, "/dst") && strcmp(path, "/cwd") && strcmp(path, "1:/") &&
        strcmp(path, "/cwd/d") && strlen(path) < 4090 &&
        (strcmp(path, "1:/race") || !calls)) return -3;
    memset(result, 0, sizeof file_info);
    result[8] = plain ? 0 : 16;
    return 0;
}

long shell_set_cwd(const char *path)
{
    if (!strcmp(path, "k:/")) { strcpy(inherited, "0:/system"); return 0; }
    if (!strcmp(path, "/kolibrios")) { strcpy(inherited, "1:/apps"); return 0; }
    if (shell_stat(path, file_info) || !(file_info[8] & 16)) return -1;
    strcpy(inherited, path);
    return 0;
}

long shell_get_cwd(char *path, unsigned long capacity)
{
    assert(capacity == 4096);
    if (!*inherited) return -1;
    strcpy(path, inherited);
    return strlen(path) + 1;
}

long shell_mutate(long operation, const char *path, const void *arg, unsigned long size)
{
    assert(!size);
    ++calls;
    op = operation;
    strcpy(source, path);
    if (op == 16) timestamp = (unsigned long)arg;
    else if (arg) strcpy(target, arg);
    return !strcmp(path, "1:/race") ? -4 : 0;
}

long shell_file_clock(long operation)
{
    assert(operation == 0 || operation == 3);
    return operation == 0 ? date : 23 << 16 | 59 << 8 | 57;
}

void shell_write(const char *text, unsigned n)
{
    assert(bytes + n < sizeof(output));
    memcpy(output + bytes, text, n);
    bytes += n;
}

long shell_open(const char *path)
{
    assert(!strcmp(path, "/cwd/bytes"));
    return 7;
}

void shell_close(long fd) { assert(fd == 7); ++closed; }

long shell_read_file(long fd, void *out, long size)
{
    assert(fd == 7 && size == 4096);
    if (!reads++) { memset(out, 'a', size); return size; }
    if (reads == 2) { memcpy(out, "b\0c", 3); return 3; }
    return read_error ? -7 : 0;
}

LinkResult shell_read_symlink(const char *path, char *out, unsigned long capacity)
{
    assert(!strcmp(path, "/cwd/link") && capacity == 4096);
    strcpy(out, "../out");
    return (LinkResult){0, link_error ? capacity + 1 : 7};
}

int main(void)
{
    shell_initial_directory();
    assert(!strcmp(current_path, "/"));
    /* Program lookup uses private stat storage. Leave the file commands' buffer intact. */
    file_info[8] = 0x55;
    assert(shell_find_program("/plain", 0));
    assert(!shell_find_program("/dst", 0));
    assert(!shell_find_program("/denied", 0));
    assert(file_info[8] == 0x55);
    shell_cd((char[]){"/k"});
    assert(!strcmp(current_path, "k:/") && !strcmp(inherited, "0:/system"));
    shell_cd((char[]){"/kolibrios"});
    assert(!strcmp(current_path, "/kolibrios"));
    shell_initial_directory();
    assert(!strcmp(current_path, "1:/apps"));
    strcpy(inherited, "/cwd");
    shell_initial_directory();
    shell_cd((char[]){"d"});
    assert(!strcmp(current_path, "/cwd/d") && !strcmp(inherited, current_path));
    shell_cd((char[]){"/plain"});
    assert(errors == 1 && !strcmp(current_path, "/cwd/d") && !strcmp(inherited, current_path));
    shell_cd((char[]){".."});
    assert(!strcmp(current_path, "/cwd") && !strcmp(inherited, current_path));
    shell_cat((char[]){"bytes"});
    assert(closed == 1 && bytes == 4100 && output[4095] == 'a');
    assert(!memcmp(output + 4096, "b\0c\n", 4));
    read_error = 1;
    shell_cat((char[]){"bytes"});
    assert(closed == 2 && errors == 2 && bytes == 4100);
    bytes = 0;
    shell_readlink((char[]){"link"});
    assert(bytes == 7 && !memcmp(output, "../out\n", 7));
    link_error = 1;
    shell_readlink((char[]){"link"});
    assert(errors == 3 && bytes == 7);

    shell_mkdir((char[]){"1:/race\\child/new"});
    assert(op == 1 && calls == 3 && !strcmp(source, "1:/race/child/new"));
    shell_mkdir((char[]){"/plain/dir"});
    assert(errors == 4 && calls == 3 && !strcmp(first_path, "/plain/dir"));
    shell_touch((char[]){"\"file name\""});
    assert(op == 16 && !strcmp(source, "/cwd/file name"));
    assert(timestamp == (0xff9f0000U | 23 << 11 | 59 << 5 | 28));
    date += 1 << 16;
    shell_touch((char[]){"outside"});
    assert(errors == 5 && calls == 4);

    shell_ln((char[]){"-s \"../missing target\" link"});
    assert(op == 20 && !strcmp(source, "/cwd/link") && !strcmp(target, "../missing target"));
    shell_ln((char[]){"../file link"});
    assert(op == 21 && !strcmp(source, "/file") && !strcmp(target, "/cwd/link"));
    shell_ren((char[]){"1:/a/old \"new name\""});
    assert(op == 37 && !strcmp(source, "1:/a/old") && !strcmp(target, "new name"));
    shell_rmdir((char[]){"empty/"});
    assert(op == 15 && !strcmp(source, "/cwd/empty"));
    shell_rm((char[]){"single"});
    assert(op == 2 && !strcmp(source, "/cwd/single"));
    shell_rm((char[]){"-r old"});
    assert(op == 10 && !strcmp(source, "/cwd/old"));

    for (int i = 0; i < 4; ++i) {
        int requested = i < 2 ? i + 3 : i + 20;
        shell_transfer(requested, (char[]){"\"Журнал 1.txt\" /dst/"});
        assert(op == requested && !strcmp(source, "/cwd/Журнал 1.txt"));
        assert(!strcmp(target, "/dst/Журнал 1.txt"));
    }
    shell_transfer(22, (char[]){"a 1:/"});
    assert(!strcmp(target, "1:/a"));
    shell_transfer(23, (char[]){"a new"});
    assert(!strcmp(target, "/cwd/new"));

    char boundary[4100] = "a /";
    memset(boundary + 3, 'z', 4093);
    boundary[4095] = 0;
    shell_transfer(22, boundary);
    assert(strlen(target) == 4095 && !strcmp(target + 4093, "/a"));
    int saved = calls;
    boundary[1] = ' ';
    boundary[4095] = 'z';
    shell_transfer(22, boundary);
    shell_transfer(23, (char[]){"a /denied"});
    assert(errors == 7 && calls == saved);
    shell_transfer(23, (char[]){"a /dst extra"});
    shell_rm((char[]){"a extra"});
    shell_rm((char[]){"-r d/.//"});
    shell_rm((char[]){"-r d/../"});
    shell_rmdir((char[]){"1:/"});
    shell_ln((char[]){"-s \"\" link"});
    shell_ren((char[]){"x ../bad"});
    shell_ren((char[]){"x \"open"});
    assert(bad_args == 8 && calls == saved);
    puts("Shell file commands: transfers, links, timestamps, binary reads and invalid paths passed");
}
