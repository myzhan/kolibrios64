/* Run twice to catch lost task state after exit with an outstanding range. */
#include <sys/ksys.h>
#include <stdio.h>
#include <stdlib.h>
#define MIB (1024UL*1024)
#define FOUR (4096UL*MIB)
#define REQUIRE(test) do { if (!(test)) { printf("failed at %d\n",__LINE__); return 1; } } while (0)

static int diagnostics(void) {
    static unsigned char board[8192*2];
    ksys_kernel_version_t v;
    ksys_memory_info_t m;
    REQUIRE(sizeof(v)==16 && sizeof(m)==72);
    REQUIRE(_ksys_get_kernel_version(NULL)==-1 && _ksys_get_memory_info(NULL)==-1);
    REQUIRE(!_ksys_get_kernel_version(&v));
    REQUIRE(v.ABI_high==1 && !v.ABI_low && !v.reserved);
    long pages=_ksys_get_memory_info(&m);
    REQUIRE(pages>0 && pages==m.total_ram_pages && pages*4096UL>FOUR);
    REQUIRE(m.total_ram_pages*4==_ksys_get_full_ram() && m.free_ram_pages*4==_ksys_get_ram_size());
    REQUIRE(m.kernel_heap_free<=m.kernel_heap_size);
    REQUIRE(m.kernel_heap_largest_free_block<=m.kernel_heap_free);
    REQUIRE(m.kernel_heap_largest_alloc_block<=m.kernel_heap_size);
    REQUIRE(m.kernel_heap_free_blocks<=m.kernel_heap_total_blocks);
    _ksys_debug_putc('K');
    _ksys_debug_putc(0);
    _ksys_debug_putc((char)0xfe);
    long n=k64_call(13,38,(long)board,sizeof(board),0);
    for(long i=0;i+2<n;i++) {
        unsigned char *p=board+i*2;
        if(p[0]==1 && p[1]=='K' && p[2]==1 && p[3]==0 && p[4]==1 && p[5]==0xfe) {
            puts("diagnostic counters and debug bytes OK");
            return 0;
        }
    }
    return 1;
}

int main(void) {
    REQUIRE(!diagnostics());
    ksys_memory_info_t before,after;
    REQUIRE(_ksys_get_memory_info(&before)>0);
    size_t capacity=k64_block_capacity();
    REQUIRE(sizeof(size_t)==8 && capacity>=2*FOUR);
    REQUIRE(!k64_reserve(0) && !k64_reserve(capacity+1) && !malloc(~0UL));
    unsigned char *p=k64_reserve(FOUR+3*4096);
    REQUIRE(p && (unsigned long)p>FOUR);
    REQUIRE(!p[0] && !p[FOUR] && !p[FOUR-1]);
    REQUIRE(_ksys_get_memory_info(&after)>0 && after.page_faults>=before.page_faults+3);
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
