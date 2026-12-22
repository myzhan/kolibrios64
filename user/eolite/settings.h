// State shared with the font, list and options renderers.
static unsigned settings,font_size,line_height,smoothing;
static unsigned pending,new_font,new_height;
enum { DEVICE_NAMES=8 };

#include "font.h"
static struct {
    unsigned work,paper,ink,edge,pressed,button,wave,focus,selected,odd,line,slider,shadow;
    int dark;
} colors;
static void set_colors(void) {
    unsigned sc[10];
    colors.work=0xddd7cf;colors.edge=EDGE;colors.pressed=0xb5d9ed;colors.button=0xf3efe9;
    colors.paper=PAPER;colors.ink=INK;colors.wave=0x00699c;colors.focus=0x92b1d9;
    colors.selected=INK;colors.odd=0xf4f5f5;colors.line=0xddd7cf;colors.slider=0xcdcfcf;
    colors.shadow=0xbdb8b1;colors.dark=0;
    if (OS(SYS_SYSTEM,120,sc,sizeof sc,0)!=sizeof sc) return;
    unsigned work=sc[5],r=work>>16&255,g=work>>8&255,b=work&255;
    colors.work=work;
    colors.shadow=mix(0,work,35);
    if (r*r+g*g+b*b>=195*195) return;
    colors.dark=1;
    colors.paper=work;colors.ink=sc[8];colors.line=colors.edge=sc[9];
    colors.wave=mix(sc[9],work,65);
    colors.pressed=colors.focus=sc[6]==work?sc[9]:sc[6];
    colors.button=mix(sc[3],work,55);
    colors.selected=sc[7];
    colors.odd=mix(0xffffff,work,15);
    colors.slider=mix(0xced0d0,work,35);
}
