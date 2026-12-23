/* Exercise game states without relying on the host keyboard repeat rate. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../../user/invaders/invaders.c"

const unsigned sprites[480*1024/4];
const unsigned char defaults[RECORD_BYTES];
static unsigned char saved[RECORD_BYTES];
static int writes;

long native_call(long id,long op,long name,long data,long size) {
    assert(id==11 && op==0 && !strcmp((const char *)name,"/INVADERS.DAT"));
    assert(size==sizeof saved);
    memcpy(saved,(const void *)data,sizeof saved);
    writes++;
    return 0;
}
long load_bounded(const char *file,void *dest,unsigned long size) {
    assert(!strcmp(file,"/INVADERS.DAT") && size==sizeof saved);
    if (!writes) return -1;
    memcpy(dest,saved,size);
    return size;
}
int key_event(void) { return 0; }
void present(int w,int h) { assert(w==W && h==H); }

int main(void) {
    handle_key(ENTER<<8);
    for(int round=1;round<=9;round++) {
        assert(mode==PLAY && level==round);
        assert(!memcmp(enemies,levels+20*((round-1)%8),20));
        for(int i=0;i<20;i++) if(enemies[i]) {
            int expected=score+enemies[i];
            bullet_x=ex(i);
            bullet_y=ey(i);
            bullet_collision();
            assert(!enemies[i] && !bullet_y && score==expected);
        }
        render_enemies();
        assert(mode==NEXT_LEVEL);
        handle_key(ENTER<<8);
    }
    enemy_y=SHIP_Y;
    render_enemies();
    assert(mode==GAME_OVER);
    score=257;
    handle_key(ENTER<<8);
    assert(mode==ENTER_NAME);
    handle_key('X');
    handle_key(BACKSPACE<<8);
    for(const char *s="K64AndMoreZ";*s;s++) handle_key(*s);
    handle_key(ENTER<<8);
    assert(mode==HIGH_SCORES && writes==1);
    assert(saved[0]==('K'<<1) && saved[100]==2 && saved[101]==2);
    memset(records,0,sizeof records);
    load_highscores();
    assert(points_at(0)==257 && !memcmp(records,"K64AndMore",10));
    score=258;
    name_pos=1;
    save_highscores();
    assert(saved[1]==26 && saved[2]==34);
    load_highscores();
    assert(points_at(1)==257 && !memcmp(records+10,"K64AndMore",10));
    score=0;
    save_highscores();
    assert(writes==2);
    puts("PASS Invaders eight formations, transitions, hit scores and leaderboard format");
}
