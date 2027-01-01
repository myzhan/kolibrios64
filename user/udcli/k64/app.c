// Native ABI and the small subset of stdio used by udcli and udis86 1.7.
// Compile the upstream frontend and both translators in one C translation unit.
#include <stddef.h>
#include <stdint.h>
#include <stdarg.h>

#define __UD_STANDALONE__
#define assert(x) ((void)0)
#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1
#define EOF (-1)
typedef struct { size_t pos, end; int eof; } FILE;
static FILE file_input, console_input, output;
#define stdin (&console_input)

extern long load_bounded(const char *, void *, size_t);
extern long save_output(const char *, const char *, size_t);
extern void print_output(const char *, size_t);
extern long read_console(void *, size_t);
extern int console_attached(void);
extern void set_title(const char *, size_t);

void *memset(void *buf, int value, size_t size) {
    unsigned char *p = buf;
    while (size--) *p++ = value;
    return buf;
}

static size_t strlen(const char *s) {
    size_t i = 0;
    while (s[i]) ++i;
    return i;
}

static int strcmp(const char *a, const char *b) {
    while (*a && *a == *b) { ++a; ++b; }
    return (unsigned char)*a - (unsigned char)*b;
}

static const char digits[] = "0123456789abcdef";
static void hex_byte(char *p, uint8_t v) {
    p[0] = digits[v >> 4];
    p[1] = digits[v & 15];
    p[2] = 0;
}

// Width, alignment and zero padding are used by the upstream console
// layout. All format strings are program constants, never input data.
static unsigned render(size_t cap, char *p, const char *fmt, va_list ap) {
    if (!cap) return 0;
    unsigned n = 0;
    while (*fmt && n + 1 < cap) {
        if (*fmt != '%') { p[n++] = *fmt++; continue; }
        ++fmt;
        if (*fmt == '%') { ++fmt; p[n++] = '%'; continue; }
        int left = *fmt == '-';
        if (left) ++fmt;
        char fill = *fmt == '0' ? '0' : ' ';
        unsigned width = 0;
        while (*fmt >= '0' && *fmt <= '9') width = width * 10 + *fmt++ - '0';
        int wide = 0;
        while (*fmt == 'l') { wide = 1; ++fmt; }
        char kind = *fmt++;
        char tmp[24];
        const char *s;
        unsigned len;
        if (kind == 's') {
            s = va_arg(ap, const char *);
            len = strlen(s);
        } else {
            uint64_t v = wide ? va_arg(ap, uint64_t) : va_arg(ap, unsigned);
            unsigned base = kind == 'x' ? 16 : 10;
            len = 0;
            do { tmp[sizeof tmp - ++len] = digits[v % base]; v /= base; } while (v);
            s = tmp + sizeof tmp - len;
        }
        unsigned spaces = width > len ? width - len : 0;
        if (!left) for (unsigned i=0; i<spaces && n+1<cap; ++i) p[n++] = fill;
        for (unsigned i=0; i<len && n+1<cap; ++i) p[n++] = s[i];
        if (left) for (unsigned i=0; i<spaces && n+1<cap; ++i) p[n++] = ' ';
    }
    p[n] = 0;
    return n;
}

#include "itab.c"
#include "input.c"
#include "decode.c"
#include "udis86.c"
#include "syn.c"
#include "syn-intel.c"
#define gen_operand att_operand
#define opr_cast att_cast
#include "syn-att.c"
#undef gen_operand
#undef opr_cast

static uint8_t input_bytes[768*1024];
static char listing[1024*1024], terminal[8192], scratch[8192];
static size_t pending;
static int input_error, output_error;

static void con_set_title(const char *s) {
    // A console child cannot change the title of its parent terminal.
    if (!console_attached()) set_title(s, strlen(s));
}

static void flush_terminal(void) {
    if (pending) print_output(terminal, pending);
    pending = 0;
}
static void printf(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    unsigned n = render(sizeof scratch, scratch, fmt, ap);
    va_end(ap);
    if (pending + n > sizeof terminal) flush_terminal();
    for (unsigned i=0; i<n; ++i) terminal[pending++] = scratch[i];
}

static void fprintf(FILE *file, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    unsigned n = render(sizeof scratch, scratch, fmt, ap);
    va_end(ap);
    if (n > sizeof listing - file->pos) { output_error = 1; return; }
    for (unsigned i=0; i<n; ++i) listing[file->pos++] = scratch[i];
}

