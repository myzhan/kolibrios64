#ifndef K64_SHELL_API_H
#define K64_SHELL_API_H
#include <conio.h>

/* Public libshell calls over the native foreground console channel. */
unsigned shell_get_pid(void);
int shell_ping(void);
void shell_cls(void);
void shell_putc(char c);
size_t shell_write_string(const char *s,size_t len);
size_t shell_puts(const char *s);
int shell_printf(const char *format,...);
int shell_getc(void);
char *shell_gets(char *str,int n);
void shell_exit(void);
#endif
