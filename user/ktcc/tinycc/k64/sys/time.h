/* The upstream driver uses gettimeofday only for elapsed benchmark time. */
#include <time.h>
struct timeval { long tv_sec, tv_usec; };
static inline int gettimeofday(struct timeval *t, void *zone)
{
    clock_t ticks = clock();
    t->tv_sec = ticks / CLOCKS_PER_SEC;
    t->tv_usec = (ticks % CLOCKS_PER_SEC) * 1000000UL / CLOCKS_PER_SEC;
    return 0;
}
