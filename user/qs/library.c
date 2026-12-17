// From programs/develop/libraries/qs/qs.c (Albom, based on algolist.manual.ru).
// The sample passes the element count, yet qs.c uses n as the last index.
// Keep the original partition loop, correcting the right bound and recursing
// only into the shorter side so even unbalanced partitions have bounded stack.
#include "qs.h"
#define BEFORE(x,y) ((x)<(y))
#define BEFORE_FP(x,y) ((x)<(y) || (__builtin_isnan(y) && !__builtin_isnan(x)))
#define SORT(name,type,less)                     \
void name(type *a,int n) {                       \
    while (n>1) {                                \
        int i=0,j=n-1;                           \
        type temp,p=*(a+(j>>1));                 \
        do {                                     \
            while (less(*(a+i),p)) i++;          \
            while (less(p,*(a+j))) j--;          \
            if (i<=j) {                          \
                temp=*(a+i);                     \
                *(a+i)=*(a+j);                   \
                *(a+j)=temp;                     \
                i++;                             \
                j--;                             \
            }                                    \
        } while (i<=j);                          \
        if (j+1<n-i) {                           \
            if (j>0) name(a,j+1);                \
            a+=i;                                \
            n-=i;                                \
        } else {                                 \
            if (n-i>1) name(a+i,n-i);            \
            n=j+1;                               \
        }                                        \
    }                                            \
}

SORT(qsi,int,BEFORE)
SORT(qss,short,BEFORE)
SORT(qsc,char,BEFORE)
SORT(qsui,unsigned,BEFORE)
SORT(qsus,unsigned short,BEFORE)
SORT(qsuc,unsigned char,BEFORE)
SORT(qsf,float,BEFORE_FP)
SORT(qsd,double,BEFORE_FP)
