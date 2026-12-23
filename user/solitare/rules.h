// SPDX-License-Identifier: GPL-2.0-only
// Port of Max's programs/games/solitare/solitare.asm (KolibriOS, 2026).
#ifndef SOLITARE_RULES_H
#define SOLITARE_RULES_H
typedef struct {
    unsigned char value, suit, state, loc;
    short x, y, old_x, old_y;
} Card;

enum { SOL_STOCK=7, SOL_FOUND=8, SOL_WASTE=9, SOL_UP=1, SOL_SCORED=128 };
static Card deck_data[52];
static int score, game_won, active_card_count, active_stack[13];
static int sol_down, sol_dx, sol_dy, sol_frame, sol_vx[52], sol_vy[52];
static unsigned sol_seed;

static unsigned sol_next(void) {
    sol_seed=sol_seed*1103515245u+12345;
    return (sol_seed>>16)&32767;
}

static void sol_new(unsigned seed) {
    score=game_won=sol_frame=active_card_count=sol_down=0;
    sol_seed=seed;
    sol_next();
    for(int i=0;i<52;i++) {
        Card *c=&deck_data[i];
        c->value=i%13+1;
        c->suit=i/13;
        c->state=0;
        c->loc=SOL_STOCK;
        c->x=20;
        c->y=20;
    }
    for(int i=51;i>0;i--) {
        int j=sol_next()%(i+1);
        Card tmp=deck_data[i];
        deck_data[i]=deck_data[j];
        deck_data[j]=tmp;
    }
    int n=0;
    for(int col=0;col<7;col++) {
        for(int row=0;row<=col;row++) {
            Card *c=&deck_data[n++];
            c->x=40+105*col;
            c->y=140+25*row;
            c->loc=col;
            c->state=row==col;
        }
    }
}

static int is_card_active(int i) {
    for(int k=0;k<active_card_count;k++) if(active_stack[k]==i) return 1;
    return 0;
}

// Deck order is also paint order. Keep selected indices valid while moving a run.
static void sol_raise(int i) {
    Card tmp=deck_data[i];
    for(int k=i;k<51;k++) deck_data[k]=deck_data[k+1];
    deck_data[51]=tmp;
    for(int k=0;k<active_card_count;k++) {
        if(active_stack[k]==i) active_stack[k]=51;
        else if(active_stack[k]>i) active_stack[k]--;
    }
}

static void sol_deal(void) {
    for(int i=51;i>=0;i--) {
        Card *c=&deck_data[i];
        if(c->loc!=SOL_STOCK) continue;
        c->loc=SOL_WASTE;
        c->state|=SOL_UP;
        c->x=100;
        sol_raise(i);
        return;
    }
    score-=20;
    for(int i=0;i<52;i++) {
        Card *c=&deck_data[i];
        if(c->loc!=SOL_WASTE) continue;
        c->state&=~SOL_UP;
        c->loc=SOL_STOCK;
        c->x=20;
    }
}

static void sol_win_check(void) {
    for(int i=0;i<52;i++) if(deck_data[i].loc!=SOL_FOUND) return;
    game_won=1;
    score+=100;
    for(int i=0;i<52;i++) {
        int r=sol_next();
        sol_vx[i]=(r&15)-7;
        if(!sol_vx[i]) sol_vx[i]=1;
        sol_vy[i]=-4-((r>>4)&7);
    }
}

static void sol_cascade(void) {
    if(sol_frame<156) sol_frame++;
    for(int i=0;i<sol_frame/3;i++) {
        Card *c=&deck_data[i];
        c->y+=++sol_vy[i];
        c->x+=sol_vx[i];
        if(c->y>=460) {
            c->y=460;
            sol_vy[i]=(-sol_vy[i])>>1;
        }
        if(c->x<=0 || c->x>=690) {
            c->x=c->x<=0 ? 0 : 690;
            sol_vx[i]=-sol_vx[i];
        }
    }
}

static Card *sol_top(int x) {
    for(int i=51;i>=0;i--)
        if(deck_data[i].x==x && !is_card_active(i)) return &deck_data[i];
    return 0;
}

static int sol_match(Card *c,int x,int y) {
    return (unsigned)(c->x-x+35)<=70 && (unsigned)(c->y-y+50)<=100;
}

static void sol_place(int loc,int x,int y) {
    for(int k=0;k<active_card_count;k++) {
        Card *c=&deck_data[active_stack[k]];
        c->loc=loc;
        c->x=x;
        c->y=y+k*25;
        sol_raise(active_stack[k]);
    }
    active_card_count=0;
    for(int col=0;col<7;col++) {
        Card *top=sol_top(40+105*col);
        if(top) top->state|=SOL_UP;
    }
}

static void sol_drop(void) {
    Card *c=&deck_data[active_stack[0]];
    if(active_card_count==1) {
        for(int x=420;x<=660;x+=80) {
            if(!sol_match(c,x,20)) continue;
            Card *top=sol_top(x);
            if(top ? top->suit!=c->suit || top->value+1!=c->value : c->value!=1) continue;
            if(!(c->state&SOL_SCORED)) score+=10;
            c->state|=SOL_SCORED;
            sol_place(SOL_FOUND,x,20);
            sol_win_check();
            return;
        }
    }
    for(int col=0;col<7;col++) {
        int x=40+105*col;
        Card *top=sol_top(x);
        if(!sol_match(c,x,top ? top->y : 140)) continue;
        if(top ? top->suit/2==c->suit/2 || top->value!=c->value+1 : c->value!=13) continue;
        sol_place(col,x,top ? top->y+25 : 140);
        return;
    }
    for(int k=0;k<active_card_count;k++) {
        Card *p=&deck_data[active_stack[k]];
        p->x=p->old_x;
        p->y=p->old_y;
    }
    active_card_count=0;
}

static int sol_mouse(int x,int y,int down) {
    if(game_won) return 0;
    int press=down && !sol_down;
    sol_down=down;
    if(press) {
        if((unsigned)(x-20)<70 && (unsigned)(y-20)<100) {
            sol_deal();
            return 1;
        }
        for(int i=51;i>=0;i--) {
            Card *c=&deck_data[i];
            if(!(c->state&SOL_UP) || (unsigned)(x-c->x)>=70 || (unsigned)(y-c->y)>=100) continue;
            sol_dx=c->x-x;
            sol_dy=c->y-y;
            for(int j=i;j<52 && active_card_count<13;j++) {
                Card *p=&deck_data[j];
                if(p->x!=c->x || p->y!=c->y+25*active_card_count) continue;
                p->old_x=p->x;
                p->old_y=p->y;
                active_stack[active_card_count++]=j;
            }
            return 1;
        }
    }
    if(!active_card_count) return 0;
    Card *first=&deck_data[active_stack[0]];
    if(down && first->x==x+sol_dx && first->y==y+sol_dy) return 0;
    for(int k=0;k<active_card_count;k++) {
        Card *p=&deck_data[active_stack[k]];
        p->x=x+sol_dx;
        p->y=y+sol_dy+k*25;
    }
    if(!down) sol_drop();
    return 1;
}
#endif
