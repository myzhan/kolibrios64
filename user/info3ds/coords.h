// SPDX-License-Identifier: GPL-2.0-only
// A coordinate is always stored as a little-endian IEEE-754 binary32 value.
static void set_coord(Byte *p,float x) {
    union { float f; U u; } a={x};
    put32(p,a.u);
}
static int decimal_coord(const char *text,float *result) {
    int negative=*text=='-',dot=0,any=0;
    if(negative || *text=='+') text++;
    double x=0,scale=1;
    for(;*text;text++) {
        if(*text=='.' && !dot) {dot=1;continue;}
        if(*text<'0'||*text>'9') return 0;
        x=x*10+(*text-'0');
        if(dot) scale*=10;
        any=1;
    }
    x/=scale;
    if(!any || x>1e12) return 0;
    *result=negative?-x:x;
    return 1;
}
static int average_coord(Byte *points,U n,Byte *marked,U axis) {
    double sum=0;
    U num=0;
    if(axis>2) return 0;
    for(U i=0;i<n;i++) if(marked[i]) {
        sum+=number(points+12*i+4*axis);
        num++;
    }
    if(num<2) return 0;
    for(U i=0;i<n;i++) if(marked[i]) set_coord(points+12*i+4*axis,sum/num);
    return 1;
}
// Transfer only vertex and face records, never pointers or unrelated chunks.
static U make_mesh(Byte *dst,U nv,U nf) {
    if(!nv || nv>65535 || nf>65535) return 0;
    U size=28+12*nv+8*nf;
    header(dst,0x4d4d,size);
    header(dst+6,0x4100,size-6);
    header(dst+12,0x4110,8+12*nv);
    put16(dst+18,nv);
    header(dst+20+12*nv,0x4120,8+8*nf);
    put16(dst+26+12*nv,nf);
    return size;
}
typedef struct { U index,xyz[3]; } Change;
static int apply_change(Byte *points,U n,const Change *change) {
    if(change->index>=n) return 0;
    for(U j=0;j<3;j++) {
        union { U u; float f; } a={change->xyz[j]};
        if(!(a.f>=-1e12f && a.f<=1e12f)) return 0;
    }
    for(U j=0;j<3;j++) put32(points+12*change->index+4*j,change->xyz[j]);
    return 1;
}
