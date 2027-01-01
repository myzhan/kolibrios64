#ifndef K64_STRING_H
#define K64_STRING_H
#include <stddef.h>
void *memccpy(void *,const void *,int,size_t);
void *memmem(const void *,size_t,const void *,size_t);
void *mempcpy(void *,const void *,size_t);
void *memrchr(const void *,int,size_t);
void *rawmemchr(const void *,int);
void bzero(void *,size_t);
void explicit_bzero(void *,size_t);
char *stpcpy(char *,const char *);
char *stpncpy(char *,const char *,size_t);
size_t strlcpy(char *,const char *,size_t);
size_t strlcat(char *,const char *,size_t);
char *strchrnul(const char *,int);
char *strcasestr(const char *,const char *);
char *strndup(const char *,size_t);
char *strsep(char **,const char *);
char *strlwr(char *);
char *strupr(char *);
char *strrev(char *);
int strcoll(const char *,const char *);
size_t strxfrm(char *,const char *,size_t);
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
int strcasecmp(const char *,const char *);
int strncasecmp(const char *,const char *,size_t);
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
char *strerror(int);
#ifdef _GNU_SOURCE
/* Expand in the caller's frame and evaluate the arguments once. */
#define strdupa(s) __extension__ ({ \
    const char *__k64_src = (s); \
    size_t __k64_len = strlen(__k64_src) + 1; \
    (char *)memcpy(__builtin_alloca(__k64_len), __k64_src, __k64_len); })
#define strndupa(s, n) __extension__ ({ \
    const char *__k64_src = (s); \
    size_t __k64_len = strnlen(__k64_src, (n)); \
    char *__k64_dst = __builtin_alloca(__k64_len + 1); \
    __k64_dst[__k64_len] = 0; \
    (char *)memcpy(__k64_dst, __k64_src, __k64_len); })
#endif
#endif
