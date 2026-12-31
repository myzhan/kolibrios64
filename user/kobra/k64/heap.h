/* SPDX-License-Identifier: GPL-3.0-or-later */
#ifndef KOBRA_HEAP_H
#define KOBRA_HEAP_H
#include <kobra.h>

/* Match the fixed public directory bounds in user/common/kobra.inc. */
enum { PROCESSES = 11, CLIENTS = 55, GROUPS = 30 };
/* Keep the original linked list pointers private. Only publish snapshots. */
typedef struct {
    group_list_t groups[GROUPS];
    thread_list_t members[GROUPS * CLIENTS];
    char names[GROUPS][128];
    char *new_name;
} Heap;
void halMemHeapInit(Heap *, void *(*)(Heap *, int), void *, int);
void *halMemAlloc(Heap *, int);
void halMemFree(Heap *, void *);
#endif
