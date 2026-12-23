#include "gui.h"
static void advance(Control *button,void *data) {
    (void)button;
    ProgressBarSetText(data,"Clicked");
    SetProgressBarPulse(data,5);
    RedrawControl(data);
}
int bcc_main(void) {
    if(LibGUIversion()!=91025 || InitLibGUI()) return 1;
    Control *w=CreateWindow();
    Control *label=CreateText(&(Text){24,20,0,0x19344d,0,0,"Native libGUI"});
    Control *b=CreateButtonWithText(&(Rect){24,60,110,34},"Start");
    Control *p=CreateProgressBar(&(Progress){{24,118,272,26},0.25f});
    if(!w || !label || !b || !p || !SetCallbackFunction(b,PRESSED,advance,p)) return 2;
    PackControls(w,label);
    PackControls(w,b);
    PackControls(w,p);
    SetFocuse(b);
    LibGUImain(w);
    DestroyControl(w);
    return 0;
}
