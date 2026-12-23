/* Alexandr Gorbovets' Freecell for MeOS, programs/games/freecell.
 * Coordinates below exclude the original five-pixel border and title. */
enum { W=676, H=475, PITCH=85, TOP=22, TABLE=147, STEP=30, CW=80, CH=120 };
extern long native_call(long,long,long,long,long);
extern int click_event(void),key_event(void);
extern void present(int,int);
extern const unsigned char *glyphs(void);
static unsigned *const pixels=(unsigned *)0x100600000UL;
static void rect(int x,int y,int w,int h,unsigned color) {
    for (int j=y;j<y+h && j<H;++j)
        for (int i=x;i<x+w && i<W;++i)
            if (i>=0 && j>=0) pixels[j*W+i]=color;
}
static void text(int x,int y,const char *s,unsigned color) {
    const unsigned char *font=glyphs();
    for (;*s;++s,x+=6) {
        const unsigned char *ch=font+9*(unsigned char)*s;
        for (int row=0;row<9;++row)
            for (int bit=0;bit<6;++bit)
                if (ch[row]&(1<<bit)) rect(x+bit,y+row,1,1,color);
    }
}
#include "classic-rules.h"
#include "classic-card.h"

/* Keep the entire selectable card accessible as a column grows. */
static int step(int p) {
    if (count[p]<=1 || STEP*(count[p]-1)<=H-TABLE-CH) return STEP;
    return (H-TABLE-CH)/(count[p]-1);
}
static void paint(void) {
    unsigned colors[10];
    if (native_call(13,120,(long)colors,sizeof colors,0)!=sizeof colors) return;
    rect(0,0,W,H,0x008000);
    rect(0,0,W,19,colors[9]);
    rect(0,0,81,19,colors[6]);
    rect(85,0,86,19,colors[6]);
    text(15,6,"New game",colors[7]);
    text(115,6,"Exit",colors[7]);
    rect(0,144,W,1,colors[9]);
    rect(337,19,1,125,colors[9]);
    for (int p=0;p<8;++p) {
        if (count[p+8])
            draw_card(p*PITCH,TOP,cards[p+8][count[p+8]-1],selected==p+8);
        for (int i=0;i<count[p];++i)
            draw_card(p*PITCH,TABLE+i*step(p),cards[p][i],selected==p && i==count[p]-1);
    }
    present(W,H);
}
static unsigned bcd(unsigned n) { return n/10*16+n%10; }
void classic_main(void) {
    unsigned now=native_call(13,3,0,0,0);
    unsigned seed=bcd(now&255)<<16 | bcd((now>>8)&255)<<8 | bcd(now>>16);
    init_rules(seed);
    paint();
    for (;;) {
        long ev=native_call(15,3,-1,0,0);
        if ((ev&1) && (key_event()>>8)==1) return;
        if (!(ev&2)) continue;
        int pos=click_event();
        if (pos<0) continue;
        int x=pos&65535,y=pos>>16,p=x/PITCH;
        if (y<19) {
            if (x>=85 && x<171) return;
            if (x>=81) continue;
            deal(seed);
        } else {
            if (p>=8 || x%PITCH>=CW) continue;
            if (y>=TOP && y<TOP+CH) p+=8;
            else {
                int top=TABLE+(count[p]?count[p]-1:0)*step(p);
                if (y<top || y>=top+CH) continue;
            }
            click(p);
        }
        paint();
    }
}
