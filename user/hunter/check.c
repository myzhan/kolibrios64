#include <assert.h>
#include <stdio.h>
#include "hunter.c"

long native_call(long a,long b,long c,long d,long e) {return -1;}
unsigned long clock_ticks(void) {return 0;}
unsigned long pointer_sample(void) {return 0;}
int key_event(void) {return 0;}
void present(int w,int h) {assert(w==640 && h==400);}

int main(void) {
    mx=150; my=60;
    assert(fire() && state==PLAY && lives==3);
    for(int i=0;i<16;i++) slots[i]=-1;
    targets[1]=(Target){IMG_net,100,30,4,42};
    slots[0]=slots[1]=1;
    mx=105; my=33;
    assert(fire() && shots==1 && points==42 && slots[0]<0);
    update();
    assert(targets[1].x==104 && fire() && points==84);
    for(int i=0;i<19;i++) update();
    int n=0;
    for(int i=0;i<16;i++) n+=slots[i]>=0;
    assert(n);
    ticks=2995;
    targets[1].speed=-14;
    update();
    assert(targets[1].speed==-15);
    state=PAUSE;
    update();
    assert(fire() && shots==2 && ticks==3000);
    state=PLAY;
    mx=319; my=199;
    for(int i=1;i<=15;i++) {
        assert(fire() && lives==3-i/5 && misses==i%5);
        draw();
    }
    assert(state==OVER && shots==17);
    for(int i=0;i<53;i++) update();
    assert(state==MENU);
    mx=100; my=125;
    assert(!fire());
    puts("PASS Hunter hits, layered targets, wave, speed, pause, lives and menu");
}
