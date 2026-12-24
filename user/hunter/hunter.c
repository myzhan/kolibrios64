// Hunter 1.2 by Trans (2005), adapted from hunter.asm, picture.inc and object.inc.
#include "sprites.h"
typedef unsigned U;
typedef unsigned char Byte;
extern const Byte sprites[];
extern long native_call(long,long,long,long,long);
extern unsigned long clock_ticks(void),pointer_sample(void);
extern int key_event(void);
extern void present(int,int);

enum { MENU, PLAY, PAUSE, OVER };
typedef struct { int image,x,y,speed,cost; } Target;
static Target targets[16];
static int slots[16],holes[5][2];
static U canvas[200][320];
U frame[400][640];
static U seed,shots,points,ticks;
static int state,lives,misses,mx,my,flash,ending;

static U roll(void) {
    seed=seed*1664525+1013904223;
    return seed>>24;
}
static void wave(void) {
    static const int images[]={IMG_glass,IMG_net,IMG_glaz,IMG_plane00,
                               IMG_heart02,IMG_plane01,IMG_net,IMG_glaz};
    for(int i=0;i<16;i++) {
        Target *t=&targets[i];
        t->image=images[roll()%8];
        t->speed=1+roll()%7;
        if(roll()&1) t->speed=-t->speed;
        t->x=t->speed>0?0:319;
        t->y=11+roll()%109;
        t->cost=1+roll()%255;
        slots[i]=-1;
    }
    // The original lists can refer to a single moving target multiple times.
    int count=0;
    for(int base=0;base<16;base+=8) {
        int n=roll()%8;
        for(int i=0;i<n;i++) {
            int id=roll()%8;
            if(id) { slots[base+i]=base+id; count++; }
        }
    }
    if(!count) slots[0]=1;
}
static void update(void) {
    if(state==OVER) {
        if(++ending>=53) state=MENU;
        return;
    }
    if(state!=PLAY) return;
    ticks+=5;
    if(flash) flash--;
    if(ticks%3000==0) {
        for(int i=0;i<16;i++) {
            int v=targets[i].speed;
            if(v>-15 && v<15) targets[i].speed+=v<0?-1:1;
        }
    }
    int active=0;
    for(int i=0;i<16;i++) if(slots[i]>=0) {
        Target *t=&targets[slots[i]];
        t->x+=t->speed;
        if(t->x<0) t->x=319;
        if(t->x>=320) t->x=0;
        active++;
    }
    if(!active && ticks%100==0) wave();
}
static int fire(void) {
    if(state==MENU) {
        if(mx>=86 && mx<=234 && my>=120 && my<=160) return 0;
        if(mx>=60 && mx<=260 && my>=50 && my<=90) {
            state=PLAY;
            lives=3;
            misses=shots=points=ticks=flash=0;
            wave();
        }
    } else if(state==PLAY) {
        shots++;
        flash=2;
        for(int i=0;i<16;i++) if(slots[i]>=0) {
            Target *t=&targets[slots[i]];
            const Byte *p=sprites+t->image;
            int scale=i<8?1:2;
            if(mx>=t->x && mx<=t->x+p[0]/scale && my>=t->y && my<=t->y+p[2]/scale) {
                points+=t->cost;
                slots[i]=-1;
                return 1;
            }
        }
        holes[misses][0]=mx;
        holes[misses++][1]=my;
        if(misses==5) {
            misses=0;
            if(!--lives) {state=OVER; ending=0;}
        }
    }
    return 1;
}
static void picture(int img,int x,int y,int scale) {
    const Byte *p=sprites+img;
    int w=p[0],h=p[2];
    for(int j=0;j<h/scale && y+j<200;j++) {
        const Byte *q=p+4+j*w*scale*3;
        for(int i=0;i<w/scale && x+i<320;i++,q+=3*scale) {
            U rgb=q[0]|q[1]<<8|q[2]<<16;
            if(rgb!=0xffffff) canvas[y+j][x+i]=rgb;
        }
    }
}
static void number(U n,int x,int y) {
    U divisor=1;
    while(n/divisor>=10) divisor*=10;
    for(;divisor;divisor/=10,x+=8)
        picture(IMG_num0+(IMG_num1-IMG_num0)*(n/divisor%10),x,y,1);
}
static void draw(void) {
    for(int y=0;y<200;y++) {
        U color=state==MENU?0:y<100?0xffffff-(y/2)*0x10100:0xc000+(y-100)*0x10001;
        for(int x=0;x<320;x++) canvas[y][x]=color;
    }
    if(state==MENU) {
        picture(IMG_start,60,50,1);
        picture(IMG_exit,86,120,1);
    } else {
        picture(IMG_oblako,0,0,1);
        picture(IMG_oblako,190,23,2);
        picture(IMG_sun,256,0,1);
        picture(IMG_rock,47,83,2);
        picture(IMG_rock,0,70,1);
        for(int i=15;i>=0;i--) if(slots[i]>=0) {
            Target *t=&targets[slots[i]];
            picture(t->image,t->x,t->y,i<8?1:2);
        }
        picture(IMG_kust02,256,127,1);
        picture(IMG_kust01,0,127,1);
        picture(IMG_time,5,180,1);
        picture(IMG_shots,200,180,1);
        picture(IMG_lives,5,5,1);
        for(int i=0;i<lives;i++) picture(IMG_heart,56+16*i,3,1);
        for(int i=0;i<misses;i++) {
            int x=holes[i][0],y=holes[i][1];
            picture(IMG_hole,x<8?0:x-8,y<8?0:y-8,2);
        }
        if(mx<=110) {
            picture(IMG_gun02,120,151,1);
            if(flash) picture(IMG_fire02,108,131,1);
        } else if(mx>210) {
            picture(IMG_gun01,140,151,1);
            if(flash) picture(IMG_fire01,167,128,1);
        } else {
            picture(IMG_gun00,140,144,1);
            if(flash) picture(IMG_fire00,135,124,1);
        }
        picture(IMG_score,120,5,1);
        number(shots,260,180);
        number(points,175,3);
        number(ticks/100,60,180);
    }
    picture(IMG_mushka,mx<16?0:mx-16,my<16?0:my-16,1);
    if(state==PAUSE) picture(IMG_pause,90,80,1);
    if(state==OVER) picture(IMG_gameover,42,ending<10?ending*75/10:75,1);
    for(int y=0;y<200;y++) for(int x=0;x<320;x++) {
        U c=canvas[y][x];
        frame[y*2][x*2]=frame[y*2][x*2+1]=c;
        frame[y*2+1][x*2]=frame[y*2+1][x*2+1]=c;
    }
    present(640,400);
}
int hunter_main(void) {
    if(native_call(13,31,640|(400<<16),100|(100<<16),0)<0) return 1;
    native_call(13,72,1,0,0);
    native_call(13,35,(long)"HUNTER 1.2  Trans, 2005",23,0);
    mx=144; my=84;
    unsigned long last=clock_ticks();
    seed=last;
    for(;;) {
        draw();
        long event=native_call(15,1|2|16|2048|(1<<26),state==MENU || state==PAUSE?-1:5,0,0);
        unsigned long now=clock_ticks();
        if(event<0 || (event&16)) return 0;
        if(state==PLAY || state==OVER) {
            if(now-last>100) last=now-100;
            while(now-last>=5) {update(); last+=5;}
        } else last=now;
        if(event&1) {
            int k=key_event();
            if(!(k&0x8000)) {
                if((k>>8)==1) return 0;
                if((k&255)==' ' && (state==PLAY || state==PAUSE)) state=state==PLAY?PAUSE:PLAY;
            }
        }
        if(event&(2|(1<<26))) {
            unsigned long p=pointer_sample();
            unsigned x=p&65535,y=(p>>16)&65535;
            if(x<640 && y<400 && state!=PAUSE && state!=OVER) {
                mx=x/2; my=y/2;
                if((p>>32)&256 && !fire()) return 0;
            }
        }
    }
}
