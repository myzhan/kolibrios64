#ifndef K64_XMMINTRIN_H
#define K64_XMMINTRIN_H

/* KTCC keeps 128-bit values in aligned C records between asm expressions.
   Use pointer or scalar interfaces across compiler boundaries. */
typedef struct __attribute__((aligned(16))) { float __lane[4]; } __m128;

#define _MM_SHUFFLE(z,y,x,w) (((z)<<6)|((y)<<4)|((x)<<2)|(w))
#define __K64_XLOAD(type,ins,p) \
    ({ type __k64_v; __asm__(ins " (%1),%0" : "=x"(__k64_v) : "r"(p) : "memory"); __k64_v; })
#define __K64_XSTORE(ins,p,v) \
    __asm__ __volatile__(ins " %1,(%0)" :: "r"(p), "x"(v) : "memory")
#define __K64_XOP(type,ins,a,b) \
    ({ type __k64_v; __asm__(ins " %1,%0" : "=x"(__k64_v) : "x"(b), "0"(a)); __k64_v; })
#define __K64_XZERO(type,ins) \
    ({ type __k64_v; __asm__(ins " %0,%0" : "=x"(__k64_v)); __k64_v; })
#define __K64_XMASK(ins,v) \
    ({ int __k64_m; __asm__(ins " %1,%0" : "=r"(__k64_m) : "x"(v)); __k64_m; })

#define _mm_load_ps(p)       __K64_XLOAD(__m128,"movaps",p)
#define _mm_loadu_ps(p)      __K64_XLOAD(__m128,"movups",p)
#define _mm_load_ss(p)       __K64_XLOAD(__m128,"movss",p)
#define _mm_store_ps(p,v)    __K64_XSTORE("movaps",p,v)
#define _mm_storeu_ps(p,v)   __K64_XSTORE("movups",p,v)
#define _mm_store_ss(p,v)    __K64_XSTORE("movss",p,v)
#define _mm_stream_ps(p,v)   __K64_XSTORE("movntps",p,v)
#define _mm_setzero_ps()     __K64_XZERO(__m128,"xorps")
#define _mm_movemask_ps(v)   __K64_XMASK("movmskps",v)
#define _mm_cvtss_si32(v)    __K64_XMASK("cvtss2si",v)
#define _mm_cvttss_si32(v)   __K64_XMASK("cvttss2si",v)
#define _mm_cvt_ss2si(v)     _mm_cvtss_si32(v)
#define _mm_shuffle_ps(a,b,n) \
    ({ __m128 __k64_v; __asm__("shufps %2,%1,%0" : "=x"(__k64_v) : "x"(b), "i"(n), "0"(a)); __k64_v; })
#define _mm_sfence() __asm__ __volatile__("sfence" ::: "memory")

static __inline__ __m128 _mm_setr_ps(float a, float b, float c, float d)
{
    __m128 v = {{a,b,c,d}};
    return v;
}
#define _mm_set_ps(d,c,b,a) _mm_setr_ps(a,b,c,d)
#define _mm_set1_ps(a) \
    ({ float __k64_f = (a); __m128 __k64_v; \
       __asm__("movss %1,%0; shufps $0,%0,%0" : "=x"(__k64_v) : "m"(__k64_f)); __k64_v; })
#define _mm_set_ps1(a) _mm_set1_ps(a)

#define _mm_add_ps(a,b)   __K64_XOP(__m128,"addps",a,b)
#define _mm_sub_ps(a,b)   __K64_XOP(__m128,"subps",a,b)
#define _mm_mul_ps(a,b)   __K64_XOP(__m128,"mulps",a,b)
#define _mm_div_ps(a,b)   __K64_XOP(__m128,"divps",a,b)
#define _mm_max_ps(a,b)   __K64_XOP(__m128,"maxps",a,b)
#define _mm_min_ps(a,b)   __K64_XOP(__m128,"minps",a,b)
#define _mm_and_ps(a,b)   __K64_XOP(__m128,"andps",a,b)
#define _mm_andnot_ps(a,b) __K64_XOP(__m128,"andnps",a,b)
#define _mm_or_ps(a,b)    __K64_XOP(__m128,"orps",a,b)
#define _mm_xor_ps(a,b)   __K64_XOP(__m128,"xorps",a,b)
#endif
