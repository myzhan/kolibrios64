// Native x64 adaptation of programs/bcc32/examples/color_dlg/color_dlg.cpp.
#include "runtime.h"
#include "dialogs.h"
using namespace Kolibri;

const char header[] = "Color Dialog";
static long color1,color2,color3;
static color_dialog cold;
static decltype(ColorDialog_start) *ColorDialog_Start;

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
    auto ColorDialog_Init=load_function<decltype(ColorDialog_init)>("ColorDialog_init");
    ColorDialog_Start=load_function<decltype(ColorDialog_start)>("ColorDialog_start");
    if ((long)ColorDialog_Init<=0 || (long)ColorDialog_Start<=0) return false;
    cold.draw_window=DrawWindow;
    ColorDialog_Init(&cold);
    color1=color2=color3=0xffffff;
    return true;
}

void KolibriOnPaint(void)
{
    DrawButton(2,0xf0f0f0, 10,10,60,20);
    DrawText(20,16,0,"Color 1");
    DrawButton(3,0xf0f0f0, 80,10,60,20);
    DrawText(90,16,0,"Color 2");
    DrawButton(4,0xf0f0f0, 150,10,60,20);
    DrawText(160,16,0,"Color 3");

    DrawRect( 10,40,61,100,color1);
    DrawRect( 80,40,61,100,color2);
    DrawRect(150,40,61,100,color3);
}

void KolibriOnButton(long id, TThreadData /*th*/)
{
    switch(id){
    case 2:
        ColorDialog_Start(&cold);
        if(cold.status==1){ color1 = cold.color; }
        break;
    case 3:
        ColorDialog_Start(&cold);
        if(cold.status==1){ color2 = cold.color; }
        break;
    case 4:
        ColorDialog_Start(&cold);
        if(cold.status==1){ color3 = cold.color; }
        break;
    };
}

#define HAS_BUTTON
#include "dispatch.h"
