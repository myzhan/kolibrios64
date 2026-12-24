#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "console15.c"

static unsigned seed;
static unsigned char keys[16];
static unsigned cursor;
static char output[512];
static unsigned used;

unsigned system_seed(void) { return seed; }
long read_key(unsigned char *c)
{
    if (!keys[cursor]) return 0;
    *c=keys[cursor++];
    return 1;
}
long console_out(const char *p,unsigned long n)
{
    // Force partial writes, including one in the middle of each row.
    if (n>7) n=7;
    assert(used+n < sizeof output);
    memcpy(output+used,p,n);
    used+=n;
    output[used]=0;
    return n;
}

static void check_board(void)
{
    unsigned mask=0, inversions=0;
    for (int i=0; i<16; ++i) {
        unsigned v=field[i%4][i/4];
        assert(v<16);
        mask |= 1u<<v;
        if (!v) continue;
        for (int j=0;j<i;j++) inversions += field[j%4][j/4] > v;
    }
    assert(mask==65535 && field[emptyCell_x][emptyCell_y]==0);
    assert((inversions+4-emptyCell_y)%2==1);
}

int main(void)
{
    for (seed=0; seed<10000; ++seed) {
        init();
        check_board();
        assert(!notEndYet());
    }
    for (int i=0; i<16; i++) field[i%4][i/4]=(i+1)%16;
    emptyCell_x=3;
    emptyCell_y=3;
    assert(printField());
    assert(!strcmp(output,"  1  2  3  4\n\n  5  6  7  8\n\n  9 10 11 12\n\n 13 14 15  _\n\n\n\n"));
    memcpy(keys,(unsigned char[]){'a',2,16,14,6,2,16,27},8);
    used=0;
    assert(move() && !notEndYet() && field[3][3]==12);
    assert(!strcmp(output,"Arrows to move left, up, right or down, or 'Esc' to exit: \n\n"
                          "Not valid move.\n\nNot valid move.\n\n"));
    assert(move() && field[3][2]==11);
    assert(move() && field[2][2]==11);
    assert(move() && notEndYet());
    assert(!move());
    check_board();
    puts("PASS Console15 10000 solvable deals, board layout, partial writes, edge moves, victory and Esc");
}
