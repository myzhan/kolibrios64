/* Native frontend to KReversi (Alex Garbagnati, based on Muffy Barkocy's
 * strategy). gen-reversi.py inserts the stock move generator and ranking.
 */
enum { Empty=0, User=1, Computer=2, NOMOVE=0, REALMOVE=1, PSEUDOMOVE=2,
       true=1, false=0, W=330, H=376 };
static int TheBoard[8][8], Score[8][8], OpponentScore[8][8], UserMove;
static void DrawPiece(int who,int column,int row) { TheBoard[column-1][row-1]=who; }
/* STOCK_RULES */

extern long native_call(long,long,long,long,long);
extern const unsigned char *glyphs(void);
extern void present(int,int);
extern int click_event(void), key_event(void);
static int *const pixels=(int *)0x100600000UL;
static int game_over;

static void box(int x,int y,int w,int h,int color) {
    for(int dy=0;dy<h;++dy) for(int dx=0;dx<w;++dx)
        pixels[(y+dy)*W+x+dx]=color;
}
static int text(int x,int y,const char *s,int color) {
    const unsigned char *font=glyphs();
    while(*s) {
        const unsigned char *ch=font+(unsigned char)*s++*9;
        for(int j=0;j<9;++j) for(int i=0;i<5;++i)
            if(ch[j]&(1<<i)) pixels[(y+j)*W+x+i]=color;
        x+=6;
    }
    return x;
}
static int number(int x,int value) {
    char digits[3]; int n=0;
    if(value>=10) digits[n++]='0'+value/10;
    digits[n++]='0'+value%10; digits[n]=0;
    return text(x,8,digits,0x333333);
}
static void draw(void) {
    int counts[3]={0,0,0};
    box(0,0,W,H,0x777777);
    box(4,4,40,20,0xe0e0e0); text(8,8,"New",0x333333);
    for(int n=0;n<=8;++n) {
        box(0,33+40*n,321,1,0x555555);
        box(40*n,33,1,321,0x555555);
    }
    for(int x=0;x<8;++x) for(int y=0;y<8;++y) {
        int owner=TheBoard[x][y]; ++counts[owner];
        if(owner) box(40*x+10,43+40*y,19,19,owner==User?0:0xffffff);
    }
    int x=text(58,8,"User (black): ",0x333333);
    x=number(x,counts[User]); x=text(x,8," - Computer (white): ",0x333333);
    number(x,counts[Computer]);
    if(game_over)
        text(100,360,counts[User]==counts[Computer]?"Draw":
             (counts[User]>counts[Computer]?"User Won":"Computer Won"),0xff0000);
    present(W,H);
}
static void new_game(void) {
    for(int x=0;x<8;++x) for(int y=0;y<8;++y) TheBoard[x][y]=Empty;
    TheBoard[3][3]=TheBoard[4][4]=User;
    TheBoard[3][4]=TheBoard[4][3]=Computer;
    UserMove=1; game_over=0; draw();
}
void play(void) {
    new_game();
    for(;;) {
        long events=native_call(15,3,-1,0,0);
        if(events&1 && (key_event()>>8)==1) return;
        if(!(events&2)) continue;
        int xy=click_event(), x=xy&65535, y=xy>>16;
        if(x>=4 && x<44 && y>=4 && y<24) { new_game(); continue; }
        if(x>=320 || y<33 || y>=353 || game_over) continue;
        int col=x/40+1,row=(y-33)/40+1;
        if(!IsLegalMove(User,TheBoard,col,row)) continue;
        int ongoing=MakeMove(User,col,row);
        while(ongoing && !UserMove) {
            int best[3];
            BestMove(best);
            ongoing=MakeMove(Computer,best[1],best[2]);
        }
        game_over=!ongoing; draw();
    }
}
