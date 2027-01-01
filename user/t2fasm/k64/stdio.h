#pragma once
// The original filter uses only stdin and stdout. The C runtime selects
// between the native console and file streams once, before conversion.
enum { stdin, stdout };
extern "C" {
    [[noreturn]] void t2_fail(const char *message);
    char *t2_read_line(char *out,int capacity);
    void t2_puts(const char *text);
    void t2_putc(int ch);
}
inline char *fgets(char *out,int capacity,int) { return t2_read_line(out,capacity); }
inline void fputs(const char *text,int) { t2_puts(text); }
inline void fputc(int ch,int) { t2_putc(ch); }
