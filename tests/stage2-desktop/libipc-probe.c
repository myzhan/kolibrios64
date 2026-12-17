/* Freestanding application exercising the public C bindings in ring 3. */
#include "ipc.h"

static union { IPCArea area; unsigned char data[IPC_MAX_BYTES]; } queue;
static unsigned char payload[IPC_MAX_BYTES - sizeof(IPCArea) - sizeof(Message)];
extern void ipc_peer_entry(void) __attribute__((visibility("hidden")));

static int same(const Message *msg, unsigned long tid, unsigned length) {
    if (!msg || msg->tid != tid || msg->length != length) return 0;
    const unsigned char *data = (const unsigned char *)(msg + 1);
    for (unsigned i = 0; i < length; ++i)
        if (data[i] != payload[i]) return 0;
    return 1;
}

void ipc_peer(unsigned long target) {
    native_call(10, 4, 2, 0, 0);
    IPCSend(target, payload, 17);
}

int ipc_probe(void) {
    unsigned long tid = (unsigned long)native_call(10, 33, 0, 0, 0);
    if (!(tid >> 32) || IPCCheck() || IPCSend(tid, payload, 1) != IPC_NO_AREA ||
        IPCSend(0, payload, 1) != IPC_NO_TID || IPCInit()) return 1;
    if (ipc_area->size != sizeof(IPCArea) || IPCCheckWait(1) || IPCCheckWait(-2) ||
        IPCGetNextMessage() || IPCSend(tid, payload, 0) >= 0) return 2;
    for (unsigned i = 0; i < sizeof payload; ++i) payload[i] = (unsigned char)(i * 37 + 13);

    IPCLock();
    if (IPCTryLock() || kolibri_IPC_send(tid, payload, 3) != IPC_BUFFER_LOCKED ||
        kolibri_IPC_get_next_message() || !ipc_area->lock) return 3;
    IPCUnlock();
    if (IPCSend(tid, payload, 3) || IPCSend(tid, payload, 203) || !IPCCheck()) return 4;
    Message *first = kolibri_IPC_get_next_message();
    if (!same(first, tid, 3) || !ipc_area->lock) return 4;
    kolibri_IPC_unlock();
    Message *a = IPCGetNextMessage();
    Message *b = IPCWaitMessage(0);
    if (!same(a, tid, 3) || !same(b, tid, 203) || IPCCheck() ||
        ipc_area->size != sizeof(IPCArea)) return 4;
    IPCFreeMessage(a);
    IPCFreeMessage(b);

    /* Failed replacement retains the live queue. Bad lengths must not
     * wrap, dequeue data or strand the lock. */
    if (kolibri_IPC_set_area((char *)ipc_area + 8, 64) >= 0 ||
        IPCSend(tid, payload, 2)) return 5;
    first = kolibri_IPC_get_next_message();
    if (!first) return 5;
    first->length = ~0UL;
    IPCUnlock();
    if (IPCGetNextMessage() || ipc_area->lock || ipc_area->size != 26) return 5;
    ipc_area->size = ~0U;
    if (IPCGetNextMessage() || ipc_area->lock) return 5;
    if (kolibri_IPC_init(&queue, sizeof queue) || IPCCheck()) return 6;
    if (IPCSend(tid, payload, sizeof payload) ||
        kolibri_IPC_send(tid, payload, 1) != IPC_OVERFLOW ||
        ipc_area->size != IPC_MAX_BYTES) return 6;
    a = IPCGetNextMessage();
    if (!same(a, tid, sizeof payload) || IPCCheck()) return 6;
    IPCFreeMessage(a);

    if (native_call(10, 2, (long)ipc_peer_entry, (long)tid, 0) != 1) return 7;
    a = IPCWaitMessage(1500);
    if (!a || a->tid == tid || !(a->tid >> 32) || !same(a, a->tid, 17)) return 7;
    IPCFreeMessage(a);
    if (IPCShutdown() || ipc_area || IPCSend(tid, payload, 1) != IPC_NO_AREA) return 8;
    if (IPCInit() || IPCShutdown() || IPCCheck()) return 9;
    return 0;
}
