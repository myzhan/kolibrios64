// Native Hang Programmer, adapted from programs/games/codemaster/hang_programmer.asm.
#include "words.h"
#define INTERVAL 0

enum { H_TITLE, H_PLAY, H_OVER, H_COUNT=sizeof hang_words/sizeof hang_words[0] };
static unsigned char hang_order[H_COUNT];
static int hang_next, hang_scene, hang_errors;
static unsigned hang_used, hang_target;
static const char *hang_word;

static unsigned hang_bit(int ch) {
    return 1u<<(ch-'A');
}

static void hang_start(void) {
    hang_word=hang_words[hang_order[hang_next++]];
    if(hang_next==H_COUNT) hang_next=0;
    hang_used=hang_target=0;
    hang_errors=0;
    for(const char *s=hang_word;*s;s++)
        if(*s!=' ') hang_target|=hang_bit(*s);
    hang_scene=H_PLAY;
}

static void init(void) {
    for(int i=0;i<H_COUNT;i++) {
        int j=rnd(i+1);
        hang_order[i]=hang_order[j];
        hang_order[j]=i;
    }
    hang_next=0;
    hang_scene=H_TITLE;
}

static void hang_text(const char *s,int x,int y) {
    for(;*s;s++) {
        if(*s!=' ') {
            int id=IMG_A+(*s-'A');
            tint(id,x,y,WHITE,0);
            x+=iw(id);
        }
        x+=4;
    }
}

static void hang_message(void) {
    int y=80;
    for(const char *s=hang_word;*s;y+=70) {
        while(*s==' ') s++;
        int n=0;
        while(s[n] && s[n]!=' ') n++;
        int x=445-n*18;
        for(int i=0;i<n;i++,x+=36,s++) {
            if(hang_used&hang_bit(*s)) {
                int id=IMG_A+(*s-'A');
                tint(id,x+18-iw(id)/2,y,WHITE,0);
            }
            rect(x+2,y+48,32,3,WHITE);
        }
    }
}

// Use the image bounds for both rendering and pointer selection.
static int hang_alphabet(int paint,int mx,int my) {
    for(int row=0;row<2;row++) {
        int x=row?248:255, y=row?370:308;
        for(int i=13*row;i<13*(row+1);i++) {
            int id=IMG_A+i;
            if(paint) tint(id,x,y,(hang_used&(1u<<i))?0x409040:WHITE,0);
            else if(mx>=x && mx<x+iw(id) && my>=y && my<y+ih(id)) return 'A'+i;
            x+=iw(id)+4;
        }
    }
    return 0;
}

static void hang_figure(int parts,int win) {
    if(!win) {
        tint(IMG_STAND1,40,62,WHITE,0);
        tint(IMG_STAND2,67,62,WHITE,0);
    }
    if(parts>0) tint(IMG_HEAD,120,102,WHITE,0);
    if(parts>1) tint(IMG_BODY,135,212,WHITE,0);
    if(parts>2) tint(IMG_ARM1,win?107:110,win?149:212,WHITE,win);
    if(parts>3) tint(IMG_ARM2,win?187:183,win?149:212,WHITE,win);
    if(parts>4) tint(IMG_LEG1,127,290,WHITE,0);
    if(parts>5) tint(IMG_LEG2,158,290,WHITE,0);
    if(win) {
        tint(IMG_SMILE,547,307,WHITE,0);
        tint(IMG_SMILE,310,307,WHITE,0);
        tint(IMG_MONEY,547,342,0xddffdd,0);
        tint(IMG_1000,367,377,WHITE,0);
    }
}

static void draw(void) {
    image(IMG_BOARD,0,0);
    tint(IMG_LOGO,240,32,WHITE,0);
    if(hang_scene==H_TITLE) {
        hang_text("CLICK TO START",237,100);
        hang_figure(6,0);
    } else if(hang_scene==H_PLAY) {
        hang_message();
        hang_alphabet(1,0,0);
        hang_figure(hang_errors,0);
    } else {
        int win=hang_errors<6;
        hang_text(win?"WINNER":"LOOSER",362,308);
        hang_message();
        hang_figure(6,win);
    }
    image(IMG_CLOSE,663,28);
}

static int input(int ch,int scan,int x,int y,int press,int down,int tick) {
    (void)tick;
    if(press && x>=663 && x<663+iw(IMG_CLOSE) && y>=28 && y<28+ih(IMG_CLOSE))
        return -1;
    if(hang_scene!=H_PLAY) {
        if(!press && !ch && !scan) return 0;
        if(hang_scene==H_TITLE) hang_start();
        else hang_scene=H_TITLE;
        return 1;
    }
    if(!ch && (press || down)) ch=hang_alphabet(0,x,y);
    if(ch>='a' && ch<='z') ch-='a'-'A';
    if(ch<'A' || ch>'Z' || (hang_used&hang_bit(ch))) return 0;
    hang_used|=hang_bit(ch);
    if(!(hang_target&hang_bit(ch))) hang_errors++;
    if((hang_used&hang_target)==hang_target || hang_errors==6) hang_scene=H_OVER;
    return 1;
}
