// Simple Paint v0.3, programs/media/paint/PAINT.ASM
#include "../common/media.h"
#include "../common/resize.h"
static const unsigned swatches[]={0xdddddd,0x444444,0x00dd00,0x0000dd,0xdd0000,0xdd00dd,0xdddd00,0x00dddd,0x559955};
static const unsigned ink[]={0xffffff,0,0x00ff00,0x0000ff,0xff0000,0xff00ff,0xffff00,0x00ffff,0x77bb77};
static int pen=1,drag,last_x,last_y;
static unsigned char *paper;
static int pitch,rows;

// Keep the largest painted extent in palette indices, independent of the blit buffer.
static int grow(int w,int h) {
    if(w<=pitch && h<=rows) return 1;
    if(w<pitch) w=pitch;
    if(h<rows) h=rows;
    long prefix=(1L*w*h+15)&~15L;
    if(native_call(13,57,prefix+4L*client_width*client_height,0,0)<0) return 0;
    for(int y=h-1;y>=0;y--) for(int x=w-1;x>=0;x--)
        paper[y*w+x]=(y<rows && x<pitch)?paper[y*pitch+x]:0;
    pitch=w;rows=h;
    client_prefix=prefix;
    frame=(unsigned *)(paper+prefix);
    return 1;
}
static void render(void) {
    int w=client_width,h=client_height;
    rect(w,0,0,w,h,0xd8d8d8);
    for(int i=0;i<9;i++) button(w,10+18*i,7,15,15,swatches[i]);
    for(int y=0;y<h-38;y++) for(int x=0;x<w-20;x++)
        frame[(y+30)*w+x+5]=(x<pitch && y<rows)?ink[paper[y*pitch+x]]:0xffffff;
    draw_grip();
    present(w,h);
}
static int pointer(void) {
    unsigned long p=block_pointer();
    int x=(p&65535)-5,y=((p>>16)&65535)-30,flags=p>>32;
    int start=flags&256;
    if(start) {
        drag=0;
        if(y>=-23 && y<-8 && x>=5 && x<5+9*18 && (x-5)%18<15)
            pen=(x-5)/18;
    }
    if((!start && !(flags&1)) || x<=0 || y<=0 || x>=client_width-20 || y>=client_height-38) {
        drag=0;return 0;
    }
    if(!drag) {last_x=x;last_y=y;}
    else if(x==last_x && y==last_y) return 0;
    if(!grow(client_width,client_height)) {drag=0;return 0;}
    drag=flags&1;
    int dx=__builtin_abs(x-last_x),dy=-__builtin_abs(y-last_y),err=dx+dy;
    for(;;) {
        for(int j=-1;j<=1;j++) for(int i=-1;i<=1;i++)
            paper[(last_y+j)*pitch+last_x+i]=pen;
        if(x==last_x && y==last_y) break;
        int e=2*err;
        if(e>=dy) {err+=dy;last_x+=last_x<x?1:-1;}
        if(e<=dx) {err+=dx;last_y+=last_y<y?1:-1;}
    }
    return 1;
}
void media_main(const char *arg) {
    if(place(400|(275<<16),100|(100<<16))<0) return;
    long base=create_canvas(0,400,275,200,64);
    if(base<0) return;
    paper=(unsigned char *)base;
    int dirty=1;
    for(;;) {
        if(dirty) render();
        long e=native_call(15,7|(retry_resize?0:RESIZE_EVENT),drag?1:retry_resize?25:-1,0,0);
        if(e<0 || ((e&1) && ((key_event()>>8)&255)==1)) return;
        dirty=0;
        if(((e&RESIZE_EVENT)||retry_resize) && resize_canvas()) {drag=0;dirty=1;}
        if((e&6)||drag) dirty|=pointer();
    }
}
