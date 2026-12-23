/* Original clipboard testing module. Output remains on Debug Board. */
#include "protocol.h"
#include "clip.h"

static unsigned storage[3+100000/4];
static int run(void) {
    ClipBuffer *buf=(ClipBuffer*)storage;
    report("clipboard testing module loaded\n");
    if (!clip_init()) return 0;
    report("init ok. @clip found.\n");
    buf->size=256;
    bytes_copy(buf->data,(const Byte*)"Cthulhu Fhtagn",15);
    if (!clip_write(2,buf)) return 0;
    report("write test ok.\n");
    unsigned n;
    buf->data[0]=0;
    if (clip_read(3,buf,&n) || clip_read(88,buf,&n)) return 0;
    if (clip_read(2,buf,&n)!=1 || n!=256) return 0;
    for (int i=0;i<15;i++) if (buf->data[i]!="Cthulhu Fhtagn"[i]) return 0;
    report("read ok o_O, data: Cthulhu Fhtagn\n");
    buf->size=100000;
    for (unsigned i=3;i<25003;i++) storage[i]=12131415;
    if (!clip_write(69,buf)) return 0;
    report("mega buffer written\n");
    buf->size=99999;
    buf->data[0]=42;
    if (clip_read(69,buf,&n)!=-1 || n!=100000 || buf->data[0]!=42) return 0;
    buf->size=100000;
    for (unsigned i=3;i<25003;i++) storage[i]=0;
    if (clip_read(69,buf,&n)!=1 || n!=100000) return 0;
    for (unsigned i=3;i<25003;i++) if (storage[i]!=12131415) return 0;
    report("mega buf read: 100000 bytes verified\n");
    if (!clip_delete(69) || clip_read(69,buf,&n)) return 0;
    return 1;
}

int clip_main(void) {
    int ok=run();
    report(ok?"test complete!\n":"error!\n");
    return !ok;
}
