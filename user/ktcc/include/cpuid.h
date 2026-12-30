#ifndef K64_CPUID_H
#define K64_CPUID_H

/* Leaf 1, EDX and ECX. OSXSAVE indicates that XGETBV is available.
   Check XCR0 as well before choosing routines that touch YMM registers. */
#define bit_CMPXCHG8B (1u << 8)
#define bit_CMOV      (1u << 15)
#define bit_MMX       (1u << 23)
#define bit_FXSAVE    (1u << 24)
#define bit_SSE       (1u << 25)
#define bit_SSE2      (1u << 26)
#define bit_SSE3      (1u << 0)
#define bit_PCLMUL    (1u << 1)
#define bit_SSSE3     (1u << 9)
#define bit_FMA       (1u << 12)
#define bit_CMPXCHG16B (1u << 13)
#define bit_SSE4_1    (1u << 19)
#define bit_SSE4_2    (1u << 20)
#define bit_MOVBE     (1u << 22)
#define bit_POPCNT    (1u << 23)
#define bit_AES       (1u << 25)
#define bit_XSAVE     (1u << 26)
#define bit_OSXSAVE   (1u << 27)
#define bit_AVX       (1u << 28)
#define bit_F16C      (1u << 29)
#define bit_RDRND     (1u << 30)

/* Leaf 7, subleaf zero, EBX. */
#define bit_FSGSBASE  (1u << 0)
#define bit_BMI       (1u << 3)
#define bit_AVX2      (1u << 5)
#define bit_BMI2      (1u << 8)
#define bit_RTM       (1u << 11)
#define bit_AVX512F   (1u << 16)
#define bit_RDSEED    (1u << 18)
#define bit_ADX       (1u << 19)
#define bit_CLFLUSHOPT (1u << 23)
#define bit_CLWB      (1u << 24)
#define bit_SHA       (1u << 29)

/* Leaf 0x80000001, ECX and EDX. */
#define bit_LAHF_LM   (1u << 0)
#define bit_LZCNT     (1u << 5)
#define bit_SSE4a     (1u << 6)
#define bit_PREFETCHW (1u << 8)
#define bit_XOP       (1u << 11)
#define bit_FMA4      (1u << 16)
#define bit_TBM       (1u << 21)
#define bit_LM        (1u << 29)
#define bit_3DNOWP    (1u << 30)
#define bit_3DNOW     (1u << 31)

#define signature_INTEL_ebx 0x756e6547u
#define signature_AMD_ebx   0x68747541u

#define __cpuid_count(leaf, subleaf, a, b, c, d) \
    __asm__ volatile ("cpuid" : "=a"(a), "=b"(b), "=c"(c), "=d"(d) \
                      : "0"((unsigned)(leaf)), "2"((unsigned)(subleaf)))
#define __cpuid(leaf, a, b, c, d) __cpuid_count(leaf, 0, a, b, c, d)

static inline unsigned __get_cpuid_max(unsigned base, unsigned *signature)
{
    unsigned a, b, c, d;
    __cpuid(base, a, b, c, d);
    if (signature) *signature = b;
    return a;
}

static inline int __get_cpuid_count(unsigned leaf, unsigned subleaf, unsigned *a,
                                    unsigned *b, unsigned *c, unsigned *d)
{
    unsigned x, y, z, w;
    unsigned limit = __get_cpuid_max(leaf & 0x80000000u, 0);
    if (!limit || leaf > limit) return 0;
    __cpuid_count(leaf, subleaf, x, y, z, w);
    *a = x;
    *b = y;
    *c = z;
    *d = w;
    return 1;
}

static inline int __get_cpuid(unsigned leaf, unsigned *a, unsigned *b, unsigned *c, unsigned *d)
{
    return __get_cpuid_count(leaf, 0, a, b, c, d);
}

static inline void __cpuidex(int out[4], int leaf, int subleaf)
{
    unsigned a, b, c, d;
    __cpuid_count(leaf, subleaf, a, b, c, d);
    out[0] = a;
    out[1] = b;
    out[2] = c;
    out[3] = d;
}

#endif
