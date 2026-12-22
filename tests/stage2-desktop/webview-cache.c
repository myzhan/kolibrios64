// Link the same fasm2 code as the browser, moving the block on every growth.
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned char byte;
typedef struct Assets Assets;
struct Assets {
    byte *data;
    unsigned used, capacity;
    long (*resize)(Assets *,unsigned);
};
typedef struct {
    unsigned long start, deadline;
    unsigned key, kind;
} Request;
extern void store(Assets *,const Request *,const char *,const byte *,unsigned);
extern unsigned lookup(Assets *,const char *,unsigned,unsigned,unsigned long,byte *);

static byte in[1<<20],out[1<<20];
static int fail;
static long resize(Assets *a,unsigned capacity) {
    assert(capacity>a->capacity && capacity<=8*1024*1024);
    if (fail) return -1;
    byte *p=malloc(capacity);
    assert(p);
    if (a->used) memcpy(p,a->data,a->used);
    free(a->data);
    return (long)p;
}
static Assets a={.resize=resize};
static unsigned long now=1UL<<34;
static void add(unsigned kind,unsigned id,unsigned size) {
    char key[32];
    unsigned len=snprintf(key,sizeof key,"/asset?x=%u",id);
    Request r={now,now+100,len,kind};
    memset(in,id,size);
    store(&a,&r,key,in,size);
    assert(a.used<=a.capacity);
}
static void expect(unsigned kind,unsigned id,unsigned size) {
    char key[32];
    unsigned len=snprintf(key,sizeof key,"/asset?x=%u",id);
    assert(lookup(&a,key,len,kind,now,out)==size);
    for (unsigned i=0;i<size;i++) assert(out[i]==(byte)id);
}
int main(void) {
    add(4,1,100);
    fail=1;
    add(1,1,262144);
    expect(1,1,0);
    expect(4,1,100);
    fail=0;
    add(1,99,262145);
    expect(1,99,0);
    for (unsigned i=1;i<=32;i++) add(1,i,262144);
    expect(1,1,0);
    expect(4,1,100);
    for (unsigned i=2;i<=32;i++) expect(1,i,262144);
    // F5 leaves a hole in the middle of overlapping live ranges.
    lookup(&a,"/asset?x=3",10,1,now,NULL);
    add(1,33,262144);
    expect(1,2,262144);
    expect(1,3,0);
    expect(1,4,262144);
    expect(1,33,262144);
    now+=100;
    expect(4,1,0);
    for (unsigned i=1;i<=8;i++) add(4,i,1048544); // 32 bytes of header + key do not fit
    expect(4,1,0);
    expect(4,2,1048544);
    add(4,9,1048400);
    add(1,10,262144);
    expect(1,10,0);
    expect(4,2,1048544);
    expect(4,9,1048400);
    free(a.data);
    puts("PASS WebView asset growth, relocation, expiry, FIFO and stylesheet priority");
}
