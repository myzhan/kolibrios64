// Shared octree traversal for Voxel editor and Voxel creator.
static void cube(int x,int y,int z,int length,U color) {
    int q=quality+1,n=span()*q,h=side?4:7;
    int origin_x=(PW*q-6*n)/2,origin_y=(PH*q-h*n)/2;
    int left=origin_x+3*(x+y);
    int top=origin_y+(n-length-z)*(side?4:3)+(side?0:2*(x+n-length-y));
    U base=(n-length+x-y)*(side?3:2);
    int level=0;
    while((1<<level)<length) level++;
    if(level>3) {
        // Compose the same octants as make_brushes without a giant depth table.
        int half=length/2;
        for(int k=0;k<8;k++)
            cube(x+(k&1)*half,y+((k>>1)&1)*half,z+(k>>2)*half,half,color);
        return;
    }
    {
        const Byte *p=brushes[side][level];
        for(int j=0;j<h*length;j++) for(int i=0;i<6*length;i++) {
            U d=*p++;
            if(!d) continue;
            U pos=(top+j)*PW*q+left+i;
            d+=base;
            if(mem->depth[pos]>=d) continue;
            mem->depth[pos]=d;
            mem->image[pos]=light?depth_color(color,d,n):color;
        }
    }
    // Original draw_1g overview sits in the top left on unpaged models.
    if(size3()<=limit) {
        U d=n-length-y;
        for(int j=0;j<length;j++) for(int i=0;i<length;i++) {
            U pos=(n-z-length+j)*PW*q+x+i;
            if(d>mem->depth[pos]) {
                mem->depth[pos]=d;
                mem->image[pos]=color;
            }
        }
    }
}
static void render_nodes(U i,int x,int y,int z,int length) {
    int q=quality+1,n=span()*q,py=plane*q/n*n;
    int px=panx*q,pz=panz*q;
    if(x+length<=px || x>=px+n || y+length<=py || y>=py+n ||
       z+length<=pz || z>=pz+n) return;
    Node *node=tree->pool+i;
    if(length==1 || !node->child) {
        if(i==1 && !node->color && !node->child) return;
        // Both the octree and the page are power-of-two aligned. A larger
        // intersecting leaf completely contains this page.
        if(length>n) cube(0,0,0,n,node->color&0xffffff);
        else cube(x-px,y-py,z-pz,length,node->color&0xffffff);
        return;
    }
    length/=2;
    for(U j=node->child;j;j=tree->pool[j].next) {
        U bits=tree->header[4+(tree->pool[j].color>>24)];
        render_nodes(j,x+((bits&1)?length:0),y+((bits&2)?length:0),
                     z+((bits&4)?length:0),length);
    }
}
