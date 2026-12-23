#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdarg.h>
#include <limits.h>
// Keep host probe stdio and memory allocation separate from guest services.
#define malloc dg_malloc
#define free dg_free
#define calloc dg_calloc
#define fprintf dg_fprintf
#define fread dg_fread
#define fwrite dg_fwrite
#define toupper dg_toupper
#define isprint dg_isprint
#define abort dg_abort
#define abs dg_abs
#define snprintf dg_snprintf
typedef struct stream FILE;
typedef long jmp_buf[8];
#define assert(expr) ((void)0)
#define stderr ((FILE *)2)
#define stdout ((FILE *)1)
#define SEEK_SET 0
#define SEEK_END 2
#define EINVAL 22
#define errno 0
#define EOF (-1)
#ifdef __cplusplus
extern "C" {
#endif
void *malloc(size_t);
void *calloc(size_t,size_t);
void free(void *);
void *realloc(void *,size_t);
void *memcpy(void *,const void *,size_t);
void *memset(void *,int,size_t);
void *memmove(void *,const void *,size_t);
int memcmp(const void *,const void *,size_t);
size_t strlen(const char *);
char *strtok(char *,const char *);
char *strcpy(char *,const char *);
char *strncpy(char *,const char *,size_t);
int strcmp(const char *,const char *);
int strncmp(const char *,const char *,size_t);
char *strchr(const char *,int);
int toupper(int);
int isprint(int);
int abs(int);
int snprintf(char *,size_t,const char *,...);
int sprintf(char *,const char *,...);
int fprintf(FILE *,const char *,...);
int printf(const char *,...);
int fflush(FILE *);
int fclose(FILE *);
int fseek(FILE *,long,int);
size_t fread(void *,size_t,size_t,FILE *);
size_t fwrite(const void *,size_t,size_t,FILE *);
double pow(double,double),sin(double),log(double),floor(double);
void abort(void) __attribute__((noreturn));
void exit(int) __attribute__((noreturn));
#ifdef __cplusplus
}
#endif
