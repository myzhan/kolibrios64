/* Dungeons of Augastes and AKODE by Anton_K and AnakreonMW.
 * Native x86-64 adaptation, GPL-2.0-or-later. See Licenses.txt for artwork.
 * Coordinates are in original 512-unit cells, with y increasing south.
 */
#include "../common/raster-image.h"
typedef unsigned char Byte;
typedef unsigned Pixel;
struct Texture { unsigned offset,bytes,pixels,jpeg; };
struct Object { int texture,x,y,lit; };
#include "level.h"

extern long native_call(long,long,long,long,long);
extern long load_bounded(const char *,void *,unsigned long);
extern int decode_kp(Byte *,unsigned,const Byte *,unsigned);
extern int key_event(void);
extern unsigned clock_ticks(void);
extern void present(int,int);
extern const Byte *glyphs(void);
extern void *memcpy(void *,const void *,unsigned long);
extern void *memset(void *,int,unsigned long);

enum { WIDTH=960, HEIGHT=712, VIEW=592, CELL=512, RADIUS=128, FOG=5*CELL,
       MAGIC=0xff00ff, CLIP=960*720 };
Pixel *frame;
static Byte *archive;
static Pixel *images[N_IMAGES];
static const char *message;
static int status, px, py, angle, inventory[10], levers, columns, touched, paid;
static char cells[MAP_W*MAP_H];
static int depth[WIDTH];
static float direction_x,direction_y;

static int image(int id, Pixel *out, unsigned keep) {
    const struct Texture *t=&textures[id];
    Byte *data=archive+t->offset;
    if(!t->jpeg) return decode_kp((Byte *)out,4*t->pixels,data,t->bytes);
    struct k64_jpeg_thumbnail pic;
    if(k64_jpeg_preview(-1,t->bytes,data,&pic,keep,t->pixels) ||
       pic.image.width!=CELL || pic.image.height!=CELL) return 0;
    memcpy(out,pic.image.pixels,4*t->pixels);
    return k64_image_resize(keep)>0;
}
static int load(void) {
    // The splash, death and ending screens can all share the output buffer.
    unsigned keep=4*CLIP;
    for(int i=0;i<LevelLoading;i++) keep+=4*textures[i].pixels;
    keep+=ARCHIVE_BYTES;
    long base=k64_image_resize(keep);
    if(base<=0) return 0;
    frame=(Pixel *)base;
    Pixel *out=frame+CLIP;
    for(int i=0;i<LevelLoading;i++) {
        images[i]=out;
        out+=textures[i].pixels;
    }
    archive=(Byte *)out;
    if(load_bounded("/KOLIBRIOS/GAMES/DUNGEONS/WORLD.DAT",archive,ARCHIVE_BYTES)!=ARCHIVE_BYTES ||
       !image(LevelLoading,frame,keep)) return 0;
    present(WIDTH,HEIGHT);
    for(int i=0;i<LevelLoading;i++) if(!image(i,images[i],keep)) return 0;
    return 1;
}

static void reset(void) {
    memcpy(cells,grid,sizeof cells);
    memset(inventory,0,sizeof inventory);
    px=START_X*CELL+CELL/2;
    py=START_Y*CELL+CELL/2;
    angle=100; // 100 ticks per quarter turn
    status=levers=columns=touched=paid=0;
    message=init_message;
}

#define AT(x,y) ((y)*MAP_W+(x))
static void enter_cell(int cell) {
    message=0;
    if(cell==AT(13,2) && !touched) {
        touched=1;
        inventory[0]=Coin;
        inventory[1]=Sun1;
        inventory[2]=Sun2;
        inventory[3]=Sun3;
        message=action_message_chest;
    }
    if(cell==AT(13,14) && !paid) message=action_message_ogre;
    if(cells[cell]=='P') status=End;
}

