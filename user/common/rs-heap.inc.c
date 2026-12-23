/* The procedural texture and audio builders release their scratch planes
   between stages. Keep allocations aligned and coalesce adjacent holes. */
typedef struct Block { struct Block *next; unsigned size, used; } Block;
static Block *heap;
void *malloc(unsigned n) {
    n=(n+15)&~15u;
    for (Block *b=heap;b;b=b->next) {
        if (b->used) continue;
        while (b->next && !b->next->used) {
            b->size+=sizeof(Block)+b->next->size;
            b->next=b->next->next;
        }
        if (b->size<n) continue;
        if (b->size>n+sizeof(Block)) {
            Block *tail=(Block *)((char *)(b+1)+n);
            *tail=(Block){b->next,b->size-n-sizeof(Block),0};
            b->next=tail;
            b->size=n;
        }
        b->used=1;
        return memset(b+1,0,b->size);
    }
    rskos_exit();
    return NULL;
}
void free(void *p) { if (p) ((Block *)p)[-1].used=0; }
