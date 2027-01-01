/* Keep exact kernel bases even for alignments larger than a page.
   Padding does not consume frames or need an in-band allocation header. */
long k64_call(long,long,long,long,long);
void free(void *);
void *realloc(void *,size_t);

static int power_of_two(size_t n) {
    return n && !(n&(n-1));
}

void *memalign(size_t alignment,size_t bytes) {
    if (!power_of_two(alignment)) { errno=EINVAL; return 0; }
    if (!bytes) return 0;
    long base=k64_call(10,94,bytes,alignment,0);
    if (base<=0) { errno=ENOMEM; return 0; }
    return (void *)base;
}

void *aligned_alloc(size_t alignment,size_t bytes) {
    if (!power_of_two(alignment) || (bytes&(alignment-1))) {
        errno=EINVAL;
        return 0;
    }
    return memalign(alignment,bytes);
}

int posix_memalign(void **out,size_t alignment,size_t bytes) {
    if (!out || alignment<sizeof(void *) || !power_of_two(alignment)) return EINVAL;
    long base=bytes ? k64_call(10,94,bytes,alignment,0) : 0;
    if (base<0) return ENOMEM;
    *out=(void *)base;
    return 0;
}

void *valloc(size_t bytes) { return memalign(4096,bytes); }
void *pvalloc(size_t bytes) {
    /* The native allocator already rounds nonzero lengths to pages. */
    return valloc(bytes ? bytes : 4096);
}
size_t malloc_usable_size(void *base) {
    long bytes=base ? k64_call(10,95,(long)base,0,0) : 0;
    return bytes>0 ? bytes : 0;
}
void cfree(void *base) { free(base); }

void *reallocf(void *base,size_t bytes) {
    void *result=realloc(base,bytes);
    if (!result && bytes) free(base);
    return result;
}
void *reallocarray(void *base,size_t count,size_t size) {
    if (size && count>(size_t)-1/size) { errno=ENOMEM; return 0; }
    return realloc(base,count*size);
}
