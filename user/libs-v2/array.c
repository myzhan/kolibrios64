// Native port of libs_v2/array.c by Pavel Yakovlev, 2015.
#include "array.h"
extern long native_call(long,long,long,long,long);
#define BLOCK(op,arg) native_call(10,op,(long)(arg),0,0)
typedef struct {
    const byte *key;
    void *data;
    dword type,hash,size;
} Entry;
enum { STRING=1, BINARY=2, INTEGER=3 };
struct Array {
    dword count,capacity;
    Entry entries[];
};
static dword length(const char *s) {
    dword n=0;
    while(s[n]) n++;
    return n;
}
// The original string hash folds trailing bytes into all four octets.
// Advance past byte four before the fold for binary keys too.
dword hash_binary(const void *data,dword size) {
    const byte *p=data;
    dword hash=0;
    for(dword i=0;i<size && i<4;i++) hash|=(dword)p[i]<<(24-i*8);
    byte tail=0;
    for(dword i=4;i<size;i++) tail^=p[i];
    return hash^((dword)tail*0x01010101u);
}
dword hash_string(const char *s) { return hash_binary(s,length(s)); }
dword hash_integer(dword dec)
{
    dword tmp = dec;
    tmp <<= 16;
    tmp ^= 0xFFFFFFFF;
    dec &= tmp;
    dec ^= dec>>5;
    dec += dec<<3;
    dec ^= dec>>13;
    tmp = dec<<9;
    tmp ^= 0xFFFFFFFF;
    dec += tmp;
    dec ^= dec>>17;
    return dec;
}

static int equal(const byte *a,const byte *b,dword n) {
    while(n--) if(*a++!=*b++) return 0;
    return 1;
}
static Entry *slot(Array *a,dword type,const void *key,dword size,dword hash) {
    dword index=hash%a->capacity;
    for(;;) {
        Entry *e=&a->entries[index];
        if(!e->type || (type==e->type && e->hash==hash && e->size==size &&
                        (type==INTEGER || equal(key,e->key,size)))) return e;
        if(++index==a->capacity) index=0;
    }
}
// Allocate and rehash before releasing old storage. A failed allocation
// leaves every existing entry reachable through the caller's handle.
static Array *grow(Array **handle) {
    Array *old=*handle;
    if(old && old->capacity>=0x40000000) return 0;
    dword capacity=old?old->capacity*2+1:255;
    long p=BLOCK(48,sizeof(Array)+(unsigned long)capacity*sizeof(Entry));
    if(p<=0) return 0;
    Array *a=(Array*)p;
    a->capacity=capacity;
    a->count=old?old->count:0;
    for(dword i=0;i<capacity;i++) a->entries[i].type=0;
    if(old) {
        for(dword i=0;i<old->capacity;i++) {
            Entry *e=&old->entries[i];
            if(e->type) *slot(a,e->type,e->key,e->size,e->hash)=*e;
        }
        BLOCK(49,old);
    }
    return *handle=a;
}
// The exported XOR fold has only 256 possible outputs for every
// shared four-byte prefix. Mix the suffix in order for table placement
// so long groups of prefixed file names do not all form one probe chain.
static dword home(dword type,const byte *key,dword n) {
    if(type==INTEGER) return hash_integer(n);
    dword h=hash_binary(key,n<4?n:4);
    for(dword i=4;i<n;i++) h=(h^key[i])*16777619u;
    return hash_integer(h);
}
static Array *put(Array **handle,dword type,const void *key,dword n,void *data) {
    if(!handle || (!key && n && type!=INTEGER)) return 0;
    dword hash=home(type,key,n);
    Array *a=*handle;
    if(!a && !(a=grow(handle))) return 0;
    Entry *e=slot(a,type,key,n,hash);
    if(!e->type) {
        if(a->count>=a->capacity-a->capacity/4) {
            a=grow(handle);
            if(!a) return 0;
            e=slot(a,type,key,n,hash);
        }
        a->count++;
    }
    *e=(Entry){key,data,type,hash,n};
    return a;
}
static void *lookup(Array **handle,dword type,const void *key,dword n) {
    if(!handle || !*handle || (!key && n && type!=INTEGER)) return 0;
    dword hash=home(type,key,n);
    Entry *e=slot(*handle,type,key,n,hash);
    return e->type?e->data:0;
}
Array *key_string_set(Array **a,const char *key,void *data) {
    return key?put(a,STRING,key,length(key),data):0;
}
Array *key_binary_set(Array **a,const void *key,void *data,dword n) { return put(a,BINARY,key,n,data); }
Array *key_integer_set(Array **a,dword key,void *data) { return put(a,INTEGER,0,key,data); }
void *key_string_get(Array **a,const char *key) { return key?lookup(a,STRING,key,length(key)):0; }
void *key_binary_get(Array **a,const void *key,dword n) { return lookup(a,BINARY,key,n); }
void *key_integer_get(Array **a,dword key) { return lookup(a,INTEGER,0,key); }
dword array_count(Array **a) { return a && *a?(*a)->count:0; }
void array_free(Array **a) {
    if(a && *a && !BLOCK(49,*a)) *a=0;
}
