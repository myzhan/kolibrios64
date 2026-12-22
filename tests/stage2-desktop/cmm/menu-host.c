// Exercise the actual C-- popup state with synthetic client input.
#include <assert.h>
#include <string.h>
#define CMM_MOUSE 1
#include "runtime.h"
#include "menu.h"

dword frame_w=240;
int frame_h=90;
static qword input;
static int wheel;
static qword tick;
qword cmm_box_event(void) { return input; }
qword cmm_ticks(void) {return tick;}
qword cmm_read_input(dword op) { return input; }
long cmm_call(long sys,long op,long a,long b,long c) {
    if (sys==15 && op==CMM_POINTER_MOVE && !a) return 0;
    if (sys==13 && op==49 && a==2 && b==-1) return 35;
    assert(sys==13 && op==50);
    return wheel;
}
static void click(int x,int y) {
    input=((qword)0x100<<32)|((qword)y<<16)|x;
    cmm_menu_event(2);
}
static void key(unsigned code) {
    input=(qword)code<<32;
    cmm_menu_event(1);
}
int main(void) {
    input=((qword)0x202<<32)|((qword)8<<16)|47;
    cmm_mouse_get();
    assert(mouse.down && mouse.pkm && mouse.move && mouse.key==MOUSE_RIGHT);
    input&=0xffffffffu;
    cmm_mouse_get();
    assert(mouse.up && mouse.click && !mouse.dblclick && mouse.pkm);
    tick=20;
    input|=(qword)0x202<<32;
    cmm_mouse_get();
    input&=0xffffffffu;
    cmm_mouse_get();
    assert(mouse.up && !mouse.click && mouse.dblclick);
    input=((qword)0x101<<32)|10;
    cmm_mouse_get();
    input=((qword)1<<32)|11;
    cmm_mouse_get();
    assert(mouse.drag && mouse.move && mouse.lkm);
    input=11;
    cmm_mouse_get();
    assert(mouse.up && !mouse.drag && !mouse.click);
    char data[]="First|Ctrl+1\r\n-\nSecond\nThird";
    open_lmenu(239,89,MENU_TOP_LEFT,2,data);
    data[0]='?';
    assert(cmm_popup.count==3 && cmm_popup.current==1);
    assert(cmm_popup.x+cmm_popup.w==240 && cmm_popup.y+cmm_popup.h==90);
    assert(!strcmp(cmm_popup.items[0].name,"First"));
    assert(!strcmp(cmm_popup.items[0].key,"Ctrl+1"));
    input=((qword)(cmm_popup.y+6)<<16)|(cmm_popup.x+4);
    cmm_menu_event(CMM_POINTER_MOVE);
    assert(cmm_popup.current==0 && !get_menu_click());
    click(cmm_popup.x+4,cmm_popup.y+27);
    assert(cmm_popup.count && !get_menu_click());
    click(cmm_popup.x+4,cmm_popup.y+31);
    assert(!cmm_popup.count && get_menu_click()==2 && !get_menu_click());

    open_lmenu(1,1,MENU_BOT_RIGHT,0,"a\nb\nc\nd\ne");
    assert(!cmm_popup.x && !cmm_popup.y);
    key(72);
    assert(cmm_popup.current==4 && cmm_popup.scroll>0);
    wheel=1;
    cmm_menu_event(8);
    assert(!cmm_popup.current && !cmm_popup.scroll);
    key(79); key(71); key(80); key(28);
    assert(get_menu_click()==2 && !get_menu_click());
    open_lmenu(200,0,MENU_TOP_RIGHT,0,"a");
    assert(cmm_popup.x+cmm_popup.w==200);
    click(0,0);
    assert(!cmm_popup.count && !get_menu_click());
    open_lmenu(2,80,MENU_BOT_LEFT,0,"a");
    assert(cmm_popup.y+cmm_popup.h==80);
    key(1);
    assert(!cmm_popup.count && !get_menu_click());

    open_lmenu(0,0,0,0,"a");
    cmm_menu_event(CMM_FOCUS_LOST|2);
    assert(!cmm_popup.count && !get_menu_click());
    char many[4097];
    memset(many,'a',sizeof many);
    many[4096]=0;
    open_lmenu(0,0,0,0,many);
    assert(!cmm_popup.count);
    for (int i=1;i<258;i+=2) many[i]='\n';
    many[258]=0;
    open_lmenu(0,0,0,0,many);
    assert(!cmm_popup.count);
    many[256]=0;
    open_lmenu(0,0,0,128,many);
    assert(cmm_popup.count==128 && cmm_popup.current==127);
}
