#include <assert.h>
#include <float.h>
#include <inttypes.h>
#include <setjmp.h>
#include <stdio.h>
#include <string.h>

static jmp_buf outer,inner;
static volatile int phase;

static void jump(int depth,int value)
{
    volatile unsigned long frame[32];
    frame[0]=(unsigned long)outer;
    if (depth) jump(depth-1,value);
    else longjmp(inner,value);
    assert(!"longjmp returned");
}

static void nested(void)
{
    switch (setjmp(inner)) {
    case 0:
        phase=1;
        jump(7,0);
        break;
    case 1:
        assert(phase==1);
        phase=2;
        jump(3,-17);
        break;
    case -17:
        assert(phase==2);
        phase=3;
        longjmp(outer,0x12345678);
        break;
    }
    assert(!"failed to restore inner context");
}

int main(void)
{
    if (setjmp(outer)==0x12345678) assert(phase==3);
    else {
        assert(!phase);
        nested();
    }
    assert((uintptr_t)&outer>UINT32_MAX && outer[0].__jb[6]>UINT32_MAX);
    char text[128];
    snprintf(text,sizeof(text),"%" PRId64 " %" PRIuMAX " %" PRIxPTR,
             INT64_MIN,UINTMAX_MAX,(uintptr_t)0x123456789abcdef0UL);
    assert(!strcmp(text,"-9223372036854775808 18446744073709551615 123456789abcdef0"));
    int64_t a;
    uintmax_t b;
    uintptr_t p;
    assert(sscanf(text,"%" SCNd64 " %" SCNuMAX " %" SCNxPTR,&a,&b,&p)==3);
    assert(a==INT64_MIN && b==UINTMAX_MAX && p==0x123456789abcdef0UL);
    int8_t i;
    uint16_t u;
    assert(sscanf("-128 65535","%" SCNd8 " %" SCNu16,&i,&u)==2);
    assert(i==INT8_MIN && u==UINT16_MAX);
    imaxdiv_t parts=imaxdiv(-83,10);
    assert(imaxabs(parts.quot)==8 && parts.rem==-3);
    assert(strtoumax("ffffffffffffffff",NULL,16)==UINTMAX_MAX);
    assert(strtoimax("-4294967296",NULL,10)==-4294967296L);
    assert(FLT_RADIX==2 && FLT_MANT_DIG==24 && DBL_MANT_DIG==53 && LDBL_MANT_DIG==64);
    volatile float f=FLT_MAX;
    volatile double d=DBL_MAX;
    volatile long double l=LDBL_MIN,m=LDBL_MAX,t=LDBL_TRUE_MIN;
    volatile float nan=NAN;
    assert(f>1.0e38f && d>1.0e308 && l>0 && l<DBL_MIN);
    assert(m>d && m<INFINITY && t>0 && t<l);
    assert(nan!=nan && INFINITY>d);
    puts("KTCC headers OK");
    return 0;
}
