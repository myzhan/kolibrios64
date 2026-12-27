#include <stdarg.h>
#include <stdint.h>
#include <stddef.h>
typedef int FILE;
typedef long time_t;
struct tm {int tm_sec,tm_min,tm_hour,tm_mday,tm_mon,tm_year;};
struct stat { long st_size, st_mode, st_dev, st_ino; };
typedef long off_t;
#ifdef K64_BOOTSTRAP
#include <setjmp.h>
#else
#include "include/setjmp.h"
#endif
#define O_RDONLY 0
#define O_WRONLY 1
#define O_CREAT 2
#define O_TRUNC 4
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2
#define stdin ((FILE*)0)
#define stdout ((FILE*)1)
#define stderr ((FILE*)2)
#define EOF (-1)
#define ENOENT 3
#define alloca __builtin_alloca
void *malloc(size_t),*realloc(void *,size_t);
void free(void*);
void *memcpy(void*,const void*,size_t), *memmove(void*,const void*,size_t), *memset(void*,int,size_t);
int memcmp(const void*,const void*,size_t);
size_t strlen(const char*);
char *strcpy(char*,const char*),*strncpy(char*,const char*,size_t),*strcat(char*,const char*);
int strcmp(const char*,const char*),strncmp(const char*,const char*,size_t);
char *strchr(const char*,int),*strrchr(const char*,int),*strstr(const char*,const char*);
long read(int,void*,size_t);
int close(int),open(const char*,int,...),stat(const char*,struct stat*);
long lseek(int,long,int);
int printf(const char*,...),fprintf(FILE*,const char*,...),sprintf(char*,const char*,...),snprintf(char*,size_t,const char*,...),vsnprintf(char*,size_t,const char*,va_list),sscanf(const char*,const char*,...);
int fflush(FILE*),fclose(FILE*),fputs(const char*,FILE*),fputc(int,FILE*);
FILE *fopen(const char*,const char*),*fdopen(int,const char*);
long fwrite(const void*,size_t,size_t,FILE*),fread(void*,size_t,size_t,FILE*),ftell(FILE*);
int fseek(FILE*,long,int),unlink(const char*),remove(const char*);
#define exit kexit
void exit(int) __attribute__((noreturn));
void abort(void) __attribute__((noreturn));
int atoi(const char*);
long strtol(const char*,char**,int);
unsigned long strtoul(const char*,char**,int);
double strtod(const char*,char**),ldexp(double,int);
time_t time(time_t *);
struct tm *localtime(const time_t *);
char *getcwd(char*,size_t),*getenv(const char*);
#define S_ISDIR(m) ((m)&0x4000)
#define assert(x) ((x)?(void)0:abort())
static int errno;
int system(const char*);
char *fgets(char*,int,FILE*);
long long strtoll(const char*,char**,int);
unsigned long long strtoull(const char*,char**,int);
