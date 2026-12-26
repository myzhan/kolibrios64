#ifndef K64_STDIO_H
#define K64_STDIO_H
#include <stddef.h>
#include <stdarg.h>
typedef long fpos_t;
#define FILENAME_MAX 4096
#define EOF (-1)
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2
typedef struct K64File FILE;
extern FILE *stdin, *stdout, *stderr;
FILE *fopen(const char *, const char *);
int fclose(FILE *);
int fflush(FILE *);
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
char *fgets(char *,int,FILE *);
int fputs(const char *,FILE *);
int puts(const char *);
void debug_printf(const char *,...);
int printf(const char *, ...);
int fprintf(FILE *,const char *, ...);
int sscanf(const char *,const char *,...);
int vsscanf(const char *,const char *,va_list);
int vprintf(const char *,va_list);
int vfprintf(FILE *,const char *,va_list);
int vsnprintf(char *,size_t,const char *,va_list);
int vsprintf(char *,const char *,va_list);
int sprintf(char *,const char *,...);
int snprintf(char *,size_t,const char *, ...);
int remove(const char *);
int rename(const char *,const char *);
#endif
