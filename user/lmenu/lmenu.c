// Standalone /SYS/DEVELOP/MENU for C-- applications.
#include "../lib/gui/menu.h"

// Native callers pack geometry in their own argument. The original
// lib/gui/menu.h instead passes plain menu text and shares four DWORDs
// named LMENU. The same syscall bridge returns both base (RAX) and the
// actual mapping size (RDX), the two SysV result words of this struct.
typedef struct { long base; qword bytes; } Mapping;
extern Mapping OpenRegion(long,long,long,long,long) __asm__("cmm_call");

int Options(char *param, qword *value) {
    if (*param!='@') return 0;
    qword options=0;
    for (int i=1;i<=11;i++) {
        char c=param[i];
        if (c>='0' && c<='9') options=options*16+c-'0';
        else if (c>='a' && c<='f') options=options*16+c-'a'+10;
        else return 0;
    }
    *value=options;
    return 1;
}

// The red arrow marks the caller's current value, independent of hover.
void DrawSelection(int selected) {
    if (selected<=0 || selected>cmm_popup.count) return;
    int top=2+cmm_popup.items[selected-1].top-cmm_popup.scroll;
    if (top<2 || top+CMM_ITEM_H>cmm_popup.h-2) return;
    for (int i=0;i<5;i++)
        DrawBar(cmm_popup.x+5+i,top+8+i,1,9-2*i,0xee0000);
}

void main(char *param) {
    if (!param || !*param) return;
    qword options=0;
    int x,y,position,selected;
    addr shared=0;
    if (Options(param,&options)) {
        x=(int)(options>>28);
        y=(int)((options>>12)&65535);
        position=(int)((options>>8)&15);
        selected=(int)(options&255);
        param+=12;
    } else {
        Mapping area=OpenRegion(10,41,(long)"LMENU",1,0);
        if (area.base<=0 || area.bytes<16) return;
        shared=(addr)area.base;
        selected=(int)ESDWORD[shared];
        x=(int)ESDWORD[shared+4];
        y=(int)ESDWORD[shared+8];
        position=(int)ESDWORD[shared+12];
        // Cancel also on malformed input, failed window creation or close.
        ESDWORD[shared]=0;
    }
    if (position<0 || position>MENU_BOT_RIGHT || selected<0 || selected>128) return;
    long screen=cmm_call(13,9,0,0,0);
    int sw=(word)screen, sh=(word)(screen>>16);
    if (sw<128 || sh<52) return;
    frame_w=sw>800 ? 800 : sw;
    frame_h=sh>624 ? 600 : sh-24;
    cmm_open_lmenu(0,0,0,selected,param);
    if (!cmm_popup.count) return;
    if (shared) cmm_popup.current=-1;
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
        DrawSelection(selected);
        cmm_present();
        long events=cmm_call(15,15|16|2048|CMM_FOCUS_LOST|CMM_POINTER_MOVE,-1,0,0);
        if (events<0 || (events&16)) return;
        // Original menu/menu.c starts with no hover. The first Up/Down
        // selects the last/first real row, regardless of the marked row.
        if ((events&(15|CMM_FOCUS_LOST|CMM_POINTER_MOVE))==1 && cmm_popup.current<0) {
            switch (GetKeyScancode()) {
                case 1: case 28: return;
                case 71: case 80: cmm_menu_select(0); break;
                case 72: case 79: cmm_menu_select(cmm_popup.count-1); break;
            }
        } else if (events&(15|CMM_FOCUS_LOST|CMM_POINTER_MOVE)) cmm_menu_event(events);
    }
    int result=get_menu_click();
    if (shared) ESDWORD[shared]=result;
    cmm_call(0,result,0,0,0);
}