// Level 1 receives actions at the player's current cell, irrespective of facing.
static void action(int slot) {
    int item=slot<0?0:inventory[slot];
    if(slot>=0 && !item) return;
    int x=px/CELL,y=py/CELL,pos=AT(x,y);
    message=0;
    if(cells[pos]=='c') {
        int n=(x-16)/3;
        if(!item) message=columns_message_description;
        if(item==Sun1+n) {
            inventory[slot]=0;
            columns|=1<<n;
            message=columns_message_activated;
            if(columns==7) cells[AT(21,11)]='_';
        }
    } else if(cells[pos]=='o') {
        if(!item) status=Death;
        if(item==Coin) {
            inventory[slot]=0;
            paid=1;
            cells[AT(13,15)]='_';
            message=ogre_message_ogre;
        }
    } else if(!item) {
        if(pos==AT(8,7) && cells[AT(8,8)]=='%') message=action_message_door1_closed;
        if(pos==AT(21,10) && cells[AT(21,11)]=='%') message=action_message_door3_closed;
        if(pos==AT(11,10) && cells[AT(12,10)]=='I') message=action_message_door2_closed;
        if(pos==AT(10,5) && cells[AT(8,8)]=='%') {
            cells[AT(8,8)]='_';
            message=action_message_door1_opens;
        }
        if(y==11 && x>=8 && x<=10) {
            levers^=1<<(x-8);
            message=action_message_3levers;
            if(levers==5) {
                cells[AT(12,10)]='_';
                message=action_message_door2_opens;
            }
        }
    }
}

