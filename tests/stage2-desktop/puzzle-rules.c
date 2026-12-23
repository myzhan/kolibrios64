#include <assert.h>
#include <stdio.h>

enum { IMG_WOOD1, IMG_WOOD2, IMG_KOLIBRI, IMG_X, IMG_LOGO2, IMG_SOLVED, WHITE=0xffffff };
static int outlines,banner,wood,close_drawn,seed;
static unsigned frame[512][512];

static int rnd(int n) { return seed++%n; }
static unsigned pixel(int id,int x,int y) {
    assert(id==IMG_KOLIBRI && (unsigned)x<512 && (unsigned)y<512);
    return y*512+x;
}
static void dot(int x,int y,unsigned color) {
    assert((unsigned)(x-64)<512 && (unsigned)(y-64)<512);
    frame[y-64][x-64]=color;
}
static void image(int id,int x,int y) {
    if(id==IMG_X) {
        assert(x==600 && y==8);
        close_drawn++;
    } else {
        assert((id==IMG_WOOD1 && !x && (!y || y==576)) ||
               (id==IMG_WOOD2 && y==64 && (!x || x==576)));
        wood++;
    }
}
static void outline(int x,int y,int w,int h,unsigned c) {
    assert(c==WHITE && w==h && (w==64 || w==512));
    assert(x==64+outlines%8*64 && y==64+outlines/8*64);
    outlines++;
}
static void tint(int id,int x,int y,unsigned color,int flip) {
    assert(color==WHITE && !flip && y==13);
    assert((id==IMG_LOGO2 && x==180) || (id==IMG_SOLVED && x==132));
    banner=id;
}
#include "../../user/codemaster/puzzle.h"

static void render(int lines,int expected) {
    outlines=wood=close_drawn=banner=0;
    draw();
    assert(outlines==lines && banner==expected && wood==4 && close_drawn==1);
}
static int click(int x,int y) { return input(0,0,x,y,1,1,0); }

int main(void) {
    init();
    render(1,IMG_LOGO2);
    assert(frame[0][0]==0 && frame[511][511]==512*512-1);
    assert(!input('a',30,90,90,0,0,0));
    assert(click(600,8)==-1 && click(631,39)==-1);
    assert(click(632,40)==1);
    render(64,IMG_LOGO2);
    assert(frame[0][0]==63*512 && frame[0][64]==63*512+127 && frame[0][128]==191);
    assert(!click(63,64) && !click(64,63) && !click(576,575) && !click(575,576));
    assert(!input(0,0,64,64,0,1,0));
    assert(click(64,64)==1 && rotations[0]==2);
    assert(click(575,575)==1 && rotations[63]==2);
    for(int i=0;i<64;i++) {
        int turns=4-rotations[i];
        assert(turns>=1 && turns<=3);
        while(turns--) {
            assert(puzzle_scene==PUZZLE_PLAY);
            assert(click(96+i%8*64,96+i/8*64)==1);
        }
    }
    render(0,IMG_SOLVED);
    for(int y=0;y<512;y++) for(int x=0;x<512;x++) assert(frame[y][x]==(unsigned)(y*512+x));
    assert(click(0,0)==1);
    render(1,IMG_LOGO2);
    for(int i=0;i<64;i++) assert(rotations[i]);
    assert(click(300,300)==1 && click(600,8)==-1);
    puts("PASS Kolibri Puzzle rotations, frame, clicks, solution and replay");
}
