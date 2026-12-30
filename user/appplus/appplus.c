// Native port of app_plus/app_plus.c and added_sysdir.c.
#include "../lib/gui.h"
#include "../lib/fs.h"
#include "../lib/obj/proc_lib.h"

#define WINW 570
#define WINH 300
#define CONX 28
#define BTN_MANUAL_SEARCH 10
#define BTN_OPEN_ANYWAY 11
#define APP_PLUS_INI_PATH "/sys/settings/app_plus.ini"
#define NATIVE_INI_PATH "/settings/app_plus.ini"

extern "C" const dword warning_icon[];
char folder[4096];
opendialog o_dialog={2,0,0,0,0,0,#open_dialog_path,#draw_window,0,#folder,0,0,420,0,320,0};
int active_button_id=BTN_MANUAL_SEARCH;
const char *message;

bool SetAdditionalSystemDirectory(const char *path) {
    return cmm_call(13,59,(addr)path,0,0)==0;
}
void EventOpenApp() {
    const char *path=APP_PLUS_INI_PATH;
    CmmFileInfo info;
    int error=GetFileInfo(path,&info);
    if (error==-3) {
        path=NATIVE_INI_PATH;
        error=GetFileInfo(path,&info);
    }
    if (error || (info.attributes & 16) || !info.size || info.size>65536) {
        message="Could not read APP_PLUS.INI.";
        return;
    }
    int pid=RunProgram("/SYS/SYSPANEL",path);
    if (pid==-3) pid=RunProgram("/PROGRAMS/SYSPANEL.BIN",path);
    if (pid<0) message="Could not start System Panel.";
    else ExitProcess();
}
// WaitAutosearch in app_plus.c lets SEARCHAP finish binding the external
// directory before declaring floppy mode. Bound the wait for a stuck helper.
struct AppProcess { qword pid; char name[32]; dword threads,mode; };
static bool searching() {
    AppProcess tasks[11];
    long count=cmm_call(13,1,#tasks,sizeof(tasks),0);
    for (int i=0;i<count;i++) {
        if (tasks[i].mode==3) continue;
        const char *s=tasks[i].name;
        int n=0;
        while (n<8 && (s[n]|32)=="searchap"[n]) ++n;
        if (n==8 && (!s[n] || (s[n]=='.' && (s[n+1]|32)=='b' &&
            (s[n+2]|32)=='i' && (s[n+3]|32)=='n' && !s[n+4]))) return true;
    }
    return false;
}
void WaitAutosearch() {
    for (int i=0;i<500 && searching();i++) cmm_call(10,4,2,0,0);
}
void CheckKosMounted() {
    if (dir_exists("/kolibrios")) { EventOpenApp(); return; }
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
    // Do not expose an unpainted window during a delayed volume search.
    bool waiting=searching();
    if (waiting) {
        cmm_call(13,82,0,0,0);
        WaitAutosearch();
    }
    CheckKosMounted();
    if (waiting) cmm_call(13,82,1,0,0);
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
