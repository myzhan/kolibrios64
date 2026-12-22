// Native adaptation of Leency's C-- downloader. Keep upstream controls,
// settings and key dispatch, stream responses into K64 staged writes.
#include "../lib/gui.h"
#include "../lib/random.h"
#include "../lib/strings.h"
#include "../lib/gui/checkbox.h"
#include "../lib/obj/libini.h"
#include "../lib/obj/box_lib.h"
#include "../lib/obj/http.h"
#include "../lib/fs.h"
#include "../lib/obj/proc_lib.h"
#include "controls.cmm"

char settings_file[256], proxy_address[256];
#include "settings.cmm"

_http http;
http_handoff web;
bool from_web;
checkbox autoclose;
#include "progress.cmm"
char filepath[4096], save_dir[4096];
const char *active_status;
bool invisible, open_file, save_path_set, staged, complete, speed_test;
int redirect_count, attempt, win_x, win_y;
int image_action;
char test_result[80];
qword start_time, last_draw;

#include "destination.cmm"

void DrawDlButton(int x,int id,const char *t) {
    DrawCaptButton(x,102,BUT_W,24,id,sc.work_button,sc.work_button_text,t);
}
void DrawWindow() {
    if (invisible) return;
    DefineAndDrawWindow(win_x,win_y,WIN_W,WIN_H,0x34,sc.work,speed_test ? "Network speed test" : "Download Manager",0);
    pb.frame_color=ed.border_color=ed.focus_border_color=sc.work_graph;
    autoclose.disabled=complete;
    if (http.transfer) DrawDlButton((WIN_W-BUT_W)/2,BTN_STOP,"Cancel");
    else if (complete) {
        DrawDlButton(GAPX,BTN_RUN,"Open file");
        DrawDlButton((WIN_W-BUT_W)/2,BTN_DIR," Show in folder ");
        DrawDlButton(WIN_W-BUT_W-GAPX,BTN_NEW,"New download");
    } else {
        if (!speed_test) {
            DrawDlButton(GAPX,BTN_FOLDER,"Folder...  F3");
            DrawDlButton(WIN_W-BUT_W-GAPX,BTN_SAVE_AS,"Save as...  F2");
        }
        DrawDlButton((WIN_W-BUT_W)/2,BTN_START,speed_test ? "Start test" : "Download");
    }
    WriteTextWithBg(GAPX,pb.top+22,0xD0,sc.work_text,active_status,sc.work);
    DrawBar(GAPX,WIN_H-58,WIN_W-GAPX-GAPX,1,sc.work_light);
    DrawBar(GAPX,WIN_H-57,WIN_W-GAPX-GAPX,1,sc.work_dark);
    if (speed_test) {
        WriteText(GAPX,WIN_H-48,0x90,sc.work_text,"Network speed test. No file is saved.");
        WriteText(GAPX,WIN_H-24,0x90,sc.work_text,"Enter to retry    N for a new URL    Esc to cancel or close");
    } else {
        DrawDestination();
        autoclose.draw(GAPX,WIN_H-24);
    }
    edit_box_draw stdcall (#ed);
    progressbar_draw stdcall (#pb);
}

void StopDownloading() {
    if (staged) cmm_call(11,9,0,0,0);
    staged=false;
    http.stop();
}
void DlFail() {
    StopDownloading();
    cmm_call(0,1,0,0,0);
    __builtin_unreachable();
}
void DlExit() {
    StopDownloading();
    ExitProcess();
}
void InitDownload() {
    if (from_web) {
        if (image_action) autoclose.checked=false;
        image_action=0;
        from_web=false;
    }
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
    if (invisible) DlFail();
    StopDownloading();
    cmm_notice(2,"Download manager",reason);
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
    ResetDownloadSpeed(start_time);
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

// Keep the extension and the end of a long UTF-8 name when a collision
// prefix would exceed FAT's 255 UTF-16 units or the native path buffer.
bool choose_name() {
    const char *leaf=http.target();
    if (!leaf || !*leaf) return false;
    unsigned units=0;
    for (const byte *p=(const byte *)leaf;*p;p++)
        if ((*p&192)!=128) units+=*p>=240 ? 2 : 1;
    unsigned bytes=(unsigned)strlen(leaf);
    while (attempt<=65535) {
        if (!strcpy(#filepath,save_dir)) return false;
        unsigned dir_len=(unsigned)strlen(filepath);
        if (!dir_len || (filepath[dir_len-1]!='/' && !chrcat(#filepath,'/'))) return false;
        unsigned base=(unsigned)strlen(filepath);
        if (attempt && (!strcat(#filepath,itoa(attempt)) || !chrcat(#filepath,'_'))) return false;
        attempt++;
        unsigned length=(unsigned)strlen(filepath);
        while (*leaf && (units+length-base>255 || length+bytes>=sizeof(filepath))) {
            units-=(byte)*leaf>=240 ? 2 : 1;
            do { leaf++; bytes--; } while (((byte)*leaf&192)==128);
        }
        if (!*leaf || !strcat(#filepath,leaf)) return false;
        if (!file_exists(#filepath)) return true;
    }
    return false;
}
bool SaveSpan() {
    if (speed_test) return true;
    if (!staged) {
        attempt=0;
        if (!save_path_set) {
            if (!dir_exists(save_dir)) CreateDir(save_dir);
            if (!choose_name()) return false;
        }
        if (cmm_call(11,6,#filepath,!save_path_set,0)) return false;
        staged=true;
    }
    return !http.delivered() || !cmm_call(11,7,http.span(),http.delivered(),0);
}
void DrawDownloadingProgress() {
    dword kb=http.content_received/1024;
    pb.max=http.content_length;
    pb.value=http.content_received;
    if (!pb.max) { pb.max=100; pb.value=kb%100; }
    DownloadStatus(http.content_received,last_draw);
    active_status=received_status;
    DrawWindow();
}
void report_saved() {
    if (invisible || image_action) return;
    char text[121],display[4096];
    strcpy(#display,#filepath);
    utf8rutodos(#display);
    strcpy(#text,"File saved as ");
    int len=(int)strlen(display);
    if (len>106) {
        strcat(#text,"...");
        strcat(#text,#display+len-103);
    } else strcat(#text,#display);
    cmm_notice(10,"Download manager",text);
}
bool dispatch_file() {
    // WebView image operations bypass extension-based actions entirely.
    if (image_action=='s') return true;
    if (image_action=='i') return RunProgram("/PROGRAMS/KIV.BIN",#filepath)>0;
    if (from_web) return true;  // no automatic extraction of attachments
    int len=(int)strlen(filepath);
    if (len>4 && !strcmpi(#filepath+len-4,".zip")) {
        // Unz derives the output directory from the archive's stem.
        char args[4096];
        if (strchr(filepath,'"') || !strcpy(#args,"-h \"") ||
            !strcat(#args,#filepath) || !chrcat(#args,'"')) return false;
        return RunProgram("/SYS/UNZ",#args)>0;
    }
    return !open_file || RunProgram("/SYS/@OPEN",#filepath)>0;
}
void test_summary() {
    qword elapsed=cmm_ticks()-start_time;
    if (!elapsed) elapsed=1;
    qword average=(qword)http.content_received*100/elapsed/1024;
    char digits[12];
    unsigned i=11;
    digits[i]=0;
    dword value=http.content_received;
    do { digits[--i]='0'+value%10; value/=10; } while (value);
    strcpy(#test_result,"Received ");
    strcat(#test_result,#digits+i);
    strcat(#test_result," bytes (");
    strcat(#test_result,itoa((int)average));
    strcat(#test_result," KB/s)");
    active_status=test_result;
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
    bool launched=true;
    if (!speed_test) {
        launched=dispatch_file();
        if (launched) report_saved();
        else if (!invisible) cmm_notice(3,"Download manager","File saved, unable to start handler.");
    }
    if (autoclose.checked) DlExit();
    pb.value=pb.max=1;
    pb.progress_color=PB_COL_COMPLETE;
    active_status=launched ? "Download completed successfully." : "File saved, unable to start handler.";
    if (speed_test) test_summary();
    complete=!speed_test;
    if (speed_test) EditBox_UpdateText(#ed,ed_focus+ed_always_focus);
    DrawWindow();
}
void MonitorProgress() {
    if (!http.transfer) return;
    if (invisible && cmm_ticks()-start_time>2500) DlFail();
    http.receive(true);
    if (http.flags & FLAG_TRANSFER_FAILED) { DownloadBroken("Download interrupted, nothing saved."); return; }
    if ((http.flags & FLAG_GOT_HEADER) && http.status_code>=200 && http.status_code<300) {
        if (from_web && !staged) {
            edit_box_set_text stdcall (#ed,web.url);
            if (web.kind==2) {
                image_action='i';
                autoclose.checked=true;
            }
        }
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
        ResetDownloadSpeed(cmm_ticks());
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
        case BTN_FOLDER: ChooseDestination(false); break;
        case BTN_SAVE_AS: ChooseDestination(true); break;
        case BTN_START:
            if (complete) RunProgram("/SYS/@OPEN",#filepath);
            else StartDownloading();
            break;
        case BTN_STOP:
            if (!http.transfer) DlExit();
            StopDownloading();
            InitDownload();
            DrawWindow();
            break;
        case BTN_NEW:
            speed_test=save_path_set=open_file=false;
            image_action=0;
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
    strcpy(#save_dir,dir_exists("/tmp0/1") ? DEFAULT_SAVE_DIR : "/Downloads");
    autoclose.text="Close this window when download completes";
    autoclose.id=32;
    InitDownload();
    const char *reader=0;
    if (!strncmp(param,"-wv ",4)) {
        reader=param+4;
        param+=strlen(param);
    }
    else if (!strncmp(param,"-i ",3)) { invisible=true; autoclose.checked=true; param+=3; }
    else if (!strncmp(param,"-ei ",4) || !strncmp(param,"-es ",4)) {
        image_action=param[2];
        autoclose.checked=true;
        param+=4;
    }
    else if (!strncmp(param,"-eo ",4)) { open_file=true; autoclose.checked=true; param+=4; }
    else if (!strncmp(param,"-e ",3)) { autoclose.checked=true; param+=3; }
    else if (!strncmp(param,"-test ",6) || streq(param,"-test")) {
        speed_test=true;
        param+=5;
        if (*param) param++;
        if (!*param && !strcpy(#uEdit,URL_SPEED_TEST)) DlFail();
    }
    addr separator=strchr(param,'|');
    qword n=separator ? separator-(addr)param : strlen(param);
    if (n>ed.max || n>=sizeof(uEdit)) DlFail();
    if (n) {
        memmov(#uEdit,(addr)param,(dword)n);
        uEdit[n]=0;
    }
    if (separator) {
        const char *path=(const char *)(separator+1);
        if (!*path || !strcpy(#filepath,path)) DlFail();
        save_path_set=true;
    }
    if (!invisible) {
        int max_x=GetScreenWidth()+1-WIN_W;
        int max_y=GetScreenHeight()+1-WIN_H-24-32;
        win_x=110+random(300);
        win_y=100+random(300);
        if (win_x>max_x) win_x=max_x>0 ? max_x : 0;
        if (win_y>max_y) win_y=max_y>0 ? max_y : 0;
    }
    if (reader) {
        from_web=true;
        start_time=last_draw=cmm_ticks();
        ResetDownloadSpeed(start_time);
        if (!http.adopt(reader,web)) DlFail();
        pb.back_color=0xffffff;
        active_status="Downloading...";
        EditBox_UpdateText(#ed,ed_disabled);
        DrawWindow();
    }
    else if (uEdit[0]) StartDownloading();
    else if (invisible) DlFail();
    else edit_box_set_text stdcall (#ed,"http://");
    @SetEventMask(EVM_REDRAW + EVM_KEY + EVM_BUTTON + EVM_MOUSE);
    loop() {
        switch (@WaitEventTimeout(http.transfer ? 1 : -1)) {
            case evMouse: edit_box_mouse stdcall (#ed); break;
            case evButton: ProcessButtonClick(@GetButtonID()); break;
            case evKey:
                if (!speed_test) {
                    ProcessKeyPress();
                    if (key_scancode==0x3c) ChooseDestination(true);
                    if (key_scancode==0x3d) ChooseDestination(false);
                    if (complete && key_scancode==49) ProcessButtonClick(BTN_NEW);
                } else {
                    GetKey();
                    if (key_scancode==SCAN_CODE_ESC) {
                        if (!http.transfer) DlExit();
                        ProcessButtonClick(BTN_STOP);
                    } else if (key_scancode==SCAN_CODE_ENTER) StartDownloading();
                    else if (!http.transfer && key_scancode==49 && active_status==test_result) {
                        InitDownload();
                        edit_box_set_text stdcall (#ed,"");
                        DrawWindow();
                    } else edit_box_key stdcall (#ed);
                }
                break;
            case evReDraw: DrawWindow(); break;
        }
        // Drain queued spans before sleeping, but bound work between UI events.
        for (int burst=0;http.transfer && burst<32;burst++) {
            dword before=http.content_received;
            MonitorProgress();
            if (http.content_received==before) break;
        }
    }
}
