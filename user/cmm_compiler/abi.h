// Use the C linkage of the KTCC SDK. SPHINX's legacy port.h also declares
// a 32-bit lseek and other host functions, which the SDK already provides.
extern "C" {
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#include <ctype.h>
#include <fcntl.h>
static inline char *getenv(const char *) { return 0; }
}

static inline bool is_switch(const char *arg) {
    if (*arg == '-') return true;
    if (*arg != '/') return false;
    // Absolute K64 source/ini paths share the slash prefix with DOS options.
    const char *mark = strpbrk(arg + 1, "=./");
    return !mark || *mark == '=';
}
