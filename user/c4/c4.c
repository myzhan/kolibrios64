/* C4 by Thomas Mathys, GPL-2.0-or-later. Native port of board.inc,
 * ai.inc and the English UI. A zero border terminates each winning line. */
enum { WIDTH=260, HEIGHT=276, INF=1000000000 };
extern __attribute__((visibility("hidden"))) const unsigned stones[2][32][32];
extern const unsigned char *glyphs(void);
extern long native_call(long,long,long,long,long);
extern int click_event(void), key_event(void);
extern unsigned clock_ticks(void);
extern void present(int,int);
static unsigned *const pixels=(unsigned *)0x100600000UL;
static unsigned char board[72], available[7], level[3];
static int player,remaining,winner;
static unsigned seed;
static const int order[7]={3,4,2,5,1,6,0};
static const int weights[6][7]={
    {3,4,5,7,5,4,3},{4,6,8,10,8,6,4},{5,8,12,13,12,8,5},
    {5,8,12,13,12,8,5},{4,6,8,10,8,6,4},{3,4,5,7,5,4,3}
};
static void reset(void) {
    for(int i=0;i<72;++i) board[i]=0;
    for(int c=0;c<7;++c) available[c]=6;
    player=1; remaining=42; winner=0;
}
static int place(int c,int p) {
    int cell=9*available[c]+c+1;
    --available[c]; --remaining; board[cell]=p;
    return cell;
}
static void undo(int c,int cell) {
    ++available[c]; ++remaining; board[cell]=0;
}
static int win(int cell,int p) {
    static const int step[]={1,9,8,10};
    for(int i=0;i<4;++i) {
        int n=1;
        for(int j=cell+step[i];board[j]==p;j+=step[i]) ++n;
        for(int j=cell-step[i];board[j]==p;j-=step[i]) ++n;
        if(n>=4) return 1;
    }
    return 0;
}
static int score(int p) {
    int sum=0;
    for(int y=0;y<6;++y) for(int x=0;x<7;++x) {
        int stone=board[(y+1)*9+x+1];
        if(stone) sum+=stone==p?weights[y][x]:-weights[y][x];
    }
    return sum;
}
static int search(int p,int depth,int alpha,int beta,int previous) {
    if(win(previous,p^3)) return -1000000-depth*1024;
    if(!remaining) return 0;
    if(!depth) return score(p);
    for(int k=0;k<7 && alpha<beta;++k) {
        int c=order[k];
        if(!available[c]) continue;
        int cell=place(c,p);
        int val=-search(p^3,depth-1,-beta,-alpha,cell);
        undo(c,cell);
        if(val>alpha) alpha=val;
    }
    return alpha;
}
static int choose(void) {
    int moves[7],count=0,best=-INF;
    for(int k=0;k<7;++k) {
        int c=order[k];
        if(!available[c]) continue;
        int cell=place(c,player);
        int val=-search(player^3,level[player],-INF,INF,cell);
        undo(c,cell);
        if(val>best) { best=val; count=0; }
        if(val==best) moves[count++]=c;
    }
    seed=__builtin_bswap32(seed*32719+123);
    return moves[seed%(unsigned)count];
}
static void move(int c) {
    if(c<0 || c>=7 || !available[c] || winner || !remaining) return;
    int cell=place(c,player);
    if(win(cell,player)) winner=player;
    else player^=3;
}
static void box(int x,int y,int w,int h,unsigned color) {
    for(int j=0;j<h;++j) for(int i=0;i<w;++i) pixels[(j+y)*WIDTH+x+i]=color;
}
static void text(int x,int y,const char *str) {
    const unsigned char *font=glyphs();
    for(;*str;++str,x+=6) for(int j=0;j<9;++j) for(int i=0;i<5;++i)
        if(font[(unsigned char)*str*9+j]&(1<<i)) pixels[(y+j)*WIDTH+x+i]=0xffffff;
}
static void button(int x,int y,int w,int h,const char *label,int tx,int ty) {
    box(x,y,w,h,0x888888); box(x+1,y+1,w-2,h-2,0x505050);
    text(tx,ty,label);
}
static void draw(void) {
    box(0,0,WIDTH,HEIGHT,0);
    button(14,6,57,33,"New game",18,19);
    for(int p=1;p<=2;++p) {
        int y=6+20*(p-1);
        text(90,y+3,p==1?"Player 1:":"Player 2:");
        char type[]="CPU level 0";
        type[10]='0'+level[p];
        text(150,y+3,level[p]?type:"Human");
        button(228,y,9,13,"<",230,y+3); button(237,y,9,13,">",240,y+3);
    }
    for(int c=0;c<=7;++c) box(14+c*33,46,1,199,0x808080);
    for(int r=0;r<=6;++r) box(14,46+r*33,232,1,0x808080);
    for(int r=0;r<6;++r) for(int c=0;c<7;++c) {
        int p=board[(r+1)*9+c+1];
        if(p) for(int y=0;y<32;++y) for(int x=0;x<32;++x)
            pixels[(47+33*r+y)*WIDTH+15+33*c+x]=stones[p-1][y][x];
    }
    const char *status;
    if(winner) status=winner==1?"Player 1 wins":"Player 2 wins";
    else if(!remaining) status="It's a draw";
    else if(level[player]) status=player==1?"Player 1 is thinking, please wait...":"Player 2 is thinking, please wait...";
    else status=player==1?"Make your move, player 1":"Make your move, player 2";
    text(14,255,status); present(WIDTH,HEIGHT);
}
static void click(int xy) {
    if(xy<0) return;
    int x=xy&65535,y=xy>>16;
    if(x>=14 && x<=70 && y>=6 && y<=38) reset();
    else if(x>=228 && x<=245 && ((y>=6 && y<=18)||(y>=26 && y<=38))) {
        int p=y<26?1:2;
        if(x<237 && level[p]) --level[p];
        if(x>=237 && level[p]<8) ++level[p];
    } else if(!level[player] && x>=14 && x<245 && y>=46 && y<=244) move((x-14)/33);
}
void play(void) {
    seed=clock_ticks(); level[2]=4; reset(); draw();
    for(;;) {
        int cpu=!winner && remaining && level[player];
        long events=native_call(15,3,cpu?1:-1,0,0);
        if(events&2) click(click_event());
        if(events&1) {
            int key=key_event();
            if((key>>8)==1) return;
            if(!(key&0x8000) && !level[player]) move((key&255)-'1');
        }
        if(!events && cpu) move(choose());
        draw();
    }
}
