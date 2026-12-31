/* SPDX-License-Identifier: GPL-3.0-or-later
 * KolibriOS64 transport and private heap for Vasiliy Kosenko's Kobra.
 * The original service handles commands, group membership and multicast. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <kobra.h>
#include <heap.h>
#include <defs.h>
#include <malloc.h>

static void *dispatch_buffer(size_t);
static void finish_dispatch(Message *);

/* KTCC emits its own end symbol. The service has exactly one active request
 * and two malloc sites (persistent group name and temporary send buffer). */
#define asm(...)
#define main kobra_main
#define malloc dispatch_buffer
#define free finish_dispatch
#include <kobra.c>
#undef free
#undef malloc
#undef main
#undef asm

typedef unsigned long Id;
#if defined(__TINYC__) && defined(__KOLIBRIOS64__) && defined(__x86_64__) && __STDC_NO_ATOMICS__
/* The original TinyCC 0.9.26 lacks C11 atomics. Both publication
 * boundaries need a locked 64-bit increment and a compiler barrier.
 * No caller needs the previous value. */
typedef unsigned long Sequence;
static void advance(Sequence *seq) {
    __asm__ volatile("lock\n\tincq (%%rax)" : : "a"(seq) : "memory", "cc");
}
#else
#include <stdatomic.h>
typedef atomic_ulong Sequence;
static void advance(Sequence *seq) {
    atomic_fetch_add(seq, 1);
}
#endif

enum { DEPTH = 8 };
#define LIST_KEY   0x696c5f6172626f6bUL  /* kobra_li */
#define THREAD_KEY 0x32745f6172626f6bUL  /* kobra_t2 */

/* user/common/kobra.inc. The first view is readable by process-only clients. */
typedef struct { unsigned mask; char name[128]; } ProcessGroup;
typedef struct { Id mask; char name[128]; } Group;
typedef struct {
    Sequence sequence;
    Id pid[PROCESSES];
    ProcessGroup group[GROUPS];
} Legacy;
typedef struct {
    Sequence sequence;
    Id broker_tid, id[CLIENTS];
    Group group[GROUPS];
} Directory;
_Static_assert(sizeof(group_list_t) != sizeof(thread_list_t), "distinguish heap nodes by size");
_Static_assert(sizeof(Id) == 8 && sizeof(int) == 4, "LP64 message bridge");
_Static_assert(offsetof(Legacy, group) == 96 && sizeof(Legacy) <= 4096, "process directory");
_Static_assert(offsetof(Directory, group) == 456 && sizeof(Directory) <= 8192, "thread directory");
static Legacy *legacy;
static Directory *directory;
static Id endpoints[CLIENTS];
static struct { Message header; char bytes[128]; } input;
typedef struct { int length; char data[128]; } Packet;
typedef struct { int first, count; Packet packets[DEPTH]; } Queue;
static Queue queues[CLIENTS];

void malloc_init(void) {
    k64_call(13, 82, 0, 0, 0); /* withdraw the service window */
}

kolibri_memarea_t kolibri_new_named_memory(const char *name, int size, int flags) {
    kolibri_memarea_t memory;
    if (flags != (KOLIBRI_ACCESS_READ | KOLIBRI_CREATE) || size != KOBRA_MEM_SIZE)
        exit(1);
    memory.addr = k64_region_create(LIST_KEY, size);
    if (!memory.addr) exit(1);
    directory = k64_region_create(THREAD_KEY, 8192);
    if (!directory || k64_region_publish(LIST_KEY, name) < 0)
        exit(1);
    return memory;
}

void halMemHeapInit(Heap *heap, void *(*grow)(Heap *, int), void *view, int size) {
    legacy = view;
    memset(heap, 0, sizeof(*heap));
}

/* One node per group and one per (group, endpoint). Admission below rejects
 * duplicate joins and exhausted slots before the upstream code can link a
 * NULL node. Each circular list has non-NULL next links while in use. */
static int free_group(Heap *heap) {
    for (int i = 0; i < GROUPS; i++)
        if (!heap->groups[i].next) return i;
    return -1;
}

void *halMemAlloc(Heap *heap, int size) {
    if (size == sizeof(group_list_t)) {
        int i = free_group(heap);
        if (i >= 0) {
            heap->new_name = heap->names[i];
            return heap->groups + i;
        }
    } else if (size == sizeof(thread_list_t)) {
        for (int i = 0; i < GROUPS * CLIENTS; i++)
            if (!heap->members[i].next) return heap->members + i;
    }
    exit(2);
    return NULL;
}

void halMemFree(Heap *heap, void *node) {
    if ((uintptr_t)node < (uintptr_t)heap->members)
        memset(node, 0, sizeof(group_list_t));
    else
        memset(node, 0, sizeof(thread_list_t));
}

static void *dispatch_buffer(size_t n) {
    /* new_group_list requests strlen(name) but also copies its terminator.
     * send_group_message stores an unsigned long before writing at offset 4,
     * so even a one-byte message must have space for an aligned 8-byte store. */
    static unsigned long scratch[16];
    char *name = memarea_heap.new_name;
    memarea_heap.new_name = NULL;
    if (n >= 128) exit(2);
    if (name) return name;
    return scratch;
}

