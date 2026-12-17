// Build together with library.c. End sentinels exercise the count contract.
#include <assert.h>
#include <math.h>
#include "qs.h"

#define TEST(name,type) do {                                      \
    type a[1026];                                                 \
    name(0,0);                                                    \
    a[0]=11; a[1025]=12;                                          \
    for(int i=1;i<=1024;i++) a[i]=(type)((i*347)%257-128);         \
    name(a+1,1024);                                               \
    for(int i=2;i<=1024;i++) assert(a[i-1]<=a[i]);                 \
    assert(a[0]==11 && a[1025]==12);                              \
    name(a+1,1024);                                               \
    for(int i=2;i<=1024;i++) assert(a[i-1]<=a[i]);                 \
    for(int i=1;i<=1024;i++) a[i]=11;                             \
    name(a+1,1024);                                               \
    for(int i=1;i<=1024;i++) assert(a[i]==11);                    \
} while(0)

int main(void) {
    TEST(qsi,int);
    TEST(qss,short);
    TEST(qsc,char);
    TEST(qsui,unsigned);
    TEST(qsus,unsigned short);
    TEST(qsuc,unsigned char);
    TEST(qsf,float);
    TEST(qsd,double);
    float a[]={NAN,1,-1,NAN,-INFINITY,INFINITY};
    qsf(a,6);
    assert(a[0]==-INFINITY && a[1]==-1 && a[2]==1 && a[3]==INFINITY);
    assert(isnan(a[4]) && isnan(a[5]));
    return 0;
}
