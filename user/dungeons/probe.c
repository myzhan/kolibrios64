/* Local host probe. The generator supplies level.h and the original pixels. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "engine.c"
static Byte font[256*9];
const Byte *glyphs(void) {return font;}
long native_call(long n,long a,long b,long c,long d) {abort();}
long k64_image_resize(unsigned long n) {abort();}
int k64_jpeg_preview(int fd,unsigned long n,const void *p,struct k64_jpeg_thumbnail *r,
                     unsigned long keep,unsigned size) {abort();}
long load_bounded(const char *name,void *p,unsigned long n) {abort();}
int decode_kp(Byte *p,unsigned n,const Byte *src,unsigned len) {abort();}
int key_event(void) {abort();}
unsigned clock_ticks(void) {abort();}
void present(int x,int y) {assert(x==WIDTH && y==HEIGHT);}

static void walk(int x,int y) {
    assert(x==px/CELL || y==py/CELL);
    int to_x=x*CELL+CELL/2,to_y=y*CELL+CELL/2;
    while(px!=to_x || py!=to_y) {
        int dx=to_x-px,dy=to_y-py;
        if(dx>64) dx=64;
        if(dx< -64) dx=-64;
        if(dy>64) dy=64;
        if(dy< -64) dy=-64;
        int a=px,b=py;
        move(dx,dy);
        assert(a+dx==px && b+dy==py);
    }
    if(!status) render();
}
int main(void) {
    frame=calloc(CLIP,sizeof *frame);
    assert(frame);
    assert(fread(font,1,sizeof font,stdin)==sizeof font);
    for(int i=0;i<LevelLoading;i++) {
        int count=textures[i].pixels;
        images[i]=malloc(4*count);
        assert(fread(images[i],4,count,stdin)==count);
    }
    reset();
    for(angle=0;angle<400;angle+=5) {
        rotate_camera();
        render();
    }
    angle=100;
    rotate_camera();
    render();
    assert(frame[296*WIDTH+480]==0);
    int chars=0;
    for(int y=622;y<682;y++) for(int x=165;x<495;x++) chars+=frame[y*WIDTH+x]==0xe4e2ad;
    assert(chars>500);
    walk(8,7);
    action(-1);
    assert(message==action_message_door1_closed);
    for(int i=0;i<10;i++) move(0,64);
    assert(py==8*CELL-RADIUS-1);
    walk(8,5); walk(10,5); action(-1);
    assert(message==action_message_door1_opens);
    walk(8,5); walk(8,11); action(-1);
    assert(message==action_message_3levers);
    walk(10,11); action(-1);
    assert(message==action_message_door2_opens);
    walk(10,10); walk(14,10); walk(14,2); walk(13,2);
    assert(touched && inventory[0]==Coin && inventory[3]==Sun3);
    walk(13,3); walk(18,3); walk(18,6); walk(16,6);
    action(2); assert(columns==0 && inventory[2]==Sun2);
    action(1); assert(columns==1);
    walk(19,6); walk(19,7); action(2); assert(columns==3);
    walk(22,7); walk(22,6); action(3); assert(columns==7);
    walk(21,6); walk(21,12); walk(13,12); walk(13,14);
    assert(message==action_message_ogre);
    action(-1); assert(status==Death);
    status=0;
    action(0); assert(paid && !inventory[0]);
    walk(13,16); walk(12,16); walk(12,20); walk(19,20);
    assert(status==End);
    for(int i=0;i<LevelLoading;i++) free(images[i]);
    free(frame);
    puts("PASS AKODE camera, collisions, lever puzzle, chest, pillars, ogre and portal");
}
