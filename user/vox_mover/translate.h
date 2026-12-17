// Walk the source in its current orientation, stopping at the selected level.
// In the original vox_draw.inc each coordinate contributes only its low
// "zoom" bits. The unsigned mask gives the same wrap for negative offsets.
static int move_node(const Tree *src,Tree *dst,U i,U x,U y,U z,U step,U mask) {
    if(!step) {
        const Node *node=&src->pool[i];
        if(i==1 && !node->color && !node->child) return 1;
        return voxel(dst,x&mask,y&mask,z&mask,node->color&0xffffff,1)!=EMPTY;
    }
    for(U j=src->pool[i].child;j;j=src->pool[j].next) {
        U bits=src->header[4+(src->pool[j].color>>24)];
        if(!move_node(src,dst,j,x+((bits&1)?step:0),y+((bits&2)?step:0),
                      z+((bits&4)?step:0),step/2,mask)) return 0;
    }
    return 1;
}
static int translate_tree(const Tree *src,Tree *dst,const int offset[3]) {
    static const Byte blank_vox[]={2,0,0,0,0,1,2,3,4,5,6,7,0,0,0,0};
    if(src==dst || src->header[0]>VOX_LEVELS) return 0;
    decode_tree(dst,blank_vox,sizeof blank_vox);
    dst->header[0]=src->header[0];
    U width=1u<<src->header[0];
    return move_node(src,dst,1,offset[0],offset[1],offset[2],width/2,width-1);
}
