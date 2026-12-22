// One private block per browser. Offsets stay valid when the allocator
// moves the block. Records include both URL and payload in the budget.
typedef unsigned dword;
typedef unsigned long addr, qword;
typedef unsigned char byte;
typedef struct {
    byte *data;
    dword used, capacity;
} Assets;
typedef struct {
    qword deadline;
    dword stride, kind, key_size, size;
} Entry;
_Static_assert(sizeof(Assets)==16 && sizeof(Entry)==24, "cache ABI");
_Static_assert(__builtin_offsetof(Entry,stride)==8 && __builtin_offsetof(Entry,kind)==12, "trim ABI");

#include "cache-trim.h"

extern long asset_resize(Assets *assets, dword capacity);

static void copy_bytes(byte *out, const byte *in, dword size) {
    while (size--) *out++=*in++;
}

dword asset_lookup(Assets *a, const byte *url, dword key, dword kind, qword now, byte *out) {
    for (dword pos=0;pos<a->used;) {
        Entry *e=(Entry *)(a->data+pos);
        pos+=e->stride;
        if (e->deadline<=now || e->kind!=kind || e->key_size!=key) continue;
        const byte *name=(const byte *)(e+1);
        dword i=0;
        while (i<key && name[i]==url[i]) ++i;
        if (i!=key) continue;
        if (!out) {
            e->deadline=0; // F5 invalidates the matching resource only.
            return 0;
        }
        copy_bytes(out,name+key,e->size);
        return e->size;
    }
    return 0;
}

// The request metadata is populated by cache_lookup, before the transfer.
typedef struct {
    qword start, deadline;
    dword key, kind;
} Request;
void asset_store(Assets *a, const Request *r, const byte *url, const byte *body, dword size) {
    if (!size || (r->kind!=CACHE_SHEET && size>IMG_CACHE_BIG) ||
        size>1048576 || r->key>4095 || r->deadline<=r->start) return;
    dword need=(sizeof(Entry)+r->key+size+7)&~7u;
    dword total=cache2_trim((addr)a->data,a->used,need,r->kind,r->start);
    if (total!=a->used) {
        dword dest=0;
        for (dword pos=0;pos<a->used;) {
            Entry *e=(Entry *)(a->data+pos);
            dword n=e->stride;
            if (e->deadline) {
                if (dest!=pos) copy_bytes(a->data+dest,a->data+pos,n);
                dest+=n;
            }
            pos+=n;
        }
        a->used=dest;
    }
    if (total+need>IMG_CACHE_LIMIT) return;
    if (total+need>a->capacity) {
        dword capacity=a->capacity ? a->capacity : 16384;
        while (capacity<total+need) capacity*=2;
        long base=asset_resize(a,capacity);
        if (base<=0) return;
        a->data=(byte *)base;
        a->capacity=capacity;
    }
    Entry *e=(Entry *)(a->data+total);
    e->deadline=r->deadline;
    e->stride=need;
    e->key_size=r->key;
    e->kind=r->kind;
    e->size=size;
    byte *name=(byte *)(e+1);
    copy_bytes(name,url,r->key);
    copy_bytes(name+r->key,body,size);
    a->used=total+need;
}
