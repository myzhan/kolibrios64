/* Private single-translation-unit libc API from user/ktcc/include at 696ad84f. */
#ifndef LUA64_RUNTIME_H
#define LUA64_RUNTIME_H
#include <stddef.h>

int isalnum(int);
int isalpha(int);
int isblank(int);
int iscntrl(int);
int isdigit(int);
int isgraph(int);
int islower(int);
int isprint(int);
int ispunct(int);
int isspace(int);
int isupper(int);
int isxdigit(int);
int isascii(int);
int toascii(int);
int tolower(int);
int toupper(int);

#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1
void *malloc(size_t);
void *realloc(void *,size_t);
void free(void *);
void exit(int);
void *calloc(size_t,size_t);
void abort(void);
int abs(int);
long labs(long);
long long llabs(long long);
int atoi(const char *);
long atol(const char *);
long long atoll(const char *);
long strtol(const char *,char **,int);
unsigned long strtoul(const char *,char **,int);
long long strtoll(const char *,char **,int);
unsigned long long strtoull(const char *,char **,int);
#define RAND_MAX 2147483647
void srand(unsigned);
int rand(void);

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
int printf(const char *, ...);
int fprintf(FILE *,const char *, ...);
int snprintf(char *,size_t,const char *, ...);
int remove(const char *);
int rename(const char *,const char *);

void *memcpy(void *,const void *,size_t);
void *memmove(void *,const void *,size_t);
void *memset(void *,int,size_t);
size_t strlen(const char *);
int strcmp(const char *,const char *);
char *strcpy(char *,const char *);
int memcmp(const void *,const void *,size_t);
void *memchr(const void *,int,size_t);
size_t strnlen(const char *,size_t);
int strncmp(const char *,const char *,size_t);
char *strncpy(char *,const char *,size_t);
char *strncat(char *,const char *,size_t);
char *strcat(char *,const char *);
char *strdup(const char *);
char *strchr(const char *,int);
char *strrchr(const char *,int);
char *strstr(const char *,const char *);
size_t strspn(const char *,const char *);
size_t strcspn(const char *,const char *);
char *strpbrk(const char *,const char *);
char *strtok(char *,const char *);
char *strtok_r(char *,const char *,char **);

extern int errno;
#define EINVAL 22
#define ERANGE 34
#endif
