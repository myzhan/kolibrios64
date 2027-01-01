#ifndef K64_EMMINTRIN_H
#define K64_EMMINTRIN_H
#include <xmmintrin.h>

typedef long long __m128i __attribute__((__vector_size__(16)));
typedef double __m128d __attribute__((__vector_size__(16)));

#define _mm_load_si128(p)     __K64_XLOAD(__m128i,"movdqa",p)
#define _mm_loadu_si128(p)    __K64_XLOAD(__m128i,"movdqu",p)
#define _mm_store_si128(p,v)  __K64_XSTORE("movdqa",p,v)
#define _mm_storeu_si128(p,v) __K64_XSTORE("movdqu",p,v)
#define _mm_stream_si128(p,v) __K64_XSTORE("movntdq",p,v)
#define _mm_setzero_si128()   __K64_XZERO(__m128i,"pxor")
#define _mm_movemask_epi8(v)  __K64_XMASK("pmovmskb",v)
#define _mm_mfence() __asm__ __volatile__("mfence" ::: "memory")
#define _mm_lfence() __asm__ __volatile__("lfence" ::: "memory")
#define _mm_pause()  __asm__ __volatile__("pause" ::: "memory")

static __inline__ __m128i _mm_setr_epi32(int a, int b, int c, int d)
{
    int lanes[4] = {a,b,c,d};
    return _mm_loadu_si128(lanes);
}
#define _mm_set_epi32(d,c,b,a) _mm_setr_epi32(a,b,c,d)
#define _mm_set1_epi32(a) \
    ({ __m128i __k64_v; __asm__("movd %1,%0; pshufd $0,%0,%0" : "=x"(__k64_v) : "r"((int)(a))); __k64_v; })
#define _mm_set1_epi16(a) _mm_set1_epi32((unsigned short)(a)*0x10001u)
#define _mm_set1_epi8(a)  _mm_set1_epi32((unsigned char)(a)*0x1010101u)
#define _mm_cvtsi32_si128(a) \
    ({ __m128i __k64_v; __asm__("movd %1,%0" : "=x"(__k64_v) : "r"((int)(a))); __k64_v; })
#define _mm_cvtsi128_si32(v) __K64_XMASK("movd",v)
#define _mm_shuffle_epi32(a,n) \
    ({ __m128i __k64_v; __asm__("pshufd %2,%1,%0" : "=x"(__k64_v) : "x"(a), "i"(n)); __k64_v; })
#define __K64_XSHIFT(ins,a,n) \
    ({ __m128i __k64_v; __asm__(ins " %1,%0" : "=x"(__k64_v) : "i"(n), "0"(a)); __k64_v; })
#define _mm_slli_epi16(a,n) __K64_XSHIFT("psllw",a,n)
#define _mm_slli_epi32(a,n) __K64_XSHIFT("pslld",a,n)
#define _mm_slli_epi64(a,n) __K64_XSHIFT("psllq",a,n)
#define _mm_srli_epi16(a,n) __K64_XSHIFT("psrlw",a,n)
#define _mm_srli_epi32(a,n) __K64_XSHIFT("psrld",a,n)
#define _mm_srli_epi64(a,n) __K64_XSHIFT("psrlq",a,n)
#define _mm_srai_epi16(a,n) __K64_XSHIFT("psraw",a,n)
#define _mm_srai_epi32(a,n) __K64_XSHIFT("psrad",a,n)
#define _mm_slli_si128(a,n) __K64_XSHIFT("pslldq",a,n)
#define _mm_srli_si128(a,n) __K64_XSHIFT("psrldq",a,n)

