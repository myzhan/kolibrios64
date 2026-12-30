// Based on programs/cmm/misc/easyshot.c. Keep K64's DIRECT hotkey
// and stream screenshots to a create-only FAT32 transaction.
#include "../lib/kolibri.h"
#include "../lib/strings.h"
#include "../lib/gui.h"
#include "../lib/fs.h"
#include "../lib/obj/box_lib.h"
#include "../lib/obj/proc_lib.h"

#define PD 18
#define SETTINGS_Y 106
enum {
    BTN_SCREENSHOT=10, BTN_RECORD, BTN_SETTINGS, BTN_CHOOSE_SAVING_PATH,
    BTN_LESS, BTN_MORE
};

proc_info Form;
bool recording=false, show_settings=false;
int delay=1, next_number=1;
qword deadline;
char save_path[4096]="/", save_file_name[4096], selected[4096];
// Original LANG_RUS captions, with UTF-8 status text and file paths.
bool ru;
enum { READY, RECORDING, NO_DIR, EXHAUSTED, WRITE_ERROR, HIDE_ERROR, TOO_LONG, SAVED, COPIED, COPY_ERROR };
int status=READY;
const char *StatusText() {
    if (status==COPIED) return ru ? "Снимок скопирован" : "Image copied to clipboard.";
    if (status==COPY_ERROR) return ru ? "Ошибка копирования" : "Clipboard copy failed.";
    if (status==SAVED) return save_file_name;
    if (status==RECORDING) return ru ? "Запись кадров экрана" : "Recording desktop frames";
    if (status==NO_DIR) return ru ? "Папка для сохранения не существует!" : "Saving directory not found";
    if (status==EXHAUSTED) return ru ? "Нет свободного номера" : "No free screenshot number";
    if (status==WRITE_ERROR) return ru ? "Ошибка сохранения скриншота" : "Could not save the screenshot";
    if (status==HIDE_ERROR) return ru ? "Не удалось скрыть окно" : "Could not hide window";
    if (status==TOO_LONG) return ru ? "Слишком длинный путь" : "Save path too long";
    return ru ? "Готов." : "Ready.";
}

