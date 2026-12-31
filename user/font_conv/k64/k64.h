/* SPDX-License-Identifier: GPL-3.0-only
 * The original reads one character at a time and emits one byte per row.
 * Buffer each redirected file by the page. If allocation fails, K64's
 * unbuffered stream still works. Keep mode and newline handling intact. */
#include <stdio.h>
static inline FILE *fontconv_freopen(const char *path, const char *mode, FILE *stream) {
    FILE *file = freopen(path, mode, stream);
    if (file) setvbuf(file, NULL, _IOFBF, 4096);
    return file;
}
#define freopen fontconv_freopen
