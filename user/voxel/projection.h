// Depth brushes from voxel_editor.asm and buf2d/fun_voxel.inc.
// Level k covers a cube with side 2^k. The two cameras use distinct
// depth increments and base heights, even with lighting disabled.
static const Byte front_depth[42]={
    0,0,1,1,0,0,
    0,2,2,2,2,0,
    2,2,2,2,2,2,
    2,3,2,2,3,2,
    2,3,3,3,3,2,
    0,3,3,3,3,0,
    0,0,3,3,0,0
};
static const Byte side_depth[6]={1,2,3,3,2,1};
static Byte brushes[2][4][48*56];
static void make_brushes(void) {
    for(int camera=0;camera<2;camera++) {
        int h=camera?4:7;
        for(int j=0;j<h*6;j++)
            brushes[camera][0][j]=camera?side_depth[j%6]:front_depth[j];
        for(int level=1;level<=3;level++) {
            int half=1<<(level-1),w=6*half;
            Byte *src=brushes[camera][level-1],*dst=brushes[camera][level];
            for(int oct=0;oct<8;oct++) {
                int x=oct&1,y=(oct>>1)&1,z=oct>>2;
                int left=3*half*(x+y);
                int top=half*(camera?4*(1-z):3*(1-z)+2*(1+x-y));
                int base=half*(camera?3:2)*(1+x-y);
                for(int j=0;j<h*half;j++) for(int i=0;i<w;i++) {
                    U d=src[j*w+i];
                    Byte *out=dst+(top+j)*w*2+left+i;
                    if(d && d+base>*out) *out=d+base;
                }
            }
        }
    }
}
static U depth_color(U color,U depth,U width) {
    // vox_correct_z uses one additional shift when the scale is above 5.
    U alpha=(depth*(width>32?16:32)/width)&255;
    U factor=255-alpha;
    return (((color&0xff00ff)*factor>>8)&0xff00ff)|
           (((color&0xff00)*factor>>8)&0xff00);
}
static U shade_mix(U c,U background) {
    U result=0;
    for(int k=0;k<24;k+=8)
        result|=((((c>>k)&255)*127+((background>>k)&255)*128)>>8)<<k;
    return result;
}
