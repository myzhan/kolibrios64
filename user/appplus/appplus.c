// Native port of app_plus/app_plus.c and added_sysdir.c.
#include "../lib/gui.h"
#include "../lib/fs.h"
#include "../lib/obj/proc_lib.h"

#define WINW 570
#define WINH 300
#define CONX 28
#define BTN_MANUAL_SEARCH 10
#define BTN_OPEN_ANYWAY 11
#define APP_PLUS_INI_PATH "/settings/app_plus.ini"

extern "C" const dword warning_icon[];
char folder[4096];
opendialog o_dialog={2,0,0,0,0,0,#open_dialog_path,#draw_window,0,#folder,0,0,420,0,320,0};
int active_button_id=BTN_MANUAL_SEARCH;
const char *message;

bool SetAdditionalSystemDirectory(const char *path) {
    return cmm_call(13,59,(addr)path,0,0)==0;
}
void EventOpenApp() {
    if (!file_exists(APP_PLUS_INI_PATH)) message="Could not read /settings/app_plus.ini.";
    else if (RunProgram("/PROGRAMS/SYSPANEL.BIN",APP_PLUS_INI_PATH)<0)
        message="Could not start System Panel.";
    else ExitProcess();
}
void CheckKosMounted() {
    if (real_dir_exists("/kolibrios")) { EventOpenApp(); return; }
    // Physical volume zero is already covered by the default alias.
    long count=cmm_call(12,0,0,0,0);
    char physical[]="1:/kolibrios";
    for (int i=1;i<count && i<10;i++) {
        physical[0]='0'+i;
        if (SetAdditionalSystemDirectory(physical)) { EventOpenApp(); return; }
    }
}
void DrawButtons() {
    for (int i=0;i<2;i++) {
        int id=BTN_MANUAL_SEARCH+i,y=217+36*i,w=i ? 426 : 246;
        DrawBar(CONX,y,w,26,0x888888);
        DrawBar(CONX+1,y+1,w-2,24,id==active_button_id ? 0xb5d7f1 : 0xd8d8d8);
        DefineHiddenButton(CONX,y,w,26,id);
        WriteText(CONX+10,y+6,0x90,0x202020,i ?
            "Open APP+ anyway (some programs won't be available)" : "Choose /kolibrios/ folder...");
    }
}
void draw_window() {
    DefineAndDrawWindow(227,100,WINW,WINH,WINDOW_NORMAL,0xf0f0f0,"Warning!",0);
    for (int i=0;i<324;i++) PutPixel(CONX+i%18,24+i/18,warning_icon[i]);
    WriteText(55,25,0x90,0xb92234,"KolibriOS is running in floppy mode");
    WriteText(CONX,67,0x90,0x202020,"A lot of apps aren't available.");
    WriteText(CONX,107,0x90,0x202020,"The reason is that additional system directory is not mounted.");
    WriteText(CONX,127,0x90,0x202020,"But you can find and set it manually. Its name is 'kolibrios'.");
    WriteText(CONX,147,0x90,0x202020,"You can also download latest-dirstr.7z via WebView and find");
    WriteText(CONX,167,0x90,0x202020,"it inside.");
    if (message) WriteText(CONX,191,0x90,0xb92234,message);
    DrawButtons();
}
void EventManualSearch() {
    int result=OpenDialog_start(#o_dialog);
    if (result==NativeProc::UNAVAILABLE) message="Could not open the folder chooser.";
    else if (o_dialog.status) {
        if (SetAdditionalSystemDirectory(folder)) EventOpenApp();
        else message="Could not use the selected directory.";
    }
}
void EventButton(int id) {
    if (id==1) ExitProcess();
    if (id==BTN_MANUAL_SEARCH) EventManualSearch();
    if (id==BTN_OPEN_ANYWAY) EventOpenApp();
    draw_window();
}
void main() {
    if (param[0]) { SetAdditionalSystemDirectory(param); return; }
    CheckKosMounted();
    SetEventMask(EVM_REDRAW+EVM_KEY+EVM_BUTTON);
    loop() switch(WaitEvent()) {
        case evButton: EventButton(GetButtonID()); break;
        case evKey: {
            int key=GetKeyScancode();
            if (key==1) ExitProcess();
            if (key==28) EventButton(active_button_id);
            if (key==15) { active_button_id^=1; draw_window(); }
            break;
        }
        case evReDraw: draw_window(); break;
    }
}
