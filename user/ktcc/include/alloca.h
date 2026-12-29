#ifndef K64_ALLOCA_H
#define K64_ALLOCA_H
#include <stdlib.h>
#ifndef alloca
#define alloca(size) __builtin_alloca(size)
#endif
#endif
