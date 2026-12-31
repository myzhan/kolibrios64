// SPDX-License-Identifier: GPL-3.0-or-later
// Freestanding subset for the fasm2 package. Guest KTCC compiles main.c
// directly and supplies its own startup, heap and C library.
#include "main.c"
#undef main
#undef malloc

void exit(int status) {
    SYS(0,status,0,0,0);
    for (;;) {}
}
void *malloc(size_t n) {
    long p=SYS(10,48,n,0,0).value;
    return p>0 ? (void *)p : NULL;
}
void *calloc(size_t count,size_t size) {
    // Native private blocks are zero-filled.
    if (size && count>(size_t)-1/size) return NULL;
    return malloc(count*size);
}
void free(void *p) { if (p) SYS(10,49,p,0,0); }
void *memcpy(void *dst,const void *src,size_t n) {
    for (size_t i=0;i<n;i++) ((char *)dst)[i]=((const char *)src)[i];
    return dst;
}
size_t strlen(const char *s) {
    size_t n=0;
    while (s[n]) n++;
    return n;
}
int strcmp(const char *a,const char *b) {
    while (*a && *a==*b) { a++; b++; }
    return (unsigned char)*a-(unsigned char)*b;
}
char *strcpy(char *d,const char *s) { return memcpy(d,s,strlen(s)+1); }
time_t time(time_t *out) {
    long now=SYS(13,3,0,0,0).value;
    if (out) *out=now;
    return now;
}
// The sole sprintf in writeErrorF formats "[%s] %s\n".
int sprintf(char *dst,const char *format,...) {
    __builtin_va_list args;
    __builtin_va_start(args,format);
    char *p=dst;
    while (*format) {
        if (format[0]=='%' && format[1]=='s') {
            const char *s=__builtin_va_arg(args,const char *);
            while (*s) *p++=*s++;
            format+=2;
        } else *p++=*format++;
    }
    *p=0;
    __builtin_va_end(args);
    return p-dst;
}

// Reuse KTCC's argument splitter and actual launch path. This standalone
// image has no stdio streams or atexit handlers.
static void __run_atexit(void) {}
static void __k64_close_streams(void) {}
#define k64_call km_scalar_call
#include "../ktcc/crtmain.c"
