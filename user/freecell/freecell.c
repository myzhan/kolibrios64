/* SPDX-License-Identifier: GPL-2.0-only
 * Port of Max's FreeCell 1.0, shipped as GAMES/FREECELL by KolibriOS.
 */
#include "rules.h"
enum { GREEN=0x207020,SLOT=0x185018,RED=0xcc0000,WHITE=0xffffff };
extern long native_call(long,long,long,long,long),clock_ticks(void);
extern unsigned long pointer_state(void);
extern int key_event(void);
extern void present(int,int);
extern const Byte *glyphs(void);
static unsigned *const pixels=(unsigned *)0x100600000UL;
static const Byte suits[4][7]={
    {8,28,62,127,54,8,28}, {8,28,62,127,62,28,8},
    {28,28,107,127,54,8,28}, {54,127,127,127,62,28,8}
};
static int pile_x(int p) { return PAD+SPACING*(p%8); }
static int card_y(int p,int i) { return p<FREE?TABLE_Y+i*STEP:PAD; }
static void rect(int x,int y,int w,int h,unsigned color) {
    for (int j=0;j<h;++j)
        for (int i=0;i<w;++i) pixels[(y+j)*W+x+i]=color;
}
static void symbol(int x,int y,int s) {
    unsigned color=(s&1)?RED:0;
    for (int j=0;j<7;++j)
        for (int i=0;i<7;++i)
            if (suits[s][j]&(64>>i)) rect(x+2*i,y+2*j,2,2,color);
}
static void text_at(int x,int y,const char *str,int scale,unsigned color) {
    const Byte *font=glyphs();
    for (;*str;++str,x+=6*scale) {
        const Byte *ch=font+(Byte)*str*9;
        for (int j=0;j<9;++j)
            for (int i=0;i<6;++i)
                if (ch[j]&(1<<i)) rect(x+scale*i,y+scale*j,scale,scale,color);
    }
}
static void paint_card(int x,int y,Byte c) {
    static const char ranks[]="A 2 3 4 5 6 7 8 9 10J Q K ";
    char text[3]={ranks[2*(rank(c)-1)],ranks[2*(rank(c)-1)+1],0};
    rect(x,y,CARD_W,CARD_H,0);
    rect(x+1,y+1,CARD_W-2,CARD_H-2,WHITE);
    symbol(x+52,y+6,suit(c));
    text_at(x+6,y+6,text,2,(suit(c)&1)?RED:0);
}
static void paint(void) {
    rect(0,0,W,H,GREEN);
    if (won) text_at((W-144)/2,(H-72)/2,"WON",8,WHITE);
    else {
        for (int p=FREE;p<PILES;++p) {
            int x=pile_x(p);
            rect(x,PAD,CARD_W,CARD_H,SLOT);
            if (p>=FOUNDATION) symbol(x+29,PAD+41,p-FOUNDATION);
        }
        for (int p=0;p<PILES;++p) {
            const struct Pile *pile=&piles[p];
            int n=(drag.pile==p)?drag.first:pile->n;
            for (int i=(p>=FREE && n)?n-1:0;i<n;++i)
                paint_card(pile_x(p),card_y(p,i),pile->cards[i]);
        }
        if (drag.pile>=0) {
            struct Pile *src=&piles[drag.pile];
            for (int i=drag.first;i<src->n;++i)
                paint_card(drag.x,drag.y+(i-drag.first)*STEP,src->cards[i]);
        }
    }
    present(W,H);
}
static void grab(int x,int y) {
    if (x<PAD || y<PAD) return;
    int col=(x-PAD)/SPACING;
    if (col>=8 || (x-PAD)%SPACING>=CARD_W) return;
    int p=y<TABLE_Y?FREE+col:col;
    struct Pile *src=&piles[p];
    for (int i=src->n-1;i>=0;--i) {
        int cy=card_y(p,i);
        if (y<cy || y>=cy+CARD_H) continue;
        if (take(p,i)) {
            drag.x=pile_x(p); drag.y=cy;
            drag.offset_x=x-drag.x; drag.offset_y=y-cy;
        }
        return;
    }
}
static int clamp(int v,int high) { return v<0?0:v>high?high:v; }
static void track(int x,int y) {
    drag.x=clamp(x-drag.offset_x,W-CARD_W);
    drag.y=clamp(y-drag.offset_y,H-CARD_H-(piles[drag.pile].n-drag.first-1)*STEP);
}
static void drop(void) {
    int center=drag.x+CARD_W/2-PAD;
    int col=center/SPACING;
    if (center>=0 && col<8) {
        if (drag.y>TABLE_Y-10) place(col);
        else if (center%SPACING<CARD_W && (unsigned)(drag.y+CARD_H/2-PAD)<CARD_H) place(FREE+col);
    }
    drag.pile=-1;
}
static unsigned bcd(unsigned v) { return v/10*16+v%10; }
static void restart(void) {
    unsigned now=native_call(13,3,0,0,0);
    unsigned time=bcd(now&255)<<16 | bcd((now>>8)&255)<<8 | bcd(now>>16);
    deal(time^(unsigned)clock_ticks());
    paint();
}
void freecell_main(void) {
    restart();
    for (;;) {
        long ev=native_call(15,3,drag.pile>=0?2:-1,0,0);
        if (ev&1) {
            int scan=key_event()>>8;
            if (scan==1) return;
            if (scan==0x13) { restart(); continue; }
        }
        if (!(ev&2) && drag.pile<0) continue;
        unsigned long state=pointer_state();
        int x=state&65535,y=(state>>16)&65535,buttons=state>>32;
        if (won) continue;
        if (drag.pile<0) {
            if (buttons&256) grab(x,y);
        } else if ((unsigned)state==0xffffffffu) {
            drag.pile=-1;
            paint();
        } else {
            int oldx=drag.x,oldy=drag.y;
            track(x,y);
            if (!(buttons&1)) drop();
            else if (oldx==drag.x && oldy==drag.y) continue;
            paint();
        }
    }
}
