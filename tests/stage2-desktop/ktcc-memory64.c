/* Run twice to catch lost task state after exit with an outstanding range. */
#include <kolibri.h>
#include <stdio.h>
#include <stdlib.h>
#define MIB (1024UL*1024)
#define FOUR (4096UL*MIB)
#define REQUIRE(test) do { if (!(test)) { printf("failed at %d\n",__LINE__); return 1; } } while (0)

int main(void) {
    size_t capacity=k64_block_capacity();
    REQUIRE(sizeof(size_t)==8 && capacity>=2*FOUR);
    REQUIRE(!k64_reserve(0) && !k64_reserve(capacity+1) && !malloc(~0UL));
    unsigned char *p=k64_reserve(FOUR+3*4096);
    REQUIRE(p && (unsigned long)p>FOUR);
    REQUIRE(!p[0] && !p[FOUR] && !p[FOUR-1]);
    p[0]=13; p[FOUR]=37; p[FOUR-1]=21; p[FOUR+8192]=42;
    REQUIRE(p[0]==13 && p[FOUR-1]==21 && p[FOUR]==37);
    REQUIRE(!k64_discard(p,FOUR+5,1) && !p[FOUR] && p[0]==13);
    REQUIRE(k64_discard(p,FOUR+8192,4097)<0);
    REQUIRE(p[FOUR+8192]==42);
    /* This allocation's head itself has a page index beyond 4 GiB. */
    unsigned char *q=malloc(4097);
    REQUIRE(q && (unsigned long)q>=(unsigned long)p+FOUR+3*4096);
    q[4096]=71;
    REQUIRE(!realloc(p,capacity) && p[0]==13 && q[4096]==71);
    REQUIRE(!k64_discard(q,0,4096) && !q[0] && q[4096]==71);
    REQUIRE(realloc(q,3*4096)==q && q[4096]==71 && !q[8192]);
    REQUIRE(!k64_discard(p,FOUR-4096,8192));
    FILE *f=fopen("/input.dat","rb");
    REQUIRE(f && fread(p+FOUR-4,1,8,f)==8 && !fclose(f));
    REQUIRE(p[FOUR-4]=='K' && p[FOUR+3]=='4' && p[0]==13);
    REQUIRE(realloc(p,4096)==p && p[0]==13 && q[4096]==71);
    free(p);
    free(q);
    /* A forced move preserves a hole on the far side of a metadata leaf. */
    p=k64_reserve(6*MIB);
    q=malloc(4096);
    REQUIRE(p && q);
    p[0]=7; p[5*MIB]=11; q[0]=97;
    unsigned char *r=realloc(p,9*MIB);
    REQUIRE(r && r!=p && r[0]==7 && r[5*MIB]==11 && q[0]==97);
    REQUIRE(!r[3*MIB] && !r[9*MIB-1]);
    free(r);
    free(q);
    p=malloc(260*MIB+1);
    REQUIRE(p && !p[260*MIB]);
    p[260*MIB]=83;
    r=realloc(p,272*MIB);
    REQUIRE(r && r[260*MIB]==83 && !r[272*MIB-1]);
    free(r);
    p=k64_reserve(FOUR+1);
    REQUIRE(p && !p[FOUR]);
    puts("64-bit blocks OK");
    return 0;
}
