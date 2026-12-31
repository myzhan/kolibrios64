/* Private compiler-host ABI. cc.h still describes the original i386 target. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#undef NULL
#define NULL 0
#define YES 1
#define NO 0
#define CR 13
#define LF 10
#define SPACE ' '
#define NEWLINE LF
#define BELL 7
#define inline scc_read_line
#define main scc_compile
#define int long

/* The old source passes expression levels by address before defining them. */
long level1(), level2(), level3(), level4(), level5(), level6(), level7();
long level8(), level9(), level10(), level11(), level12(), level13(), level14();
long scc_compile(long, long *);
long scc_close(long);
long scc_open(const char *, const char *);
long scc_put(long, long);
long scc_write(const char *, long);
long scc_get(long);
char *scc_line(char *, long, long);
void *scc_buffer(long, long);
#define fopen scc_open
#define fclose scc_close
#define fputs scc_write
#define fputc scc_put
#define fgetc scc_get
#define fgets scc_line
#define calloc scc_buffer

/* level1 uses a two-slot destination, level2 a full seven-slot expression.
   Keep the original seven-slot initializer for ordinary expression arrays. */
#define null_is(a) clear_##a(a)
#define clear_is2(a) memset(a, 0, sizeof(a))
#define clear_is3(a) memset(a, 0, sizeof(a))
