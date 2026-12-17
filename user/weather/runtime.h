// Freestanding runtime for the original Weather json/json.c (see json-LICENSE).
#include <stddef.h>
static unsigned char arena[160*1024] __attribute__((aligned(16)));
static size_t arena_used;
static void *allocate(size_t size, int zero, void *unused) {
    if (size > sizeof(arena) - arena_used) return 0;
    unsigned char *p = arena + arena_used;
    arena_used += (size + 15) & ~(size_t)15;
    if (zero) for (size_t i = 0; i < size; i++) p[i] = 0;
    return p;
}
static void discard(void *p, void *unused) {}
static double decimal_power(double base, double exponent) {
    if (exponent > 308) return __builtin_huge_val();
    if (exponent < -308) return 0;
    int e = (int)exponent;
    double result = 1;
    for (unsigned n = e < 0 ? -e : e; n; n >>= 1, base *= base)
        if (n & 1) result *= base;
    return e < 0 ? 1 / result : result;
}
#define isdigit(c) ((unsigned)((c)-'0') < 10)
#define malloc(n) allocate(n, 0, 0)
#define calloc(one,n) allocate(n, 1, 0)
#define free(p) discard(p, 0)
#define pow decimal_power
#define memcpy __builtin_memcpy
#define memset __builtin_memset
// Parse errors are reported in the Weather window, not interpolated from
// network text into the original diagnostic string.
#define sprintf(...) ((void)0)
#define strcpy(...) ((void)0)
