// KolibriOS buf2d VOX, not MagicaVoxel. Each node stores BGR and a child
// bitmap. Children follow recursively, in ascending bit order. The table
// maps physical child indices to oriented XYZ octants at every level.
typedef unsigned char Byte;
typedef unsigned int U;
enum { VOX_LEVELS=11 };
enum { LIMIT=524288, CAP=LIMIT*4+12, EMPTY=0x80000000u, PEN=0x40000000u };
typedef struct { U color,child,next; } Node;
typedef struct {
    Node pool[LIMIT+1];
    U high,free_head,live;
    Byte header[12],inverse[8];
} Tree;
static U alloc_node(Tree *t,U color) {
    U i=t->free_head;
    if(i) t->free_head=t->pool[i].next;
    else i=++t->high;
    t->pool[i].color=color;
    t->pool[i].child=t->pool[i].next=0;
    t->live++;
    return i;
}
static void release_node(Tree *t,U i) {
    for(U j=t->pool[i].child;j;) {
        U next=t->pool[j].next;
        release_node(t,j);
        j=next;
    }
    t->pool[i].next=t->free_head;t->free_head=i;t->live--;
}
static void orient(Tree *t) {
    for(U i=0;i<8;i++) t->inverse[t->header[4+i]]=i;
}
static void rotate_tree(Tree *t,U axis) {
    // Rotation cycles from the stock vox_rotate.inc (Z, X, Y).
    U a=axis==2?2:1,b=axis==0?2:4;
    for(U i=4;i<12;i++) {
        U v=t->header[i];
        if(axis==0) t->header[i]=(v&4)|((v&1)?2:0)|((v&2)?0:1);
        else t->header[i]=(v&~(a|b))|((v&a)?0:b)|((v&b)?a:0);
    }
    orient(t);
}
static int validate_node(const Byte *p,U len,U *at,U depth) {
    if(depth>VOX_LEVELS || *at>=len) return 0;
    U mask=p[*at+3];*at+=4;
    for(;mask;mask&=mask-1) if(!validate_node(p,len,at,depth+1)) return 0;
    return 1;
}
static U decode_node(Tree *t,const Byte *p,U *at) {
    const Byte *v=p+*at;*at+=4;
    U i=alloc_node(t,v[0]|v[1]<<8|v[2]<<16);
    U *link=&t->pool[i].child;
    for(U k=0;k<8;k++) if(v[3]&(1u<<k)) {
        U child=decode_node(t,p,at);
        *link=child;
        t->pool[child].color|=k<<24;
        link=&t->pool[child].next;
    }
    return i;
}
static int decode_tree(Tree *t,const Byte *p,U len) {
    if(len<16 || len>CAP || (len&3) || p[0]>VOX_LEVELS) return 0;
    U seen=0,at=12;
    for(U i=4;i<12;i++) {
        if(p[i]>7) return 0;
        seen|=1u<<p[i];
    }
    if(seen!=255 || !validate_node(p,len,&at,0) || at!=len) return 0;
    for(U i=0;i<12;i++) t->header[i]=p[i];
    orient(t);
    t->high=t->free_head=t->live=0;
    at=12;decode_node(t,p,&at);
    return 1;
}
static U encode_node(Tree *t,Byte *p,U i) {
    Node *n=t->pool+i;
    for(U k=0;k<3;k++) p[k]=n->color>>(8*k);
    p[3]=0;
    U length=4;
    for(U j=n->child;j;j=t->pool[j].next) {
        p[3]|=1u<<(t->pool[j].color>>24);
        length+=encode_node(t,p+length,j);
    }
    return length;
}
static U encode_tree(Tree *t,Byte *p) {
    for(U i=0;i<12;i++) p[i]=t->header[i];
    return 12+encode_node(t,p+12,1);
}
static U at_level(Tree *t,U x,U y,U z,U color,int edit,U level) {
    U i=1;
    if((x|y|z)>=(1u<<level)) return EMPTY;
    while(level) {
        level--;
        U oct=t->inverse[((x>>level)&1)|(((y>>level)&1)<<1)|(((z>>level)&1)<<2)];
        U *link=&t->pool[i].child;
        while(*link && (t->pool[*link].color>>24)<oct) link=&t->pool[*link].next;
        if(!*link || (t->pool[*link].color>>24)!=oct) {
            if(!edit || color==EMPTY || t->live+level+1>LIMIT) return EMPTY;
            U child=alloc_node(t,color|(oct<<24));
            t->pool[child].next=*link;*link=child;
        }
        i=*link;
        if(!level && edit && color==EMPTY) {
            *link=t->pool[i].next;
            release_node(t,i);
            return 0;
        }
    }
    if(edit && color!=EMPTY) t->pool[i].color=(t->pool[i].color&0xff000000)|color;
    return t->pool[i].color&0xffffff;
}
static U voxel(Tree *t,U x,U y,U z,U color,int edit) {
    return at_level(t,x,y,z,color,edit,t->header[0]);
}
