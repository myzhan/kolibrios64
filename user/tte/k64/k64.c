/* SPDX-License-Identifier: GPL-3.0-or-later
 * Native console bindings for Daniel Morales' TTE 0.0.5, KolibriOS port
 * by Siemargl and maxcodehack. The original TCC_BUILD files are unchanged. */
#include <conio.h>
#include <stdlib.h>
#include <sys/ksys.h>

/* notify.c contains a single 32-bit interrupt for syscall 70.7. Use its
 * original path and arguments, passing the full pointers to the SDK. */
#define asm val = (int)_ksys_exec(file_op.app_name, file_op.args);
#define volatile(...)
#include "notify.c"
#undef volatile
#undef asm

/* The editor uses Kolibri console's zero-based x;y cursor address.
 * Terminal consumes ANSI one-based row;column positions. */
static int tte_format(char *s, size_t size, const char *format, ...) {
    va_list args;
    va_start(args, format);
    int len;
    if (!strcmp(format, "\033[%d;%dH")) {
        int x = va_arg(args, int);
        int y = va_arg(args, int);
        len = snprintf(s, size, format, y+1, x+1);
    } else len = vsnprintf(s, size, format, args);
    va_end(args);
    return len;
}

/* editorCopy is the sole strcpy in tte.c. Keep the editor's own paste
 * buffer and also supply Terminal, which handles Ctrl+V itself. */
static char *copy_line(char *dest, const char *src) {
    strcpy(dest, src);
    k64_call(13, 131, (long)dest, strlen(dest)+1, KSYS_CLIP_UTF8);
    return dest;
}

/* editorSave tests the byte count but not fclose. Report buffered write
 * errors before it clears the dirty flag. */
static size_t write_rows(const void *p, size_t width, size_t n, FILE *f) {
    size_t written = fwrite(p, width, n, f);
    if (written == n && fflush(f)) return (size_t)-1;
    return written;
}

#define con_init_console_dll_param con_init_opt
#define snprintf tte_format
#define strcpy copy_line
#define fwrite write_rows
#define main tte_main
#include "tte.c"
#undef main
#undef fwrite
#undef strcpy
#undef snprintf
#undef con_init_console_dll_param

int main(int argc, char **argv) {
    /* Like the original console DLL, supply a window when launched by the
     * desktop. Reuse an attached console when started in Terminal or Shell. */
    if (k64_call(14, 2, 0, 0, 0) != 1) {
        if (handleArgs(argc, argv) < 0) return 0;
        char request[4096];
        const char *format = argc > 1 ? "--exec \"%s\" \"%s\"" : "--exec \"%s\"";
        int n = snprintf(request, sizeof(request), format, argv[0], argv[1]);
        if (n < 0 || (size_t)n >= sizeof(request)) return 1;
        return _ksys_exec("/SYS/TERMINAL", request) < 0;
    }
    /* Match CONSOLE_TEXT_COLUMNS and Terminal's DISPLAY_ROWS. */
    con_def_wnd_width = 74;
    con_def_wnd_height = 17;
    if (argc > 1) {
        /* Upstream lowercases the filename and appends its title directly
         * to argv[1]. That argument has no spare space in the K64 ABI. */
        char *path = malloc(strlen(argv[1]) + sizeof(" - TinyTextEditor"));
        if (!path) return 1;
        argv[1] = strcpy(path, argv[1]);
    }
    return tte_main(argc, argv);
}
