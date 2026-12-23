/* Native port of programs/games/invaders/invaders.asm.
 * Copyright (C) hidnplayr 2007-2014. See invaders.asm for the GPL notice. */
extern long native_call(long,long,long,long,long);
extern long load_bounded(const char *,void *,unsigned long);
extern int key_event(void);
extern void present(int,int);
extern __attribute__((visibility("hidden"))) const unsigned sprites[];
extern __attribute__((visibility("hidden"))) const unsigned char defaults[];
typedef struct { int offset,w,h; } Image;
#include "sprites.inc"

enum { W=640,H=480,SHIP_Y=421,STEP=42,SPEED=12,STARS=226 };
enum { MENU,PLAY,GAME_OVER,PAUSE,ABOUT,HIGH_SCORES,NEXT_LEVEL,ENTER_NAME };
enum { ESC=1, BACKSPACE=14, ENTER=28, P=25, UP=72, LEFT=75, RIGHT=77, DOWN=80 };
unsigned frame[W*H];
static int mode,menu,intro,level,score,ship_x,bullet_x,bullet_y,alien_x;
static int enemy_x,enemy_y,enemy_d,enemy_speed;
static unsigned char enemies[20];
static const Image *const enemy_images[]={
    &img_enemy1,&img_enemy2,&img_enemy3,&img_enemy4,&img_enemy5
};

static void paint(Image img,int x,int y,int highlight) {
    const unsigned *src=sprites+img.offset;
    for(int j=0;j<img.h;j++) for(int i=0;i<img.w;i++) {
        unsigned pixel=*src++ & 0xffffff;
        if(pixel==0xffffff || (unsigned)(x+i)>=W || (unsigned)(y+j)>=H) continue;
        // aimgtoimg2 rotates the blue component into the red channel.
        frame[(y+j)*W+x+i]=highlight?((pixel&255)<<16)|(pixel>>8):pixel;
    }
}
static void draw(Image img,int x,int y) { paint(img,x,y,0); }
static void text(int x,int y,const char *s) {
    int left=x;
    for(;*s;s++) {
        int c=*s, offset=0,advance=20;
        Image img;
        if(c==13) { y+=26; x=left; continue; }
        if(c==' ') { x+=20; continue; }
        if(c>='0' && c<='9') { img=img_numbers; img.h=20; c-='0'; }
        else if(c>='a' && c<='z') {
            img=img_smallfont; img.h=12; c-='a'; offset=4;
        } else if(c>='A' && c<='Z') {
            img=img_bigfont; img.h=20; c-='A'; advance=28;
        } else continue;
        img.offset+=c*img.w*img.h;
        draw(img,x,y+offset);
        x+=advance;
    }
}
static void digits(int x,int y,unsigned value,int count) {
    char s[7];
    s[count]=0;
    while(count) { s[--count]='0'+value%10; value/=10; }
    text(x,y,s);
}

static struct Star { int x,y,depth; } stars[STARS];
static unsigned generator=0x45dd4d15;
static unsigned random_generator(unsigned mix) {
    unsigned a=((generator^mix)*214013u)^0xdeadbeef;
    generator=(a<<9)|(a>>23);
    return (generator>>16)&32767;
}
static int star_depth(unsigned v) { return (v&3)?(v&3):1; }
static void init_starfield(void) {
    unsigned a=0;
    for(int i=0;i<STARS;i++) {
        stars[i].depth=star_depth(random_generator(a));
        stars[i].x=(random_generator(stars[i].depth)&(W-1))+1;
        a=stars[i].y=(random_generator(stars[i].x)&(H-1))+1;
    }
}
static void render_starfield(void) {
    for(int i=0;i<W*H;i++) frame[i]=0;
    for(struct Star *s=stars;s<stars+STARS;s++) {
        s->x+=s->depth;
        if(s->x>=W) {
            s->x=1;
            unsigned a=random_generator(s->depth);
            s->y=(generator&(H-1))+1;
            s->depth=star_depth(random_generator(a));
        }
        if(s->y<H) frame[s->y*W+s->x]=(s->depth+1)*63*0x010101;
    }
}

