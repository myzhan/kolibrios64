// Host checks for the native CodeMaster Hang Programmer.
#include <assert.h>
#include <stdio.h>
#include <string.h>

enum { WHITE=0xffffff, IMG_BOARD, IMG_LOGO, IMG_STAND1, IMG_STAND2,
       IMG_HEAD, IMG_BODY, IMG_ARM1, IMG_ARM2, IMG_LEG1, IMG_LEG2,
       IMG_SMILE, IMG_MONEY, IMG_1000, IMG_CLOSE, IMG_A };
static int prize,legs,arms,slots,letters,dim;
static int iw(int id) { return id==IMG_CLOSE?32:24; }
static int ih(int id) { return id==IMG_CLOSE?32:48; }
static int rnd(int n) { assert(n>0); return n/3; }
static void image(int id,int x,int y) {
    if(id==IMG_BOARD) {
        assert(x==0 && y==0);
        prize=legs=arms=slots=letters=dim=0;
    } else assert(id==IMG_CLOSE && x==663 && y==28);
}
static void rect(int x,int y,int w,int h,unsigned color) {
    assert(x>=0 && y>=80 && w==32 && h==3 && color==WHITE);
    slots++;
}
static void tint(int id,int x,int y,unsigned color,int flip) {
    assert(x>=0 && y>=0);
    if(id==IMG_1000) prize++;
    if(id==IMG_LEG2) legs++;
    if(flip) { assert(id==IMG_ARM1 || id==IMG_ARM2); arms++; }
    if(id>=IMG_A) {
        assert(id<IMG_A+26);
        letters++;
        if(color==0x409040) dim++;
    }
}

#include "../../user/codemaster/hang.h"

static int key(int c) { return input(c,0,0,0,0,0,0); }
static int click(int x,int y) { return input(0,0,x,y,1,1,0); }

int main(void) {
    init();
    draw();
    assert(legs && letters==12 && !prize && !slots);
    assert(!input(0,0,255,308,0,0,0) && hang_scene==H_TITLE);
    assert(click(100,100)==1 && hang_scene==H_PLAY);
    assert(!click(279,308)); // Four-pixel gap between glyphs.
    assert(click(255,308)==1 && !key('a'));
    assert(click(248+12*28,370)==1 && !key('Z'));
    assert(!key('1') && !key(' '));
    draw();
    assert(dim==2 && !legs && !prize);
    for(int c='A';c<='Z' && hang_scene==H_PLAY;c++)
        if(!(hang_target&hang_bit(c))) assert(key(c));
    assert(hang_scene==H_OVER && hang_errors==6);
    draw();
    assert(legs && !prize && !arms);
    assert(click(50,40)==1 && hang_scene==H_TITLE);

    init();
    assert(H_COUNT==114);
    int seen[H_COUNT]={0};
    for(int i=0;i<H_COUNT;i++) {
        assert(key(' ') && hang_scene==H_PLAY && !hang_used && !hang_errors);
        assert(hang_order[i]<H_COUNT && !seen[hang_order[i]]++);
        int count=0;
        for(const char *p=hang_word;*p;p++) if(*p!=' ') {
            assert(*p>='A' && *p<='Z');
            count++;
        }
        draw();
        assert(slots==count && letters==26 && !dim);
        for(int c='A';c<='Z';c++) if(strchr(hang_word,c)) assert(key(c+32));
        assert(hang_scene==H_OVER && !hang_errors);
        draw();
        assert(prize && arms==2 && slots==count && letters==count+6);
        assert(key(' ') && hang_scene==H_TITLE);
    }
    assert(!hang_next && click(663,28)==-1);
    puts("PASS Hang Programmer 114 phrases, mouse and keyboard, repeated guesses, loss, win and wrap");
}
