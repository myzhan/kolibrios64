/* The tokenizer builds thousands of short-lived dictionaries. Their
 * 72-byte entries and the 32-byte register arrays would waste almost
 * half each power-of-two allocation. Pack small buffers in a private
 * heap, leaving the process block arena for page-sized VM arrays. */
typedef struct block {
    struct block *next;
    size_t bytes;
} Block;
enum { SMALL_LIMIT=16384, QUANTUM=16, PAGE_SIZE=4096, EXTENT=65536 };
static Block *bins[SMALL_LIMIT/QUANTUM+1];
static unsigned char *arena;
static size_t used_bytes, reserved_bytes;

void *malloc(size_t n) {
    if (n>32UL*1024*1024-sizeof(Block)) return NULL;
    size_t size=(n+sizeof(Block)+QUANTUM-1)&~(size_t)(QUANTUM-1);
    Block *b;
    if (size>SMALL_LIMIT) {
        size=(size+PAGE_SIZE-1)&~(size_t)(PAGE_SIZE-1);
        long address=call(10,48,size,0,0);
        if (address<=0) return NULL;
        b=(Block*)address;
    } else if ((b=bins[size/QUANTUM])) {
        bins[size/QUANTUM]=b->next;
    } else {
        if (used_bytes+size>reserved_bytes) {
            long base=call(13,57,reserved_bytes+EXTENT,0,0);
            if (base<=0) return NULL;
            arena=(unsigned char*)base;
            reserved_bytes+=EXTENT;
        }
        b=(Block*)(arena+used_bytes);
        used_bytes+=size;
    }
    b->bytes=size;
    return b+1;
}
void free(void *p) {
    if (!p) return;
    Block *b=(Block*)p-1;
    if (b->bytes>SMALL_LIMIT) call(10,49,b,0,0);
    else {
        size_t i=b->bytes/QUANTUM;
        b->next=bins[i];
        bins[i]=b;
    }
}