void ActionButton(int x,int width,int id,dword bg,const char *label) {
    DefineButton(x,PD,width,28,id,bg);
    int cells=0;
    for (const char *s=label; *s;) {
        unsigned code;
        s+=utf8_cell(s,4,&code);
        cells+=utf8_cell_width(code);
    }
    x+=(width-cells*8)/2+1;
    dword shadow=0;
    for (int bit=0;bit<24;bit+=8) shadow|=(((bg>>bit)&255)*230/255)<<bit;
    WriteTextUTF8(x+1,PD+9,0x90,shadow,label);
    WriteTextUTF8(x,PD+8,0x90,0xffffff,label);
}
edit_box edit_save={260,PD,SETTINGS_Y+50,0xffffff,0x94AECE,0x808080,0x808080,
    0x10000000,sizeof(save_path)-18,#save_path,0,ed_utf8,1,1};
opendialog open_folder_dialog={2,#Form,#communication_area_name,0,0,#save_path,
    #open_dialog_path,#DrawWindow,0,#selected,0,0,420,NULL,320,NULL};

void DrawWindow() {
    sc.get();
    int x=screen.w-400,y=screen.h/3;
    if (frame_w) {
        x=cmm_left; y=cmm_top;
        if (show_settings!=(frame_w==345)) {
            qword geom=cmm_menu_geometry();
            if (geom) { x=(word)geom; y=(word)(geom>>16)-skin_h; }
        }
    }
    DefineAndDrawWindow(x,y,show_settings ? 345 : 280,show_settings ? 196 : 86,
        0x34,sc.work,"EasyShot",0);
    GetProcessInfo(#Form,SelfInfo);
    if (!recording) {
        ActionButton(PD,101,BTN_SCREENSHOT,0x0090B8,ru ? "Скриншот" : "Screenshot");
        ActionButton(PD+105,75,BTN_RECORD,0x0090B8,ru ? "Запись" : "Record");
    } else {
        ActionButton(PD,180,BTN_RECORD,0xC75C54,ru ? "Остановить запись" : "Stop recording");
    }
    DefineButton(PD+200,PD,35,28,BTN_SETTINGS,sc.button);
    for (int i=0;i<=2;i++) DrawBar(PD+210,i*5+PD+9,15,2,sc.button_text);
    DrawPathUTF8(PD,35+PD,(int)frame_w-2*PD,1,sc.work_text,StatusText(),1,sc.light);
    if (show_settings) {
        WriteTextUTF8(PD,SETTINGS_Y-26,0x90,sc.work_text,
            ru ? "Ctrl+C: снимок без настроек" : "Ctrl+C copies when settings are closed");
        WriteTextUTF8(PD,SETTINGS_Y,0x90,sc.work_text,ru ? "Задержка в секундах" : "Delay in seconds");
        DrawCaptButton(192,SETTINGS_Y-6,28,24,BTN_LESS,sc.button,sc.button_text,"-");
        WriteText(232,SETTINGS_Y,0x90,sc.work_text,itoa(delay));
        DrawCaptButton(258,SETTINGS_Y-6,28,24,BTN_MORE,sc.button,sc.button_text,"+");
        WriteTextUTF8(PD,SETTINGS_Y+30,0x90,sc.work_text,ru ? "Путь сохранения скриншота" : "Save path");
        edit_box_draw stdcall (#edit_save);
        DrawCaptButton(286,SETTINGS_Y+50,38,22,BTN_CHOOSE_SAVING_PATH,sc.button,sc.button_text,"...");
    }
}

bool GetSavingPath() {
    int n=(int)strlen(#save_path);
    if (!n || n>(int)sizeof(save_file_name)-18 || !dir_exists(#save_path)) {
        status=NO_DIR;
        return false;
    }
    strcpy(#save_file_name,#save_path);
    if (save_file_name[n-1]!='/') save_file_name[n++]='/';
    for (int i=next_number;i<=9999;i++) {
        save_file_name[n]=0;
        if (n==1) {
            strcpy(#save_file_name,"/EASY0000.PNG");
            int value=i;
            for (int j=8;j>=5;j--) { save_file_name[j]='0'+value%10; value/=10; }
        } else {
            strcat(#save_file_name,"scr_");
            strcat(#save_file_name,itoa(i));
            strcat(#save_file_name,".png");
        }
        if (!file_exists(#save_file_name)) {
            next_number=i;
            return true;
        }
    }
    status=EXHAUSTED;
    return false;
}

bool MakeScreenshot() {
    if (!GetSavingPath()) return false;
    if (cmm_screen_png(#save_file_name)) {
        status=WRITE_ERROR;
        return false;
    }
    next_number++;
    status=SAVED;
    return true;
}

void EventScreenshotClick(bool clipboard) {
    if (recording) return;
    if (cmm_call(13,15,1,0,0)) { status=HIDE_ERROR; return; }
    cmm_call(15,0,delay*100+1,0,0);
    if (clipboard) {
        status=COPY_ERROR;
        if (!cmm_call(13,12,0,0,0)) {
            if (!cmm_call(13,223,0,0,0)) status=COPIED;
            cmm_call(13,14,0,0,0);
        }
    } else MakeScreenshot();
    cmm_call(13,15,0,0,0);
}
void NextFrame() {
    deadline=cmm_ticks()+(delay ? delay : 1)*100;
}
void EventRecordingClick() {
    recording=!recording;
    status=recording ? RECORDING : READY;
    if (recording) NextFrame();
}
void EventChooseSavePathClick() {
    selected[0]=0;
    OpenDialog_init stdcall (#open_folder_dialog);
    OpenDialog_start stdcall (#open_folder_dialog);
    if (open_folder_dialog.status) {
        if (strlen(#selected)>edit_save.max) { status=TOO_LONG; return; }
        next_number=1;
        edit_box_set_text stdcall (#edit_save,#selected);
    }
}
void ChangeDelay(int delta) {
    if (delay+delta>=0 && delay+delta<=10) delay+=delta;
    if (recording) NextFrame();
}
void main() {
    if (streq(#param,"DIRECT")) {
        cmm_call(13,82,0,0,0);
        cmm_call(15,0,1,0,0);
        cmm_call(0,MakeScreenshot() ? 0 : 1,0,0,0);
        return;
    }
    // Prefer the original temporary volume when it has been mounted.
    if ((cmm_call(13,73,0,0,0)&1) && dir_exists("/tmp0/1"))
        edit_box_set_text stdcall (#edit_save, "/tmp0/1");
    ru=(byte)cmm_call(13,115,0,0,0)==3;
    SetEventMask(EVM_REDRAW+EVM_KEY+EVM_BUTTON+EVM_MOUSE);
    loop() {
        long timeout=-1;
        if (recording) {
            qword now=cmm_ticks();
            timeout=now<deadline ? (long)(deadline-now) : 0;
        }
        int event=WaitEventTimeout(timeout);
        if (event==evButton) {
            int id=GetButtonID();
            if (id==1) ExitProcess();
            if (id==BTN_SCREENSHOT) EventScreenshotClick(false);
            if (id==BTN_RECORD) EventRecordingClick();
            if (id==BTN_SETTINGS) show_settings=!show_settings;
            if (id==BTN_CHOOSE_SAVING_PATH) EventChooseSavePathClick();
            if (id==BTN_MORE || id==BTN_LESS) ChangeDelay(id==BTN_MORE ? 1 : -1);
            DrawWindow();
        } else if (event==evKey) {
            GetKey();
            if (key_scancode==SCAN_CODE_ESC) ExitProcess();
            if (key_scancode==SCAN_CODE_ENTER) EventScreenshotClick(false);
            else if (key_scancode==46 && !show_settings && (key_modifier&(KEY_LCTRL|KEY_RCTRL)))
                EventScreenshotClick(true);
            else if (key_scancode==64) ru=!ru;
            else if (key_scancode==60) EventRecordingClick();
            else if (key_scancode==72 || key_scancode==80) ChangeDelay(key_scancode==72 ? 1 : -1);
            else if (show_settings) {
                edit_box_key stdcall (#edit_save);
                next_number=1;
            }
            DrawWindow();
        } else if (event==evMouse && show_settings) {
            edit_box_mouse stdcall (#edit_save);
        } else if (event==evReDraw) DrawWindow();
        if (recording && cmm_ticks()>=deadline) {
            if (!MakeScreenshot()) recording=false;
            else NextFrame();
            DrawWindow();
        }
    }
}
