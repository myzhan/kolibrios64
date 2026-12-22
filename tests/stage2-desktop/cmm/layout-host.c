// Run the translated layout engine with the same packed records as flex.inc.
#include <assert.h>
#include <string.h>
#include "css-flex-translated.h"

static void grid(const char *spec,int room,int gap,int left,int center,int right) {
    Options options={.display=2,.gap=gap};
    Item items[3]={0};
    wv_flex_css(&options,(const byte *)spec,strlen(spec),12);
    assert(fx_rows(items,3,room,&options));
    assert(items[0].width==left && items[1].width==center && items[2].width==right);
    assert(items[1].x==left+gap && items[2].x==left+center+gap*2);
}

int main(void) {
    const char *columns="[start] 1fr [main start] minmax(0, 96rem) [end] 1fr";
    grid(columns,2048,0,256,1536,256);
    grid("40px minmax(0,96rem) 40px",320,8,40,224,40);
    grid("40px minmax(80px,96rem) 40px",100,0,40,80,40);
    grid("1fr 80px 1fr",320,0,120,80,120);
    grid("repeat(3, minmax(0, 1fr))",320,4,104,104,104);
    Track cols[GRID_COLS];
    const byte spec[]="repeat(2, [pair] 20px 1fr) 30px";
    assert(grid_tracks(cols,(Token){spec,spec+sizeof(spec)-1},320,0,5)==5);
    assert(cols[0].width==20 && cols[2].width==20 && cols[4].width==30);
    assert(cols[1].weight && cols[3].weight==cols[1].weight);
    Options opts={0};
#define GAP(value) wv_flex_css(&opts,(const byte *)value,sizeof(value)-1,4)
    GAP(".5rem 1.25rem");
    assert(opts.rowgap==8 && opts.gap==20);
    GAP("4px invalid");
    GAP("2px 4px 6px");
    GAP("2048.5rem");
    assert(opts.rowgap==8 && opts.gap==20);
    Position pos={.mode=2};
    Rect cb={10,20,300,200}, child={0,0,50,40};
#define POSITION(value,key) wv_position_css(&pos,(const byte *)value,sizeof(value)-1,key)
    POSITION("1.5rem 10%",7);
    POSITION("translate(-50%,.25rem)",5);
    wv_position_rect(&pos,&cb,&child,0);
    assert(child.x==15 && child.y==48);
}
