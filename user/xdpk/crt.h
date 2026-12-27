/* SPDX-License-Identifier: BSD-2-Clause
 * XD Pascal CRT.pas on the native TERM channel. The KTCC CRT owns the
 * shared pending scan code used by both single-byte and word reads. */
#ifndef XDPK_CRT_H
#define XDPK_CRT_H

typedef struct { unsigned char charcode,scancode; } xp_tkey;
enum {
    xp_black=0, xp_blue, xp_green, xp_cyan, xp_red, xp_magenta, xp_brown,
    xp_lightgray, xp_darkgray, xp_lightblue, xp_lightgreen, xp_lightcyan,
    xp_lightred, xp_lightmagenta, xp_yellow, xp_white
};

extern int k64_console_pending(void);
extern int k64_console_key(int,int);

static void xp_crt_initialization(void) {
    k64_call(14,7,1,0,0);
}
static void xp_delay(int ms) {
    if(ms>0) k64_call(10,4,((long)ms+5)/10,0,0);
}

/* TERM reports coordinates and attributes after draining pending output.
 * Bound the wait if an older terminal has no state reporter. */
static long xp_crt_state(void) {
    for(int i=0;i<100;i++) {
        long state=k64_call(14,6,0,0,0);
        if(state!=-12) return state;
        xp_delay(10);
    }
    return -1;
}

static void xp_crt_command(int row,int col,char op) {
    char text[16];
    int n=0;
    text[n++]=27;
    text[n++]='[';
    for(int field=0;field<2;field++) {
        int value=field?col:row;
        if((unsigned)value>9999) value=9999;
        int place=1;
        while(value/place>=10) place*=10;
        do {
            text[n++]='0'+value/place%10;
            place/=10;
        } while(place);
        if(!field) text[n++]=';';
    }
    text[n++]=op;
    k64_write(text,n);
}

static void xp_gotoxy(int x,int y) {
    xp_crt_command(y>0?y:9999,x>0?x:9999,'H');
}
static int xp_wherex(void) {
    long s=xp_crt_state();
    return s<0?0:1+((s>>24)&255);
}
static int xp_wherey(void) {
    long s=xp_crt_state();
    return s<0?0:1+((s>>32)&65535);
}

static int xp_crt_attributes(int keep,int bits) {
    long s=xp_crt_state();
    if(s<0) return 0x200;
    int old=s&511;
    xp_crt_command(1,(old&keep)|bits,'z');
    return old;
}
static int xp_normvideo(void) { return xp_crt_attributes(0x300,7); }
static int xp_textbackground(int color) { return xp_crt_attributes(0x30f,(color&15)<<4); }
static int xp_textcolor(int color) { return xp_crt_attributes(0x3f0,color&15); }

static void xp_clreol(void) { k64_write("\033[K",3); }
static void xp_clrscr(void) { k64_write("\033[2J",4); }

static int xp_keypressed(void) {
    return xp_start<xp_end || (xp_console && k64_console_pending());
}
static int xp_crt_key(int split) {
    /* A prior System.Read may still have text from its edited line. */
    if(xp_start<xp_end) {
        int c=xp_readchar();
        return c==10?13:c;
    }
    xp_crt_initialization();
    int key=k64_console_key(split,0);
    return key<0?0:key;
}
static int xp_readkey(void) { return xp_crt_key(1)&255; }
static int xp_readkeyword(void) { return xp_crt_key(0)&65535; }
static xp_tkey xp_readkeyex(void) {
    int word=xp_readkeyword();
    xp_tkey key;
    key.charcode=word;
    key.scancode=word>>8;
    return key;
}

static void xp_settitle(xp_string title) {
    unsigned n=xp_length(&title);
    if(n>63) return;
    char text[68];
    text[0]=27; text[1]=']'; text[2]='2'; text[3]=';';
    for(unsigned i=0;i<n;i++) {
        unsigned c=title.data[i];
        if(c<32 || c==127) return;
        text[4+i]=c;
    }
    text[4+n]=7;
    k64_write(text,5+n);
}

#endif
