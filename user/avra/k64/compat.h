#ifndef AVRA_K64_COMPAT_H
#define AVRA_K64_COMPAT_H
/* macro.c supplies its own three-argument itoa. The KTCC libc version
 * has a different prototype and is linked by the runtime. */
#include <stdlib.h>
#define itoa avra_itoa

/* The declarations in avra.h return char *, but stdextra.c implements
 * both comparisons with an int result. Keep the real ABI in every unit. */
#define nocase_strcmp avra_legacy_strcmp
#define nocase_strncmp avra_legacy_strncmp
#include "avra.h"
#undef nocase_strcmp
#undef nocase_strncmp
int nocase_strcmp(char *, char *);
int nocase_strncmp(char *, char *, int);

/* The two passes use fgetc per input character and fputc for each
 * AVR record byte. KTCC starts file streams unbuffered. Batch the
 * underlying FAT requests, keeping console diagnostics immediate. */
static inline FILE *avra_open(const char *path,const char *mode)
{
    FILE *stream = fopen(path,mode);
    if (stream) setvbuf(stream,NULL,_IOFBF,16384);
    return stream;
}
#define fopen avra_open
#endif
