/* Native KPack file operations. File data is staged before replacing the
 * selected output. Each compression pass reads the same original bytes. */
typedef unsigned char Byte;
extern long native_call(long,long,long,long,long);
extern void lzma_set_dict_size(unsigned);
extern unsigned lzma_compress(const void *,void *,unsigned,void *);
extern int decode_kp(Byte *,unsigned,const Byte *,unsigned);
extern void *memcpy(void *,const void *,unsigned long);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
#include "filters.h"
static int save(const char *path,const Byte *bytes,unsigned length) {
    if(OS(11,6,path,0,0)<0) return 0;
    while(length) {
        unsigned chunk=length>32768?32768:length;
        if(OS(11,7,bytes,chunk,0)<0) break;
        bytes+=chunk; length-=chunk;
    }
    if(!length && OS(11,8,0,0,0)==0) return 1;
    OS(11,9,0,0,0); return 0;
}
