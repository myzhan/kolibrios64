#include <assert.h>
#include <stdio.h>
#include "piton.c"

unsigned frame[scrw*scrh];

static int count(unsigned ink)
{
    int pixels=0;
    for (int i=0;i<scrw*scrh;i++) pixels+=frame[i]==ink;
    return pixels;
}

int main(void)
{
    piton_init(7);
    assert(mode==0 && frame[0]==0xbb && count(0xffffff)>300);
    assert(piton_tick(32)==37 && mode==1 && len==2);
    assert(count(color[1])==124*64 && count(color[2])==128 && count(color[3])==64);
    assert(z[0].x==16 && z[0].y==16 && M[16][16]==2);
    M[r.x][r.y]=0;
    r=(p_point){17,16};
    put_r();
    assert(piton_tick(176)==7 && v.x==1 && len==3);
    assert(M[15][16]==2 && M[17][16]==2 && count(color[2])==192);
    assert(M[r.x][r.y]==3 && count(color[3])==64);
    assert(piton_tick(178)==7 && v.y==-1 && v.x==0);
    assert(piton_tick(32)==-1 && mode==2 && frame[0]==0xbb0000);
    assert(piton_tick(0)==-1 && z[0].y==15);
    assert(piton_tick(32)==7 && mode==1);
    assert(piton_tick(176)==7 && v.x==-1);
    assert(piton_tick(177)==7 && v.y==1);
    assert(piton_tick(179)==7 && v.x==1);
    assert(piton_tick(27)==-1 && mode==0);
    assert(piton_tick(32)==37 && len==2);
    for (int i=0;i<14;i++) assert(piton_tick(0)==7);
    assert(piton_tick(0)==170 && mode==3 && frame[0]==0xee0000);
    assert(piton_tick(0)==-1 && mode==0 && frame[0]==0xbb);
    piton_tick(32);
    M[17][16]=2;
    assert(piton_tick(0)==170 && mode==3);
    puts("PITON title, pixels, growth, arrows, pause, restart, wall and self collision passed");
}
