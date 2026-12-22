#include "../lib/obj/libimg.h"
#include "img-scaled.cmm"
#include "img-export.cmm"

libimg_image signs,strip;
void main() {
    addr canvas,scaled;
    load_dll(libimg, #libimg_init, 1);
    if (!transform_image()) return;
    // Cross-check every decoded BGRA byte against the @RESHARE sets.
    if (!strip.load("/SYS/ICONS18.PNG") || strip.w!=18 || strip.h!=1350 ||
        img_crc((byte *)strip.imgsrc,strip.w*strip.h*4)!=0xd9b6f39d) return;
    if (!export_image(strip.image,LIBIMG_FORMAT_PNG,(addr)"/LARGE.PNG")) return;
    if (!strip.load("/SYS/ICONS32.PNG") || strip.w!=32 || strip.h!=4192 ||
        img_crc((byte *)strip.imgsrc,strip.w*strip.h*4)!=0xb68f48be) return;
    if (!signs.load("/SIGNS.PNG") || signs.w!=800 || signs.h!=600) return;
    if (!strip.load("/STRIP.PNG") || strip.w!=2 || strip.h!=1) return;
    if (strip.load("/BAD.PNG") || strip.load("/SHORT.PNG")) return;
    if (DSDWORD[strip.imgsrc]!=0x80ff0000 || DSDWORD[strip.imgsrc+4]!=0xff0000ff) return;
    if (!export_image(strip.image,LIBIMG_FORMAT_PNG,(addr)"/ALPHA.PNG")) return;
    img_create stdcall(2,1,IMAGE_BPP32);
    canvas=EAX;
    if (!canvas || img_create(65535,65535,IMAGE_BPP32)) return;
    img_blend stdcall(canvas,strip.image,-1,0,0,0,3,1);
    img_blend stdcall(canvas,strip.image,0,0,0,0,1,1);
    if (!strip.convert_into(IMAGE_BPP24) || !strip.convert_into(IMAGE_BPP32)) return;
    strip.replace_2colors(0xffff0000,0xff00ff00,0xff0000ff,0xff0000ff);
    scaled=img_scaled(strip.image,2,1,3,1);
    if (!scaled || scaled==strip.image || img_scaled(scaled,3,1,3,1)!=scaled) return;
    strip.image=scaled;
    strip.set_vars();
    loop() switch (WaitEvent()) {
        case evButton: ExitProcess(); break;
        case evKey:
            if (GetKeyScancode()==SCAN_CODE_ESC) ExitProcess();
            save_crop();
            break;
        case evReDraw:
            DefineAndDrawWindow(210,170,320,140,WINDOW_NORMAL,0xeeeeee,"libimg",0);
            signs.draw(-1,0,2,1,754,2);
            img_draw stdcall(canvas,1,0,1,1,0,0);
            strip.draw(2,0,4,1,0,0);
            break;
    }
}