#define _mm_and_si128(a,b)    __K64_XOP(__m128i,"pand",a,b)
#define _mm_andnot_si128(a,b) __K64_XOP(__m128i,"pandn",a,b)
#define _mm_or_si128(a,b)     __K64_XOP(__m128i,"por",a,b)
#define _mm_xor_si128(a,b)    __K64_XOP(__m128i,"pxor",a,b)
#define _mm_mul_epu32(a,b)    __K64_XOP(__m128i,"pmuludq",a,b)
#define _mm_mullo_epi16(a,b)  __K64_XOP(__m128i,"pmullw",a,b)
#define _mm_mulhi_epi16(a,b)  __K64_XOP(__m128i,"pmulhw",a,b)
#define _mm_mulhi_epu16(a,b)  __K64_XOP(__m128i,"pmulhuw",a,b)
#define _mm_madd_epi16(a,b)   __K64_XOP(__m128i,"pmaddwd",a,b)
#define _mm_packs_epi32(a,b)  __K64_XOP(__m128i,"packssdw",a,b)
#define _mm_packs_epi16(a,b)  __K64_XOP(__m128i,"packsswb",a,b)
#define _mm_packus_epi16(a,b) __K64_XOP(__m128i,"packuswb",a,b)
#define _mm_add_epi8(a,b) __K64_XOP(__m128i,"paddb",a,b)
#define _mm_sub_epi8(a,b) __K64_XOP(__m128i,"psubb",a,b)
#define _mm_cmpeq_epi8(a,b) __K64_XOP(__m128i,"pcmpeqb",a,b)
#define _mm_cmpgt_epi8(a,b) __K64_XOP(__m128i,"pcmpgtb",a,b)
#define _mm_unpacklo_epi8(a,b) __K64_XOP(__m128i,"punpcklbw",a,b)
#define _mm_unpackhi_epi8(a,b) __K64_XOP(__m128i,"punpckhbw",a,b)
#define _mm_add_epi16(a,b) __K64_XOP(__m128i,"paddw",a,b)
#define _mm_sub_epi16(a,b) __K64_XOP(__m128i,"psubw",a,b)
#define _mm_cmpeq_epi16(a,b) __K64_XOP(__m128i,"pcmpeqw",a,b)
#define _mm_cmpgt_epi16(a,b) __K64_XOP(__m128i,"pcmpgtw",a,b)
#define _mm_unpacklo_epi16(a,b) __K64_XOP(__m128i,"punpcklwd",a,b)
#define _mm_unpackhi_epi16(a,b) __K64_XOP(__m128i,"punpckhwd",a,b)
#define _mm_add_epi32(a,b) __K64_XOP(__m128i,"paddd",a,b)
#define _mm_sub_epi32(a,b) __K64_XOP(__m128i,"psubd",a,b)
#define _mm_cmpeq_epi32(a,b) __K64_XOP(__m128i,"pcmpeqd",a,b)
#define _mm_cmpgt_epi32(a,b) __K64_XOP(__m128i,"pcmpgtd",a,b)
#define _mm_unpacklo_epi32(a,b) __K64_XOP(__m128i,"punpckldq",a,b)
#define _mm_unpackhi_epi32(a,b) __K64_XOP(__m128i,"punpckhdq",a,b)
#define _mm_add_epi64(a,b) __K64_XOP(__m128i,"paddq",a,b)
#define _mm_sub_epi64(a,b) __K64_XOP(__m128i,"psubq",a,b)
#define _mm_unpacklo_epi64(a,b) __K64_XOP(__m128i,"punpcklqdq",a,b)
#define _mm_unpackhi_epi64(a,b) __K64_XOP(__m128i,"punpckhqdq",a,b)

#define _mm_load_pd(p)     __K64_XLOAD(__m128d,"movapd",p)
#define _mm_loadu_pd(p)    __K64_XLOAD(__m128d,"movupd",p)
#define _mm_store_pd(p,v)  __K64_XSTORE("movapd",p,v)
#define _mm_storeu_pd(p,v) __K64_XSTORE("movupd",p,v)
#define _mm_setzero_pd()   __K64_XZERO(__m128d,"xorpd")
#define _mm_add_pd(a,b)    __K64_XOP(__m128d,"addpd",a,b)
#define _mm_sub_pd(a,b)    __K64_XOP(__m128d,"subpd",a,b)
#define _mm_mul_pd(a,b)    __K64_XOP(__m128d,"mulpd",a,b)
#define _mm_div_pd(a,b)    __K64_XOP(__m128d,"divpd",a,b)
#define _mm_set1_pd(a) \
    ({ double __k64_d = (a); __m128d __k64_v; \
       __asm__("movsd %1,%0; punpcklqdq %0,%0" : "=x"(__k64_v) : "m"(__k64_d)); __k64_v; })
#endif
