/* SPDX-License-Identifier: GPL-3.0-or-later */
#ifndef KOBRA_IPC_H
#define KOBRA_IPC_H
/* Original code uses int throughout. Only this private header carries a
 * directory index. Kernel calls and public messages use full PID/TID values. */
typedef struct { int tid, length; } Message, kolibri_IPC_message_t;
void IPCInit(void);
Message *IPCWaitMessage(int timeout);
void IPCSend(int slot, const void *data, int length);
void kolibri_IPC_send(int slot, const void *data, int length);
int kolibri_get_my_tid(void);
#endif
