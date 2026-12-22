#include "../lib/obj/libimg.h"

libimg_image src;
bool save_pixels(const char *input,const char *output) {
    if (!src.load(input) || src.w!=17 || src.h!=9) return false;
    addr pixels=src.imgsrc;
    if (src.load("/SHORT.JPG") || src.imgsrc!=pixels) return false;
    return !CreateFile(src.w*src.h*(src.type==IMAGE_BPP8g ? 1 : 3),src.imgsrc,output);
}
void main() {
    if (!src.load("/SIDE.TIF") || src.w!=1 || src.h!=2 ||
        DSDWORD[src.imgsrc]!=0x8037587b || DSDWORD[src.imgsrc+4]!=0xff090a0b) return;
    if (!src.load("/MIX.XCF") || src.w!=128 || src.h!=128 ||
        DSDWORD[src.imgsrc]!=0xff804078) return;
    if (!src.load("/INDEX.XCF") || DSDWORD[src.imgsrc]!=0xff17325e ||
        DSDWORD[src.imgsrc+256]!=0) return;
    if (!src.load("/OLD.XBM") || src.w!=9 || src.h!=2 || DSDWORD[src.imgsrc]!=0xff000000 ||
        DSDWORD[src.imgsrc+36]!=0xffffffff || DSDWORD[src.imgsrc+68]!=0xff000000) return;
    if (!src.load("/STATIC.Z80") || src.next || src.w!=256 || src.h!=192 ||
        DSDWORD[src.imgsrc]!=0xffff0000 || DSDWORD[src.imgsrc+1024]!=0xff0000ff) return;
    if (!src.load("/FLASH.Z80") || !src.next || src.delay!=32 ||
        DSDWORD[src.imgsrc+1028]!=0xffff0000) return;
    src.image=src.next;
    src.set_vars();
    if (src.next || !src.previous || DSDWORD[src.imgsrc]!=0xff0000ff ||
        DSDWORD[src.imgsrc+4]!=0xffff0000) return;
    addr flash_pixels=src.imgsrc;
    if (src.load("/BROKEN.XCF") || src.load("/CUT.XBM") || src.load("/SHORT.TIF") ||
        src.imgsrc!=flash_pixels) return;
    if (!src.load("/ADAM.PNG") || src.w!=9 || src.h!=9 ||
        CreateFile(324,src.imgsrc,"/ADAM.BIN")) return;
    if (!src.load("/KEY.PNG") || src.h!=5 || DSDWORD[src.imgsrc+32]!=0x0012569a ||
        DSDWORD[src.imgsrc+36]!=0xff12569a) return;
    if (!src.load("/ADAM.ICO") || DSDWORD[src.imgsrc]!=0xffff0000 ||
        DSDWORD[src.imgsrc+8]!=0x8000ff00) return;
    if (!src.load("/MASK.CUR") || DSDWORD[src.imgsrc]!=0x00ff0000 ||
        DSDWORD[src.imgsrc+8]!=0xff00ff00) return;
    if (!src.load("/PAL.BMP") || !src.convert_into(IMAGE_BPP32) ||
        DSDWORD[src.imgsrc]!=0xffff0000 || DSDWORD[src.imgsrc+4]!=0xff00ff00) return;
    if (!src.load("/RUN.TGA") || DSDWORD[src.imgsrc]!=0xff00ff00 ||
        DSDWORD[src.imgsrc+12]!=0xffff0000) return;
    if (!src.load("/MONO.WBMP") || src.w!=129 || src.type!=IMAGE_BPP1 ||
        !src.convert_into(IMAGE_BPP32) || DSDWORD[src.imgsrc]!=0xffffffff ||
        DSDWORD[src.imgsrc+4]!=0xff000000) return;
    addr previous_pixels=src.imgsrc;
    if (src.load("/CUT.PNG") || src.load("/CUT.CUR") || src.load("/BAD.TGA") ||
        src.imgsrc!=previous_pixels) return;
    if (!save_pixels("/RGB.JPG","/RGB.BIN") || !save_pixels("/PROG.JPG","/PROG.BIN") ||
        !save_pixels("/CMYK.JPG","/CMYK.BIN") || !save_pixels("/GREY.JPG","/GREY.BIN")) return;
    if (!src.load("/MOVIE.GIF") || src.w!=3 || src.h!=1 || src.flags!=1 || src.delay!=35 ||
        !src.next || src.previous || src.load("/SHORT.GIF")) return;
    if (DSDWORD[src.imgsrc]!=0xfffe8040 || DSDWORD[src.imgsrc+4]!=0) return;
    src.image=src.next;
    src.set_vars();
    if (!src.previous || src.delay!=47 || DSDWORD[src.imgsrc+4]!=0xff4080fe) return;
    if (!src.convert_into(IMAGE_BPP24) || src.delay!=47 || !src.previous || !src.next) return;
    addr scaled=img_scale(src.image,0,0,3,1,0,LIBIMG_SCALE_STRETCH,LIBIMG_INTER_NONE,6,2);
    if (!scaled) return;
    img_destroy(src.image);
    src.image=scaled;
    src.set_vars();
    if (!src.next || !src.previous || src.delay!=47 || src.w!=6 || src.h!=2) return;
    if (!img_rotate(src.image,ROTATE_90_CW) || !img_flip(src.image,FLIP_VERTICAL)) return;
    src.image=src.next;
    src.set_vars();
    if (src.w!=2 || src.h!=6 || src.delay!=51 || DSBYTE[src.imgsrc]!=0x40) return;
    img_destroy(src.image);
    CreateFile(2,"OK","/CODEC.OK");
}
