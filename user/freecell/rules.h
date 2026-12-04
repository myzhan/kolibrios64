/* SPDX-License-Identifier: GPL-2.0-only
 * Port of Max's FreeCell 1.0, shipped as GAMES/FREECELL by KolibriOS.
 */
typedef unsigned char Byte;
enum { W=720,H=540,CARD_W=72,CARD_H=96,PAD=16,SPACING=88,STEP=25,TABLE_Y=128,
       FREE=8,FOUNDATION=12,PILES=16,SUIT_SIZE=13 };
static struct Pile { Byte cards[SUIT_SIZE]; int n; } piles[PILES];
static struct Drag { int pile,first,x,y,offset_x,offset_y; } drag;
static int won;
static int suit(Byte c) { return c/SUIT_SIZE; }
static int rank(Byte c) { return c%SUIT_SIZE+1; }
static int fits(Byte upper,Byte lower) {
    return rank(upper)+1==rank(lower) && ((suit(upper)^suit(lower))&1);
}
static void deal(unsigned seed) {
    Byte deck[52];
    for (int i=0;i<52;++i) deck[i]=i;
    seed=(seed<<7)|(seed>>25);
    seed=seed*1103515245u+12345;
    for (int i=51;i>0;--i) {
        seed=seed*1103515245u+12345;
        int j=((seed>>16)&32767)%(i+1);
        Byte swap=deck[i]; deck[i]=deck[j]; deck[j]=swap;
    }
    int pos=0;
    for (int p=0;p<PILES;++p) {
        piles[p].n=p<8?6+(p<4):0;
        for (int i=0;i<piles[p].n;++i) piles[p].cards[i]=deck[pos++];
    }
    drag.pile=-1;
    won=0;
}
static int move_limit(void) {
    int limit=1,empty=0;
    for (int i=0;i<8;++i) empty+=!piles[i].n;
    for (int i=FREE;i<FOUNDATION;++i) limit+=!piles[i].n;
    return limit<<empty;
}
static int take(int p,int first) {
    struct Pile *src=&piles[p];
    int count=src->n-first;
    if (first<0 || count<1 || count>move_limit()) return 0;
    for (int j=first+1;j<src->n;++j)
        if (!fits(src->cards[j],src->cards[j-1])) return 0;
    drag.pile=p; drag.first=first;
    return 1;
}
static int place(int dest) {
    int from=drag.pile;
    if (from<0 || dest<0 || dest>=PILES || dest==from) return 0;
    struct Pile *src=&piles[from],*out=&piles[dest];
    int count=src->n-drag.first;
    Byte card=src->cards[drag.first];
    if (dest>=FOUNDATION) {
        if (count!=1 || suit(card)!=dest-FOUNDATION || rank(card)!=out->n+1) return 0;
    } else if (dest>=FREE) {
        if (count!=1 || out->n) return 0;
    } else if (out->n+count>SUIT_SIZE || (out->n && !fits(card,out->cards[out->n-1]))) {
        return 0;
    }
    for (int i=drag.first;i<src->n;++i) out->cards[out->n++]=src->cards[i];
    src->n=drag.first;
    int total=0;
    for (int i=FOUNDATION;i<PILES;++i) total+=piles[i].n;
    won=total==52;
    return 1;
}
