// Native x86-64 programs/demos/use_mb/use_mb.asm.
#include "msgbox.h"
#include "messages.h"
#include "../inputbox/system.h"
static Byte record[1024],next[128],codes[5];
static unsigned help_count;
static void mb_text(int x,int y,const char *s,int color) {
    SYS(159,pack(y,x),0x80000000u|color,s);
}
static void digit(int x,int y,unsigned n,int color) {
    char s[2]={n+'0',0};
    mb_text(x,y,s,color);
}
static void draw_square(void) {
    unsigned n=__atomic_load_n(&help_count,__ATOMIC_ACQUIRE);
    if(n) {
        rect(105,15,70,50,0x8080ff);
        mb_text(110,25,"Help...",0xffffff);
        digit(150,40,n,0xffff);
    }
}
static void fun_show_help(void) {
    __atomic_store_n(&help_count,(__atomic_load_n(&help_count,__ATOMIC_RELAXED)+1)%10,__ATOMIC_RELEASE);
    draw_square();
}
static void redraw(void) {
    rect(0,0,200,146,0xffffd0);
    for(unsigned i=0;i<5;i++) {
        rect(10,10+25*i,30,20,0xffd040);
        digit(25,15+25*i,codes[i],0xd00000);
    }
    mb_text(50,15,"Simple",0x4000d0);
    mb_text(50,40,"3 buttons",0x4000d0);
    mb_text(50,65,"3 lines",0x4000d0);
    mb_text(50,90,"Big",0x4000d0);
    mb_text(50,115,"mb_reinit",0x4000d0);
    draw_square();
}
static unsigned prepare(int row) {
    const Byte *src;
    unsigned n;
#define RECORD(r,m) if(row==r) {src=m; n=sizeof(m);}
    RECORD(0,msgbox_1)
    else RECORD(1,msgbox_2)
    else RECORD(2,msgbox_3)
    else RECORD(3,msgbox_4)
    else {src=msgbox_5; n=sizeof(msgbox_5);}
    for(unsigned i=0;i<n;i++) record[i]=src[i];
    record[0]=codes[row];
    return n;
}
int Main(void) {
    long h=OS(10,23,"/LIB/MSGBOX.K64",0,0).value;
    if(h<0) return 1;
    Create create=(Create)OS(10,29,h,"mb_create",0).value;
    SetFunctions callbacks=(SetFunctions)OS(10,29,h,"mb_setfunctions",0).value;
    Reinit reinit=(Reinit)OS(10,29,h,"mb_reinit",0).value;
    if((long)create<=0 || (long)callbacks<=0 || (long)reinit<=0) return 1;
    title("MsgBox usage example");
    if(SYS(31,pack(200,146),pack(50,30),0)<0) return 1;
    SYS(72,1,0,0);
    redraw();
    long tid=0;
    unsigned row=0;
    Word deadline=0;
    Byte *result=record;
    for(;;) {
        Reply r=OS(15,2048|16|2|1,tid?4:-1,0,0);
        long ev=r.value;
        if(ev<0 || (ev&16)) break;
        if(tid && OS(10,36,tid,0,0).value<0) {
            codes[row]=*result;
            tid=0;
            ev|=2048;
        }
        if(tid && row==4 && deadline && r.extra>=deadline) {
            for(unsigned i=0;i<sizeof(msgbox_5_2);i++) next[i]=msgbox_5_2[i];
            if(!reinit(next,sizeof(msgbox_5_2))) result=next;
            deadline=0;
        }
        if(ev&2048) redraw();
        if(ev&1) OS(2,0,0,0,0);
        if(!(ev&2)) continue;
        Reply p=OS(3,0x434c4e54,0,0,0);
        if(!(p.extra&256)) continue;
        if(tid) { SYS(99,4,tid,0); continue; }
        for(unsigned i=0;i<5;i++) if(pressed(p,10,10+25*i,30,20)) {
            row=i;
            result=record;
            tid=create(record,inputbox_entry,prepare(row));
            if(tid<=0) { tid=0; break; }
            if(row==1) {
                Action actions[3]; actions[0]=actions[1]=0; actions[2]=fun_show_help;
                callbacks(actions,3);
            }
            deadline=row==4?r.extra+100:0;
            break;
        }
    }
    // SYS_EXIT tears down the shared address space, including any worker.
    if(!tid) OS(10,25,h,0,0);
    return 0;
}
