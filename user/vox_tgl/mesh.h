// Mesh coordinates stay integral until submission to TinyGL. Bits 2a and
// 2a+1 mark exposed faces in the negative and positive direction of axis a.
typedef struct {
    unsigned short x,y,z,width;
    U color;
    unsigned short faces,diagonals;
} Cell;
typedef struct { U count,facets; Cell cells[LIMIT]; } Mesh;

static U oriented_child(const Tree *t,U i,U bits) {
    U oct=t->inverse[bits];
    for(U j=t->pool[i].child;j;j=t->pool[j].next)
        if((t->pool[j].color>>24)==oct) return j;
    return 0;
}
// A coarser neighbor covers the whole face. A subdivided one covers it only
// when all four touching quadrants are occupied down to the chosen depth.
static int covered(const Tree *t,U i,U width,U axis,U side) {
    if(!i) return 0;
    if(width==1 || !t->pool[i].child) return 1;
    for(U b=0;b<8;b++) if((b&axis)==side &&
       !covered(t,oriented_child(t,i,b),width/2,axis,side)) return 0;
    return 1;
}
// XY, XZ and YZ each have four edge neighbors. Carry these paths down
// the octree alongside the six direct neighbors instead of sorting cells.
static U diagonal(U a,U b) {
    if(a>b) {U swap=a;a=b;b=swap;}
    return 4*((a>>1)+(b>>1)-1)+(a&1)+2*(b&1);
}
static U descend(const Tree *t,U i,U bits) {
    if(!i) return 0;
    if(i==EMPTY || !t->pool[i].child) return EMPTY; // adjacent coarse leaf
    return oriented_child(t,i,bits);
}
static int normal_component(const Cell *p,U f,U corner,U axis) {
    U side=(corner>>axis)&1,edge=2*axis+side;
    int sign=side?-1:1;
    if((f>>1)==axis) return sign;
    if(p->diagonals&(1u<<diagonal(f,edge))) return -sign;
    return p->faces&(1u<<edge)?sign:0;
}
static void emit_cell(const Tree *t,Mesh *m,U i,U x,U y,U z,U w,const U adjacent[18]) {
    const Node *node=t->pool+i;
    if(w==1 || !node->child) {
        if(i==1 && !node->color && !node->child) return;
        U mask=0;
        for(U f=0;f<6;f++) {
            U axis=1u<<(f/2);
            if(adjacent[f]!=EMPTY && !covered(t,adjacent[f],w,axis,(f&1)?0:axis)) {
                mask|=1u<<f;m->facets++;
            }
        }
        Cell *p=&m->cells[m->count++];
        p->x=x;p->y=y;p->z=z;p->width=w;p->color=node->color&0xffffff;p->faces=mask;
        p->diagonals=0;
        for(U k=0;k<12;k++) {
            U j=adjacent[6+k];
            if(j && j!=EMPTY && (w==1 || !t->pool[j].child)) p->diagonals|=1u<<k;
        }
        return;
    }
    w/=2;
    for(U j=node->child;j;j=t->pool[j].next) {
        U b=t->header[4+(t->pool[j].color>>24)],neighbors[18];
        for(U f=0;f<6;f++) {
            U axis=1u<<(f/2);
            int cross=((b&axis)!=0)==(f&1);
            neighbors[f]=descend(t,cross?adjacent[f]:i,b^axis);
            for(U g=(f|1)+1;g<6;g++) {
                U second=1u<<(g/2),d=6+diagonal(f,g);
                int cross2=((b&second)!=0)==(g&1);
                U other=cross?(cross2?adjacent[d]:adjacent[f]):(cross2?adjacent[g]:i);
                neighbors[d]=descend(t,other,b^axis^second);
            }
        }
        emit_cell(t,m,j,x+((b&1)?w:0),y+((b&2)?w:0),z+((b&4)?w:0),w,neighbors);
    }
}
static void mesh_build(const Tree *t,Mesh *m) {
    static const U outside[18]={0};
    m->count=m->facets=0;
    emit_cell(t,m,1,0,0,0,1u<<t->header[0],outside);
}
