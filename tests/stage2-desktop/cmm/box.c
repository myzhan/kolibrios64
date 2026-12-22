#include "../lib/obj/box_lib.h"
#include "../lib/obj/http.h"
#include "../lib/fs.h"

// DL_CONTROLS
char full_path[]="/sys/apps/large/example.txt",short_name[15];
PathShow_data FileShow={0,90,15,8,112,1,1,0x123456,0xffffcc,#full_path,#short_name,0};

void ProcessButtonClick(int id) {
    if (id==BTN_START) {
        EditBox_UpdateText(#ed, ed_disabled);
        edit_box_draw stdcall (#ed);
        pb.progress_color=PB_COL_COMPLETE;
        pb.value=pb.max;
        progressbar_draw stdcall (#pb);
    }
    if (id==BTN_STOP) {
        CreateFile(ed.size,#uEdit,"/EDIT.TXT");
        ExitProcess();
    }
}
void main() {
    load_dll(boxlib, #box_lib_init,0);
    SetEventMask(EVM_REDRAW + EVM_KEY + EVM_BUTTON + EVM_MOUSE);
    pb.min=10;
    pb.max=20;
    pb.value=14;
    pb.progress_color=PB_COL_PROGRESS;
    loop() switch(WaitEvent()) {
        case evReDraw:
            DefineAndDrawWindow(100,100,WIN_W,WIN_H,WINDOW_NORMAL,0xDED7CE,"Download",0);
            if (param[0]) ed.flags|=ed_utf8;
            edit_box_set_text stdcall (#ed,param[0] ? "A中Z" : "http://");
            progressbar_progress stdcall (#pb);
            PathShow_prepare stdcall (#FileShow);
            PathShow_draw stdcall (#FileShow);
            DrawPathUTF8(15,112,48,1,0x123456,"中A",1,0xffffcc);
            DrawPathUTF8(15,134,48,0,0x123456,"中A",1,0xffffcc);
            break;
        case evMouse: edit_box_mouse stdcall (#ed); break;
        case evKey: ProcessKeyPress(); break;
        case evButton: ExitProcess();
    }
}