static void render_menu(void) {
    draw(img_logo,50,80);
    paint(img_menu1,30,200,menu==0);
    paint(img_menu2,80,250,menu==1);
    paint(img_menu3,120,300,menu==2);
    paint(img_menu4,150,350,menu==3);
    static const char *const points[]={points_50,points_100,points_150,points_200,
                                       points_250,points_1000};
    if(intro<200) intro++;
    for(int i=0;i<6 && i*30<=intro;i++) {
        int y=180+i*40;
        if(i==5) draw(img_alien,380,y);
        else draw(*enemy_images[i],390,y);
        if(i*30+15<=intro) text(i==5?430:i?450:470,y,points[i]);
    }
}

// The original .dat stores ten padded names followed by ten little-endian
// scores in units of five points. Each byte of the file is rotated left once.
enum { RECORD_BYTES=140 };
static unsigned char records[RECORD_BYTES];
static char player[11];
static int name_pos;
static const char path[]="/INVADERS.DAT";
static int alnum(int c) {
    return (c>='A' && c<='Z') || (c>='a' && c<='z') || (c>='0' && c<='9');
}
static unsigned points_at(int rank) {
    unsigned value=0;
    for(int j=0;j<4;j++) value|=(unsigned)records[100+4*rank+j]<<(8*j);
    return value;
}
static void load_highscores(void) {
    unsigned char disk[RECORD_BYTES];
    const unsigned char *bytes=load_bounded(path,disk,sizeof disk)==sizeof disk?disk:defaults;
    for(int i=0;i<RECORD_BYTES;i++) records[i]=(bytes[i]>>1)|(bytes[i]<<7);
}
static void save_highscores(void) {
    int i;
    for(i=0;i<10 && points_at(i)>=(unsigned)score;i++) {}
    if(i==10) return;
    for(int j=9;j>i;j--) {
        for(int n=0;n<10;n++) records[j*10+n]=records[(j-1)*10+n];
        for(int n=0;n<4;n++) records[100+j*4+n]=records[96+j*4+n];
    }
    for(int n=0;n<10;n++) records[i*10+n]=n<name_pos?player[n]:n==name_pos?13:17;
    for(int n=0;n<4;n++) records[100+i*4+n]=score>>(8*n);
    unsigned char disk[RECORD_BYTES];
    for(int j=0;j<RECORD_BYTES;j++) disk[j]=(records[j]<<1)|(records[j]>>7);
    native_call(11,0,(long)path,(long)disk,sizeof disk);
}
static void render_highscores(void) {
    draw(img_highscore,60,40);
    for(int i=0;i<10;i++) {
        char row[11]={0};
        for(int j=0;j<10 && alnum(records[i*10+j]);j++) row[j]=records[i*10+j];
        text(100,120+i*26,row);
        digits(420,120+i*26,points_at(i)*5,6);
    }
}

