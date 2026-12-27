#ifndef K64_SETJMP_H
#define K64_SETJMP_H

/* The first nine words hold the AMD64 context. Retain the original
 * reserved signal fields for source compatibility with libc.obj. */
typedef unsigned long __jmp_buf[9];
typedef struct __jmp_buf_tag {
    __jmp_buf __jb;
    unsigned long __fl;
    unsigned long __ss[128 / sizeof(long)];
} jmp_buf[1];

#ifdef __clang__
int setjmp(jmp_buf) __attribute__((returns_twice));
void longjmp(jmp_buf,int) __attribute__((noreturn));
#else
int setjmp(jmp_buf);
void longjmp(jmp_buf,int);
#endif
#endif
