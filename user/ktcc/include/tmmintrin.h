#ifndef K64_TMMINTRIN_H
#define K64_TMMINTRIN_H
#include <emmintrin.h>
/* SSSE3 requires runtime feature selection by the caller. */
#define _mm_shuffle_epi8(a,b)  __K64_XOP(__m128i,"pshufb",a,b)
#define _mm_maddubs_epi16(a,b) __K64_XOP(__m128i,"pmaddubsw",a,b)
#define _mm_mulhrs_epi16(a,b)  __K64_XOP(__m128i,"pmulhrsw",a,b)
#endif
