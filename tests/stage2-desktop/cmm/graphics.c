#include "../lib/kolibri.h"
#include "../lib/gui/reshare.h"

byte packed[]={0x80,0x40,0x01,0x20,0x37,0xff,0xff,0x56,0x34,0x12,0xfe};
dword colors[256]={0,0x994411,0x669922,0x227799};

void main() {
    if (GetPixelColorFromScreen(screen.w,0)!=0xffffffffu) return;
    if (BG_SetImageSize(4097,1) || BG_SetImageSize(1025,17)) return;
    if (!BG_PaintMode(DRAW_DESKTOP_BG_TILE) || !BG_SetImageSize(2,1)) return;
    if (BG_PutPixels(#packed,5,2) || BG_Redraw()) return;
    if (!BG_SetImageSize(2,1) || !BG_PutPixels(#packed+7,0,3) ||
        !BG_PutPixels(#packed+4,3,3) || !BG_Redraw()) return;
    loop() switch (WaitEvent()) {
        case evButton: ExitProcess(); break;
        case evKey: if (GetKeyScancode()==SCAN_CODE_ESC) ExitProcess(); break;
        case evReDraw:
            DefineAndDrawWindow(210,170,320,140,WINDOW_NORMAL,0xeeeeee,"Graphics",0);
            if (PutPaletteImage(#packed,1,1,0,0,3,#colors)) return;
            PutPaletteImage(#packed,3,2,-1,0,1,#colors);
            PutPaletteImage(#packed,1,1,2,0,2,#colors);
            PutPaletteImage(#packed+3,1,1,3,0,4,#colors);
            PutPaletteImage(#packed+2,1,1,4,0,8,#colors);
            PutPaletteImage(#packed+4,1,1,5,0,9,0);
            PutPaletteImage(#packed+5,1,1,6,0,15,0);
            PutPaletteImage(#packed+5,1,1,7,0,16,0);
            PutImage(8,0,1,1,#packed+7);
            PutPaletteImage(#packed+7,1,1,9,0,32,0);
            PutPixel(9,0,0x1000000);
            if (draw_icon_32(0,0,0,131) || draw_icon_16(0,0,75)) return;
            if (!draw_icon_32(10,20,0xabcdef,0) || !draw_icon_16(50,20,0) ||
                !draw_icon_16w(80,20,0)) return;
            break;
    }
}
