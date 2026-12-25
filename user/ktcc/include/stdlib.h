#ifndef K64_STDLIB_H
#define K64_STDLIB_H
#include <stddef.h>
#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1
void *malloc(size_t);
void *realloc(void *,size_t);
void free(void *);
void exit(int);
void _Exit(int);
void _exit(int);
int atexit(void (*)(void));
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
void qsort(void *,size_t,size_t,int (*)(const void *,const void *));
void *bsearch(const void *,const void *,size_t,size_t,int (*)(const void *,const void *));
#define RAND_MAX 2147483647
void srand(unsigned);
int rand(void);
#endif
