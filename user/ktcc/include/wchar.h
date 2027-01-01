#ifndef K64_WCHAR_H
#define K64_WCHAR_H
#include <stddef.h>
#include <limits.h>
#include <stdarg.h>

/* K64 uses one Unicode scalar per wchar_t and UTF-8 at byte interfaces. */
typedef unsigned int wint_t;
typedef struct {
    int __count;
    union { wint_t __wch; unsigned char __wchb[4]; } __value;
} mbstate_t;
#define WEOF ((wint_t)-1)

#ifndef K64_FILE_DECLARED
#define K64_FILE_DECLARED
typedef struct K64File FILE;
#endif
struct tm;
size_t wcsftime(wchar_t *,size_t,const wchar_t *,const struct tm *);
int fwide(FILE *,int);
wint_t fgetwc(FILE *);
wint_t getwc(FILE *);
wint_t getwchar(void);
wint_t fputwc(wchar_t,FILE *);
wint_t putwc(wchar_t,FILE *);
wint_t putwchar(wchar_t);
wint_t ungetwc(wint_t,FILE *);
wchar_t *fgetws(wchar_t *,int,FILE *);
int fputws(const wchar_t *,FILE *);

#ifdef _VA_LIST_DEFINED
int fwscanf(FILE *,const wchar_t *,...);
int wscanf(const wchar_t *,...);
int swscanf(const wchar_t *,const wchar_t *,...);
int vfwscanf(FILE *,const wchar_t *,va_list);
int vwscanf(const wchar_t *,va_list);
int vswscanf(const wchar_t *,const wchar_t *,va_list);
int fwprintf(FILE *,const wchar_t *,...);
int wprintf(const wchar_t *,...);
int swprintf(wchar_t *,size_t,const wchar_t *,...);
int vfwprintf(FILE *,const wchar_t *,va_list);
int vwprintf(const wchar_t *,va_list);
int vswprintf(wchar_t *,size_t,const wchar_t *,va_list);
#endif

size_t wcslen(const wchar_t *);
size_t wcsnlen(const wchar_t *,size_t);
wchar_t *wcscpy(wchar_t *,const wchar_t *);
wchar_t *wcsncpy(wchar_t *,const wchar_t *,size_t);
wchar_t *wcscat(wchar_t *,const wchar_t *);
wchar_t *wcsncat(wchar_t *,const wchar_t *,size_t);
size_t wcslcpy(wchar_t *,const wchar_t *,size_t);
size_t wcslcat(wchar_t *,const wchar_t *,size_t);
wchar_t *wcsdup(const wchar_t *);
int wcscmp(const wchar_t *,const wchar_t *);
int wcsncmp(const wchar_t *,const wchar_t *,size_t);
int wcscasecmp(const wchar_t *,const wchar_t *);
int wcsncasecmp(const wchar_t *,const wchar_t *,size_t);
int wcwidth(wchar_t);
int wcswidth(const wchar_t *,size_t);
long wcstol(const wchar_t *,wchar_t **,int);
unsigned long wcstoul(const wchar_t *,wchar_t **,int);
long long wcstoll(const wchar_t *,wchar_t **,int);
unsigned long long wcstoull(const wchar_t *,wchar_t **,int);
float wcstof(const wchar_t *,wchar_t **);
double wcstod(const wchar_t *,wchar_t **);
long double wcstold(const wchar_t *,wchar_t **);

int wcscoll(const wchar_t *,const wchar_t *);
size_t wcsxfrm(wchar_t *,const wchar_t *,size_t);
wchar_t *wcschr(const wchar_t *,wchar_t);
wchar_t *wcsrchr(const wchar_t *,wchar_t);
wchar_t *wcspbrk(const wchar_t *,const wchar_t *);
wchar_t *wcsstr(const wchar_t *,const wchar_t *);
wchar_t *wcstok(wchar_t *,const wchar_t *,wchar_t **);
size_t wcsspn(const wchar_t *,const wchar_t *);
size_t wcscspn(const wchar_t *,const wchar_t *);
wchar_t *wmemchr(const wchar_t *,wchar_t,size_t);
int wmemcmp(const wchar_t *,const wchar_t *,size_t);
wchar_t *wmemcpy(wchar_t *,const wchar_t *,size_t);
wchar_t *wmemmove(wchar_t *,const wchar_t *,size_t);
wchar_t *wmemset(wchar_t *,wchar_t,size_t);

wint_t btowc(int);
int wctob(wint_t);
int mbsinit(const mbstate_t *);
size_t mbrlen(const char *,size_t,mbstate_t *);
size_t mbrtowc(wchar_t *,const char *,size_t,mbstate_t *);
size_t wcrtomb(char *,wchar_t,mbstate_t *);
size_t mbsrtowcs(wchar_t *,const char **,size_t,mbstate_t *);
size_t wcsrtombs(char *,const wchar_t **,size_t,mbstate_t *);
size_t mbsnrtowcs(wchar_t *,const char **,size_t,size_t,mbstate_t *);
size_t wcsnrtombs(char *,const wchar_t **,size_t,size_t,mbstate_t *);
#endif
