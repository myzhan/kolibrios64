/* Exercise native allocation heads and first-fit reuse without an
   over-allocation prefix. Run in both the on-demand CRT and libc.a. */
#include <malloc.h>
#include <memory.h>
#include <errno.h>
#include <stdio.h>
#include <sys/ksys.h>

#define PAGE 4096UL
#define SPAN (512*PAGE)
#define FOUR (1UL<<32)
#define CHECK(c) do { if (!(c)) { printf("allocation failure %d\n",__LINE__); return 1; } } while (0)
typedef unsigned char byte;

static size_t round_up(size_t n,size_t alignment) {
    return (n+alignment-1)&-alignment;
}

int main(void) {
    size_t cap=k64_block_capacity();
    CHECK(cap>=2*FOUR && sizeof(void*)==8);
    CHECK(!malloc_usable_size(NULL) && !k64_block_size(&cap));
    CHECK(k64_call(10,94,1,0,0)==-1 && k64_call(10,94,1,3,0)==-1);
    CHECK(k64_call(10,94,0,16,0)==-1 && k64_call(10,94,1,16,FOUR)==-1);
    CHECK(!k64_reserve_aligned(FOUR+PAGE,1) && !k64_reserve_aligned(16,cap+1));
    CHECK(!k64_reserve_aligned(1UL<<63,1));
    errno=0;
    CHECK(!aligned_alloc(64,65) && errno==EINVAL);
    CHECK(!memalign(0,1) && !memalign(24,1));
    CHECK(!calloc(FOUR,FOUR) && errno==ENOMEM);
    CHECK(!pvalloc(~0UL) && errno==ENOMEM);
    void *out=&cap;
    errno=42;
    CHECK(posix_memalign(&out,4,1)==EINVAL && out==&cap && errno==42);
    CHECK(posix_memalign(&out,24,1)==EINVAL && out==&cap && errno==42);
    CHECK(posix_memalign(&out,64,cap+1)==ENOMEM && out==&cap && errno==42);
    CHECK(!posix_memalign(&out,64,0) && !out && errno==42);

    /* The live sparse block starts before a candidate 2 MiB boundary
       and ends past it. Skipping the gap would overlap its interior. */
    byte *first=malloc(1);
    CHECK(first && malloc_usable_size(first)==PAGE);
    byte *bridge=k64_reserve(SPAN+PAGE);
    CHECK(bridge==first+PAGE);
    bridge[SPAN]=53;
    byte *limit=bridge+SPAN+PAGE;
    byte *p=memalign(SPAN,PAGE+1);
    CHECK(p && (size_t)p==round_up((size_t)limit,SPAN));
    CHECK(malloc_usable_size(p)==2*PAGE && !malloc_usable_size(p+PAGE));
    CHECK(!k64_block_size(p+3) && k64_call(10,95,(long)(p+PAGE),0,0)<0);
    CHECK(!p[0] && !p[2*PAGE-1] && bridge[SPAN]==53);
    byte *gap=malloc(PAGE);
    CHECK(gap==limit && gap<p);
    gap[0]=31;
    p[0]=73; p[PAGE]=71;
    CHECK(!k64_discard(p,0,1) && malloc_usable_size(p)==2*PAGE);
    CHECK(!p[0] && p[PAGE]==71 && gap[0]==31);
    CHECK(!reallocarray(p,FOUR,FOUR) && errno==ENOMEM && p[PAGE]==71);
    CHECK(!realloc(p,cap+1) && errno==ENOMEM && malloc_usable_size(p)==2*PAGE);
    byte *barrier=memalign(SPAN,1);
    CHECK(barrier==p+SPAN);
    barrier[0]=89;
    byte *moved=reallocarray(p,SPAN+1,1);
    CHECK(moved && moved!=p && !k64_block_size(p) && moved[PAGE]==71);
    CHECK(malloc_usable_size(moved)==SPAN+PAGE && barrier[0]==89);
    CHECK(realloc(moved,1)==moved && malloc_usable_size(moved)==PAGE);
    CHECK(!reallocf(moved,cap+1) && !k64_block_size(moved));
    free(barrier);
    free(gap);
    free(bridge);
    cfree(first);

    /* First-fit includes the alignment gap before the first live head.
       A failed second 8 GiB alignment must not alter the first one. */
    p=k64_reserve_aligned(2*FOUR,FOUR+1);
    CHECK(p && !((size_t)p%(2*FOUR)) && k64_block_size(p)==FOUR+PAGE);
    CHECK(!k64_reserve_aligned(2*FOUR,1));
    p[FOUR]=57;
    CHECK(!k64_discard(p,FOUR,PAGE) && !p[FOUR]);
    CHECK(!realloc(p,0) && !malloc_usable_size(p));
    p=aligned_alloc(65536,65536);
    CHECK(p && !((size_t)p&65535) && malloc_usable_size(p)==65536);
    memset(p,0x5a,65536);
    free(p);
    CHECK(!posix_memalign(&out,SPAN,37) && out && !((size_t)out&(SPAN-1)));
    free(out);
    p=valloc(PAGE+1);
    CHECK(p && !((size_t)p&(PAGE-1)) && malloc_usable_size(p)==2*PAGE);
    free(p);
    p=pvalloc(0);
    CHECK(p && malloc_usable_size(p)==PAGE);
    free(p);
    p=calloc(1024,64);
    CHECK(p && malloc_usable_size(p)==65536);
    for(size_t i=0;i<65536;i++) CHECK(!p[i]);
    free(p);
    p=k64_reserve(cap);
    CHECK(p && k64_block_size(p)==cap);
    free(p);
    puts("aligned native blocks OK");
    return 0;
}