static int blocked(int x,int y) {
    char c=cells[AT(x/CELL,y/CELL)];
    return c!='_' && c!='.' && c!='P' && c!='c' && c!='o';
}
static int fits(int x,int y) {
    return !blocked(x-RADIUS,y-RADIUS) && !blocked(x+RADIUS,y-RADIUS) &&
           !blocked(x-RADIUS,y+RADIUS) && !blocked(x+RADIUS,y+RADIUS);
}
static void move(int dx,int dy) {
    int old=AT(px/CELL,py/CELL);
    // AKODE keeps a quarter-block clearance. Resolve axes independently
    // to slide along walls and stop flush against a blocked corner.
    if(fits(px+dx,py)) px+=dx;
    else px=px/CELL*CELL+(dx>0?CELL-RADIUS-1:RADIUS);
    if(fits(px,py+dy)) py+=dy;
    else py=py/CELL*CELL+(dy>0?CELL-RADIUS-1:RADIUS);
    int now=AT(px/CELL,py/CELL);
    if(now!=old) enter_cell(now);
}
static void rotate_camera(void) {
    // Reduce to [0,pi/2] before evaluating the two direction cosines.
    float t=(angle%100)*0.015707963267949f;
    float q=t*t;
    float s=t*(1+q*(-1/6.f+q*(1/120.f+q*(-1/5040.f+q*(1/362880.f-q/39916800.f)))));
    float c=1+q*(-1/2.f+q*(1/24.f+q*(-1/720.f+q*(1/40320.f-q/3628800.f))));
    direction_x=angle<100?c:angle<200?-s:angle<300?-c:s;
    direction_y=angle<100?s:angle<200?c:angle<300?-s:-c;
}
static int brightness(int distance) {
    return distance>=FOG?0:256-distance/10;
}
static Pixel shade(Pixel p,int k) {
    return (((p&0xff00ff)*k>>8)&0xff00ff)|(((p&0xff00)*k>>8)&0xff00);
}
// 60 degree field of view, 960 pixels wide. Perspective depths and screen
// heights are measured perpendicular to the camera, not along each ray.
#define FOCAL 831.384388f
static void planes(void) {
    memset(frame,0,WIDTH*VIEW*4);
    for(int row=0;row<VIEW/2;row++) {
        float distance=(CELL/2*FOCAL)/(row+.5f);
        int k=brightness((int)distance);
        if(!k) continue;
        float step=distance/FOCAL;
        int du=(int)(-direction_y*step*65536);
        int dv=(int)(direction_x*step*65536);
        int u=(int)((px+distance*direction_x)*65536)-du*(WIDTH/2);
        int v=(int)((py+distance*direction_y)*65536)-dv*(WIDTH/2);
        Pixel *floor=frame+WIDTH*(VIEW/2+row), *ceiling=frame+WIDTH*(VIEW/2-1-row);
        for(int x=0;x<WIDTH;x++,u+=du,v+=dv) {
            unsigned a=(unsigned)u>>16,b=(unsigned)v>>16;
            if(a>=MAP_W*CELL || b>=MAP_H*CELL) continue;
            int i=(b&511)*CELL+(a&511);
            char c=cells[AT(a/CELL,b/CELL)];
            Pixel p=shade(images[c=='.'||c=='P'?RedStone1:YellowStone1][i],k);
            floor[x]=c=='P'?shade(images[PortalFloor][i],k):p;
            ceiling[x]=p;
        }
    }
}
static void walls(void) {
    for(int col=0;col<WIDTH;col++) {
        float slope=(col+.5f-WIDTH/2)/FOCAL;
        float rx=direction_x-slope*direction_y, ry=direction_y+slope*direction_x;
        int sx=rx<0?-1:1, sy=ry<0?-1:1, x=px/CELL,y=py/CELL;
        float ax=rx==0?1e9f:sx/rx,ay=ry==0?1e9f:sy/ry;
        float tx=(sx<0?px%CELL:CELL-px%CELL)*ax;
        float ty=(sy<0?py%CELL:CELL-py%CELL)*ay;
        float d;
        int side;
        char c;
        // Step to the nearer of the two grid lines. The border is solid.
        do {
            side=tx<ty;
            if(side) { x+=sx; d=tx; tx+=ax*CELL; }
            else { y+=sy; d=ty; ty+=ay*CELL; }
            c=cells[AT(x,y)];
        } while(c=='_' || c=='.' || c=='P' || c=='c' || c=='o' || c=='0');
        depth[col]=(int)d;
        int h=(int)(FOCAL*(CELL/2)/d+.5f);
        int top=h>VIEW/2?0:VIEW/2-h, bottom=VIEW-top;
        int k=brightness((int)(d*__builtin_sqrtf(1+slope*slope)));
        int u=(int)(side?py+d*ry:px+d*rx)&511;
        if(side?sx<0:sy>0) u=511-u;
        int bg=c=='w'?GreenStone2:c=='I'?IronDoor:GreenStone1, fg=-1;
        if(c=='%') fg=CrazyWoodDoor;
        if(!side) {
            if(c=='L') fg=(sy<0 && cells[AT(8,8)]=='%')?RedLeverUp:RedLeverDown;
            if(c=='q'||c=='v'||c=='e') {
                int down=(levers>>(x-8))&1;
                fg=(down^(sy<0))?RedLeverDown:RedLeverUp;
            }
        }
        int stride=(int)(65536*d/FOCAL);
        int offset=(CELL/2<<16)+(top-VIEW/2)*stride+stride/2;
        for(int j=top;j<bottom;j++,offset+=stride) {
            int index=((offset>>16)&511)*CELL+u;
            Pixel p=fg<0?MAGIC:images[fg][index];
            if(p==MAGIC) p=images[bg][index];
            frame[j*WIDTH+col]=shade(p,k);
        }
    }
}
static void objects_view(void) {
    struct Sprite { int id,lit; float z,offset; } sprites[sizeof objects/sizeof *objects];
    int count=0;
    for(unsigned i=0;i<sizeof objects/sizeof *objects;i++) {
        struct Object o=objects[i];
        if((o.texture==Chest && touched) || (o.texture==Ogre && paid)) continue;
        if(o.texture>=Column1 && o.texture<=Column3 && (columns&(1<<(o.texture-Column1)))) {
            o.texture=Column4;
            o.lit=1;
        }
        int dx=o.x*CELL+CELL/2-px, dy=o.y*CELL+CELL/2-py;
        float z=dx*direction_x+dy*direction_y;
        if(z<1) continue;
        int j=count++;
        while(j && sprites[j-1].z<z) {
            sprites[j]=sprites[j-1];
            j--;
        }
        sprites[j]=(struct Sprite){o.texture,o.lit,z,dy*direction_x-dx*direction_y};
    }
    for(int i=0;i<count;i++) {
        struct Sprite sp=sprites[i];
        int k=sp.lit?256:brightness((int)__builtin_sqrtf(sp.z*sp.z+sp.offset*sp.offset));
        int size=(int)(FOCAL*CELL/sp.z), left=(int)(WIDTH/2+sp.offset*FOCAL/sp.z)-size/2;
        int top=VIEW/2-size/2;
        int high=top+size>VIEW?VIEW:top+size;
        int right=left+size>WIDTH?WIDTH:left+size;
        for(int x=left<0?0:left;x<right;x++) {
            if(sp.z>=depth[x]) continue;
            int u=(x-left)*CELL/size;
            for(int y=top<0?0:top;y<high;y++) {
                int v=(y-top)*CELL/size;
                Pixel p=images[sp.id][v*CELL+u];
                if(p!=MAGIC) frame[y*WIDTH+x]=shade(p,k);
            }
        }
    }
}
static void hud(void) {
    Pixel *panel=frame+WIDTH*VIEW;
    memcpy(panel,images[Panel],WIDTH*120*4);
    for(int i=0;i<10;i++) if(inventory[i]) {
        Pixel *icon=images[inventory[i]];
        int offset=570+(i%5)*50+(15+i/5*50)*WIDTH;
        for(int y=0;y<40;y++) for(int x=0;x<40;x++) {
            Pixel p=icon[y*40+x];
            if(p!=MAGIC) panel[offset+y*WIDTH+x]=p;
        }
    }
    if(message) {
        const Byte *font=glyphs();
        int left=165, top=30;
        for(const Byte *s=(const Byte *)message;*s;s++) {
            if(*s=='\n') { left=165; top+=10; continue; }
            for(int y=0;y<9;y++) for(int x=0;x<6;x++)
                if(font[*s*9+y]&(1<<x)) panel[(top+y)*WIDTH+left+x]=0xe4e2ad;
            left+=6;
        }
    }
}
static void render(void) {
    if(status) image(status,frame,0);
    else { planes(); walls(); objects_view(); hud(); }
    present(WIDTH,HEIGHT);
}

