/* Ivushkin Andrey's SOKO.ASM. Cell codes follow CELLTYPE.INC. */
#ifndef SOKO_RULES_H
#define SOKO_RULES_H

enum {
    SOKO_BAN=0xf1, SOKO_COLOR=0xf2, SOKO_NEX=0xf3,
    SQ_FLOOR=0, SQ_GOAL=1, SQ_PLAYER=2, SQ_WALL=4, SQ_BOX=6,
    SQ_HOLE=7, SQ_CONNECT=8, SQ_FIXED=9, SQ_PLATE=10, SQ_BROKEN=11,
    SQ_WEST=12, SQ_SOUTH=13, SQ_NORTH=14, SQ_EAST=15
};

static unsigned char beams[65536];
static unsigned short soko_queue[65536];

static int soko_valid_field(void) {
    return width>0 && height>0 && height<=65536/width;
}

/* Use the original direction order. Do not wrap across an open row edge. */
static int soko_adjacent(int i,int dir) {
    if(dir==0) return i%width ? i-1 : -1;
    if(dir==1) return i+width<width*height ? i+width : -1;
    if(dir==2) return i>=width ? i-width : -1;
    return (i+1)%width ? i+1 : -1;
}

static int lasers(void) {
    if(!soko_valid_field()) return 0;
    int size=width*height,lost=0;
    for(int i=0;i<size;i++) beams[i]=0;
    if(mode!=SOKO_NEX) return 0;

    /* check_lasers destroys targets in field order. An emitter can fire
       and then be destroyed, so draw_lasers traces only the survivors. */
    for(int draw=0;draw<2;draw++) {
        for(int i=0;i<size;i++) {
            int dir=field[i]-SQ_WEST;
            if((unsigned)dir>3) continue;
            for(int j=soko_adjacent(i,dir);j>=0;j=soko_adjacent(j,dir)) {
                int cell=field[j];
                if(cell==SQ_FLOOR || cell==SQ_HOLE) {
                    if(draw) beams[j]|=(dir==0 || dir==3) ? 1 : 2;
                } else if(!draw && cell>=SQ_BROKEN && cell<=SQ_EAST) {
                    field[j]=SQ_FLOOR;
                } else {
                    if(!draw && cell==SQ_PLAYER) lost=2;
                    break;
                }
            }
        }
    }
    return lost;
}

static int soko_group(int tile) {
    if(mode==SOKO_COLOR && tile>=8 && tile<=11) return tile-8;
    if(mode==SOKO_NEX && (tile==SQ_CONNECT || tile==SQ_FIXED)) return 0;
    return -1;
}

/* Every color must have just one orthogonally connected component.
   Fixed and movable connectors belong to the same component. The beam
   buffer is rebuilt immediately after this traversal. */
static int soko_connected(void) {
    int size=width*height,groups=0;
    for(int i=0;i<size;i++) beams[i]=0;
    for(int i=0;i<size;i++) {
        int group=soko_group(field[i]);
        if(group<0 || beams[i]) continue;
        if(groups & (1<<group)) return 0;
        groups|=1<<group;
        int end=1;
        soko_queue[0]=(unsigned short)i;
        beams[i]=1;
        for(int start=0;start<end;start++) {
            for(int dir=0;dir<4;dir++) {
                int j=soko_adjacent(soko_queue[start],dir);
                if(j<0 || beams[j] || soko_group(field[j])!=group) continue;
                beams[j]=1;
                soko_queue[end++]=(unsigned short)j;
            }
        }
    }
    return groups!=0;
}

/* Result 0 means play continues, 1 victory, 2 hit by a laser. */
static int move_player(int dx,int dy) {
    if(!soko_valid_field() || (unsigned)player>=(unsigned)(width*height)) return 0;
    int dir;
    if(!dy && (dx==-1 || dx==1)) dir=dx<0 ? 0 : 3;
    else if(!dx && (dy==-1 || dy==1)) dir=dy<0 ? 2 : 1;
    else return 0;
    int at=soko_adjacent(player,dir);
    if(at<0) return 0;
    int tile=field[at],goal=mode==SOKO_BAN ? 1 : 0;
    int pushed=tile>goal;
    if(pushed) {
        if(mode==SOKO_BAN) {
            if((tile&~1)!=SQ_BOX) return 0;
        } else if(mode==SOKO_COLOR) {
            if(tile<8 || tile>11) return 0;
        } else if(mode==SOKO_NEX) {
            if(tile<SQ_CONNECT || tile==SQ_FIXED || tile>SQ_EAST) return 0;
        } else return 0;
        int to=soko_adjacent(at,dir);
        if(to<0) return 0;
        if(field[to]<=goal) field[to]|=tile & ~goal;
        else if(mode==SOKO_NEX && field[to]==SQ_HOLE && tile>=SQ_PLATE) {
            /* Plates fill holes, damaged plates and emitters sink. */
            if(tile==SQ_PLATE) field[to]=SQ_FLOOR;
        } else return 0;
    }
    field[player]&=goal;
    field[at]=SQ_PLAYER | (tile&goal);
    player=at;
    if(mode==SOKO_BAN) {
        if(!pushed) return 0;
        for(int i=0;i<width*height;i++) if(field[i]==SQ_BOX) return 0;
        return 1;
    }
    int won=pushed && soko_group(tile)>=0 && soko_connected();
    return lasers() ? 2 : won;
}
#endif
