/* Native FASM/mini.asm and FASM/jmp2pat.asm examples. */
#include "ufmod.h"
extern long native_call(long,long,long,long,long);
extern unsigned key_event(void),click_event(void);
extern void draw_text(int,int,unsigned,const char *),present(int,int);
extern unsigned frame[] __attribute__((visibility("hidden")));
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))

enum { WIDTH=176, BG=0xc0c0c0 };
static int details,paused,error,volume,selected,mini;
static char path[4096];
static void box(int x,int y,int w,int h,unsigned color) {
    for (int j=y;j<y+h;j++) for (int i=x;i<x+w;i++) frame[j*WIDTH+i]=color;
}
static void button(int x,int y,int w,const char *text,int inset) {
    box(x,y,w,20,inset?0x505050:0xffffff);
    box(x+1,y+1,w-1,19,inset?0xffffff:0x505050);
    box(x+1,y+1,w-2,18,BG);
    int len=0;
    while (text[len]) ++len;
    draw_text(x+w/2-4*len,y+2,0,text);
}
static void place(void) {
    int h=mini || error?58:details?120:40;
    long screen=OS(13,9,0,0,0);
    int x=((screen&65535)-WIDTH)/2,y=((screen>>16)-h-24)/2;
    OS(13,31,WIDTH+(h<<16),x+(y<<16),0);
    const char *caption=error?":-(":mini?"FASM":"Jump2Pattern";
    OS(13,35,caption,error?3:mini?4:12,0);
}
static void digits(char *s,unsigned n,int len) {
    while (len) { s[--len]='0'+n%10; n/=10; }
}
static void draw(void) {
    box(0,0,WIDTH,120,BG);
    if (mini || error) {
        draw_text(10,8,0,error==2?"PCM unavailable":error?"Error":"uFMOD ruleZ!");
        button(69,28,38,"OK",0);
        present(WIDTH,58);
        return;
    }
    button(10,10,18,"1",selected==1);
    button(40,10,18,"2",selected==2);
    button(70,10,18,"3",selected==3);
    button(100,10,64,paused?"Resume":"Pause",0);
    if (details) {
        draw_text(8,36,0,uFMOD_GetTitle());
        char pos[]="Order 000  Row 000";
        unsigned where=uFMOD_GetRowOrder();
        digits(pos+6,where>>16,3);
        digits(pos+15,where&65535,3);
        draw_text(8,54,0,pos);
        char level[]="00:00       Vol 25";
        unsigned seconds=uFMOD_GetTime()/1000;
        digits(level,seconds/60,2); digits(level+3,seconds%60,2);
        digits(level+16,volume,2);
        draw_text(8,72,0,level);
        unsigned stats=uFMOD_GetStats();
        for (int k=0;k<2;k++) {
            unsigned v=(stats>>(k?0:16))&32767;
            box(8,94+k*9,160,6,0x404040);
            box(8,94+k*9,v*160/32767,6,0x00ee00);
        }
    }
    present(WIDTH,details?120:40);
}
static int option(const char **arg,const char *name) {
    const char *s=*arg;
    while (*name) if (*s++!=*name++) return 0;
    if (*s && *s!=' ') return 0;
    while (*s==' ') s++;
    *arg=s;
    return 1;
}
int examples_main(const char *arg,const void *xm,unsigned size,int is_mini) {
    mini=is_mini;
    volume=25;
    unsigned flags=0;
    if (!arg || mini) arg="";
    while (*arg) {
        if (option(&arg,"--once")) flags|=XM_NOLOOP;
        else if (option(&arg,"--paused")) flags|=XM_SUSPENDED;
        else break;
    }
    paused=(flags&XM_SUSPENDED)!=0;
    details=*arg!=0;
    if (*arg) {
        int quoted=*arg=='"',i=0;
        arg+=quoted;
        while (*arg && i<4095 && (!quoted || *arg!='"')) path[i++]=*arg++;
        path[i]=0;
        error=!uFMOD_LoadSong(path,0,XM_FILE|flags);
    } else error=!uFMOD_LoadSong(xm,size,XM_MEMORY|flags);
    place();
    int dirty=1;
    unsigned prev=0;
    for (;;) {
        if (!error && uFMOD_WaveOut()) {
            error=2;
            place();
            dirty=1;
        }
        unsigned now=uFMOD_GetTime();
        if (details && now-prev>=80) dirty=1;
        if (dirty) { draw(); prev=now; dirty=0; }
        long ev=OS(15,1|2|8|2048,error || paused?-1:1,0,0);
        if (ev<0) break;
        if (!ev) continue;
        dirty=1;
        int action=0,delta=0;
        if (ev&1) {
            unsigned scan=(key_event()>>8)&255;
            if (scan==1 || ((error || mini) && scan==28)) break;
            if (scan>=2 && scan<=4) action=scan-1;
            if (scan==25 || scan==19 || scan==57) action=4;
            if (scan==15 && !mini && !error) { details=!details; place(); }
            if (scan==72 || scan==13) delta=1;
            if (scan==80 || scan==12) delta=-1;
            if ((scan==75 || scan==77) && !mini && !error) {
                unsigned order=uFMOD_GetRowOrder()>>16;
                uFMOD_Jump2Pattern(scan==75?order?order-1:0:order+1);
                selected=0;
            }
        }
        if (ev&2) {
            unsigned xy=click_event(),x=xy&65535,y=xy>>16;
            if (mini || error) {
                if (x>=69 && x<107 && y>=28 && y<48) break;
            } else if (y>=10 && y<30) {
                if (x>=100 && x<164) action=4;
                for (int i=0;i<3;i++) if (x-10-30*i<18) action=i+1;
            }
        }
        if (ev&8) delta=OS(13,50,0,0,0)<0?1:-1;
        if (mini || error) continue;
        if (action==4) {
            paused=!paused;
            if (paused) uFMOD_Pause(); else uFMOD_Resume();
        } else if (action) {
            selected=action;
            uFMOD_Jump2Pattern(action==1?0:action==2?8:11);
        }
        if (delta && volume+delta>=0 && volume+delta<=25) {
            volume+=delta;
            uFMOD_SetVolume(volume);
        }
    }
    uFMOD_StopSong();
    return error;
}
