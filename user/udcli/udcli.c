// Native frontend for KolibriOS contrib/other/udcli, udis86 1.7.
// libudis86 Copyright (c) 2002-2007 Vivek Mohan <vivek@sig9.com>.
#include <stddef.h>
#include <stdint.h>
#include <stdarg.h>
typedef void FILE;
#define __UD_STANDALONE__
#define assert(x) ((void)0)

void *memset(void *buf, int value, size_t size) {
    unsigned char *p = buf;
    while (size--) *p++ = value;
    return buf;
}

static const char digits[] = "0123456789abcdef";
static void hex_byte(char *p, uint8_t v) {
    p[0] = digits[v >> 4];
    p[1] = digits[v & 15];
    p[2] = 0;
}

// Formats used in syn-att.c and syn-intel.c. Leave room for a terminator.
static unsigned render(size_t cap, char *p, const char *fmt, va_list ap) {
    unsigned n = 0;
    while (*fmt && n + 1 < cap) {
        if (*fmt != '%') { p[n++] = *fmt++; continue; }
        fmt++;
        int wide = 0;
        while (*fmt == 'l') { wide = 1; fmt++; }
        char kind = *fmt++;
        if (kind == '%') p[n++] = '%';
        else if (kind == 's') {
            const char *s = va_arg(ap, const char *);
            while (*s && n + 1 < cap) p[n++] = *s++;
        } else {
            unsigned long value = wide ? va_arg(ap, unsigned long) : va_arg(ap, unsigned);
            unsigned base = kind == 'x' ? 16 : 10;
            char tmp[24];
            unsigned k = 0;
            do { tmp[k++] = digits[value % base]; value /= base; } while (value);
            while (k && n + 1 < cap) p[n++] = tmp[--k];
        }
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

extern long load_bounded(const char *, void *, size_t);
extern long save_output(const char *, const char *, size_t);
extern void print_output(const char *, size_t);
static uint8_t input_bytes[768*1024];
static char listing[1024*1024], args[4096];

static int same(const char *a, const char *b) {
    while (*a && *a == *b) { a++; b++; }
    return *a == *b;
}
static char *next_arg(char **cursor) {
    char *p = *cursor;
    while (*p == ' ' || *p == 9) p++;
    if (!*p) return NULL;
    int quoted = *p == '"';
    char *start = p + quoted;
    p = start;
    while (*p && (quoted ? *p != '"' : *p != ' ' && *p != 9)) p++;
    if (*p) *p++ = 0;
    *cursor = p;
    return start;
}
static int number(const char *s, unsigned base, uint64_t *v) {
    if (!s) return 0;
    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) { base = 16; s += 2; }
    if (!*s) return 0;
    *v = 0;
    while (*s) {
        unsigned c = *s++;
        unsigned d = c >= '0' && c <= '9' ? c-'0' :
                     (c|32) >= 'a' && (c|32) <= 'f' ? (c|32)-'a'+10 : 16;
        if (d >= base || *v > (UINT64_MAX-d)/base) return 0;
        *v = *v*base+d;
    }
    return 1;
}
#define message(s) print_output(s, sizeof(s)-1)
int udcli_main(const char *cmd) {
    unsigned mode = 32, vendor = UD_VENDOR_AMD;
    int att = 0, off = 1, hex = 1, text = 0;
    uint64_t pc = 0, skip = 0, count = UINT64_MAX;
    char *file = NULL, *p = args, *opt;
    for (unsigned i=0; cmd && cmd[i] && i<sizeof args-1; i++) args[i] = cmd[i];
    while ((opt = next_arg(&p))) {
        if (same(opt,"-16")) mode = 16;
        else if (same(opt,"-32")) mode = 32;
        else if (same(opt,"-64")) mode = 64;
        else if (same(opt,"-att")) att = 1;
        else if (same(opt,"-intel")) att = 0;
        else if (same(opt,"-noff")) off = 0;
        else if (same(opt,"-nohex")) hex = 0;
        else if (same(opt,"-x")) text = 1;
        else if (same(opt,"-o")) { if (!number(next_arg(&p),16,&pc)) goto bad; }
        else if (same(opt,"-s")) { if (!number(next_arg(&p),10,&skip)) goto bad; }
        else if (same(opt,"-c")) { if (!number(next_arg(&p),10,&count)) goto bad; }
        else if (same(opt,"-v")) {
            char *v = next_arg(&p);
            if (v && same(v,"intel")) vendor = UD_VENDOR_INTEL;
            else if (v && same(v,"amd")) vendor = UD_VENDOR_AMD;
            else goto bad;
        } else if (same(opt,"--version")) { message("udis86 1.7\n"); return 0; }
        else if (same(opt,"-h")) goto help;
        else if (*opt == '-' || file) goto bad;
        else file = opt;
    }
    if (!file) goto bad;
    long size = load_bounded(file,input_bytes,sizeof input_bytes-1);
    if (size < 0) { message("Cannot read input (limit 768 KiB).\n"); return 2; }
    if (text) {
        for (long i=0;i<size;i++) {
            if (!input_bytes[i] || input_bytes[i]=='"') goto bad;
            if (input_bytes[i]==10 || input_bytes[i]==13) input_bytes[i]=' ';
        }
        p = (char *)input_bytes;
        size = 0;
        while ((opt = next_arg(&p))) {
            uint64_t byte;
            if (!number(opt,16,&byte) || byte>255) goto bad;
            input_bytes[size++] = byte;
        }
    }
    if (skip > (uint64_t)size) goto bad;
    size -= skip;
    if (count < (uint64_t)size) size = count;
    ud_t u;
    ud_init(&u);
    ud_set_mode(&u,mode);
    ud_set_vendor(&u,vendor);
    ud_set_pc(&u,pc);
    ud_set_syntax(&u,att ? UD_SYN_ATT : UD_SYN_INTEL);
    ud_set_input_buffer(&u,input_bytes+skip,size);
    unsigned n = 0;
    while (ud_disassemble(&u)) {
        if (sizeof listing-n < 384) { message("Listing exceeds 1 MiB. Use -c.\n"); return 3; }
        if (off) {
            for (int i=60;i>=0;i-=4) listing[n++] = digits[(ud_insn_off(&u)>>i)&15];
            listing[n++] = ' ';
        }
        if (hex) {
            unsigned start = n;
            for (p=ud_insn_hex(&u);*p;p++) listing[n++] = *p;
            while (n-start<16) listing[n++] = ' ';
        }
        listing[n++] = ' ';
        for (p=ud_insn_asm(&u);*p;p++) listing[n++] = *p;
        listing[n++] = 10;
    }
    if (save_output("disasm.out",listing,n)<0) { message("Cannot save disasm.out\n"); return 2; }
    if (n) print_output(listing,n);
    return 0;
bad:
    message("Invalid arguments or input.\n");
    return 1;
help:
    message("udcli [-16|-32|-64] [-intel|-att] [-v intel|amd] [-x]\n"
            "      [-o hexpc] [-s skip] [-c count] [-noff] [-nohex] FILE\n");
    return 0;
}