static void publish(void) {
    advance(&directory->sequence);
    advance(&legacy->sequence);
    memcpy(directory->id, endpoints, sizeof(endpoints));
    memcpy(legacy->pid, endpoints, sizeof(legacy->pid));
    for (int i = 0; i < GROUPS; i++) {
        group_list_t *g = memarea_heap.groups + i;
        thread_list_t *t = g->thread_list;
        Id mask = 0;
        if (t) do {
            mask |= 1UL << t->tid;
            t = t->next;
        } while (t != g->thread_list);
        directory->group[i].mask = mask;
        legacy->group[i].mask = mask & ((1U << PROCESSES) - 1);
        strcpy(directory->group[i].name, mask ? g->name : "");
        strcpy(legacy->group[i].name, legacy->group[i].mask ? g->name : "");
    }
    advance(&legacy->sequence);
    advance(&directory->sequence);
}

int kolibri_get_my_tid(void) { return 0; } /* reserved broker slot */
void IPCInit(void) {
    endpoints[0] = k64_call(10, 1, 0, 0, 0);
    directory->broker_tid = k64_call(10, 33, 0, 0, 0);
    publish();
}

static void drop(int slot) {
    for (int i = 0; i < GROUPS; i++) {
        group_list_t *g = memarea_heap.groups + i;
        thread_list_t *t = find_tid(g, slot);
        if (t) remove_from_group(g, t);
    }
    queues[slot].count = 0;
    endpoints[slot] = 0;
}

static void reap(void) {
    int changed = 0;
    for (int i = 1; i < CLIENTS; i++) {
        if (endpoints[i] && k64_call(10, i < PROCESSES ? 37 : 36, endpoints[i], 0, 0) < 0) {
            drop(i);
            changed = 1;
        }
    }
    if (changed) publish();
}

static void enqueue(int slot, Id sender, const void *data, int length) {
    Queue *q = queues + slot;
    if (!slot || q->count == DEPTH) return;
    Packet *p = &q->packets[(q->first + q->count++) % DEPTH];
    int prefix = sender ? sizeof(sender) : 0;
    p->length = prefix + length;
    if (sender) memcpy(p->data, &sender, prefix);
    memcpy(p->data + prefix, data, length);
}

void IPCSend(int slot, const void *data, int length) {
    /* Only the low four bytes survive the original msg+4 payload copy.
     * Restore the real ID rather than forwarding that private slot. */
    unsigned sender;
    memcpy(&sender, data, sizeof(sender));
    enqueue(slot, endpoints[sender], (const char *)data + 4, length - 4);
}

void kolibri_IPC_send(int slot, const void *data, int length) {
    enqueue(slot, 0, data, length); /* unprefixed list name */
}

static int flush(void) {
    int pending = 0;
    for (int i = 1; i < CLIENTS; i++) {
        Queue *q = queues + i;
        if (!q->count) continue;
        Packet *p = q->packets + q->first;
        long rc = k64_call(10, i < PROCESSES ? 6 : 34, endpoints[i], (long)p->data, p->length);
        if (rc == -3) q->count = 0;
        else if (rc != -12) {
            q->first = (q->first + 1) % DEPTH;
            q->count--;
        }
        pending |= q->count != 0;
    }
    return pending;
}

static int accept_request(Id id, int n, int thread) {
    char *p = input.bytes;
    int start = thread ? PROCESSES : 1, end = thread ? CLIENTS : PROCESSES;
    int slot = start;
    if (*p == 'R') reap();
    while (slot < end && endpoints[slot] != id) slot++;
    if (slot == end) {
        if (*p != 'R' || n != 1) return 0;
        for (slot = start; slot < end && endpoints[slot]; slot++);
        if (slot == end) return 0;
        endpoints[slot] = id;
    }
    input.header.tid = slot;
    input.header.length = n;
    if (*p == 'R' || *p == 'G') return n == 1;
    int k = 1;
    while (k < n && p[k]) k++;
    if (k == 1 || k == n) return 0;
    if (*p == 'S') return n > k + 1 && n - k - 1 <= 120;
    if (n != k + 1) return 0;
    if (*p == 'J') {
        group_list_t *g = find_group(p + 1);
        return g ? !find_tid(g, slot) : free_group(&memarea_heap) >= 0;
    }
    return *p == 'U';
}

/* After dispatch the upstream loop frees its borrowed request. Publish
 * changed memberships before the next G reply can reach a reader. */
static void finish_dispatch(Message *msg) {
    if (input.bytes[0] == 'U' && !find_tid(main_group_list, msg->tid))
        drop(msg->tid);
    if (input.bytes[0] != 'S' && input.bytes[0] != 'G') publish();
}

typedef struct { long size; Id sender; } Receipt;
extern Receipt receive_message(long,long,long,long,long,long,long) __asm__("k64_call6");

Message *IPCWaitMessage(int timeout) {
    static int channel, rounds;
    for (;;) {
        int pending = flush();
        if (++rounds == 64) { reap(); rounds = 0; }
        for (int i = 0; i < 2; i++) {
            int thread = channel;
            channel ^= 1;
            Receipt r = receive_message(10, thread ? 35 : 7, (long)input.bytes, 128, 0, 0, 0);
            if (r.size > 0 && accept_request(r.sender, r.size, thread))
                return &input.header;
        }
        if (!k64_call(15, 64 | 8192, pending ? 1 : 100, 0, 0)) reap();
    }
}

int main(void) {
    kobra_main();
    return 0;
}
