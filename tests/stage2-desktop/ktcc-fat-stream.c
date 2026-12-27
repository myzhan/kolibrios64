/* Guest timing includes the kernel's 4 KiB bounce buffer and user copy.
 * Check every byte outside the timed interval. */
#include <stdio.h>
#include <stdlib.h>
typedef struct { long status; unsigned long value; } Pair;
extern Pair k64_call6(long,long,long,long,long,long,long);
long k64_call(long,long,long,long,long);
#define LENGTH (4*1024*1024+123)
static unsigned long cycles(void) {return k64_call6(13,113,0,0,0,0,0).value;}
static int match(unsigned char *data,unsigned pos,unsigned length) {
    for(unsigned i=0;i<length;i++) {
        unsigned x=i+pos;
        if(data[i]!=(unsigned char)(x*7+(x>>9)*5+(x>>17))) return 0;
    }
    return 1;
}
int main(void) {
    unsigned char *p=malloc(LENGTH+4096);
    if(!p) return 1;
    long fd=k64_call(4,(long)"/stream.dat",0,0,0);
    if(fd<0) return 2;
    for(int i=0;i<3;i++) {
        if(k64_call(7,fd,0,0,0)) return 3;
        unsigned long start=cycles();
        long n=k64_call(5,fd,(long)p,LENGTH+4096,0);
        unsigned long elapsed=cycles()-start;
        if(n!=LENGTH || k64_call(5,fd,(long)p,1,0) || !match(p,0,LENGTH)) return 4;
        printf("cycles %lu\n",elapsed);
    }
    unsigned positions[]={2048,512,13,1000000,0};
    for(int j=0;j<5;j++) {
        unsigned x=positions[j];
        if(k64_call(7,fd,x,0,0)!=x) return 5;
        if(k64_call(5,fd,(long)p,511,0)!=511) return 6;
        if(k64_call(5,fd,(long)(p+511),1,0)!=1) return 7;
        if(k64_call(7,fd,-1,0,0)!=-1) return 8;
        if(k64_call(5,fd,(long)(p+512),8193,0)!=8193 || !match(p,x,8705)) return 9;
    }
    if(k64_call(6,fd,0,0,0)) return 10;
    fd=k64_call(4,(long)"/other.dat",0,0,0);
    if(fd<0 || k64_call(5,fd,(long)p,1,0)!=1 || p[0]!=43) return 11;
    free(p);
    return 0;
}
