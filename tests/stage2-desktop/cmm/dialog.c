#include "../lib/gui.h"
#include "../lib/fs.h"
#include "../lib/obj/proc_lib.h"
char default_dir[]="/test";
od_filter filter2={8,"TXT\0\0"};
#include "../lib/patterns/simple_open_dialog.h"

char folder[4096]="/test";
opendialog choose_dir={2,#pr_inf,#communication_area_name,0,0,#folder,
    #open_dialog_path,#draw_window,0,#folder,0,0,420,NULL,320,NULL};

char short_dir[4]="dir", full_name[64]="/test/file.txt", leaf[16]="old";
opendialog short_output={0,#pr_inf,0,0,#short_dir,#default_dir,0,0,
    0,#full_name,#leaf,0,420,0,320,0};

void draw_window() {
    DefineAndDrawWindow(20,30,330,100,WINDOW_NORMAL,0xded7ce,"C-- picker",0);
    WriteText(10,10,0x90,0,"Ready");
}
void main() {
    load_dll(Proc_lib, #OpenDialog_init,0);
    if (OpenDialog_init(#short_output)!=NativeProc::UNAVAILABLE || short_output.status ||
        !streq(short_dir,"dir") || !streq(full_name,"/test/file.txt") || !streq(leaf,"old")) return;
    OpenDialog_init stdcall (#o_dialog);
    OpenDialog_init stdcall (#choose_dir);
    loop() switch(WaitEvent()) {
        case evButton: ExitProcess(); break;
        case evReDraw: draw_window(); break;
        case evKey:
            if (GetKeyScancode()!=SCAN_CODE_ENTER) break;
            OpenDialog_start stdcall (#o_dialog);
            if (!o_dialog.status || !streq(openfile_path,"/test/Example File.txt") ||
                !streq(opendir_path,"/test/") || !streq(filename_area,"Example File.txt")) return;
            o_dialog.type=1;
            OpenDialog_start stdcall (#o_dialog);
            if (!o_dialog.status || !streq(openfile_path,"/test/new")) return;
            OpenDialog_start stdcall (#choose_dir);
            if (!choose_dir.status || !streq(folder,"/test")) return;
            filter2.size=3;
            o_dialog.type=0;
            if (OpenDialog_start(#o_dialog)!=NativeProc::UNAVAILABLE || o_dialog.status ||
                !streq(openfile_path,"/test/new")) return;
            CreateFile(2,"OK","/PICK.OK");
            return;
    }
}
