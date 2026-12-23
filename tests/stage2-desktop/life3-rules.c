#include <assert.h>
#include <stdio.h>
#include "../../user/life3/field.h"
#include "../../user/life3/rle.h"

#define INPUT(s) (s), (sizeof(s)-1)
static Life3Field memory[2];
static unsigned mask;
static int dx,dy;

static void collect(int x,int y,unsigned age) {
    x-=dx;
    y-=dy;
    assert((unsigned)x<3 && (unsigned)y<3 && age<=(unsigned)generation);
    unsigned bit=1u<<(3*y+x);
    assert(!(mask&bit));
    mask|=bit;
}

static void glider(int x,int y,int gen) {
    dx=x;
    dy=y;
    mask=0;
    each_cell(collect);
    assert(population==5 && generation==gen);
    assert(mask==(2u | (4u<<3) | (7u<<6)));
}

int main(void) {
    field_init(memory);
    const char pattern[]="#N Glider\r\nx = 3, y = 3, rule = B3/S23\r\nbob$2bo$3o!";
    assert(is_rle(INPUT(pattern)));
    assert(load_rle(INPUT(pattern)));
    glider(-1,-1,0);
    for(int i=1;i<=12;i++) {
        assert(next_gen());
        if(i%4==0) glider(i/4-1,i/4-1,i);
    }
    assert(!load_rle(INPUT("x=3,y=3\no$4o!")));
    assert(!load_rle(INPUT("x=3,y=3\n3o")));
    assert(!load_rle(INPUT("x=3,y=3,rule=B36/S23\n3o!")));
    assert(!load_lif(INPUT("#P 0 0\n**\n#P 888888888 9\n*")));
    glider(2,2,12);
    /* The live row plus its neighbour frontier exceeds the sparse budget. */
    assert(!load_rle(INPUT("x=30000,y=1\n30000o!")));
    glider(2,2,12);

    const char coords[]="#Life 1.06\n-199 300\n-198 301\n-200 302\n-199 302\n-198 302\n-198 302\n";
    assert(!is_rle(INPUT(coords)));
    assert(load_lif(INPUT(coords)));
    glider(-200,300,0);
    assert(load_rle(INPUT("#P -200 300\nx=3,y=3\nbo$2bo$3o!")));
    glider(-200,300,0);
    puts("PASS Life3 RLE, LIF 1.06, glider translation and failed import rollback");
    return 0;
}