void dungeons_main(void) {
    if(!load()) return;
    reset();
    rotate_camera();
    render();
    Byte keys[128]={0};
    unsigned then=clock_ticks();
    int moving=0;
    for(;;) {
        long events=native_call(15,1|(1<<25),moving?4:-1,0,0);
        if(events<0) return;
        if(events&(1<<25)) {
            memset(keys,0,sizeof keys);
            moving=0;
        }
        int dirty=0;
        if(events&1) {
            unsigned scan=(key_event()>>8)&255, key=scan&127;
            int press=!(scan&128);
            if(press && key==1) return;
            if(status) continue;
            if(press && !keys[key] && (key==57 || (key>=2 && key<=11))) {
                if(keys[42] || keys[54]) message=0;
                else action(key==57?-1:key-2);
                dirty=1;
            }
            keys[key]=press;
        }
        int walk=(keys[72]||keys[17])-(keys[80]||keys[31]);
        int turn=(keys[77]||keys[32])-(keys[75]||keys[30]);
        unsigned now=clock_ticks(), ticks=moving?now-then:4;
        if(!moving || ticks>=4) then=now;
        moving=!status && (walk || turn);
        if(moving && ticks>=4) {
            if(ticks>100) ticks=100;
            angle=(angle+400+turn*(int)ticks)%400;
            rotate_camera();
            int step=ticks*640/100;
            if(step>126) step=126;
            if(walk) move((int)(walk*step*direction_x),(int)(walk*step*direction_y));
            dirty=1;
        }
        if(dirty) render();
    }
}
