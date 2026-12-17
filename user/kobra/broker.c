// SPDX-License-Identifier: GPL-3.0-or-later
// Native port of Vasiliy Kosenko's Kobra 0.1.1 (2009).
#include <stdint.h>
#include <stddef.h>
typedef uint64_t Pid;
typedef uint8_t Byte;
enum { PROCESSES=11, CLIENTS=PROCESSES+44, GROUPS=30, DEPTH=8 };
typedef struct { unsigned mask; Byte name[128]; } ProcessGroup;
typedef struct { volatile Pid sequence; Pid pid[PROCESSES]; ProcessGroup group[GROUPS]; } Legacy;
typedef struct { uint64_t mask; Byte name[128]; } Group;
typedef struct { volatile Pid sequence; Pid broker_tid,pid[CLIENTS]; Group group[GROUPS]; } Directory;
typedef struct { Pid pid; Byte rest[40]; } Process;
typedef struct { unsigned size; Byte data[128]; } Packet;
typedef struct { unsigned head,used; Packet data[DEPTH]; } Queue;
_Static_assert(offsetof(Legacy,group)==96 && sizeof(ProcessGroup)==132 && sizeof(Legacy)<=4096,"directory ABI");
_Static_assert(offsetof(Directory,group)==456 && sizeof(Group)==136 && sizeof(Directory)<=8192,"thread ABI");
extern long thread_owner(Pid);
extern long send_ipc(Pid,const Byte *,unsigned);
extern long receive_ipc(Byte *,Pid *,unsigned);
extern void wait_ipc(unsigned);
extern long processes(Process *);
static Queue pending[CLIENTS];

static void drop(Directory *d,unsigned i) {
    d->pid[i]=0;
    pending[i].used=0;
    for(unsigned j=0;j<GROUPS;j++) {
        Group *g=d->group+j;
        g->mask&=~(1ULL<<i);
        if(!g->mask) g->name[0]=0;
    }
}

static void reap(Directory *d) {
    Process procs[PROCESSES];
    long count=processes(procs);
    if(count<0) return;
    for(unsigned i=1;i<CLIENTS;i++) {
        if(!d->pid[i]) continue;
        if(i>=PROCESSES) {
            if(thread_owner(d->pid[i])<0) drop(d,i);
            continue;
        }
        long j=0;
        while(j<count && d->pid[i]!=procs[j].pid) j++;
        if(j==count) drop(d,i);
    }
}

static void enqueue(unsigned i,Pid sender,const Byte *p,unsigned size) {
    Queue *q=pending+i;
    if(q->used==DEPTH) return;
    Packet *msg=q->data+((q->head+q->used++)%DEPTH);
    unsigned pos=0;
    if(sender) for(;pos<8;pos++) msg->data[pos]=sender>>(8*pos);
    for(unsigned j=0;j<size;j++) msg->data[pos++]=p[j];
    msg->size=pos;
}

static int flush(Directory *d) {
    int busy=0;
    for(unsigned i=1;i<CLIENTS;i++) {
        Queue *q=pending+i;
        if(!q->used) continue;
        Packet *m=q->data+q->head;
        long rc=send_ipc(d->pid[i],m->data,m->size);
        if(rc==-3) {q->used=0;continue;}
        if(rc!=-12) {q->head=(q->head+1)%DEPTH;q->used--;}
        busy|=q->used!=0;
    }
    return busy;
}

static void handle(Directory *d,Pid pid,const Byte *p,unsigned n) {
    unsigned i=1;
    while(i<CLIENTS && d->pid[i]!=pid) i++;
    if(i==CLIENTS) {
        if(*p!='R' || n!=1) return;
        int thread=(pid>>62)&1;
        unsigned end=thread?CLIENTS:PROCESSES;
        for(i=thread?PROCESSES:1;i<end && d->pid[i];i++);
        if(i==end) return;
        d->pid[i]=pid;
        d->group[0].mask|=1ULL<<i;
        return;
    }
    if(*p=='G' && n==1) {
        enqueue(i,0,(const Byte *)"kobra_list",11);
        return;
    }
    unsigned end=1;
    while(end<n && p[end]) end++;
    if(end==1 || end==n) return;
    if(*p=='S') {
        if(n==end+1 || n-end-1>120) return;
    } else if((*p!='J' && *p!='U') || end+1!=n) return;
    Group *free_group=NULL;
    for(unsigned j=0;j<GROUPS;j++) {
        Group *g=d->group+j;
        if(!g->mask) {if(!free_group) free_group=g;continue;}
        unsigned k=1;
        while(k<=end && g->name[k-1]==p[k]) k++;
        if(k<=end) continue;
        if(*p=='J') g->mask|=1ULL<<i;
        if(*p=='U') {
            if(!j) {drop(d,i);return;}
            g->mask&=~(1ULL<<i);
            if(!g->mask) g->name[0]=0;
        }
        if(*p=='S') for(unsigned m=1;m<CLIENTS;m++)
            if(g->mask&(1ULL<<m)) enqueue(m,pid,p+end+1,n-end-1);
        return;
    }
    if(*p=='J' && free_group) {
        for(unsigned k=1;k<=end;k++) free_group->name[k-1]=p[k];
        free_group->mask=1ULL<<i;
    }
}

// Keep the original 4 KiB process directory readable by existing clients.
static void publish(const Directory *d,Legacy *view) {
    __atomic_fetch_add(&view->sequence,1,__ATOMIC_ACQ_REL);
    for(unsigned i=0;i<PROCESSES;i++) view->pid[i]=d->pid[i];
    for(unsigned j=0;j<GROUPS;j++) {
        const Group *g=d->group+j;
        ProcessGroup *out=view->group+j;
        out->mask=g->mask&((1u<<PROCESSES)-1);
        for(unsigned k=0;k<128;k++) {
            Byte c=out->mask?g->name[k]:0;
            out->name[k]=c;
            if(!c) break;
        }
    }
    __atomic_fetch_add(&view->sequence,1,__ATOMIC_RELEASE);
}

void broker(Directory *d,Pid self,Legacy *view,Pid tid) {
    d->sequence=1;
    d->broker_tid=tid;
    d->pid[0]=self;
    d->group[0].mask=1;
    for(unsigned k=0;k<5;k++) d->group[0].name[k]="main"[k];
    publish(d,view);
    __atomic_store_n(&d->sequence,2,__ATOMIC_RELEASE);
    unsigned rounds=0;
    for(unsigned delay=100;;) {
        wait_ipc(delay);
        __atomic_fetch_add(&d->sequence,1,__ATOMIC_ACQ_REL);
        int idle=1;
        // Service both inboxes every round even under sustained traffic.
        for(unsigned channel=0;channel<2;channel++) {
            Byte packet[128];
            Pid pid;
            long n=receive_ipc(packet,&pid,channel?35:7);
            if(n<=0) continue;
            idle=0;
            if(packet[0]=='R') reap(d);
            handle(d,pid,packet,n);
        }
        if(idle || ++rounds>=64) {reap(d);rounds=0;}
        publish(d,view);
        __atomic_fetch_add(&d->sequence,1,__ATOMIC_RELEASE);
        delay=flush(d)?1:100;
    }
}
