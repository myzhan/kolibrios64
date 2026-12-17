// Pic4 desktop background generator, programs/media/pic4/pic4.asm
#include "../common/media.h"
#include "points.h"
enum { W=293,H=383,N=256*256 };
unsigned *frame;
static unsigned canvas[W*H],*source,sc[10];
static unsigned char image[N*3+2];
static int width,height,mode=1;
static const unsigned colors[]={0x770000,0x007700,0x000077,0x777700,0x770077,0x007777,0x777777,
    0x335577,0x775533,0x773355,0x553377,0x111111,0xcccccc};
static const unsigned channels[]={0x5555bb,0xbb5555,0x55bb55};

static int distance2(int delta) {
    int d=((delta+128)&255)-128;
    return d*d;
}
static void generate(int pattern) {
    const unsigned char *p=points[pattern];
    for(int i=0;i<N;i++) {
        int best=32768;
        for(int k=0;k<p[0];k++) {
            int d=distance2((i&255)-p[1+k*2])+distance2((i>>8)-p[2+k*2]);
            if(d<best) best=d;
        }
        image[3*i]=best/24;
        image[3*i+1]=(best/24)>>8;
    }
}
static unsigned pixel(int offset) {
    return image[offset]|(image[offset+1]<<8)|(image[offset+2]<<16);
}
// Read the original raster regardless of how the desktop displays it.
static int current(void) {
    long info=native_call(13,126,0,-1,0);
    int w=info&65535,h=(info>>16)&65535;
    if(info<0) return 0;
    if(!info) {w=1024;h=768;}
    if(!w || !h || w>4096 || h>768 || (w>1024 && h>16)) return 0;
    if(native_call(13,169,(long)source,0,(w<<16)|h)<0) return 0;
    width=w;height=h;
    return 1;
}
static void publish(void) {
    if(!width) return;
    native_call(13,34,(long)source,width|(height<<16),mode);
}
static void apply(int offset) {
    // Original switches channels by shifting the packed BGR stream by bytes.
    if(native_call(13,34,(long)(image+offset),256|(256<<16),mode|0x200)==0)
        width=0; // The kernel has the raster. Read it only on reshape.
}
static void text(int x,int y,const char *s,unsigned color) {
    for(;*s;s++,x+=6) {
        const unsigned char *p=glyphs()+9*(unsigned char)*s;
        for(int j=0;j<9;j++) for(int i=0;i<6;i++)
            if(p[j]&(1<<i)) frame[(y+j)*W+x+i]=color;
    }
}
static void draw(void) {
    native_call(13,120,(long)sc,sizeof(sc),0);
    rect(W,0,0,W,H,sc[5]);
    for(int i=0;i<4;i++) button(W,13+19*i,19,18,13,sc[6]);
    button(W,90,19,63,13,sc[6]);
    button(W,154,19,61,13,sc[6]);
    text(94,23,"  TILED     STRETCH",sc[7]);
    text(215,5,"Apply:",sc[8]);
    for(int i=0;i<3;i++) button(W,217+18*i,19,17,13,channels[i]);
    for(int i=0;i<256*255;i++) frame[(40+(i>>8))*W+14+(i&255)]=pixel(3*i);
    text(14,301,"Select pattern:",sc[8]);
    for(int i=0;i<9;i++) button(W,13+i*29,315,25,20,sc[6]);
    text(14,342,"Single-color background:",sc[8]);
    for(int i=0;i<13;i++) button(W,13+i*20,355,17,14,colors[i]);
    present(W,H);
}
static void click(int x,int y) {
    if(x<13 || x>=270) return;
    int dx=x-13;
    if(y>=315 && y<335 && dx%29<25) {
        generate(dx/29);
        draw();
    } else if(y>=355 && y<369 && dx%20<17) {
        if(native_call(13,34,(long)&colors[dx/20],1|(1<<16),1|0x200)==0) {
            mode=1;
            width=0;
        }
    } else if(y>=19 && y<32) {
        if(x>=217 && (x-217)%18<17) apply((x-217)/18);
        else if((x>=90 && x<153)||(x>=154 && x<215)) {
            int next=x<154?1:3;
            if(native_call(13,170,next,0,0)<0) return;
            mode=next;
            width=0; // Refresh on the next reshape, even for another app's raster.
        } else if(dx<76 && dx%19<18) {
            if(!width && !current()) return;
            width=512<<(dx/19);
            height=16;
            publish();
        }
    }
}
void media_main(const char *arg) {
    long base=native_call(13,57,1024*768*4,0,0);
    if(base<0) return;
    source=(unsigned *)base;
    if((native_call(13,126,0,-1,0)>>32)==3) mode=3;
    generate(0);
    if(arg && (arg[0]|32)=='b' && (arg[1]|32)=='o' && (arg[2]|32)=='o' && (arg[3]|32)=='t') {
        mode=3;apply(0);return;
    }
    if(place(W|(H<<16),220|(50<<16))<0) return;
    frame=canvas;
    draw();
    for(;;) {
        long e=native_call(15,2051,-1,0,0);
        if(e<0 || ((e&1) && ((key_event()>>8)&255)==1)) return;
        if(e&2048) draw();
        if(e&2) {
            int p=click_event();
            if(p>=0) click(p&65535,p>>16);
        }
    }
}
