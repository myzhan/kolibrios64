#ifndef K64_SMMINTRIN_H
#define K64_SMMINTRIN_H
#include <tmmintrin.h>
/* SSE4.1 requires runtime feature selection by the caller. */
#define _mm_stream_load_si128(p) __K64_XLOAD(__m128i,"movntdqa",p)
#define _mm_mullo_epi32(a,b) __K64_XOP(__m128i,"pmulld",a,b)
#define _mm_cmpeq_epi64(a,b) __K64_XOP(__m128i,"pcmpeqq",a,b)
#define _mm_max_epu32(a,b)   __K64_XOP(__m128i,"pmaxud",a,b)
#define _mm_min_epu32(a,b)   __K64_XOP(__m128i,"pminud",a,b)
#define _mm_max_epi32(a,b)   __K64_XOP(__m128i,"pmaxsd",a,b)
#define _mm_min_epi32(a,b)   __K64_XOP(__m128i,"pminsd",a,b)
#define _mm_max_epu16(a,b)   __K64_XOP(__m128i,"pmaxuw",a,b)
#define _mm_min_epu16(a,b)   __K64_XOP(__m128i,"pminuw",a,b)
#define _mm_max_epi8(a,b)    __K64_XOP(__m128i,"pmaxsb",a,b)
#define _mm_min_epi8(a,b)    __K64_XOP(__m128i,"pminsb",a,b)
#endif
