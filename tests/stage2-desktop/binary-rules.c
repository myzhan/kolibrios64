#include <assert.h>
#include <stdio.h>
#include <string.h>

enum { IMG_BITS,IMG_X,IMG_0,IMG_1,WHITE,BLACK,GRAY,RED };
static unsigned seed=1;
static int rnd(int limit) {
    seed=seed*0x343fdu+0x269ec3u;
    return ((seed>>16)&32767)%limit;
}
static void rect(int x,int y,int w,int h,unsigned color) {
    assert(x>=0 && y>=0 && x+w<=360 && y+h<=492 && color<=RED);
}
#define outline rect
static int bits,ones,hex_score;
static void image(int id,int x,int y) {
    assert(x>=0 && y>=0 && x<360 && y<492);
    bits+=id==IMG_0 || id==IMG_1;
    ones+=id==IMG_1;
}
static void text(int x,int y,const char *s,unsigned color) {
    assert(x>=0 && y>=0 && x<360 && y<492 && color==WHITE);
    if (x==184 && y==4 && !strcmp(s,"FF")) hex_score++;
}
#include "../../user/codemaster/binary.h"

static int tick(void) { return input(0,0,0,0,0,0,1); }
static int key(int c) { return input(c,0,0,0,0,0,0); }
static int click(int x,int y) { return input(0,0,x,y,1,0,0); }
static void check_targets(void) {
    unsigned char seen[256]={0};
    for (int i=0;i<8;i++) assert(bm_targets[i] && !seen[bm_targets[i]]++);
}

int main(void) {
    for (int i=0;i<1024;i++) {
        init();
        check_targets();
        assert(bm_scene==BM_TITLE && !tick());
        assert(key(' ') && bm_scene==BM_PLAY);
        unsigned expected=0;
        for (int j=0;j<12;j++) {
            unsigned n=bm_targets[0];
            expected+=n;
            for (int k=0;k<8;k++) if (n&(128>>k)) assert(click(4+k*32,406));
            assert(bm_score==expected && bm_rows==1 && bm_values[0]==0);
            check_targets();
        }
    }
    init();
    draw();
    assert(bits==8 && ones==5);
    assert(click(100,100) && bm_scene==BM_PLAY);
    assert(!click(3,406) && !click(260,406) && !click(4,405) && !click(4,454));
    bm_targets[0]=255;
    for (int i=0;i<7;i++) assert(click(4+i*32,453));
    assert(bm_values[0]==254 && !bm_score);
    assert(input(0,0,259,453,1,1,0));
    assert(bm_values[0]==255 && !bm_score && !tick());
    assert(input(0,0,0,0,0,0,0) && bm_score==255 && !bm_values[0]);
    draw();
    assert(hex_score==1);
    assert(tick() && tick() && bm_rows==3);
    bm_targets[0]=4;
    bm_targets[1]=128;
    bm_targets[2]=2;
    assert(click(4,310) && click(259,453));
    assert(click(4,358) && bm_rows==2 && bm_score==383);
    assert(bm_values[0]==128 && bm_values[1]==1 && bm_targets[1]==2);
    assert(key('p') && bm_scene==BM_PAUSE && !tick());
    draw();
    assert(key('p') && bm_scene==BM_PLAY);
    for (int i=0;i<6;i++) assert(tick() && bm_scene==BM_PLAY);
    assert(bm_rows==8);
    draw();
    assert(tick() && bm_scene==BM_OVER && !tick());
    draw();
    assert(key(' ') && bm_scene==BM_TITLE && !bm_score);
    assert(key(' ') && key('r') && bm_scene==BM_TITLE);
    assert(key(27)==-1 && click(324,4)==-1);
    puts("PASS Binary Master targets, byte toggles, release, row removal, scoring and game states");
}
