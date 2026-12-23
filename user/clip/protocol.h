/* barsuk's @clip v0.2 wire protocol, little endian, independent of pointer width. */
#define IPC_BUFFER_SIZE 65536
#include "../common/ipc.h"
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
typedef unsigned char Byte;
typedef unsigned long TID;
enum { SET_SIZE=1, SET, GET_SIZE, GET, DELETE, ALL_FORMATS=65535,
       MAX_FORMATS=16, MAX_BYTES=16*1024*1024,
       CHUNK=IPC_BUFFER_SIZE-sizeof(IPCArea)-sizeof(Message)-8 };
typedef struct { unsigned short cmd, format; unsigned reserved; } Command;
_Static_assert(sizeof(Command)==8,"@clip header");

/* A zero reserved word is the original protocol. A nonzero word in a
 * large SET or GET is one plus the byte offset. Each large GET requests
 * one reply. A final large SET is acknowledged with its total size. */
static inline int send_message(TID tid, const void *p, unsigned n) {
    for (int i=0; i<5; i++) {
        long err=OS(10,IPC_SEND,tid,p,n);
        if (!err) return 1;
        if (err!=-10 && err!=-12 && err!=-7) break;
        OS(10,IPC_SLEEP,10,0,0);
    }
    return 0;
}

static inline void bytes_copy(Byte *dst, const Byte *src, unsigned count) {
    while (count--) *dst++=*src++;
}

static inline void report(const char *s) {
    unsigned len=0;
    while (s[len]) len++;
    OS(13,39,s,len,0);
}
