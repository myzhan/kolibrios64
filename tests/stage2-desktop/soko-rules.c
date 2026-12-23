#include <assert.h>
#include <stdio.h>
#include <string.h>

static unsigned char field[65536];
static int width,height,mode,player;
#include "../../user/soko/rules.h"

static void board(int variant,int w,int h,int pos) {
    mode=variant;
    width=w;
    height=h;
    player=pos;
    memset(field,0,sizeof field);
    field[pos]=2;
}

int main(void) {
    board(0xf1,6,1,0);
    field[0]=3; field[1]=7; field[3]=1;
    assert(!move_player(-1,0) && !move_player(0,1) && player==0);
    assert(!move_player(1,0) && field[0]==1 && field[1]==3 && field[2]==6);
    assert(move_player(1,0)==1 && field[1]==1 && field[2]==2 && field[3]==7);
    board(0xf1,3,2,1);
    field[2]=6;
    assert(!move_player(1,0) && player==1 && field[2]==6 && !field[3]);
    field[2]=0; field[4]=4;
    assert(!move_player(0,1) && player==1);
    assert(!move_player(1,0) && !move_player(1,0) && player==2);
    board(0xf1,4,1,0);
    field[1]=field[2]=6;
    assert(!move_player(1,0) && player==0);

    board(0xf2,5,2,0);
    field[1]=field[3]=8;
    field[5]=field[7]=9;
    assert(!move_player(1,0) && player==1 && field[2]==8);
    assert(!move_player(-1,0));
    assert(!move_player(0,1) && player==0);
    board(0xf2,5,2,0);
    field[1]=field[8]=11;
    field[6]=field[7]=10;
    assert(!move_player(1,0)); /* Only diagonal contact is insufficient. */
    assert(move_player(1,0)==1 && field[3]==11);
    for(int i=0;i<10;i++) assert(!beams[i]);

    board(0xf3,5,1,0);
    field[1]=8; field[3]=9;
    assert(move_player(1,0)==1 && field[2]==8);
    board(0xf3,5,1,0);
    field[1]=9;
    assert(!move_player(1,0) && !player);
    field[1]=7;
    assert(!move_player(1,0) && !player);
    for(int obj=10;obj<=15;obj++) {
        board(0xf3,4,1,0);
        field[1]=obj; field[2]=7;
        assert(!move_player(1,0) && player==1 && field[2]==(obj==10?0:7));
    }
    board(0xf3,7,2,12);
    field[0]=15; field[1]=11; field[2]=7; field[3]=13; field[4]=10;
    assert(!lasers() && !field[1] && !field[3] && field[2]==7);
    assert(beams[1]==1 && beams[2]==1 && beams[3]==1 && !beams[4] && !beams[10]);
    board(0xf3,5,4,17);
    field[2]=13; field[5]=15; field[12]=4;
    assert(!lasers() && beams[7]==3 && !beams[12] && !beams[10]);
    assert(!move_player(-1,0) && !move_player(0,-1));
    assert(move_player(0,-1)==2);
    board(0xf3,5,3,5);
    field[4]=12; field[13]=14;
    assert(!lasers() && beams[0]==1 && beams[8]==2 && !field[3]);
    assert(move_player(0,-1)==2);
    puts("PASS Soko goals, color groups, connectors, plates, holes, laser order and edges");
}
