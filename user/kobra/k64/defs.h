/* SPDX-License-Identifier: GPL-3.0-or-later */
#ifndef KOBRA_DEFS_H
#define KOBRA_DEFS_H
enum { KOLIBRI_ACCESS_READ = 1, KOLIBRI_CREATE = 8 };
typedef struct { void *addr; } kolibri_memarea_t;
kolibri_memarea_t kolibri_new_named_memory(const char *name, int size, int flags);
#endif
