// SPDX-License-Identifier: GPL-2.0-only
#include <assert.h>
#include <stdio.h>
#include "../../user/solitare/rules.h"

static void drag(int x,int y,int target_x,int target_y) {
    assert(sol_mouse(x+5,y+5,1));
    assert(sol_mouse(target_x+5,target_y+5,1));
    assert(sol_mouse(target_x+5,target_y+5,0));
    assert(!active_card_count);
}

static void stock(void) {
    assert(sol_mouse(20,20,1));
    assert(!sol_mouse(30,30,1));
    assert(!sol_mouse(30,30,0));
}

static void empty_table(void) {
    sol_new(900);
    for(int i=0;i<52;i++) deck_data[i]=(Card){1,0,0,7,20,20,0,0};
}

int main(void) {
    for(unsigned seed=0;seed<4096;seed++) {
        sol_new(seed);
        int seen[4][14]={0}, n=0;
        for(int i=0;i<52;i++) {
            Card c=deck_data[i];
            assert(c.value>=1 && c.value<=13 && c.suit<4);
            assert(!seen[c.suit][c.value]++);
        }
        for(int col=0;col<7;col++) for(int j=0;j<=col;j++) {
            Card c=deck_data[n++];
            assert(c.loc==col && c.x==40+105*col && c.y==140+25*j && c.state==(j==col));
        }
        for(;n<52;n++) assert(deck_data[n].loc==7 && !deck_data[n].state);
    }
    for(int i=0;i<24;i++) {
        Card old=deck_data[51-i];
        stock();
        Card c=deck_data[51];
        assert(c.value==old.value && c.suit==old.suit && c.state==1 && c.loc==9 && c.x==100);
    }
    stock();
    assert(score==-20);
    for(int i=28;i<52;i++) assert(!deck_data[i].state && deck_data[i].loc==7);

    empty_table();
    deck_data[0]=(Card){3,1,0,0,40,140,0,0};
    deck_data[1]=(Card){9,0,1,0,40,165,0,0};
    deck_data[2]=(Card){8,2,1,0,40,190,0,0};
    deck_data[3]=(Card){10,1,1,1,145,140,0,0};
    deck_data[4]=(Card){10,2,1,2,250,140,0,0};
    assert(!sol_mouse(41,141,1));
    sol_mouse(41,141,0);
    drag(40,165,145,140); // Same color
    drag(40,165,355,140); // Empty column needs a king
    assert(deck_data[1].x==40 && deck_data[2].y==190 && !deck_data[0].state);
    drag(40,165,250,140);
    assert(deck_data[50].value==9 && deck_data[51].value==8);
    assert(deck_data[51].x==250 && deck_data[51].y==190 && deck_data[0].state);
    deck_data[51].value=13;
    drag(250,190,355,140);
    assert(deck_data[51].loc==3 && deck_data[51].y==140);

    empty_table();
    deck_data[0]=(Card){1,0,1,9,100,20,0,0};
    deck_data[1]=(Card){2,2,1,0,40,140,0,0};
    drag(100,20,420,20);
    assert(score==10);
    drag(40,140,420,20); // Wrong suit
    assert(deck_data[0].value==2 && deck_data[0].x==40 && score==10);
    drag(420,20,40,140);
    assert(deck_data[51].loc==0);
    drag(40,165,420,20);
    assert(score==10); // Same ace scored once

    empty_table();
    for(int i=0;i<52;i++) deck_data[i]=(Card){1+i%13,i/13,1,9,100,20,0,0};
    for(int suit=0;suit<4;suit++) for(int rank=1;rank<=13;rank++) {
        // Arrange the next waste card above the remaining deck.
        sol_raise(0);
        drag(100,20,420+80*suit,20);
        assert(deck_data[51].loc==8 && deck_data[51].value==rank);
    }
    assert(game_won && score==620 && !sol_mouse(30,30,1));
    for(int i=0;i<400;i++) sol_cascade();
    for(int i=0;i<52;i++) {
        Card c=deck_data[i];
        assert(c.x>=0 && c.x<=690 && c.y<=460);
    }
    sol_new(1);
    assert(!game_won && !score && !active_card_count);
    puts("PASS Solitare shuffle, stock, stacks, foundations, score, cascade and replay");
}
