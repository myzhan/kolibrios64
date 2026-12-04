#include <assert.h>
#include <string.h>
#include "../../user/lines/rules.h"

int main(void) {
    /* Four complete, intersecting lines extend through the board edges. */
    Lines g = {.selected = -1, .record = 25};
    for (int x = 0; x < SIDE; ++x)
        for (int y = 0; y < SIDE; ++y)
            if (x == 4 || y == 4 || x == y || x+y == 8) {
                g.board[cell_at(x,y)] = 7;
                ++g.occupied;
            }
    assert(clear_lines(&g,40) == 33 && !g.occupied && g.score == 33);

    /* A diagonal gap cannot be traversed. An illegal move keeps the selection. */
    g.board[0]=1; g.board[1]=2; g.board[9]=3; g.occupied=3;
    play_cell(&g,0);
    play_cell(&g,10);
    assert(g.selected == 0 && g.board[0] == 1 && !g.board[10] && g.occupied == 3);

    /* Moving onto a line consumes no preview entries or RNG values. */
    memset(&g,0,sizeof g);
    for (int x = 0; x < 4; ++x) g.board[cell_at(x,4)] = 3;
    g.selected=cell_at(4,5); g.board[g.selected]=3; g.occupied=5;
    g.preview[0]=2; g.preview[1]=5; g.preview[2]=6;
    play_cell(&g,40);
    assert(g.occupied == 0 && g.score == 5 && !g.seed && g.selected == -1);

    /* A preview piece clears its own line and the following two still spawn. */
    for (int i = 0; i < CELLS; ++i) g.board[i] = 1 + (i / SIDE + 2*(i % SIDE)) % 6;
    for (int x = 0; x < 4; ++x) g.board[cell_at(x,0)] = 7;
    g.occupied = 80;
    g.selected = cell_at(4,0);
    g.board[g.selected] = 2;
    g.board[cell_at(4,1)] = 0;
    g.preview[0]=7; g.preview[1]=3; g.preview[2]=4;
    play_cell(&g,cell_at(4,1));
    assert(g.score == 10 && g.occupied == 78);

    /* At capacity the game stops inserting and updates the session record. */
    for (int i = 0; i < CELLS; ++i) g.board[i] = 1 + (i / SIDE + 2*(i % SIDE)) % 6;
    g.board[1]=0; g.selected=0; g.occupied=80; g.score=27; g.record=25;
    g.preview[0]=7;
    play_cell(&g,1);
    assert(g.occupied == 81 && g.record == 27 && g.board[0] == 7);
    new_board(&g);
    assert(g.score == 0 && g.record == 27 && g.occupied == 5 && g.selected == -1);
    return 0;
}
