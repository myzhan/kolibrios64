/* K64 private blocks use newlib's public allocation signatures. */
#ifndef K64_MALLOC_H
#define K64_MALLOC_H
#include <stdlib.h>
void *memalign(size_t alignment,size_t size);
void *valloc(size_t size);
void *pvalloc(size_t size);
size_t malloc_usable_size(void *base);
void cfree(void *base);
#endif
