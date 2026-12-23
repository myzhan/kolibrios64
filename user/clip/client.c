#include "protocol.h"
#include "clip.h"

static TID server;
static struct { Command header; Byte body[CHUNK]; } packet;

int clip_init(void) {
    struct Process { unsigned long pid; char title[32]; unsigned threads,mode; } processes[11];
    long count=OS(13,1,processes,sizeof(processes),0);
    server=0;
    for (long i=0;i<count;i++) {
        const char *s=processes[i].title;
        if (s[0]!='@' || (s[1]|32)!='c' || (s[2]|32)!='l' ||
            (s[3]|32)!='i' || (s[4]|32)!='p') continue;
        if (s[5] && (s[5]!='.' || (s[6]|32)!='b' || (s[7]|32)!='i' ||
                     (s[8]|32)!='n' || s[9])) continue;
        long thread=OS(10,37,processes[i].pid,0,0);
        if (thread>0) {
            if (!ipc_area && IPCInit()) return 0;
            server=thread;
            return 1;
        }
    }
    return 0;
}

int clip_send(const Byte *p,unsigned n) {
    return server && n && n<=CHUNK+8 && send_message(server,p,n);
}

int clip_receive(Byte *p,unsigned count) {
    for (unsigned i=0; i<16; i++) {
        Message *m=IPCWaitMessage(1000);
        if (!m) return 0;
        int ours=m->tid==server;
        int ok=ours && m->length==count;
        if (ok) bytes_copy(p,(Byte*)(m+1),count);
        IPCFreeMessage(m);
        if (ours) return ok;
    }
    return 0;
}

static int submit(unsigned cmd,unsigned format,unsigned reserved,unsigned size) {
    packet.header.cmd=cmd;
    packet.header.format=format;
    packet.header.reserved=reserved;
    return clip_send((Byte*)&packet,8+size);
}

int clip_write(unsigned format,const ClipBuffer *buffer) {
    unsigned size=buffer->size;
    if (format>=ALL_FORMATS || size>MAX_BYTES) return 0;
    bytes_copy(packet.body,(Byte*)&size,4);
    if (!submit(SET_SIZE,format,0,4)) return 0;
    for (unsigned off=0;;) {
        unsigned n=size-off;
        if (n>CHUNK) n=CHUNK;
        bytes_copy(packet.body,buffer->data+off,n);
        if (!submit(SET,format,size>CHUNK ? off+1 : 0,n)) return 0;
        off+=n;
        if (off==size) break;
    }
    if (size<=CHUNK) return 1;
    unsigned ack;
    return clip_receive((Byte*)&ack,4) && ack==size;
}

int clip_read(unsigned format,ClipBuffer *buffer,unsigned *size) {
    *size=0;
    if (format>=ALL_FORMATS || !submit(GET_SIZE,format,0,0) ||
        !clip_receive((Byte*)size,4) || !*size || *size>MAX_BYTES) return 0;
    if (*size>buffer->size) return -1;
    for (unsigned off=0;off<*size;) {
        unsigned n=*size-off;
        if (n>CHUNK) n=CHUNK;
        if (!submit(GET,format,*size>CHUNK ? off+1 : 0,0) ||
            !clip_receive(buffer->data+off,n)) return 0;
        off+=n;
    }
    return 1;
}

int clip_delete(unsigned format) {
    return format<=ALL_FORMATS && submit(DELETE,format,0,0);
}
