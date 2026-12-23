/* Binary Master by codemaster, adapted from games/codemaster/binary_master.asm. */
#define INTERVAL 400

enum { BM_TITLE, BM_PLAY, BM_PAUSE, BM_OVER };
static int bm_scene, bm_rows, bm_pending;
static unsigned bm_score;
static unsigned char bm_values[8], bm_targets[8];

static unsigned char bm_target(void) {
    for (;;) {
        int kind=rnd(4);
        int n=rnd(kind<2 ? 17 : kind==2 ? 129 : 256);
        if (!n) n=1;
        int i=0;
        while (i<8 && bm_targets[i]!=n) ++i;
        if (i==8) return n;
    }
}

static void init(void) {
    bm_scene=BM_TITLE;
    bm_rows=1;
    bm_score=bm_pending=0;
    for (int i=0;i<8;i++) bm_values[i]=bm_targets[i]=0;
    for (int i=0;i<8;i++) bm_targets[i]=bm_target();
}

static int bm_release(void) {
    bm_pending=0;
    for (int i=0;i<bm_rows;i++) {
        if (bm_values[i]!=bm_targets[i]) continue;
        bm_score+=bm_values[i];
        // Move both queues together, including the targets yet to appear.
        for (int j=i;j<7;j++) {
            bm_values[j]=bm_values[j+1];
            bm_targets[j]=bm_targets[j+1];
        }
        bm_values[7]=0;
        bm_targets[7]=bm_target();
        if (bm_rows>1) --bm_rows;
        return 1;
    }
    return 0;
}

static int input(int ch,int scan,int x,int y,int press,int down,int tick) {
    if (scan==1 || ch==27) return -1;
    if (ch || scan) {
        if (bm_scene==BM_TITLE) bm_scene=BM_PLAY;
        else if (bm_scene==BM_OVER || ch=='r') init();
        else if (ch=='p') bm_scene=bm_scene==BM_PAUSE ? BM_PLAY : BM_PAUSE;
        else return 0;
        return 1;
    }
    if (tick) {
        if (bm_scene!=BM_PLAY || down || bm_pending) return 0;
        if (bm_rows==8) bm_scene=BM_OVER;
        else ++bm_rows;
        return 1;
    }
    if (!press) return bm_pending && !down ? bm_release() : 0;
    if (x>=324 && x<356 && y>=4 && y<36) return -1;
    if (bm_scene!=BM_PLAY) {
        init();
        bm_scene=BM_PLAY;
        return 1;
    }
    int top=70+(8-bm_rows)*48;
    if (x<4 || x>=260 || y<top || y>=454) return 0;
    bm_values[(y-top)/48]^=128>>((x-4)/32);
    bm_pending=1;
    if (!down) bm_release();
    return 1;
}

static void bm_byte(int x,int y,int value) {
    for (int i=0;i<8;i++)
        image(value&(128>>i) ? IMG_1 : IMG_0,x+i*32,y);
}

static int bm_number(int x,int y,unsigned value,unsigned base) {
    char buf[11];
    char *p=buf+10;
    *p=0;
    do {
        *--p="0123456789ABCDEF"[value%base];
        value/=base;
    } while (value);
    text(x,y,p,WHITE);
    return x+12*(buf+10-p);
}

static void draw(void) {
    rect(0,0,360,492,BLACK);
    text(4,4,"Binary Master: ",WHITE);
    text(bm_number(184,4,bm_score,16),4,"h",WHITE);
    image(IMG_X,324,4);
    outline(0,0,359,491,GRAY);
    if (bm_scene!=BM_PLAY) {
        if (bm_scene==BM_TITLE)
            text(16,130,"Fun Game for Programmers.\nClick BITs. Count in binary.\n"
                 "Match the decimal number\nin the red box to make rows\n"
                 "disappear. Press any key.\nr=Reset. p=Pause. Esc=exit",WHITE);
        else if (bm_scene==BM_PAUSE)
            text(16,130,"Paused. Press p to continue\nor r=Reset. Esc=exit",WHITE);
        else {
            text(44,170,"Game over. Score: ",WHITE);
            text(bm_number(260,170,bm_score,16),170,"h.",WHITE);
            text(44,192,"Press any key",WHITE);
        }
        bm_byte(50,300,0xad);
        return;
    }
    image(IMG_BITS,4,35);
    image(IMG_BITS,4,457);
    for (int i=0;i<8;i++) {
        int y=70+i*48;
        for (int x=4;x<260;x+=32) outline(x,y,32,48,GRAY);
        outline(260,y,48,48,WHITE);
        outline(308,y,48,48,RED);
        int row=i+bm_rows-8;
        if (row>=0) {
            bm_number(268,y+11,bm_values[row],10);
            bm_number(312,y+11,bm_targets[row],10);
        }
    }
    for (int i=0;i<bm_rows;i++) bm_byte(4,404-48*i,bm_values[bm_rows-i-1]);
}
