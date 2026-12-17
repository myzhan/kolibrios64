// programs/develop/libraries/gblib/example/example.c with native loading,
// a retained 24-bpp image, and a native window event loop.
#include "gblib.h"
#include "../inputbox/system.h"
extern long paint_image(const unsigned char *bgr);
int Main(void) {
    long h=OS(10,23,"/LIB/GBLIB.K64",0,0).value;
    if(h<0) return 1;
#define LOAD(fn) long fn##_addr=OS(10,29,h,#fn,0).value; \
    if(fn##_addr<=0) return 1; __typeof__(&fn) fn=(void*)fn##_addr
    LOAD(gb_pixel_set);
    LOAD(gb_pixel_get);
    LOAD(gb_line);
    LOAD(gb_rect);
    LOAD(gb_bar);
    LOAD(gb_circle);
    LOAD(gb_image_set);
    LOAD(gb_image_set_t);
    long base=SYS(57,300*200*3,0,0);
    if(base<=0) return 1;
    GB_BMP b={300,200,(unsigned char*)base,0};
    gb_bar(&b,0,0,b.w,b.h,0);
#include "example.h"
    OS(10,25,h,0,0);
    title("GBLIB");
    SYS(72,1,0,0);
    if(SYS(31,pack(350,216),pack(50,50),0)<0) return 1;
    for(;;) {
        rect(0,0,350,216,0xf0f0f0);
        if(paint_image(b.bmp)<0) return 1;
        for(;;) {
            long ev=OS(15,2048|16|1,-1,0,0).value;
            if(ev<0 || (ev&16)) return 0;
            if(ev&1) OS(2,0,0,0,0);
            if(ev&2048) break;
        }
    }
}
