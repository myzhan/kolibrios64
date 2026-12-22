// Standalone /SYS/DEVELOP/MENU for native C-- applications.
// The launch argument is a private snapshot. Return one-based row or zero.
#include "../lib/gui/menu.h"

void main(char *param) {
    if (!param || *param!='@') return;
    qword options=0;
    for (int i=1;i<=11;i++) {
        char c=param[i];
        if (c>='0' && c<='9') options=options*16+c-'0';
        else if (c>='a' && c<='f') options=options*16+c-'a'+10;
        else return;
    }
    int x=(int)(options>>28), y=(int)((options>>12)&65535);
    int position=(int)((options>>8)&15), selected=(int)(options&255);
    if (position>MENU_BOT_RIGHT || selected>128) return;
    long screen=cmm_call(13,9,0,0,0);
    int sw=(word)screen, sh=(word)(screen>>16);
    if (sw<128 || sh<52) return;
    frame_w=sw>800 ? 800 : sw;
    frame_h=sh>624 ? 600 : sh-24;
    cmm_open_lmenu(0,0,0,selected,param+12);
    if (!cmm_popup.count) return;
    int w=cmm_popup.w,h=cmm_popup.h;
    x=cmm_menu_anchor(x,w,sw,position&1);
    y=cmm_menu_anchor(y,h,sh,position&2);
    if (y<24) y=24;

    // The regular window has a 24-pixel caption and a 128-pixel minimum
    // width. Both the compositor and hit testing obey the same shape.
    int width=w<128 ? 128 : w;
    int left=x+width>sw ? sw-width : x;
    cmm_popup.x=x-left;
    frame_w=width;
    frame_h=h;
    if (cmm_call(13,31,width|(h<<16),left|((y-24)<<16),1)) return;
    addr shape=#frame;
    for (int row=0;row<h+24;row++)
        for (int col=0;col<width;col++)
            DSBYTE[shape++]=row>=24 && col>=cmm_popup.x && col<cmm_popup.x+w;
    if (cmm_call(13,100,#frame,0,0)) return;
    sc.get();
    cmm_call(13,72,1,0,0);
    while (cmm_popup.count) {
        cmm_menu_draw();
        cmm_present();
        long events=cmm_call(15,15|16|2048|CMM_FOCUS_LOST|CMM_POINTER_MOVE,-1,0,0);
        if (events<0 || (events&16)) return;
        if (events&(15|CMM_FOCUS_LOST|CMM_POINTER_MOVE)) cmm_menu_event(events);
    }
    cmm_call(0,get_menu_click(),0,0,0);
}
