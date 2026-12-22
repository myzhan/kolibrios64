// Native adaptation of Leency's C-- downloader. Keep upstream controls,
// settings and key dispatch, stream responses into K64 staged writes.
#include "../lib/gui.h"
#include "../lib/strings.h"
#include "../lib/gui/checkbox.h"
#include "../lib/obj/libini.h"
#include "../lib/obj/box_lib.h"
#include "../lib/obj/http.h"
#include "../lib/fs.h"
#include "controls.cmm"

char settings_file[256], proxy_address[256];
#include "settings.cmm"

_http http;
checkbox autoclose;
char filepath[4096], progress[80];
const char *save_dir, *active_status;
bool invisible, open_file, save_path_set, staged, complete, speed_test;
int redirect_count, attempt;
qword start_time, last_draw;

bool append(char *dst, dword cap, const char *s) {
    dword n=strlen(dst);
    if (n>=cap || strlen(s)>=cap-n) return false;
    while (*s) dst[n++]=*s++;
    dst[n]=0;
    return true;
}
void DrawDlButton(int x,int id,const char *t) {
    DrawCaptButton(x,102,BUT_W,24,id,sc.work_button,sc.work_button_text,t);
}
void DrawWindow() {
    if (invisible) return;
    DefineAndDrawWindow(110,100,WIN_W,WIN_H,0x34,sc.work,"Download Manager",0);
    pb.frame_color=ed.border_color=ed.focus_border_color=sc.work_graph;
    autoclose.disabled=complete;
    if (http.transfer) DrawDlButton((WIN_W-BUT_W)/2,BTN_STOP,"Cancel");
    else if (complete) {
        DrawDlButton(GAPX,BTN_RUN,"Open file");
        DrawDlButton((WIN_W-BUT_W)/2,BTN_DIR," Show in folder ");
        DrawDlButton(WIN_W-BUT_W-GAPX,BTN_NEW,"New download");
    } else DrawDlButton((WIN_W-BUT_W)/2,BTN_START,"Download");
    WriteTextWithBg(GAPX,pb.top+22,0xD0,sc.work_text,active_status,sc.work);
    DrawBar(GAPX,WIN_H-58,WIN_W-GAPX-GAPX,1,sc.work_light);
    DrawBar(GAPX,WIN_H-57,WIN_W-GAPX-GAPX,1,sc.work_dark);
    WriteTextWithBg(GAPX,WIN_H-48,0xD0,sc.work_text,"Download to:",sc.work);
    WriteTextWithBg(GAPX+108,WIN_H-48,0xD0,sc.work_text,filepath[0]?filepath:save_dir,sc.work_light);
    edit_box_draw stdcall (#ed);
    progressbar_draw stdcall (#pb);
    autoclose.draw(GAPX,WIN_H-24);
}

void StopDownloading() {
    if (staged) cmm_call(11,9,0,0,0);
    staged=false;
    http.stop();
}
void DlExit() {
    StopDownloading();
    ExitProcess();
}
void InitDownload() {
    pb.value=0;
    pb.max=100;
    pb.back_color=sc.work_light;
    pb.progress_color=PB_COL_PROGRESS;
    if (!save_path_set) filepath[0]=0;
    complete=false;
    active_status="Ready to download ^_^";
    redirect_count=0;
    EditBox_UpdateText(#ed,ed_focus+ed_always_focus);
}
void DownloadBroken(const char *reason) {
    if (invisible) DlExit();
    StopDownloading();
    pb.progress_color=PB_COL_ERROR;
    pb.max=pb.value=1;
    active_status=reason;
    EditBox_UpdateText(#ed,ed_focus+ed_always_focus);
    DrawWindow();
}
void StartDownloading() {
    if (http.transfer || complete) return;
    InitDownload();
    start_time=last_draw=cmm_ticks();
    if (!strncmp(uEdit,"https://",8) && !proxy_address[0]) {
        DownloadBroken("HTTPS requires proxy_address in app.ini");
        return;
    }
    if (!http.get(#uEdit)) { DownloadBroken("Error while starting download"); return; }
    pb.back_color=0xffffff;
    active_status="Downloading...";
    EditBox_UpdateText(#ed,ed_disabled);
    DrawWindow();
}

bool choose_name() {
    const char *leaf=http.target();
    if (!leaf || !*leaf) return false;
    while (attempt<10) {
        filepath[0]=0;
        if (!append(filepath,sizeof(filepath),save_dir) || !append(filepath,sizeof(filepath),"/")) return false;
        if (attempt) {
            if (!append(filepath,sizeof(filepath),itoa(attempt)) || !append(filepath,sizeof(filepath),"_")) return false;
        }
        attempt++;
        if (!append(filepath,sizeof(filepath),leaf)) return false;
        if (!file_exists(#filepath)) return true;
    }
    return false;
}
bool SaveSpan() {
    if (speed_test) return true;
    if (!staged) {
        attempt=0;
        if (!save_path_set && !choose_name()) return false;
        if (cmm_call(11,6,#filepath,!save_path_set,0)) return false;
        staged=true;
    }
    return !http.delivered() || !cmm_call(11,7,http.span(),http.delivered(),0);
}
void DrawDownloadingProgress() {
    dword kb=http.content_received/1024;
    qword elapsed=cmm_ticks()-start_time;
    pb.max=http.content_length;
    pb.value=http.content_received;
    if (!pb.max) { pb.max=100; pb.value=kb%100; }
    progress[0]=0;
    append(progress,sizeof(progress),"Downloading... ");
    append(progress,sizeof(progress),itoa((int)kb));
    append(progress,sizeof(progress)," KB received (");
    append(progress,sizeof(progress),itoa((int)((qword)kb*100/(elapsed?elapsed:1))));
    append(progress,sizeof(progress)," KB/s)");
    active_status=progress;
    DrawWindow();
}
void CompleteDownload() {
    if (staged) {
        long status=cmm_call(11,8,#filepath,0,0);
        while (status==-4 && !save_path_set && choose_name())
            status=cmm_call(11,11,#filepath,0,0);
        if (status) { DownloadBroken("Could not save file"); return; }
        staged=false;
    }
    StopDownloading();
    if (open_file) RunProgram("/SYS/@OPEN",#filepath);
    if (autoclose.checked) DlExit();
    pb.value=pb.max=1;
    pb.progress_color=PB_COL_COMPLETE;
    active_status="Download completed successfully.";
    complete=!speed_test;
    if (speed_test) EditBox_UpdateText(#ed,ed_focus+ed_always_focus);
    DrawWindow();
}
void MonitorProgress() {
    if (!http.transfer) return;
    if (invisible && cmm_ticks()-start_time>2500) DlExit();
    http.receive(true);
    if (http.flags & FLAG_TRANSFER_FAILED) { DownloadBroken("Download interrupted, nothing saved."); return; }
    if ((http.flags & FLAG_GOT_HEADER) && http.status_code>=200 && http.status_code<300) {
        if (!SaveSpan()) { DownloadBroken("Could not write file"); return; }
    }
    if (http.receive_result) {
        if (!invisible && cmm_ticks()-last_draw>=10) {
            last_draw=cmm_ticks();
            DrawDownloadingProgress();
        }
        return;
    }
    if (!(http.flags & HTTP_GOT_ALL_DATA)) { DownloadBroken("Download interrupted, nothing saved."); return; }
    if (http.status_code>=300 && http.status_code<400) {
        const char *next=http.target();
        if (++redirect_count>=5 || !next || strlen(next)>ed.max) {
            DownloadBroken("Invalid or excessive redirects");
            return;
        }
        edit_box_set_text stdcall (#ed,next);
        http.stop();
        if (!http.get(#uEdit)) DownloadBroken("Cannot follow redirect");
        return;
    }
    if (http.status_code<200 || http.status_code>=300) {
        DownloadBroken("HTTP error, nothing saved.");
        return;
    }
    CompleteDownload();
}
void ProcessButtonClick(int id) {
    if (autoclose.click(id)) return;
    switch (id) {
        case BTN_EXIT: DlExit(); break;
        case BTN_START: StartDownloading(); break;
        case BTN_STOP: StopDownloading(); InitDownload(); DrawWindow(); break;
        case BTN_NEW:
            speed_test=save_path_set=open_file=false;
            InitDownload();
            DrawWindow();
            break;
        case BTN_DIR: RunProgram("/PROGRAMS/EOLITE.BIN",#filepath); break;
        case BTN_RUN: RunProgram("/SYS/@OPEN",#filepath); break;
    }
}
void main(char *param) {
    load_dll(libini, #lib_init,1);
    load_dll(boxlib, #box_lib_init,0);
    load_dll(libHTTP, #http_lib_init,1);
    LoadIniConfig();
    sc.get();
    save_dir=dir_exists("/tmp0/1") ? DEFAULT_SAVE_DIR : "/Downloads";
    autoclose.text="Close this window when download completes";
    autoclose.id=32;
    InitDownload();
    if (!strncmp(param,"-i ",3)) { invisible=true; autoclose.checked=true; param+=3; }
    else if (!strncmp(param,"-eo ",4)) { open_file=true; autoclose.checked=true; param+=4; }
    else if (!strncmp(param,"-e ",3)) { autoclose.checked=true; param+=3; }
    else if (!strncmp(param,"-test ",6) || streq(param,"-test")) {
        speed_test=true;
        param+=5;
        if (*param) param++;
        else append(uEdit,sizeof(uEdit),URL_SPEED_TEST);
    }
    addr separator=strchr(param,'|');
    qword n=separator ? separator-(addr)param : strlen(param);
    if (n>ed.max || n>=sizeof(uEdit)) DlExit();
    if (n) {
        memmov(#uEdit,(addr)param,(dword)n);
        uEdit[n]=0;
    }
    if (separator) {
        const char *path=(const char *)(separator+1);
        if (!*path || !append(filepath,sizeof(filepath),path)) DlExit();
        save_path_set=true;
    }
    if (!save_path_set && !speed_test && !dir_exists(save_dir)) CreateDir(save_dir);
    if (uEdit[0]) StartDownloading();
    else if (invisible) DlExit();
    else edit_box_set_text stdcall (#ed,"http://");
    @SetEventMask(EVM_REDRAW + EVM_KEY + EVM_BUTTON + EVM_MOUSE);
    loop() {
        switch (@WaitEventTimeout(http.transfer ? 1 : -1)) {
            case evMouse: edit_box_mouse stdcall (#ed); break;
            case evButton: ProcessButtonClick(@GetButtonID()); break;
            case evKey: ProcessKeyPress(); break;
            case evReDraw: DrawWindow(); break;
        }
        MonitorProgress();
    }
}
