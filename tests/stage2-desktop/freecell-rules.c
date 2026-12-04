#include <assert.h>
#include <string.h>
#include "../../user/freecell/rules.h"

static void board_clear(void) {
    memset(piles,0,sizeof piles);
    drag.pile=-1;
    won=0;
}
static void add(int p,int s,int r) { piles[p].cards[piles[p].n++]=s*13+r-1; }
int main(void) {
    int seen[52]={0};
    deal(12345);
    for (int p=0;p<PILES;++p) {
        assert(piles[p].n==(p<8?6+(p<4):0));
        for (int i=0;i<piles[p].n;++i) ++seen[piles[p].cards[i]];
    }
    for (int i=0;i<52;++i) assert(seen[i]==1);
    board_clear();
    add(0,0,7); add(0,1,6); add(0,2,5);
    add(1,0,8); add(2,1,8);
    assert(take(0,0));
    assert(!place(FREE) && !place(FOUNDATION) && !place(1) && place(2));
    assert(piles[2].n==4 && !piles[0].n);

    board_clear();
    for (int p=0;p<8;++p) add(p,0,8);
    for (int p=FREE;p<FOUNDATION;++p) add(p,1,8);
    add(0,1,7); add(0,2,6);
    assert(move_limit()==1 && !take(0,0));
    piles[FREE].n=0;
    assert(move_limit()==2 && !take(0,0) && take(0,1));
    piles[7].n=0;
    assert(move_limit()==4 && take(0,0) && place(7));

    board_clear();
    add(0,1,1); add(1,0,2);
    assert(take(0,0) && !place(FOUNDATION) && place(FREE));
    assert(take(1,0) && !place(FREE) && !place(FOUNDATION));
    assert(take(FREE,0) && place(FOUNDATION+1));
    for (int s=0;s<4;++s) {
        piles[FOUNDATION+s].n=0;
        for (int r=1;r<=13-(s==3);++r) add(FOUNDATION+s,s,r);
    }
    add(0,3,13);
    assert(take(0,0) && place(FOUNDATION+3) && won);
    deal(1); assert(!won && drag.pile==-1);
    return 0;
}
