#ifndef K64_STDIO_H
#define K64_STDIO_H
#include <stddef.h>
#include <stdarg.h>
typedef long fpos_t;
#define FILENAME_MAX 4096
#define FOPEN_MAX 16
#define BUFSIZ 1024
#define _IOFBF 0
#define _IOLBF 1
#define _IONBF 2
#define L_tmpnam 32
#define TMP_MAX 2147483647
#define EOF (-1)
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2
/* Storage for fopen_r. Keep the runtime's native alignment even inside
   a packed application header. The members are private to stdio. */
#pragma pack(push,8)
#ifndef K64_FILE_DECLARED
#define K64_FILE_DECLARED
typedef struct K64File FILE;
#endif
struct K64File {
    unsigned flags;
    int endpoint;
    int eof, error, pushed;
    long pos, generation;
    char *path, *buffer;
    size_t capacity, used, next;
    struct K64File *link;
    unsigned char lookahead[4]; /* one UTF-8 scalar, in reverse order */
};
#pragma pack(pop)
/* Keep the original pointer symbols available to existing objects and
   to code that undefines the macros. The addresses are link-time constants,
   including in a static initializer in a different translation unit. */
extern FILE *stdin, *stdout, *stderr;
extern FILE __k64_stdin, __k64_stdout, __k64_stderr;
#define stdin  (&__k64_stdin)
#define stdout (&__k64_stdout)
#define stderr (&__k64_stderr)
FILE *fdopen(int,const char *);
int fileno(FILE *);
FILE *fopen_r(const char *, const char *, FILE *);
int fclose_r(FILE *);
FILE *fopen(const char *, const char *);
FILE *freopen(const char *, const char *, FILE *);
FILE *tmpfile(void);
char *tmpnam(char *);
int fclose(FILE *);
int fflush(FILE *);
void setbuf(FILE *,char *);
int setvbuf(FILE *,char *,int,size_t);
size_t fread(void *,size_t,size_t,FILE *);
size_t fwrite(const void *,size_t,size_t,FILE *);
int fseek(FILE *,long,int);
long ftell(FILE *);
int fgetpos(FILE *,fpos_t *);
int fsetpos(FILE *,const fpos_t *);
int ungetc(int,FILE *);
void rewind(FILE *);
int feof(FILE *);
int ferror(FILE *);
void clearerr(FILE *);
int fgetc(FILE *);
int fputc(int,FILE *);
int getc(FILE *);
int putc(int,FILE *);
int getchar(void);
int putchar(int);
/* libc.obj also accepted getc() and putc(ch) on the standard streams.
   An empty stream argument stringifies to "" and leaves a legal trailing
   comma in the initializer. Evaluate the stream only once, also in C99. */
#define getc(stream) (getc)(((FILE *[2]){stdin,stream})[sizeof(#stream)>1])
#define K64_STDIO_PICK(_1,_2,fn,...) fn
#define putc(...) K64_STDIO_PICK(__VA_ARGS__,(putc),putchar,0)(__VA_ARGS__)
char *fgets(char *,int,FILE *);
/* Legacy KTCC compatibility. Use fgets for bounded input. */
char *gets(char *);
int fputs(const char *,FILE *);
int puts(const char *);
void perror(const char *);
void debug_printf(const char *,...);
int printf(const char *, ...);
int fprintf(FILE *,const char *, ...);
int scanf(const char *,...);
int fscanf(FILE *,const char *,...);
int sscanf(const char *,const char *,...);
int vscanf(const char *,va_list);
int vfscanf(FILE *,const char *,va_list);
int vsscanf(const char *,const char *,va_list);
int vprintf(const char *,va_list);
int vfprintf(FILE *,const char *,va_list);
int vsnprintf(char *,size_t,const char *,va_list);
int vsprintf(char *,const char *,va_list);
int sprintf(char *,const char *,...);
int asprintf(char **,const char *,...);
int vasprintf(char **,const char *,va_list);
int dprintf(int,const char *,...);
int vdprintf(int,const char *,va_list);
int snprintf(char *,size_t,const char *, ...);
int remove(const char *);
int rename(const char *,const char *);
#endif
