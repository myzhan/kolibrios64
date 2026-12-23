#include "protocol.h"

typedef struct {
    Byte *data;
    unsigned format, length;
} Slot;
static Slot slots[MAX_FORMATS];
/* Large writes stay private until all chunks have arrived. */
typedef struct {
    Slot buf;
    TID owner;
    unsigned used;
} Transfer;
static Transfer partial[MAX_FORMATS];
static IPCArea queue[IPC_BUFFER_SIZE/sizeof(IPCArea)];

static Slot *lookup(unsigned format) {
    for (unsigned i=0; i<MAX_FORMATS; i++)
        if (slots[i].data && slots[i].format==format) return slots+i;
    return 0;
}

static void release(Slot *p) {
    if (p->data) OS(10,IPC_FREE,p->data,0,0);
    p->length=0;
    p->data=0;
}

static void clear(unsigned format) {
    for (unsigned i=0; i<MAX_FORMATS; i++) {
        if (format==ALL_FORMATS || slots[i].format==format) release(slots+i);
        if (format==ALL_FORMATS || partial[i].buf.format==format) release(&partial[i].buf);
    }
}

static int commit(unsigned format,Byte *data,unsigned length) {
    Slot *s=lookup(format);
    for (unsigned i=0; !s && i<MAX_FORMATS; i++)
        if (!slots[i].data) s=slots+i;
    if (!s) { OS(10,IPC_FREE,data,0,0); return 0; }
    release(s);
    s->format=format;
    s->data=data;
    s->length=length;
    return 1;
}

static Transfer *pending(TID sender) {
    for (unsigned i=0; i<MAX_FORMATS; i++)
        if (partial[i].buf.data && partial[i].owner==sender) return partial+i;
    return 0;
}

static void reserve(TID sender,unsigned format,unsigned n) {
    Transfer *p=pending(sender);
    if (p) release(&p->buf);
    if (n<=CHUNK || n>MAX_BYTES) return;
    for (unsigned i=0; !p && i<MAX_FORMATS; i++) {
        Transfer *t=partial+i;
        if (t->buf.data && OS(10,36,t->owner,0,0)<0) release(&t->buf);
        if (!t->buf.data) p=t;
    }
    if (!p) return;
    long mem=OS(10,IPC_ALLOC,n,0,0);
    if (mem<=0) return;
    p->owner=sender;
    p->buf.data=(Byte*)mem;
    p->buf.length=n;
    p->buf.format=format;
    p->used=0;
}

static void serve(Message *msg) {
    if (msg->length<sizeof(Command)) return;
    TID sender=msg->tid;
    Command *c=(Command*)(msg+1);
    unsigned n=msg->length-sizeof(Command), f=c->format;
    Byte *bytes=(Byte*)(c+1);
    if (f==ALL_FORMATS && c->cmd!=DELETE) return;
    Slot *s=lookup(f);
    unsigned size=s?s->length:0;
    switch (c->cmd) {
    case SET_SIZE:
        if (n==4 && !c->reserved) reserve(sender,f,*(unsigned*)bytes);
        break;
    case SET:
        if (!c->reserved) {
            if (!n) { clear(f); return; }
            long mem=OS(10,IPC_ALLOC,n,0,0);
            if (mem<=0) return;
            bytes_copy((Byte*)mem,bytes,n);
            commit(f,(Byte*)mem,n);
        } else {
            Transfer *p=pending(sender);
            if (!p || p->buf.format!=f || p->used!=c->reserved-1 ||
                !n || n>p->buf.length-p->used) return;
            bytes_copy(p->buf.data+p->used,bytes,n);
            p->used+=n;
            if (p->used==p->buf.length) {
                unsigned ok=commit(f,p->buf.data,p->used)?p->used:0;
                p->buf.data=0;
                send_message(sender,&ok,4);
            }
        }
        break;
    case GET_SIZE:
        if (!n && !c->reserved) send_message(sender,&size,4);
        break;
    case GET:
        if (n || !s) return;
        unsigned off=c->reserved?c->reserved-1:0;
        if (off<size && (c->reserved || size<=CHUNK)) {
            unsigned count=size-off;
            send_message(sender,s->data+off,count>CHUNK?CHUNK:count);
        }
        break;
    case DELETE:
        if (!n && !c->reserved) clear(f);
        break;
    }
}

/* Keep draining DELETE and GET even when clipboard storage has exhausted
 * the private allocator. Never hold the receive lock while sending replies. */
static void process_one(void) {
    static Byte snapshot[IPC_BUFFER_SIZE];
    unsigned bytes,left;
    Message *msg=ipc_front_locked(&bytes,&left);
    if (!msg) return;
    bytes_copy(snapshot,(Byte*)msg,bytes);
    bytes_copy((Byte*)msg,(Byte*)msg+bytes,left);
    ipc_area->size=sizeof(IPCArea)+left;
    IPCUnlock();
    serve((Message*)snapshot);
}

extern long key_event(void);
static void paste(void) {
    Slot *s=lookup(1);
    if (!s) return;
    unsigned n=0;
    while (n<s->length && s->data[n]) n++;
    if (n && OS(13,208,s->data,n,0)<0)
        OS(13,131,s->data,n,1); /* still allow ordinary paste without a target */
}

int clip_main(void) {
    /* Replace only an identical @clip image that joined this service. */
    long peer=OS(10,88,queue,sizeof(queue),0);
    if (peer>0) {
        long pid=OS(10,36,peer,0,0);
        if (pid>0) OS(13,2,pid,0,0);
        for (unsigned i=0; peer>0 && i<10; i++) {
            OS(10,IPC_SLEEP,1,0,0);
            peer=OS(10,88,queue,sizeof(queue),0);
        }
    }
    if (peer) { report("@clip: IPC registration failed\n"); return 1; }
    report("@clip: clipboard server ready\n");
    ipc_area=queue;
    IPC_CONTEXT->capacity=sizeof(queue);
    if (OS(10,53,47,0x110,0)<0) report("@clip: Ctrl+Alt+V unavailable\n");
    for (;;) {
        long event=OS(15,IPC_EVENT|1,-1,0,0);
        if (event<0) break;
        if ((event&1) && key_event()==((47<<8)|2)) paste();
        if (event&IPC_EVENT) process_one();
    }
    return 0;
}
