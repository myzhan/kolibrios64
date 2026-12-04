/* Native port of CH@YKIN EVGENY's ATAKA, using its original playfield and timings. */
typedef unsigned char Byte;
enum { W=300, H=200 };
extern long native_call(long,long,long,long,long), clock_ticks(void);
extern int key_event(void);
extern void present(int,int);
extern const Byte *glyphs(void);
#define ASSET __attribute__((visibility("hidden"))) extern const
ASSET struct Art { unsigned palette[256]; Byte field[W*H], shields[4][1200], bullets[2][147]; } artwork;
ASSET Byte small_font[],msg_new_game[],msg_continue[],msg_you_lost[],msg_you_won[],
           msg_control_by_numpad[],msg_controls[];
static unsigned *const pixels=(unsigned *)0x100600000UL;
static const Byte shot_xy[4][4][2]={
    {{44,33},{59,46},{75,58},{90,70}}, {{42,156},{56,144},{74,129},{89,117}},
    {{250,34},{236,46},{224,57},{211,68}}, {{251,156},{237,143},{223,131},{210,119}}
};
static const int speed[]={10,8,7,6,5,4,3};
static int shield,health,level,phase,side_counter,next_side;
static Byte sides[4], distances[4];

static void sprite(int x,int y,int size,const Byte *p) {
    for (int j=0;j<size;++j)
        for (int i=0;i<size;++i,p+=3)
            pixels[(y+j)*W+x+i]=p[0]|(p[1]<<8)|(p[2]<<16);
}
static void lettering(int x,int y,const Byte *p,int large,unsigned color) {
    int w=large?8:6,h=large?16:9;
    const Byte *table=large?glyphs():small_font;
    for (;*p && x+w<=W;++p,x+=w) {
        const Byte *rows=table+*p*h;
        for (int j=0;j<h && y+j<H;++j)
            for (int i=0;i<w;++i)
                if (rows[j]&(large?(128>>i):(1<<i))) pixels[(y+j)*W+x+i]=color;
    }
}
static void menu_screen(int can_continue) {
    for (int i=0;i<W*H;++i) pixels[i]=0;
    for (int dx=0;dx<2;++dx)
        for (int dy=0;dy<2;++dy) lettering(140+dx,60+dy,(const Byte *)"ATAKA",1,0xbbbbbb);
    lettering(110,95,msg_new_game,1,0x999999);
    if (can_continue) lettering(110,110,msg_continue,1,0x999999);
    lettering(34,160,msg_control_by_numpad,0,0x888888);
    lettering(34,170,msg_controls,0,0x888888);
    lettering(55,190,(const Byte *)"(c) 2009 CH@YKIN EVGENY",1,0x444444);
    present(W,H);
}
static void field_screen(void) {
    for (int i=0;i<W*H;++i) pixels[i]=artwork.palette[artwork.field[i]] & 0xffffff;
    sprite(shield<2?90:200,(shield&1)?105:70,20,artwork.shields[shield]);
    for (int s=0;s<4;++s)
        for (int d=1;d<4;++d)
            sprite(shot_xy[s][d][0],shot_xy[s][d][1],7,artwork.bullets[0]);
    for (int i=0;i<4;++i) {
        int d=distances[i];
        if (d<4) sprite(shot_xy[sides[i]][d][0],shot_xy[sides[i]][d][1],7,artwork.bullets[1]);
    }
    for (int i=0;i<W;++i) pixels[i]=i<health?0x0000ff:0xff0000;
    present(W,H);
}
static void reset_game(void) {
    health=24; shield=3; level=0; phase=1; side_counter=3; next_side=3;
    for (int i=0;i<4;++i) { sides[i]=i; distances[i]=i; }
}
static void tone(int note) { native_call(13,42,note,15,0); }
static void wait_ticks(int ticks) { native_call(15,0,ticks,0,0); }
static void finish_round(int won) {
    /* The original defeat sequence references two pitches outside its note table.
       Normalize them across octave boundaries before calling the native driver. */
    static const Byte tune[2][3]={{0x11,0x09,0x1c},{0x36,0x35,0x31}};
    for (int n=0;n<3;++n) { wait_ticks(10); tone(tune[won][n]); }
    if (won) wait_ticks(10);
    lettering(105,100,won?msg_you_won:msg_you_lost,0,0xff0000);
    present(W,H);
    wait_ticks(won?200:100);
}
static void advance(void) {
    static const Byte sequence[]={0,3,2,3,0,1,0,1,2};
    if (++side_counter>9) { side_counter=1; next_side=2; }
    else next_side=sequence[side_counter-1];
    if (++phase<10) return;
    phase=0;
    for (int i=0;i<4;++i) {
        if (++distances[i]==5) {
            tone(0x63);
            distances[i]=0;
            sides[i]=next_side;
        }
    }
    for (int i=0;i<4;++i) {
        if (distances[i]!=4) continue;
        int caught=sides[i]==shield;
        health+=caught?3:-12;
        tone(caught?0x63:0x31);
    }
}
void ataka_main(void) {
    int playing=0,can_continue=0;
    long deadline=0;
    menu_screen(0);
    for (;;) {
        long now=clock_ticks();
        long remaining=playing?(deadline>now?deadline-now:0):-1;
        long ev=native_call(15,3,remaining,0,0);
        if (ev&2) native_call(3,0x434c4e54,0,0,0);
        if (ev&1) {
            int key=key_event(),scan=key>>8,ch=key&255;
            if (scan==1) return;
            if (!playing && (ch=='1' || (ch=='2' && can_continue))) {
                if (ch=='1') reset_game();
                playing=can_continue=1;
                deadline=clock_ticks()+speed[level];
                field_screen();
            } else if (playing && (ch=='p' || ch=='P')) {
                playing=0;
                menu_screen(1);
            } else if (playing && !(scan&128)) {
                int s=scan&127;
                if (ch=='4' || s==75) shield=0;
                else if (ch=='1' || s==79) shield=1;
                else if (ch=='6' || s==77) shield=2;
                else if (ch=='3' || s==81) shield=3;
                field_screen();
            }
        }
        if (!playing || clock_ticks()<deadline) continue;
        advance();
        if (health<0 || (health>297 && level==6)) {
            finish_round(health>297);
            playing=can_continue=0;
            menu_screen(0);
        } else {
            if (health>297) { ++level; health=24; }
            field_screen();
            deadline=clock_ticks()+speed[level];
        }
    }
}
