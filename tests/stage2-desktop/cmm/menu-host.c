// Exercise the actual C-- popup state with synthetic client input.
#include <assert.h>
#include <string.h>
#include "runtime.h"
#include "menu.h"

dword frame_w=240;
int frame_h=90;
static qword input;
static int wheel;
qword cmm_read_input(dword op) { return input; }
long cmm_call(long sys,long op,long a,long b,long c) {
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
    char data[]="First|Ctrl+1\r\n-\nSecond\nThird";
    open_lmenu(239,89,MENU_TOP_LEFT,2,data);
    data[0]='?';
    assert(cmm_popup.count==3 && cmm_popup.current==1);
    assert(cmm_popup.x+cmm_popup.w==240 && cmm_popup.y+cmm_popup.h==90);
    assert(!strcmp(cmm_popup.items[0].name,"First"));
    assert(!strcmp(cmm_popup.items[0].key,"Ctrl+1"));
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
