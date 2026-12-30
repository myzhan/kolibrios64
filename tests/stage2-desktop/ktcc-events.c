#include <sys/ksys.h>
#include <stdio.h>
#include <string.h>
#include <stdatomic.h>

#define CHECK(x) do { if (!(x)) { printf("FAIL events line %d\n", __LINE__); return __LINE__; } } while (0)

static const unsigned interests = KSYS_EVM_IPC | KSYS_EVM_BACKGROUND;
static long parent;
static atomic_int ready, result;
static _Alignas(8) unsigned char inbox[128];

static void worker(void)
{
    char text[16];
    ksys_ipc_msg msg = {0,0,text};
    _ksys_set_event_mask(KSYS_EVM_IPC);
    if (_ksys_ipc_register(inbox,sizeof inbox)) { ready=-1; return; }
    ready=1;
    if (_ksys_wait_event_timeout(500)!=KSYS_EVENT_IPC ||
        _ksys_ipc_receive(inbox,sizeof inbox,&msg,sizeof text)!=4 ||
        msg.pid!=parent || memcmp(text,"ping",4)) { result=-1; return; }
    result = _ksys_ipc_send(parent,"pong",4) ? -2 : 1;
}

static int desktop(void)
{
    ksys_pos_t first, last, a={0}, b={0};
    _ksys_bg_get_damage(&first,&last);
    CHECK(_ksys_set_event_mask(interests)==7);
    /* An unregistered IPC queue must not end the process or shadow event 5. */
    CHECK(_ksys_check_event()==KSYS_EVENT_NONE);
    _ksys_bg_redraw_bar(a,b);
    CHECK(_ksys_wait_event_timeout(30)==KSYS_EVENT_DESKTOP);
    CHECK(_ksys_check_event()==KSYS_EVENT_NONE);
    CHECK(_ksys_bg_get_damage(NULL,&last)==-1);
    CHECK(_ksys_bg_get_damage(&first,&last)==1 && !first.val && !last.val);
    CHECK(!_ksys_bg_get_damage(&first,&last));

    CHECK(_ksys_set_event_mask(KSYS_EVM_IPC)==interests);
    a.x=30; a.y=11; b.x=54; b.y=20;
    _ksys_bg_redraw_bar(a,b);
    a.x=20; a.y=15; b.x=42; b.y=30;
    _ksys_bg_redraw_bar(a,b);
    unsigned before=_ksys_get_tick_count();
    CHECK(!_ksys_wait_event_timeout(2));
    CHECK(_ksys_get_tick_count()-before>=2);
    CHECK(_ksys_set_event_mask(interests)==KSYS_EVM_IPC);
    CHECK(_ksys_check_event()==KSYS_EVENT_DESKTOP);
    CHECK(_ksys_bg_get_damage(&first,&last)==1);
    CHECK(first.x==20 && first.y==11 && last.x==54 && last.y==30);
    _ksys_bg_redraw_bar(b,a);
    CHECK(!_ksys_check_event() && !_ksys_bg_get_damage(&first,&last));
    _ksys_bg_redraw();
    CHECK(_ksys_bg_get_damage(&first,&last)==1);
    CHECK(!first.val && last.val==_ksys_screen_size().val && !_ksys_check_event());
    return 0;
}

