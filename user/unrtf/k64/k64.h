/* Private bindings for GNU UnRTF 0.18.1. */
#ifndef K64_UNRTF_H
#define K64_UNRTF_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define bzero(p, n) memset(p, 0, n)
int unrtf_print(const char *, ...);
FILE *unrtf_open(const char *, const char *);
int unrtf_close(FILE *);
size_t unrtf_read(void *, size_t, size_t, FILE *);
char *unrtf_append(char *, const char *, size_t);

#define main unrtf_main
#define printf unrtf_print
#define fopen unrtf_open
#define fclose unrtf_close
#define fread unrtf_read
/* Only the filename fallback and font table use strcat, both on arrays. */
#define strcat(dest, src) unrtf_append(dest, src, sizeof(dest))
#endif
