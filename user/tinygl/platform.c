// Freestanding Kos64 backend for Fabrice Bellard's TinyGL.
// One private heap per client, allocated blocks are 16-byte aligned.
typedef struct Block { size_t size; struct Block *next; } Block;
static size_t arena_size;
static Block *available;
void *malloc(size_t n) {
    if (n>arena_size-sizeof(Block)) exit(1);
    n=((n+15)&~(size_t)15)+sizeof(Block);
    for(Block **link=&available;*link;link=&(*link)->next) {
        Block *b=*link;
        if (b->size<n) continue;
        if (b->size>=n+sizeof(Block)+16) {
            Block *rest=(Block *)((unsigned char *)b+n);
            rest->next=b->next;
            rest->size=b->size-n;
            b->size=n;
            *link=rest;
        } else *link=b->next;
        return b+1;
    }
    exit(1);
}
void free(void *ptr) {
    if (!ptr) return;
    Block *b=(Block *)ptr-1,*left=NULL,**link=&available;
    while (*link && (unsigned char *)*link<(unsigned char *)b) {
        left=*link;
        link=&left->next;
    }
    b->next=*link;
    *link=b;
    if (b->next && (unsigned char *)b+b->size==(unsigned char *)b->next) {
        b->size+=b->next->size;
        b->next=b->next->next;
    }
    if (left && (unsigned char *)left+left->size==(unsigned char *)b) {
        left->size+=b->size;
        left->next=b->next;
    }
}
void *calloc(size_t count,size_t size) {
    if (size && count>arena_size/size) exit(1);
    unsigned char *p=malloc(count*size);
    __builtin_memset(p,0,count*size);
    return p;
}
void tgl_open(unsigned *pixels,int width,int height,void *arena,size_t bytes) {
    arena_size=bytes;
    available=(Block *)arena;
    available->size=arena_size;
    available->next=NULL;
    ZBuffer *zb=ZB_open(width,height,ZB_MODE_RGBA,0,NULL,NULL,pixels);
    if (!zb) exit(1);
    zb->pbuf=pixels;
    glInit(zb);
}

// The asm_fork exposes glDrawArrays, the C tree only has glArrayElement.
void glDrawArrays(GLenum mode,GLint first,GLsizei count) {
    if (first<0 || count<=0 || count>0x7fffffff-first) return;
    glBegin(mode);
    for(int i=0;i<count;i++) glArrayElement(first+i);
    glEnd();
}
