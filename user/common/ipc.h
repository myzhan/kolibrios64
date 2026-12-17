/* SPDX-License-Identifier: GPL-3.0-or-later
 * Native adaptation of KolibriOS framework/libIPC and include/ipc.h
 * Copyright (C) Vasiliy Kosenko (vkos), 2009.
 *
 * Include with the normal SysV native_call wrapper. The default receiver
 * is for one owning thread in this translation unit. For several receivers
 * define IPC_CONTEXT to a pointer to the current thread's zero-initialized
 * IPCReceiver. A context must outlive its registration. Senders need none.
 */
#ifndef K64_IPC_H
#define K64_IPC_H

extern long native_call(long, long, long, long, long);

#ifndef IPC_BUFFER_SIZE
#define IPC_BUFFER_SIZE 4096
#endif
#define IPC_MAX_BYTES 65536
#define IPC_MAX_ERRORS 10
#define IPC_NO_MEMORY 1
#define IPC_CANNOT_SET_MASK 2
#define IPC_NO_AREA 1
#define IPC_BUFFER_LOCKED 2
#define IPC_OVERFLOW 3
#define IPC_NO_TID 4

/* process.inc: 32-bit lock/used, then tightly packed 64-bit records.
 * Message + 1 points at the first payload byte. No trailing NUL or padding. */
typedef struct __attribute__((aligned(8))) kolibri_IPC_area {
    unsigned lock, size;
} IPCArea, kolibri_IPC_area_t;

typedef struct __attribute__((packed)) kolibri_IPC_message {
    unsigned long tid, length;
} Message, kolibri_IPC_message_t;

_Static_assert(sizeof(IPCArea) == 8 && sizeof(Message) == 16, "K64 IPC ABI");
_Static_assert(IPC_BUFFER_SIZE >= 25 && IPC_BUFFER_SIZE <= IPC_MAX_BYTES, "IPC capacity");

typedef struct IPCReceiver {
    IPCArea *area;
    unsigned capacity, owned;
} IPCReceiver;

#ifndef IPC_CONTEXT
static IPCReceiver ipc_default_receiver;
#define IPC_CONTEXT (&ipc_default_receiver)
#endif
#define ipc_area ((IPC_CONTEXT)->area)
#define kolibri_IPC_area ipc_area
#define kolibri_ipc_area ipc_area

enum {
    IPC_SYS_PROCESS = 10, IPC_SYS_WAIT = 15, IPC_EVENT = 65536,
    IPC_SLEEP = 4, IPC_REGISTER = 43, IPC_SEND = 44,
    IPC_ALLOC = 48, IPC_FREE = 49
};

static inline void IPCFreeMessage(Message *message) {
    if (message) native_call(IPC_SYS_PROCESS, IPC_FREE, (long)message, 0, 0);
}

/* Keep the old registration on failure. Manually provided buffers stay
 * caller-owned. Unregister before releasing or resizing such a buffer. */
static inline int kolibri_IPC_set_area(void *area, int size) {
    IPCReceiver *ctx = IPC_CONTEXT;
    /* A replacement must not keep pointing into the old block after
     * that block is freed. In-place reinitialization may reuse it. */
    if (ctx->owned && area && size > 0) {
        unsigned long base = (unsigned long)ctx->area;
        unsigned long next = (unsigned long)area;
        unsigned long end = base + ((IPC_BUFFER_SIZE + 4095UL) & ~4095UL);
        if (next < end && next + (unsigned)size > base && (next != base || next + (unsigned)size > end))
            return -1;
    }
    long status = native_call(IPC_SYS_PROCESS, IPC_REGISTER, (long)area, size, 0);
    if (status) return (int)status;
    if (ctx->area != area) {
        if (ctx->owned) native_call(IPC_SYS_PROCESS, IPC_FREE, (long)ctx->area, 0, 0);
        ctx->owned = 0;
    }
    ctx->area = (IPCArea *)area;
    ctx->capacity = (unsigned)size;
    return 0;
}

static inline int kolibri_IPC_init(void *area, int size) {
    return kolibri_IPC_set_area(area, size);
}

static inline int IPCInit(void) {
    long p = native_call(IPC_SYS_PROCESS, IPC_ALLOC, IPC_BUFFER_SIZE, 0, 0);
    if (p <= 0) return IPC_NO_MEMORY;
    int status = kolibri_IPC_set_area((void *)p, IPC_BUFFER_SIZE);
    if (status) native_call(IPC_SYS_PROCESS, IPC_FREE, p, 0, 0);
    else (IPC_CONTEXT)->owned = 1;
    return status;
}

