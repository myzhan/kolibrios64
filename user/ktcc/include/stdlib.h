#ifndef K64_STDLIB_H
#define K64_STDLIB_H
#include <stddef.h>
#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1
void *malloc(size_t);
void *realloc(void *,size_t);
void free(void *);
void exit(int);
#endif
