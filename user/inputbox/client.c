// Native version of programs/develop/libraries/InputBox/Examples/bcc/test(InputBox)BCC.c.
#include "inputbox.h"
#include "system.h"

static int error;
static void OnRedraw(void) {
    rect(0,0,315,176,0xffffff);
    rect(8,60,81,33,0xff0000);
    rect(104,60,81,33,0x00ff00);
    rect(200,60,93,33,0xffff00);
    text(16,68,"Set Left",0);
    text(116,68,"Set Top",0);
    text(203,68,"Set Caption",0);
    if(error) text(8,120,"Error",0xb00000);
}
int Main(void) {
    long h=OS(10,23,"/LIB/INPUTBOX.K64",0,0).value;
    if(h<0) return 1;
    long addr=OS(10,29,h,"InputBox",0).value;
    if(addr<=0) return 1;
    InputBoxProc show=(InputBoxProc)addr;
    title("Test InputBox");
    if(SYS(31,pack(315,176),pack(100,70),0)<0) return 1;
    SYS(72,1,0,0);
    OnRedraw();
    for(;;) {
        long ev=OS(15,2048|16|2|1,-1,0,0).value;
        if(ev<0 || (ev&16)) break;
        if(ev&2048) OnRedraw();
        if(ev&1) OS(2,0,0,0,0);
        if(!(ev&2)) continue;
        Reply r=OS(3,0x434c4e54,0,0,0);
        unsigned pos;
        char buf[100];
        if(pressed(r,8,60,81,33) || pressed(r,104,60,81,33)) {
            int left=(r.value&65535)<100;
            error=show(&pos,"Input",left?"Enter new left":"Enter new top",left?"100":"70",
                       IBF_NUMBER|(left?IBF_PARENT_REL:IBF_SCREEN_REL),sizeof(pos),OnRedraw,inputbox_entry);
            if(!error) {
                Word move=left?0xffffffffffff0000ul|pos:0xffffffff0000fffful|((Word)pos<<16);
                error=pos>=65535 || SYS(99,13,0,move)<0;
            }
        } else if(pressed(r,200,60,93,33)) {
            error=show(buf,"Input","Enter new caption","Test InputBox",
                       IBF_STRING|IBF_MOUSE_REL,sizeof(buf),OnRedraw,inputbox_entry);
            if(!error) title(buf);
        } else continue;
        OnRedraw();
    }
    OS(10,25,h,0,0);
    return 0;
}