static inline int IPCShutdown(void) {
    return kolibri_IPC_set_area(0, 0);
}

/* Map the original four send errors, preserving other native errors. */
static inline int kolibri_IPC_send(unsigned long tid, const void *message, int length) {
    if (length <= 0) return -1;
    if ((unsigned)length > IPC_MAX_BYTES - sizeof(IPCArea) - sizeof(Message)) return IPC_OVERFLOW;
    long rc = native_call(IPC_SYS_PROCESS, IPC_SEND, (long)tid, (long)message, length);
    if (rc == -7) return IPC_NO_AREA;
    if (rc == -12) return IPC_BUFFER_LOCKED;
    if (rc == -10) return IPC_OVERFLOW;
    if (rc == -3) return IPC_NO_TID;
    return (int)rc;
}

static inline int IPCSend(unsigned long tid, const void *message, int length) {
    for (unsigned n = 1;; ++n) {
        int rc = kolibri_IPC_send(tid, message, length);
        if (n == IPC_MAX_ERRORS || (rc != IPC_BUFFER_LOCKED && rc != IPC_OVERFLOW))
            return rc;
        native_call(IPC_SYS_PROCESS, IPC_SLEEP, 0, 0, 0);
    }
}

/* Time is in milliseconds as in libIPC. Round up to 100 Hz kernel ticks. */
static inline int IPCCheckWait(int time) {
    if (!ipc_area || time < -1) return 0;
    long ticks = time < 0 ? -1 : ((long)time + 9) / 10;
    return native_call(IPC_SYS_WAIT, IPC_EVENT, ticks, 0, 0) == IPC_EVENT;
}

static inline int IPCCheck(void) { return IPCCheckWait(0); }

static inline int IPCTryLock(void) {
    unsigned expected = 0;
    return ipc_area && __atomic_compare_exchange_n(&ipc_area->lock, &expected, 1,
                                                   0, __ATOMIC_ACQUIRE, __ATOMIC_RELAXED);
}

static inline void IPCLock(void) {
    while (ipc_area && !IPCTryLock()) native_call(IPC_SYS_PROCESS, IPC_SLEEP, 0, 0, 0);
}

static inline void IPCUnlock(void) {
    if (ipc_area) __atomic_store_n(&ipc_area->lock, 0, __ATOMIC_RELEASE);
}

static inline void kolibri_IPC_lock(void) { IPCLock(); }
static inline void kolibri_IPC_unlock(void) { IPCUnlock(); }

/* Borrow the first record with the lock held. On success the caller must
 * call IPCUnlock. A failed try-lock never releases somebody else's lock. */
static inline Message *ipc_front_locked(unsigned *bytes, unsigned *left) {
    if (!IPCTryLock()) return 0;
    IPCReceiver *ctx = IPC_CONTEXT;
    unsigned used = ctx->area->size;
    if (used <= ctx->capacity && used > sizeof(IPCArea) + sizeof(Message)) {
        Message *m = (Message *)(ctx->area + 1);
        unsigned long length = m->length;
        if (length && length <= used - sizeof(IPCArea) - sizeof(Message)) {
            *bytes = (unsigned)length + sizeof(Message);
            *left = used - sizeof(IPCArea) - *bytes;
            return m;
        }
    }
    IPCUnlock();
    return 0;
}

static inline Message *kolibri_IPC_get_next_message(void) {
    unsigned bytes, left;
    return ipc_front_locked(&bytes, &left);
}

/* The caller owns the returned copy. Release it using IPCFreeMessage.
 * Allocation failure or an invalid first record leaves the queue intact. */
static inline Message *IPCWaitMessage(int time) {
    if (!IPCCheckWait(time)) return 0;
    unsigned bytes, left;
    Message *m = ipc_front_locked(&bytes, &left);
    if (!m) return 0;
    long p = native_call(IPC_SYS_PROCESS, IPC_ALLOC, bytes, 0, 0);
    if (p <= 0) {
        IPCUnlock();
        return 0;
    }
    unsigned char *first = (unsigned char *)m;
    unsigned char *copy = (unsigned char *)p;
    for (unsigned i = 0; i < bytes; ++i) copy[i] = first[i];
    /* Destination precedes source. Forward copy handles overlapping records. */
    for (unsigned i = 0; i < left; ++i) first[i] = first[bytes + i];
    ipc_area->size = sizeof(IPCArea) + left;
    IPCUnlock();
    return (Message *)copy;
}

static inline Message *IPCGetNextMessage(void) { return IPCWaitMessage(0); }

#endif
