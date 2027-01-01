/* One native block per allocation. The kernel zeroes every newly mapped
   frame in both physical pools, including frames reused after free. */
static void *heap_result(long address) {
    if (address<0) errno=address==-2 ? ENOMEM : EINVAL;
    return address>0 ? (void *)address : 0;
}
static void *heap_calloc(size_t count,size_t bytes) {
    if (bytes && count>(size_t)-1/bytes) {
        errno=ENOMEM;
        return 0;
    }
    return malloc(count*bytes);
}
#include "k64/_ansi.h"
#define _malloc_r(r,n) ((n) ? heap_result(k64_call(10,48,(long)(n),0,0)) : 0)
#define _free_r(r,p) do { if (p) k64_call(10,49,(long)(p),0,0); } while (0)
#define _realloc_r(r,p,n) heap_result(k64_call(10,50,(long)(p),(long)(n),0))
#define _calloc_r(r,count,size) heap_calloc(count,size)
