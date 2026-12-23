// Original font_ex.asm by Alexey Teplov, see LICENSE.txt.
#include "runtime.h"
#include "widgets.h"
using namespace Kolibri;
extern "C" {
int initialization_font();
int get_font(unsigned);
int free_fulder_info();
int free_font();
int font_draw_on_string(const char *,const unsigned *,unsigned,Surface *);
int show_all_glif(const unsigned *,Surface *);
}

// Same CP866 string as in the original KSF sample.
static const char original[] = "\217\340\250\254\245\340 \250\341\257\256\253\354\247\256\242\240\255\250\357 \241\250\241\253\250\256\342\245\252\250 \350\340\250\344\342\256\242 fonts_lib.obj";
static char message[sizeof original+256];
static void *mouse;
static edit_box field = {350,175,5,0xffffff,0x6f9480,0,0xaabbcc,0,sizeof message-1,
                         (Size)message,(Size)&mouse,ed_focus,sizeof original-1,sizeof original-1};
static const unsigned palette[]={0x1e1eff,0xffffff};
static Surface *table;
static bool ready,show;

bool KolibriOnStart(TStartData &win,TThreadData) {
    for (unsigned i=0;i<sizeof original;i++) message[i]=original[i];
    win.Left=50; win.Top=30; win.Width=680; win.Height=176;
    win.WinData.WindowColor=palette[1];
    win.WinData.WindowType=0x34;
    win.WinData.Title="Font's demo <Lrz>";
    ready=!initialization_font() && !get_font((8<<16)+16);
    free_fulder_info();
    if (ready) {
        table=surface(138,276);
        if (table) show_all_glif(palette,table);
    }
    return true;
}
void KolibriOnPaint() {
    if (!ready) {
        DrawText(20,40,0x990000,"No valid 8x16 KSF font in /SYS/FONTS");
        return;
    }
    edit_box_draw(&field);
    if (table) DrawText(10,8,0x333333,show ? "F2: Text" : "F2: All glyphs");
    if (show && table) {
        // Split the two halves of the glyph atlas into the original short window.
        for (unsigned y=0;y<256;y++)
            for (unsigned x=0;x<128;x++)
                screen->pixels[(40+y%128)*screen->w+20+x+144*(y/128)]=
                    table->pixels[(y+20)*table->w+10+x];
    } else font_draw_on_string(message,palette,20<<16|40,screen);
}
void KolibriOnKeyPress(TThreadData) {
    if (scan==60) show=!show;
    else edit_box_key(&field);
}
void KolibriOnMouse(TThreadData) { edit_box_mouse(&field); }
void KolibriOnClose(TThreadData) {
    Free(table);
    free_font();
}
#define HAS_KEY
#define HAS_MOUSE
#define HAS_CLOSE
#include "dispatch.h"
