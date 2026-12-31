#ifndef LUA_K64_LOCALE_H
#define LUA_K64_LOCALE_H
#include <string.h>

/* K64's numeric conversion and time formatting use the C locale. */
enum { LC_ALL, LC_COLLATE, LC_CTYPE, LC_MONETARY, LC_NUMERIC, LC_TIME };
#define getlocaledecpoint() '.'
static inline char *setlocale(int category, const char *name)
{
    return !name || !*name || !strcmp(name, "C") || !strcmp(name, "POSIX") ? "C" : NULL;
}
#endif