static void load_level(void) {
    for(int i=0;i<20;i++) enemies[i]=levels[((level-1)&7)*20+i];
    enemy_x=25;
    enemy_y=50;
    enemy_d=0;
    enemy_speed=1;
    alien_x=bullet_y=0;
    mode=PLAY;
}
static int ex(int i) { return enemy_x+i%5*STEP; }
static int ey(int i) { return enemy_y+i/5*STEP; }
static void render_enemies(void) {
    if(enemy_d&2) {
        enemy_y+=5;
        enemy_speed=enemy_y/32+level;
        enemy_d&=1;
    }
    enemy_x+=enemy_d?-enemy_speed:enemy_speed;
    int alive=0;
    for(int i=0;i<20;i++) if(enemies[i]) {
        int x=ex(i),y=ey(i);
        alive++;
        draw(*enemy_images[enemies[i]-1],x,y);
        if(enemy_d==0 && x>=W-32-enemy_speed) enemy_d=3;
        else if(enemy_d==1 && x<=enemy_speed) enemy_d=2;
        if(y>SHIP_Y-STEP) { mode=GAME_OVER; return; }
    }
    if(!alive) { mode=NEXT_LEVEL; return; }
    // The stock PRNG returns 15 bits, so the spawn threshold must too.
    if( alien_x<5 && random_generator(enemy_y)<32768/50 ) alien_x=W-48;
    if(alien_x>=5) {
        draw(img_alien,alien_x,1);
        alien_x-=5;
    }
}
static void bullet_collision(void) {
    if(bullet_y<=SPEED) { bullet_y=0; return; }
    for(int i=0;i<20;i++) if(enemies[i] && (unsigned)(bullet_x-ex(i))<=32 &&
                                              (unsigned)(bullet_y-ey(i))<=32) {
        score+=enemies[i];
        enemies[i]=0;
        bullet_y=0;
        return;
    }
    if(alien_x>=5 && (unsigned)(bullet_x-alien_x)<=38 && bullet_y<=39) {
        score+=20;
        alien_x=bullet_y=0;
    }
}
static void render_frame(void) {
    render_starfield();
    switch(mode) {
    case MENU: render_menu(); return;
    case ABOUT: text(50,100,msgAbout); return;
    case HIGH_SCORES: render_highscores(); return;
    case ENTER_NAME:
        draw(img_highscore,60,40);
        text(60,200,entername);
        text(250,250,player);
        break;
    case PLAY:
        if(bullet_y>=SPEED) {
            bullet_y-=SPEED;
            draw(img_bullet,bullet_x,bullet_y);
        }
        render_enemies();
        break;
    case NEXT_LEVEL: draw(img_levelup,150,180); break;
    case GAME_OVER: draw(img_gameover,150,180); break;
    }
    if(mode!=ENTER_NAME) draw(img_ship,ship_x,SHIP_Y);
    text(0,H-24,"score ");
    digits(120,H-24,score*5,6);
    text(300,H-24,"level ");
    digits(420,H-24,level,2);
}
static int handle_key(int event) {
    int key=(event>>8)&255,c=event&255;
    if(key&128) return 1;
    if(key==ESC) {
        if(mode==MENU) return 0;
        mode=MENU; intro=0;
        return 1;
    }
    switch(mode) {
    case MENU:
        if(key==UP) menu=(menu+3)%4;
        if(key==DOWN) menu=(menu+1)%4;
        if(key==ENTER) switch(menu) {
        case 0: level=1; score=0; ship_x=304; load_level(); break;
        case 1: mode=ABOUT; break;
        case 2: load_highscores(); mode=HIGH_SCORES; break;
        case 3: return 0;
        }
        break;
    case PLAY:
        if(key==LEFT && ship_x>10) ship_x-=7;
        if(key==RIGHT && ship_x<W-42) ship_x+=7;
        if(key==UP && !bullet_y) { bullet_x=ship_x+11; bullet_y=SHIP_Y; }
        if(key==P) { draw(img_pause,150,180); present(W,H); mode=PAUSE; }
        break;
    case PAUSE: if(key==P) mode=PLAY; break;
    case NEXT_LEVEL: if(key==ENTER) { level++; load_level(); } break;
    case GAME_OVER:
        if(key==ENTER) { name_pos=0; player[0]=0; mode=ENTER_NAME; }
        break;
    case ENTER_NAME:
        if(key==ENTER) { load_highscores(); save_highscores(); mode=HIGH_SCORES; }
        else if(key==BACKSPACE && name_pos) player[--name_pos]=0;
        else if(alnum(c) && name_pos<10) { player[name_pos++]=c; player[name_pos]=0; }
        break;
    }
    return 1;
}
void invaders_main(void) {
    init_starfield();
    for(;;) {
        if(mode!=PAUSE) {
            render_frame();
            present(W,H);
            if(mode==PLAY) bullet_collision();
        }
        long ready=native_call(15,1,mode==PAUSE?-1:1,0,0);
        if(ready<0 || ((ready&1) && !handle_key(key_event()))) return;
    }
}
