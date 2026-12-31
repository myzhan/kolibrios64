/* SPDX-License-Identifier: MIT
 * Bridge the original Expat examples' stdin interface to a K64 console
 * or an optional XML file. Leave the parser and its callbacks untouched. */
#undef main
#undef fread
#undef feof
#undef ferror
#include <kolibri.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

extern int expat_example(int, char **);
static int console, ended, failed;

size_t expat_read(void *data, size_t size, size_t count, FILE *file) {
    if (!console || file != stdin || size != 1)
        return fread(data, size, count, file);
    /* Both examples ask for bytes. elements.c treats any short read as
     * EOF, so accumulate fragments until the request is full or Ctrl+D
     * ends the text stream. The next foreground program keeps typeahead. */
    size_t used = 0;
    while (used < count && !ended && !failed) {
        long n = k64_call(14, 9, (long)((char *)data+used), count-used, 0);
        if (n < 0) failed = 1;
        else if (!n) ended = 1;
        else used += n;
    }
    return used;
}

int expat_eof(FILE *file) {
    return console && file == stdin ? ended : feof(file);
}

int expat_error(FILE *file) {
    return console && file == stdin ? failed : ferror(file);
}

int main(int argc, char **argv) {
    if (argc > 2) {
        fprintf(stderr, "Usage: %s [file.xml|-]\n", argv[0]);
        return 2;
    }
    if (argc == 2 && strcmp(argv[1], "-")) {
        /* Binary mode preserves the encoding declaration, BOM and every
         * byte of UTF-16, including 0x04 in a code unit. */
        if (!freopen(argv[1], "rb", stdin)) {
            fprintf(stderr, "Cannot open %s\n", argv[1]);
            return 2;
        }
    } else console = isatty(0);
    int result = expat_example(argc, argv);
    if (failed) {
        fprintf(stderr, "Read error\n");
        return 1;
    }
    return result;
}