// fopen("disasm.out", "w") precedes argument parsing in the original.
// Delay replacement until decoding has completed successfully.
static FILE *fopen(const char *name, const char *mode) {
    if (*mode == 'w') return &output;
    long n = load_bounded(name, input_bytes, sizeof input_bytes-1);
    if (n < 0) return NULL;
    file_input.end = n;
    return &file_input;
}
static int commit_listing(FILE *file) {
    if (input_error) return input_error;
    if (output_error) { printf("Listing exceeds 1 MiB. Use -c.\n"); return 3; }
    if (save_output("disasm.out",listing,file->pos) < 0) {
        printf("Cannot save disasm.out\n");
        return 2;
    }
    return 0;
}

static int fgetc(FILE *file) {
    if (file->pos == file->end) {
        if (file != stdin || file->eof) return EOF;
        flush_terminal();
        long n = read_console(input_bytes, 1024);
        if (n <= 0) {
            if (n < 0) { printf("Cannot read stdin.\n"); input_error = 2; }
            file->eof = 1;
            return EOF;
        }
        file->pos = 0;
        file->end = n;
    }
    return input_bytes[file->pos++];
}

static unsigned digit(int c) {
    if (c >= '0' && c <= '9') return c-'0';
    if ((c|32) >= 'a' && (c|32) <= 'f') return (c|32)-'a'+10;
    return 16;
}

static int invalid_option(const char *s) {
    printf("Invalid value given for %s.\n", s);
    return 1;
}
static int sscanf(const char *s, const char *fmt, uint64_t *value) {
    unsigned base = fmt[strlen(fmt)-1] == 'x' ? 16 : 10;
    if (s[0] == '0' && (s[1]|32) == 'x') { base = 16; s += 2; }
    if (!*s) return 0;
    *value = 0;
    while (*s) {
        unsigned d = digit(*s++);
        if (d >= base || *value > (UINT64_MAX-d)/base) return 0;
        *value = *value*base+d;
    }
    return 1;
}

static int space(int c) { return c == ' ' || (c >= 9 && c <= 13); }

// fscanf("%x") for the upstream hook. Consume an entire token, even if
// it spans console reads. Out-of-range bytes remain hard errors on K64.
static int fscanf(FILE *file, const char *fmt, unsigned *out) {
    (void)fmt;
    int c;
    do { c = fgetc(file); } while (space(c));
    if (c == EOF) return EOF;
    unsigned v = 0;
    int have_digit = 0;
    if (c == '0') {
        c = fgetc(file);
        if ((c|32) == 'x') c = fgetc(file);
        else have_digit = 1;
    }
    while (c != EOF && !space(c)) {
        unsigned d = digit(c);
        if (d >= 16 || v > 15) return 0;
        v = v*16 + d;
        have_digit = 1;
        c = fgetc(file);
    }
    *out = v;
    return have_digit;
}

// Preserve full-file validation even when -c selects only a short prefix.
static int validate_hex(FILE *file) {
    unsigned byte;
    int result;
    do { result = fscanf(file, "%x", &byte); } while (result == 1);
    file->pos = 0;
    if (result == EOF) return 1;
    printf("Error: Invalid input, should be in hexadecimal form (8-bit).\n");
    return 0;
}

#define main udcli_original_main
#include "upstream/udcli.c"
#undef main

static char args[4096], *argv[2050];
int udcli_main(const char *cmd) {
    size_t len = cmd ? strlen(cmd) : 0;
    if (len >= sizeof args) return 1;
    for (size_t i=0; i<len; ++i) args[i] = cmd[i];
    args[len] = 0;
    int argc = 1;
    argv[0] = "udcli";
    char *p = args;
    for (;;) {
        while (space(*p)) ++p;
        if (!*p) break;
        int quoted = *p == '"';
        if (quoted) ++p;
        argv[argc++] = p;
        while (*p && (quoted ? *p != '"' : !space(*p))) ++p;
        if (quoted && !*p) { printf("Unclosed quote.\n"); flush_terminal(); return 1; }
        if (*p) *p++ = 0;
    }
    argv[argc] = NULL;
    int status = udcli_original_main(argc, argv);
    flush_terminal();
    return status;
}
