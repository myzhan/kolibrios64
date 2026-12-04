#include "rules.h"

extern long native_call(long,long,long,long,long);
extern int key_event(void), click_event(void);
extern void present(int,int);
extern const unsigned char *glyphs(void);
enum { WIDTH = 347, HEIGHT = 441, TILE = 34, PITCH = 37 };
static unsigned *const pixels = (unsigned *)0x100600000UL;
static Lines game;
static const unsigned colors[] = {
    0xb8c2d3, 0x804000, 0xff0000, 0xffff00, 0x008000,
    0x00ffff, 0x0000ff, 0x800080
};
static void box(int x, int y, int w, int h, unsigned color) {
    for (int j = 0; j < h; ++j)
        for (int i = 0; i < w; ++i) pixels[(y+j)*WIDTH+x+i] = color;
}
static void draw_text(int x, int y, const char *s, unsigned color) {
    const unsigned char *font = glyphs();
    for (; *s; ++s, x += 8) {
        const unsigned char *rows = font + (unsigned char)*s * 16;
        for (int j = 0; j < 16; ++j)
            for (int i = 0; i < 8; ++i)
                if (rows[j] & (128 >> i)) pixels[(y+j)*WIDTH+x+i] = color;
    }
}
static void counter(int x, unsigned value) {
    char digits[12];
    digits[11] = 0;
    for (int i = 10; i >= 0; --i) {
        digits[i] = '0' + value % 10;
        value /= 10;
    }
    box(x,20,100,20,0);
    draw_text(x+7,24,digits,0xffffff);
}
static void draw_board(void) {
    box(0,0,WIDTH,HEIGHT,0xd0d6c9);
    draw_text(12,5,"Score",0);
    draw_text(234,5,"Record",0);
    counter(8,game.score);
    counter(230,game.record);
    for (int i = 0; i < 3; ++i) {
        int x = 115 + i * PITCH;
        box(x,7,TILE,TILE,colors[0]);
        box(x+8,15,19,19,colors[game.preview[i]]);
    }
    for (int i = 0; i < CELLS; ++i) {
        int x = 3 + i / SIDE * PITCH, y = 49 + i % SIDE * PITCH;
        box(x,y,TILE,TILE,i == game.selected ? 0 : colors[0]);
        if (i != game.selected) {
            box(x,y,TILE,1,0xe6ebf3);
            box(x,y,1,TILE,0xe6ebf3);
            box(x,y+TILE-1,TILE,1,0x747e8f);
            box(x+TILE-1,y,1,TILE,0x747e8f);
        }
        if (game.board[i]) box(x+8,y+8,19,19,colors[game.board[i]]);
    }
    draw_text(20,400,"F2 - new game",0);
    present(WIDTH,HEIGHT);
}
static unsigned bcd(unsigned value) { return (value / 10) * 16 + value % 10; }
void lines_main(void) {
    static const char caption[] = "Color lines v 0.3";
    native_call(13,35,(long)caption,sizeof(caption)-1,0);
    native_call(13,31,WIDTH | (HEIGHT << 16),100 | (100 << 16),0);
    unsigned now = native_call(13,3,0,0,0);
    /* Stock syscall 3 returns hours in AL, minutes in AH, seconds in byte 2. */
    game.seed = (bcd((now >> 16) & 255) << 16) |
                (bcd((now >> 8) & 255) << 24) | bcd(now & 255);
    game.record = 25;
    new_board(&game);
    draw_board();
    for (;;) {
        long ev = native_call(15,3,-1,0,0);
        if (ev & 1) {
            int key = key_event();
            if ((key >> 8) == 1) return;
            if ((key >> 8) == 60) { new_board(&game); draw_board(); }
        }
        if (ev & 2) {
            int p = click_event();
            if (p < 0) continue;
            int x = (p & 65535) - 3, y = (p >> 16) - 49;
            if (x < 0 || y < 0 || x >= SIDE*PITCH || y >= SIDE*PITCH ||
                x % PITCH >= TILE || y % PITCH >= TILE) continue;
            play_cell(&game,cell_at(x/PITCH,y/PITCH));
            draw_board();
        }
    }
}
