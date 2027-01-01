#ifndef K64_STDLIB_H
#define K64_STDLIB_H
#include <stddef.h>
#define MB_CUR_MAX 4
int mblen(const char *,size_t);
int mbtowc(wchar_t *,const char *,size_t);
int wctomb(char *,wchar_t);
size_t mbstowcs(wchar_t *,const char *,size_t);
size_t wcstombs(char *,const wchar_t *,size_t);
#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1
#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))

typedef struct {
    int quot;
    int rem;
} div_t;

typedef struct {
    long quot;
    long rem;
} ldiv_t;

typedef struct {
    long long quot;
    long long rem;
} lldiv_t;

static inline div_t div(int num, int den)
{
    return (div_t) { num / den, num % den };
}

static inline ldiv_t ldiv(long num, long den)
{
    return (ldiv_t) { num / den, num % den };
}

static inline lldiv_t lldiv(long long num, long long den)
{
    return (lldiv_t) { num / den, num % den };
}

void itoa(int,char *);
long double strntold(const char *,char **,size_t);
long double strtold(const char *,char **);
double strtod(const char *,char **);
float strtof(const char *,char **);
double atof(const char *);
void *alloca(size_t);
void *malloc(size_t);
void *realloc(void *,size_t);
void *reallocf(void *,size_t);
void *reallocarray(void *,size_t,size_t);
void *aligned_alloc(size_t alignment,size_t size);
int posix_memalign(void **out,size_t alignment,size_t size);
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
