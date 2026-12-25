#ifndef K64_CONIO_H
#define K64_CONIO_H
#include <kolibri.h>
#include <stdio.h>
#include <string.h>

/* Native attached console. The terminal owns the window and keyboard. */
typedef unsigned int dword;
typedef unsigned short word;
#define con_printf printf
static inline int con_init(void) { return k64_call(14,2,0,0,0)!=1; }
static inline int con_init_console_dll(void) { return con_init(); }
static inline void con_write_string(const char *s,dword n) {
    k64_write(s,n);
}
static inline void con_write_asciiz(const char *s) { k64_write(s,strlen(s)); }
static inline void con_set_title(const char *s) {
    char command[68];
    size_t n=strnlen(s,64);
    if(n>63) return;
    for(size_t i=0;i<n;i++) if((unsigned char)s[i]<32 || s[i]==127) return;
    memcpy(command,"\033]2;",4);
    memcpy(command+4,s,n);
    command[4+n]=7;
    k64_write(command,5+n);
}
static inline void con_cls(void) { putchar(12); }
static inline int con_getch(void) {
    int c=getchar();
    return c==EOF ? 0 : c=='\n' ? 13 : c;
}
static inline char *con_gets(char *dst,int n) {
    if(!dst || n<=0) return NULL;
    int used=0;
    while(used<n-1) {
        int c=getchar();
        if(c==EOF) return NULL;
        if(c==8) {
            if(used) { used--; putchar(8); }
            continue;
        }
        if(c==13) c='\n';
        dst[used++]=c;
        putchar(c);
        if(c=='\n') break;
    }
    dst[used]=0;
    return dst;
}
#endif