static int messages(void)
{
    char text[64]={0};
    ksys_ipc_msg msg={0,0,text};
    CHECK(parent>0xffffffffUL);
    CHECK(_ksys_ipc_send(parent,"x",1)==-7);
    CHECK(_ksys_ipc_send(0,"x",1)==-3);
    char *block=_ksys_alloc(8192);
    CHECK(block);
    /* The first packed record straddles a page. The second is unaligned. */
    ksys_ipc_buffer *q=(ksys_ipc_buffer *)(block+4096-16);
    CHECK(_ksys_ipc_register(q,24)<0 && _ksys_ipc_register((char *)q+1,64)<0);
    CHECK(!_ksys_ipc_register(q,64) && q->used==8 && !q->lock);
    CHECK(!_ksys_ipc_receive(q,64,&msg,sizeof text));
    CHECK(_ksys_ipc_send(parent,"",0)<0 && _ksys_ipc_send(parent,NULL,1)<0);
    CHECK(_ksys_ipc_send(parent,text,41)==-10);
    CHECK(!q->lock && q->used==8 && !_ksys_check_event());
    q->lock=1;
    CHECK(_ksys_ipc_send(parent,"x",1)==-12);
    CHECK(_ksys_ipc_receive(q,64,&msg,sizeof text)==-12 && q->lock);
    q->lock=0;
    CHECK(!_ksys_ipc_send(parent,"a\0b",3));
    CHECK(!_ksys_ipc_send(parent,"second",6));
    CHECK(_ksys_ipc_send(parent,"z",1)==-10 && q->used==49);
    CHECK(_ksys_ipc_register((char *)q+1,64)<0 && q->used==49);
    /* Both events are ready. IPC remains level-triggered after a short read. */
    _ksys_bg_redraw();
    CHECK(_ksys_wait_event_timeout(~0u)==KSYS_EVENT_DESKTOP);
    CHECK(_ksys_check_event()==KSYS_EVENT_IPC && _ksys_check_event()==KSYS_EVENT_IPC);
    msg.data=(char *)q+12;
    CHECK(_ksys_ipc_receive(q,64,&msg,10)==-1 && q->used==49 && !q->lock);
    msg.data=text;
    CHECK(_ksys_ipc_receive(q,64,&msg,2)==-10 && msg.datalen==3 && q->used==49);
    CHECK(!q->lock && _ksys_wait_event()==KSYS_EVENT_IPC);
    CHECK(_ksys_ipc_receive(q,64,&msg,sizeof text)==3);
    CHECK(msg.pid==parent && msg.datalen==3 && !memcmp(text,"a\0b",3));
    CHECK(_ksys_set_event_mask(KSYS_EVM_BACKGROUND)==interests && !_ksys_check_event());
    CHECK(_ksys_set_event_mask(interests)==KSYS_EVM_BACKGROUND);
    CHECK(_ksys_check_event()==KSYS_EVENT_IPC);
    CHECK(_ksys_ipc_receive(q,64,&msg,sizeof text)==6 && !memcmp(text,"second",6));
    CHECK(q->used==8 && !q->lock && !_ksys_check_event());
    q->used=65;
    CHECK(_ksys_ipc_receive(q,64,&msg,sizeof text)==-1 && !q->lock);
    CHECK(!_ksys_ipc_register(q,64) && q->used==8);
    long tid=_ksys_create_thread(worker,NULL);
    CHECK(tid>0);
    unsigned start=_ksys_get_tick_count();
    while (!ready && _ksys_get_tick_count()-start<200) _ksys_thread_yield();
    CHECK(ready==1);
    ksys_thread_t t;
    CHECK(_ksys_thread_info(&t,_ksys_get_thread_slot(tid))>=0);
    CHECK(t.pid==tid && t.event_mask==KSYS_EVM_IPC);
    CHECK(_ksys_thread_info(&t,KSYS_THIS_SLOT)>=0 && t.event_mask==interests);
    CHECK(!_ksys_ipc_send(tid,"ping",4));
    CHECK(_ksys_wait_event_timeout(500)==KSYS_EVENT_IPC);
    CHECK(_ksys_ipc_receive(q,64,&msg,sizeof text)==4);
    CHECK(msg.pid==tid && !memcmp(text,"pong",4));
    while (_ksys_get_thread_slot(tid)) _ksys_thread_yield();
    CHECK(result==1 && _ksys_ipc_send(tid,"x",1)==-3);
    CHECK(!_ksys_ipc_register(NULL,0) && !_ksys_check_event());
    CHECK(_ksys_ipc_send(parent,"x",1)==-7);
    CHECK(!_ksys_ipc_register(q,64) && _ksys_free(block)==1);
    CHECK(!_ksys_wait_event_timeout(2) && _ksys_ipc_send(parent,"x",1)==-7);
    return 0;
}

int main(void)
{
    parent=_ksys_get_tid();
    int n=desktop();
    if (!n) n=messages();
    if (n) return n;
    puts("PASS KTCC desktop and IPC");
    return 0;
}
