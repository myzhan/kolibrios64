#include <stdio.h>
#include <stdlib.h>
#include <sys/ksys.h>

static volatile long observed;
static volatile int ready, release;
static unsigned char *stack;

static void worker(void) {
    volatile unsigned char local;
    long tid = _ksys_get_tid();
    ksys_thread_t info;
    if ((unsigned long)&local > (unsigned long)stack &&
        (unsigned long)&local < (unsigned long)stack+16384 &&
        _ksys_thread_info(&info,-1)>0 && info.pid==tid &&
        _ksys_get_thread_slot(tid)==info.slot_num_window_stack)
        observed=tid;
    ready=1;
    while(!release) _ksys_thread_yield();
    /* A normal C return must release this thread only. */
}

int main(void) {
    /* K64APP01 RX header and an unused word near the top of the RW area. */
    if (*(volatile unsigned *)0x100400008UL != 24) return 4;
    *(volatile unsigned long *)0x1007e0000UL = 0x123456789abcdef0UL;
    if (*(volatile unsigned long *)0x1007e0000UL != 0x123456789abcdef0UL) return 5;
    __asm__ volatile("movl $1234, %0" : "=m"(ready));
    __asm__ volatile("lock addl $1, %0" : "+m"(ready) : : "cc");
    if (ready != 1235) return 6;
    stack=malloc(16384);
    if(!stack || _ksys_create_thread(NULL,NULL)!=-1 ||
       _ksys_create_thread(worker,stack+4088)!=-1 ||
       _ksys_create_thread(worker,stack+16383)!=-1) return 1;
    long previous=0;
    for(int i=0;i<2;i++) {
        observed=0;
        ready=release=0;
        long tid=_ksys_create_thread(worker,stack+16384);
        if(tid<=0 || tid==previous) return 2;
        previous=tid;
        while(!ready) _ksys_thread_yield();
        if(observed!=tid || _ksys_create_thread(worker,stack+16384)!=-1) return 3;
        release=1;
        while(_ksys_get_thread_slot(tid)) _ksys_thread_yield();
    }
    free(stack);
    puts("thread stack OK");
    return 0;
}
