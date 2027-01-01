/* Compile once with Clang's vector types and once with the installed KTCC
   headers. Only aligned byte buffers cross the compiler ABI boundary. */
#include <smmintrin.h>

#ifndef __SSE2__
#error x86-64 requires SSE2
#endif

#ifdef ORACLE
#define probe reference
#else
_Static_assert(sizeof(__m128i)==16 && _Alignof(__m128i)==16,"integer vector layout");
_Static_assert(sizeof(__m128)==16 && _Alignof(__m128)==16,"float vector layout");
_Static_assert(sizeof(__m128d)==16 && _Alignof(__m128d)==16,"double vector layout");
#endif

int probe(unsigned char *out, const unsigned char *src, int n)
{
    unsigned char *start=out;
    __m128i a=_mm_load_si128((const __m128i *)src);
    __m128i b=_mm_loadu_si128((const __m128i *)(src+5));
    __m128 f=_mm_set_ps(23.5f,-2.75f,9.625f,-1.75f);
    __m128 g=_mm_setr_ps(1.25f,2.0f,3.25f,4.0f);
    __m128d d=_mm_set1_pd(3.125), e=_mm_set1_pd(-7.5);
    unsigned i;
#define V(x) do { _mm_store_si128((__m128i *)out,(x)); out+=16; } while(0)
#define F(x) do { _mm_store_ps((float *)out,(x)); out+=16; } while(0)
#define D(x) do { _mm_store_pd((double *)out,(x)); out+=16; } while(0)
#define I(x) V(_mm_cvtsi32_si128((x)))
    V(_mm_setzero_si128());
    V(_mm_set1_epi8(n)); V(_mm_set1_epi16(-n)); V(_mm_set1_epi32(n));
    V(_mm_set_epi32(n,2,3,4)); V(_mm_setr_epi32(n,2,3,4));
    V(_mm_shuffle_epi32(a,_MM_SHUFFLE(1,3,2,0))); V(_mm_shuffle_epi8(a,b));
    V(_mm_slli_epi16(a,5)); V(_mm_slli_epi32(a,31)); V(_mm_slli_epi64(a,39));
    V(_mm_srli_epi16(b,15)); V(_mm_srli_epi32(b,3)); V(_mm_srli_epi64(b,48));
    V(_mm_srai_epi16(b,9)); V(_mm_srai_epi32(b,17));
    V(_mm_slli_si128(a,4)); V(_mm_srli_si128(b,3));
    V(_mm_and_si128(a,b)); V(_mm_andnot_si128(a,b)); V(_mm_or_si128(a,b)); V(_mm_xor_si128(a,b));
    V(_mm_mul_epu32(a,b)); V(_mm_mullo_epi32(a,b)); V(_mm_mullo_epi16(a,b));
    V(_mm_mulhi_epi16(a,b)); V(_mm_mulhi_epu16(a,b)); V(_mm_madd_epi16(a,b));
    V(_mm_maddubs_epi16(a,b)); V(_mm_mulhrs_epi16(a,b));
    V(_mm_packs_epi32(a,b)); V(_mm_packs_epi16(a,b)); V(_mm_packus_epi16(a,b));
    V(_mm_add_epi8(a,b)); V(_mm_add_epi16(a,b)); V(_mm_add_epi32(a,b)); V(_mm_add_epi64(a,b));
    V(_mm_sub_epi8(a,b)); V(_mm_sub_epi16(a,b)); V(_mm_sub_epi32(a,b)); V(_mm_sub_epi64(a,b));
    V(_mm_cmpeq_epi8(a,b)); V(_mm_cmpeq_epi16(b,b)); V(_mm_cmpeq_epi32(a,b)); V(_mm_cmpeq_epi64(a,a));
    V(_mm_cmpgt_epi8(a,b)); V(_mm_cmpgt_epi16(a,b)); V(_mm_cmpgt_epi32(a,b));
    V(_mm_unpacklo_epi8(a,b)); V(_mm_unpacklo_epi16(a,b)); V(_mm_unpacklo_epi32(a,b)); V(_mm_unpacklo_epi64(a,b));
    V(_mm_unpackhi_epi8(a,b)); V(_mm_unpackhi_epi16(a,b)); V(_mm_unpackhi_epi32(a,b)); V(_mm_unpackhi_epi64(a,b));
    V(_mm_max_epu32(a,b)); V(_mm_min_epu32(a,b)); V(_mm_max_epi32(a,b)); V(_mm_min_epi32(a,b));
    V(_mm_max_epu16(a,b)); V(_mm_min_epu16(a,b)); V(_mm_max_epi8(a,b)); V(_mm_min_epi8(a,b));
    I(_mm_cvtsi128_si32(a)); I(_mm_movemask_epi8(b));
    F(_mm_setzero_ps()); F(_mm_set1_ps(13.5f)); F(_mm_set_ps1(-5.5f));
    F(_mm_add_ps(f,g)); F(_mm_sub_ps(f,g)); F(_mm_div_ps(f,g)); F(_mm_mul_ps(f,g));
    F(_mm_min_ps(f,g)); F(_mm_max_ps(f,g)); F(_mm_and_ps(f,g)); F(_mm_andnot_ps(f,g));
    F(_mm_or_ps(f,g)); F(_mm_xor_ps(f,g)); F(_mm_shuffle_ps(f,g,0x4e));
    I(_mm_cvt_ss2si(f)); I(_mm_cvtss_si32(g)); I(_mm_cvttss_si32(f)); I(_mm_movemask_ps(f));
    D(_mm_setzero_pd()); D(_mm_mul_pd(d,e)); D(_mm_add_pd(d,e)); D(_mm_div_pd(d,e)); D(_mm_sub_pd(d,e));
    _mm_stream_si128((__m128i *)out,a);
    _mm_stream_ps((float *)(out+16),f);
    _mm_sfence();
    out+=32;
    V(_mm_stream_load_si128((__m128i *)(out-32)));
    F(_mm_load_ps((float *)(out-32)));
    D(_mm_load_pd((double *)(out-32)));
    _mm_storeu_si128((__m128i *)(out+1),b);
    _mm_storeu_ps((float *)(out+19),_mm_loadu_ps((const float *)(src+1)));
    _mm_storeu_pd((double *)(out+37),_mm_loadu_pd((const double *)(src+7)));
    _mm_store_ss((float *)(out+56),_mm_load_ss((const float *)src));
    _mm_mfence(); _mm_lfence(); _mm_pause();
    out+=64;
    i=0;
    V(_mm_set1_epi8(i++));
    return i==1 ? (int)(out-start) : -1;
}
#ifndef ORACLE
#include <string.h>
int reference(unsigned char *,const unsigned char *,int);
static unsigned char in[32] __attribute__((aligned(16)));
static unsigned char x[2048] __attribute__((aligned(16)));
static unsigned char y[2048] __attribute__((aligned(16)));
int main(void)
{
    for(int n=0;n<128;n++){
        for(int i=0;i<32;i++) in[i]=n*71+i*43+(i>>2);
        int m=probe(x,in,n), k=reference(y,in,n);
        if(m!=k || m<=0 || m>sizeof x) return 1;
        for(int i=0;i<m;i++) if(x[i]!=y[i]) return 100+i/16;
    }
    return 42;
}
#endif
