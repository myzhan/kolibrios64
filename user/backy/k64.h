/* Backy 2020.05.27, native bindings for the i386 Backy_lib.h interface.
 * Build with tcc @/kolibrios/develop/tcc/build/backy.rsp -o /backy
 * or use -include user/backy/k64.h user/backy/upstream/Backy.c. */
#include <conio.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ksys.h>

static unsigned getTime(void) { return _ksys_get_time().val; }
static unsigned getDate(void) { return _ksys_get_date().val; }

/* The source calls itoab only on one packed BCD byte, in base 16.
 * Preserve the high bit of the year even when char is signed. */
static void itoab(unsigned char b, char *dest, int base) {
    snprintf(dest, 3, "%x", (unsigned)b);
}

static char *openFile(int *length, const char *path) {
    ksys_ufile_t file = _ksys_load_file(path);
    if (file.size > INT_MAX) {
        _ksys_free(file.data);
        return NULL;
    }
    *length = (int)file.size;
    return file.data;
}

static int saveFile(int length, char *buf, unsigned encoding, const char *path) {
    /* Original 80.2 with an explicit path selector. _ksys70 would assume
     * CP866 for an untagged path, but 80.2 selector zero and 68.27 use
     * native UTF-8 on K64. Keep create + write in one kernel operation. */
    long rewrite = 36 | ((long)encoding << 33); /* MUTATE_REWRITE_FILE */
    k64_file_reply r = k64_file_transfer(11, rewrite, (long)path, (long)buf, length, 0, 0);
    _ksys_free(buf);
    if (r.result) return k64_file_error(r.result, 2);
    return r.count == (unsigned)length ? 0 : 8;
}

static int checkStateOnSave(int status) {
    /* The original header falls off the end on success. */
    static const char *messages[] = {
        NULL, NULL, "The function isn't supported for the given file system!",
        "Unknown file system!", NULL, "File isn't found!", "End of a file, EOF!",
        "Pointer is outside of application memory!", "Disk is full!",
        "File system error!", "Access denied!", "Device error!",
        "File system requires more memory!"
    };
    if (status) con_printf("\n%s\n", (unsigned)status < 13 && messages[status]
                           ? messages[status] : "File system error!");
    return status;
}

/* The original uses strncpy for two exact-length slices, relying on BSS
 * for a trailing zero. A shorter -o path can leave old directory bytes
 * after .bak. Both destinations have room for the terminator (see main). */
static void backy_slice(char *dest, const char *src, size_t len) {
    memcpy(dest, src, len);
    dest[len] = 0;
}

int backy_main(int, char **);
extern char path_in[4096], path_out[4096];

int main(int argc, char **argv) {
    if (argc == 1) return backy_main(argc, argv);
    /* Guard the old fixed arrays and backward slash searches. The source
     * accepts relative names starting strictly inside the ranges below. */
    if (argc != 2 && (argc != 4 || strcmp(argv[2], "-o") || !*argv[3])) goto usage;
    const char *input = argv[1];
    const char *slash = strrchr(input, '/');
    const char *name = slash ? slash + 1 : input;
    size_t prefix = 0;
    if (*input != '/') {
        char c = *input;
        const char *last = strrchr(argv[0], '/');
        if (!last || !((c > '0' && c < '9') || (c > 'A' && c < 'Z') ||
                       (c > 'a' && c < 'z'))) goto usage;
        prefix = last + 1 - argv[0];
    }
    size_t out = argc == 4 ? strlen(argv[3]) : prefix ? prefix : name - input;
    if (!*name || prefix + strlen(input) >= sizeof path_in ||
        out + 1 + strlen(name) + 24 >= sizeof path_out) goto usage;
    if (argc == 2 && slash == input) {
        /* path_out[y-1] needs a nonempty parent for a root-level file. */
        char *root[] = {argv[0], argv[1], "-o", "/", NULL};
        return backy_main(4, root);
    }
    return backy_main(argc, argv);
usage:
    backy_main(1, argv);
    return 1;
}

#define __Backy_lib_h__
#define time backy_time
#define strncpy backy_slice
#define main backy_main
