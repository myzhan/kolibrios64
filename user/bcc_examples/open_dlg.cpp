// Native x64 adaptation of programs/bcc32/examples/open_dlg/open_dlg.cpp.
#include "runtime.h"
#include "dialogs.h"
using namespace Kolibri;

const char header[] = "Open Dialog";
static open_dialog ofd;
static decltype(OpenDialog_start) *OpenDialog_Start;
// PROC_LIB.K64 counts the bytes in the filter strings, excluding the size word.
static const struct { unsigned size; char data[4]; } filter1={4,"TXT"};

bool KolibriOnStart(TStartData &kos_start, TThreadData /*th*/)
{
    kos_start.Left = 10;
    kos_start.Top = 40;
    kos_start.Width = 420;
    kos_start.Height = 320;
    kos_start.WinData.WindowColor = 0xFFFFFF;
    kos_start.WinData.WindowType = 0x33; // 0x34 - fixed, 0x33 - not fixed
    kos_start.WinData.Title = header;
    if (!LoadLibrary()) return false;
    auto OpenDialog_Init=load_function<decltype(OpenDialog_init)>("OpenDialog_init");
    OpenDialog_Start=load_function<decltype(OpenDialog_start)>("OpenDialog_start");
    if ((long)OpenDialog_Init<=0 || (long)OpenDialog_Start<=0) return false;
    ofd.dir_default_path="/sys";
    ofd.draw_window=DrawWindow;
    ofd.filter_area=reinterpret_cast<const od_filter*>(&filter1);
    OpenDialog_Init(&ofd);
    return true;
}

void KolibriOnPaint(void)
{
    DrawButton(2,0xf0f0f0, 10,10,50,20);
    DrawText(20,16,0,"Open");
    DrawButton(3,0xf0f0f0, 70,10,50,20);
    DrawText(80,16,0,"Save");
    DrawButton(4,0xf0f0f0, 130,10,95,20);
    DrawText(140,16,0,"Select folder");

    if(ofd.openfile_path[0]) DrawText(10,40,0,ofd.openfile_path);
    if(ofd.opendir_path[0])  DrawText(10,55,0,ofd.opendir_path);
    if(ofd.filename_area[0]) DrawText(10,70,0,ofd.filename_area);
}

void KolibriOnButton(long id, TThreadData /*th*/)
{
    if (id<2 || id>4) return;
    ofd.mode=id-2; // open, save, select folder
    if (OpenDialog_Start(&ofd)==UNAVAILABLE)
        SetWindowCaption("Open Dialog unavailable");
    else SetWindowCaption(header);
}

#define HAS_BUTTON
#include "dispatch.h"
