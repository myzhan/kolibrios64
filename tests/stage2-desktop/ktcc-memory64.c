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

/* A compact reservation must survive splitting at every bitmap word
 * boundary, reuse of the discarded suffix and an unaligned move. */
static int sparse_index(size_t capacity) {
    ksys_memory_info_t before,held;
    const size_t page=4096, span=512*page;
    REQUIRE(_ksys_get_memory_info(&before)>0);
    unsigned char *p=k64_reserve(capacity);
    REQUIRE(p && !k64_reserve(page) && !malloc(1));
    REQUIRE(_ksys_get_memory_info(&held)>0);
    long cost=(long)before.free_ram_pages-(long)held.free_ram_pages;
    REQUIRE(cost==1);
    /* Keep one mapping to anchor the paging hierarchy. Fault a single
     * page in each of 64 other leaves, then decommit a range that also
     * contains thousands of never-touched 2 MiB spans. */
    p[FOUR]=91;
    REQUIRE(_ksys_get_memory_info(&before)>0);
    for(unsigned i=1;i<=64;i++) p[FOUR+i*span+(i*61%512)*page]=i;
    REQUIRE(!k64_discard(p,FOUR+span,capacity-FOUR-span));
    REQUIRE(!k64_discard(p,FOUR+span+page,capacity-FOUR-span-2*page));
    REQUIRE(_ksys_get_memory_info(&held)>0);
    long retained=(long)before.free_ram_pages-(long)held.free_ram_pages;
    printf("discard retained pages %ld\n",retained);
    REQUIRE(retained==0 && p[FOUR]==91);
    for(unsigned i=1;i<=64;i++) REQUIRE(!p[FOUR+i*span+(i*61%512)*page]);
    REQUIRE(!k64_discard(p,FOUR,capacity-FOUR));
    /* This shortens an implicit leaf, then places a new head after it. */
    REQUIRE(realloc(p,FOUR+65*page)==p);
    unsigned char *q=malloc(page);
    REQUIRE(q==p+FOUR+65*page);
    q[0]=71;
    REQUIRE(!p[FOUR] && !p[FOUR+63*page] && !p[FOUR+64*page]);
    p[FOUR+64*page]=11;
    REQUIRE(!k64_discard(p,FOUR+64*page,page));
    REQUIRE(!p[FOUR+64*page] && q[0]==71);
    free(q);
    free(p);
    printf("sparse index pages %ld\n",cost);

    /* An implicit prefix followed by a backed suffix has no new head.
     * Shrink through both, then force a split from a page fault. */
    size_t ends[]={1,63,64,65,127,255,511,512};
    for(int k=0;k<8;k++) {
        size_t n=span+ends[k]*page;
        p=k64_reserve(2*span);
        REQUIRE(p && realloc(p,n)==p && realloc(p,n+page)==p);
        p[n]=0x71;
        REQUIRE(realloc(p,n)==p);
        REQUIRE(!p[n-1] && !p[span]);
        p[n-1]=0x34;
        REQUIRE(realloc(p,n+page)==p && !p[n] && p[n-1]==0x34);
        free(p);
    }

    /* A dense continuation can be discarded into a short prefix. A
     * backed suffix and a second allocation head must both survive. */
    p=malloc(2*span+401*page);
    REQUIRE(p);
    q=malloc(page);
    REQUIRE(q==p+2*span+401*page);
    p[span+64*page]=17;
    p[2*span+400*page]=23;
    q[0]=31;
    REQUIRE(_ksys_get_memory_info(&before)>0);
    REQUIRE(!k64_discard(p,span,64*page));
    REQUIRE(_ksys_get_memory_info(&held)>0);
    REQUIRE(held.free_ram_pages==before.free_ram_pages+64);
    REQUIRE(!k64_discard(p,2*span+64*page,1));
    REQUIRE(!k64_discard(p,2*span,64*page));
    REQUIRE(!p[span+63*page] && p[span+64*page]==17);
    REQUIRE(!p[2*span+64*page] && p[2*span+400*page]==23 && q[0]==31);
    REQUIRE(!k64_discard(p,2*span,401*page) && q[0]==31);
    REQUIRE(realloc(q,2*page)==q && q[0]==31 && !q[page]);
    free(q);
    free(p);

    /* Source and destination directory entries do not line up.
     * Cloning the untouched interior must not allocate a leaf per span. */
    const size_t n=1024*MIB;
    p=k64_reserve(n);
    q=malloc(page);
    REQUIRE(p && q==p+n);
    p[0]=13; p[511*MIB]=42; p[n-1]=99; q[0]=37;
    REQUIRE(_ksys_get_memory_info(&before)>0);
    unsigned char *moved=realloc(p,n+page);
    REQUIRE(moved==q+page && moved[0]==13 && moved[511*MIB]==42);
    REQUIRE(moved[n-1]==99 && !moved[n] && q[0]==37);
    REQUIRE(_ksys_get_memory_info(&held)>0);
    REQUIRE(held.free_ram_pages+32>=before.free_ram_pages);
    REQUIRE(!moved[span-page] && !moved[span] && !moved[789*MIB]);
    free(moved);
    free(q);
    p=k64_reserve(capacity);
    REQUIRE(p && !p[capacity-1]);
    free(p);
    puts("compact reservations OK");
    return 0;
}

int main(void) {
    REQUIRE(!diagnostics());
    ksys_memory_info_t before,after;
    REQUIRE(_ksys_get_memory_info(&before)>0);
    size_t capacity=k64_block_capacity();
    REQUIRE(sizeof(size_t)==8 && capacity>=2*FOUR);
    REQUIRE(!sparse_index(capacity));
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
