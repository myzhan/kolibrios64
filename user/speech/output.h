#include "marat.h"
extern long native_call(long,long,long,long,long),load_bounded(const char *,void *,long);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
#define VOICE_PATH "/KOLIBRIOS/SPEECH/MARAT.SMP"
// Keep the block intact on EAGAIN. Callers can continue servicing input.
static int pump(Voice *v) {
    for(int j=0;j<8;j++) {
        if(!v->pending) {
            int bytes=voice_fill(v);
            if(bytes<0) return -1;
            if(!bytes) return OS(13,62,0,0,0)>0;
            v->pending=bytes;
        }
        long result=OS(13,61,v->pcm,v->pending,1);
        if(result==-12) return 1;
        if(result!=v->pending) return -1;
        v->pending=0;
    }
    return 1;
}
