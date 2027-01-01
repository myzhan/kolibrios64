/* Compile each half independently to catch symmetric calling-convention bugs. */
#include <emmintrin.h>
typedef float F __attribute__((vector_size(4*sizeof(float))));
typedef int I __attribute__((__vector_size__(16)));
typedef short S __attribute__((vector_size(16)));
typedef struct { F v; } Box;
typedef struct { double a,b; } Pair;
typedef union { F f; long low; } Mixed;
typedef struct { char c; I v; } Padded;
_Static_assert(sizeof(Padded)==32 && _Alignof(Padded)==16,"layout");
_Static_assert(__builtin_types_compatible_p(F,__m128),"typedef");
_Static_assert(!__builtin_types_compatible_p(I,__m128i),"element size");

Box transform(F, Pair, Box, F (*)(F));
__m128i ints(I, __m128i);
__m128d doubles(__m128d, __m128d);
Mixed mixed_vector(Mixed);
int spill(I,I,I,I,I,I,I,I,long,I,int);
int varied(F, ...);

#ifdef CALLER
static F twice(F x) { return x+x; }
int main(void)
{
    F f = {1,2,3,4};
    Pair p = {1.5,4.5};
    Box box;
    I i = {2,4,8,16}, j;
    __m128d d = {8,18}, e = {2,3};
    Mixed m;
    box.v = f;
    box = transform(f,p,box,twice);
    if (box.v[0]!=3 || box.v[1]!=6 || box.v[2]!=9 || box.v[3]!=12) return 11;
    j = (I)ints(i,_mm_setr_epi32(1,2,3,4));
    if (j[0]!=3 || j[1]!=6 || j[2]!=11 || j[3]!=20) return 12;
    d = doubles(d,e);
    if (d[0]!=12 || d[1]!=48) return 13;
    m.f = f;
    m = mixed_vector(m);
    if (m.f[0]!=1 || m.f[3]!=5) return 14;
    if (!spill(i,j,i,j,i,j,i,j,123,i,321)) return 15;
    if (!varied(f,i,j,i,j,i,j,i,j,i,987)) return 16;
    return 42;
}
#else
Box transform(F f, Pair p, Box a, F (*callback)(F))
{
    if (p.a!=1.5 || p.b!=4.5) return a;
    a.v = f + callback(a.v);
    return a;
}
__m128i ints(I a, __m128i b)
{
    S c = {2,3,4,5,6,7,8,9};
    S product = c*c;
    if (product[0]!=4 || product[7]!=81) return b;
    return (__m128i)((a | (I)b) + (a & (I)b));
}
__m128d doubles(__m128d a, __m128d b) { return a*b-a/b; }
Mixed mixed_vector(Mixed m) { m.f[3] += 1; return m; }
int spill(I a,I b,I c,I d,I e,I f,I g,I h,long x,I last,int y)
{
    return a[3]==16 && b[2]==11 && c[1]==4 && d[0]==3 && e[2]==8 &&
           f[1]==6 && g[0]==2 && h[3]==20 && last[3]==16 && x==123 && y==321;
}
int varied(F first, ...)
{
    __builtin_va_list ap;
    int k;
    __builtin_va_start(ap,first);
    for (k=0;k<9;++k) {
        I n = __builtin_va_arg(ap,I);
        if (n[3]!=(k&1 ? 20 : 16)) return 0;
    }
    k = __builtin_va_arg(ap,int);
    __builtin_va_end(ap);
    return k==987 && first[3]==4;
}
#endif
