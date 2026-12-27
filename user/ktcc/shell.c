/* Port of ktcc/lib/libshell to the native foreground console channel. */
#include <shell_api.h>

extern unsigned k64_terminal_pid(void);
unsigned shell_get_pid(void) { return k64_terminal_pid(); }
int shell_ping(void) { return k64_call(14,2,0,0,0)==1; }
void shell_cls(void) { con_cls(); }
void shell_putc(char c) { putchar(c); }
size_t shell_write_string(const char *s,size_t len) {
    return fwrite(s,1,len,stdout);
}
size_t shell_puts(const char *s) {
    return shell_write_string(s,strlen(s));
}
int shell_printf(const char *format,...) {
    va_list ap;
    va_start(ap,format);
    int val=vprintf(format,ap);
    va_end(ap);
    return val;
}
int shell_getc(void) { return getchar(); }
char *shell_gets(char *str,int n) {
    if(!str || n<=0) return NULL;
    int used=0;
    for(;;) {
        int c=getchar();
        if(c==EOF) {
            if(!used) return NULL;
            break;
        }
        if(c=='\n' || c=='\r') { putchar('\n'); break; }
        if(c==8) {
            if(used) { used--; putchar(8); }
        } else if(used<n-1) {
            str[used++]=c;
            putchar(c);
        }
    }
    str[used]=0;
    return str;
}
/* The kernel releases the foreground channel on process exit. */
void shell_exit(void) { fflush(stdout); }
