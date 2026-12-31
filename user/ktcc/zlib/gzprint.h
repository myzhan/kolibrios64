/* This KolibriOS zlib sets NO_vsnprintf in gzguts.h. The KTCC runtime
   has a bounded formatter. Use the capacity computed by gzvprintf and
   preserve its existing handling of a result that does not fit. */
#include <stdio.h>
#define vsprintf(dst, fmt, ap) vsnprintf((dst), size, (fmt), (ap))
