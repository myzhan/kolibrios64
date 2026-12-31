/* KolibriOS's j2k_lib.c comments out getrusage but still reads its
   uninitialized result. Use the native KTCC clock for tile timings. */
#include <time.h>
#include "j2k_lib.h"

double opj_clock(void)
{
    return (double)clock() / CLOCKS_PER_SEC;
}
