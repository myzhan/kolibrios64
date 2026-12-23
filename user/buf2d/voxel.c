// SysV AMD64 adaptation of buf2d/fun_voxel.inc. Included by library.c.
#include "voxel.h"

static int vox_dimensions(const VoxBrush *b,int scale) {
    return b && b->width && b->height && b->base<=b->height &&
           b->levels<12 && (unsigned)scale<12;
}
int buf2d_vox_obj_get_img_w_3g(const VoxBrush *b,int scale) {
    return vox_dimensions(b,scale) ? b->width<<scale : 0;
}
int buf2d_vox_obj_get_img_h_3g(const VoxBrush *b,int scale) {
    return vox_dimensions(b,scale) ? b->height<<scale : 0;
}
void buf2d_vox_brush_delete(VoxBrush *b) {
    if (!b) return;
    for (unsigned i=1;i<=b->levels && i<12;i++) buf2d_delete(b->layer+i);
    b->layer[0].data=0;
}

// The source table maps physical child numbers to oriented XYZ bits.
// Each octant's screen offset and depth use the same transform when
// composing brushes and when projecting non-uniform model nodes.
static int vox_depth_step(const VoxBrush *b) {
    return b->base/2 ? b->base/2 : b->width/2;
}
static void vox_offset(const VoxBrush *b,int oct,int half,int *x,int *y,int *z) {
    int u=oct&1,v=(oct>>1)&1,w=oct>>2;
    int side=(b->width/2)*half,rise=(b->base/2)*half;
    *x=side*(u+v);
    *y=(b->height-b->base)*half*(1-w)+rise*(1+u-v);
    *z=vox_depth_step(b)*half*(1+u-v);
}
int buf2d_vox_brush_create(VoxBrush *b,const unsigned *depth) {
    if (!vox_dimensions(b,0) || !depth || b->layer[0].data ||
        (b->width<<b->levels)>4096 || (b->height<<b->levels)>4096) return 0;
    b->layer[0]=(Buf){(Byte *)depth,0,0,b->width,b->height,0,32};
    for (unsigned i=1;i<=b->levels;i++) {
        Buf *dst=b->layer+i,*src=dst-1;
        *dst=(Buf){0,0,0,2*src->w,2*src->h,0,32};
        if (!buf2d_create(dst)) {
            buf2d_vox_brush_delete(b);
            return 0;
        }
        for (int k=0;k<8;k++) {
            int x,y,z;
            vox_offset(b,k,1<<(i-1),&x,&y,&z);
            for (int r=0;r<src->h;r++) for (int c=0;c<src->w;c++) {
                unsigned d=get(src,c,r);
                if (d && d+(unsigned)z>get(dst,x+c,y+r)) put(dst,x+c,y+r,d+z);
            }
        }
    }
    return 1;
}

static Color vox_mix(Color a,Color b,unsigned alpha) {
    Color out=0;
    for (int i=0;i<24;i+=8)
        out|=((((a>>i)&255)*(255-alpha)+((b>>i)&255)*alpha)>>8)<<i;
    return out;
}
static int vox_buffers(Buf *image,Buf *depth) {
    return valid(image) && valid(depth) && image->bits==24 && depth->bits==32 &&
           image->w==depth->w && image->h==depth->h;
}
typedef struct {
    Buf *image,*depth;
    const VoxBrush *brush;
    int x,y,z,scale,size,plane;
} VoxView;

static void vox_stamp(const VoxView *v,int x,int y,int z,int level,Color color) {
    const VoxBrush *b=v->brush;
    Buf *im=v->image,*depth=v->depth;
    int w=b?b->width<<level:1<<level,h=b?b->height<<level:1<<level;
    if (x>=im->w || y>=im->h || x+w<=0 || y+h<=0) return;
    if (b && level>b->levels) {
        for (int k=0;k<8;k++) {
            int dx,dy,dz;
            vox_offset(b,k,1<<(level-1),&dx,&dy,&dz);
            vox_stamp(v,x+dx,y+dy,z+dz,level-1,color);
        }
        return;
    }
    for (int r=max(0,-y);r<min(im->h-y,h);r++)
        for (int c=max(0,-x);c<min(im->w-x,w);c++) {
            unsigned d=b?get(b->layer+level,c,r):0;
            if (b && !d) continue;
            long value=(long)z+d;
            if (value>(long)get(depth,x+c,y+r) && value<=0xffffffffL) {
                put(im,x+c,y+r,color);
                put(depth,x+c,y+r,value);
            }
        }
}

static void vox_leaf(const VoxView *v,int x,int y,int z,int level,Color color,int divided) {
    int n=1<<v->scale,side=1<<level;
    if (v->brush) {
        const VoxBrush *b=v->brush;
        int dx=(b->width/2)*(x+y),d=n-side+x-y;
        int dy=(b->height-b->base)*(n-side-z)+(b->base/2)*d;
        int dz=vox_depth_step(b)*d;
        vox_stamp(v,v->x+dx,v->y+dy,v->z+dz,level,color);
    } else if (v->depth) {
        vox_stamp(v,v->x+x,v->y+n-side-z,n-side-y,level,color);
    } else if (y<=v->plane && v->plane<y+side) {
        int left=v->x+x*v->size,top=v->y+(n-side-z)*v->size,s=side*v->size;
        if (divided) buf2d_rect_by_size(v->image,left,top,s,s,color);
        else {
            buf2d_filled_rect_by_size(v->image,left,top,s,s,color);
            if (level && s>2) buf2d_rect_by_size(v->image,left+1,top+1,s-2,s-2,
                                                  vox_mix(color,v->image->color,128));
        }
    }
}

// A preorder stream has no subtree offsets. Even invisible nodes must
// advance the cursor, but validation completes before any pixels change.
static unsigned vox_next(const VoxModel *m,unsigned pos,unsigned depth) {
    if (depth>11 || pos>m->length-4) return 0;
    unsigned mask=m->data[pos+3];
    pos+=4;
    while (mask) {
        pos=vox_next(m,pos,depth+1);
        if (!pos) return 0;
        mask&=mask-1;
    }
    return pos;
}
static int vox_valid(const VoxModel *m) {
    if (!m || !m->data || m->length<16 || m->length>2097164 || (m->length&3)
        || m->data[0]>11) return 0;
    unsigned set=0;
    for (unsigned i=4;i<12;i++) {
        if (m->data[i]>=8) return 0;
        set|=1u<<m->data[i];
    }
    return set==255 && vox_next(m,12,0)==m->length;
}

static unsigned vox_walk(const VoxView *v,const VoxModel *m,unsigned pos,
                         int x,int y,int z,int level) {
    const Byte *p=m->data+pos;
    if (!level || !p[3]) {
        vox_leaf(v,x,y,z,level,p[0]|p[1]<<8|p[2]<<16,p[3]);
        return p[3]?vox_next(m,pos,0):pos+4;
    }
    pos+=4;
    int half=1<<(level-1);
    for (int k=0;k<8;k++) if (p[3]&(1<<k)) {
        int oct=m->data[k+4];
        pos=vox_walk(v,m,pos,x+(oct&1)*half,y+((oct>>1)&1)*half,z+(oct>>2)*half,level-1);
    }
    return pos;
}

static void vox_slider(Buf *image,int x,int y,int w,int h,int idx,int scale,Color color) {
    buf2d_rect_by_size(image,x,y,w,h,color);
    int step=w>>scale;
    buf2d_filled_rect_by_size(image,x+step*idx,y,step,h,color);
}

static int vox_render(VoxView v,const VoxModel *m,int sx,int sy,int sz,int sub,Color edge,int controls) {
    if (!valid(v.image) || v.image->bits!=24 || !bounds(v.x,v.y,v.z,0) ||
        (unsigned)v.scale>11 || (unsigned)sub>11 || (unsigned)sx>=1u<<sub ||
        (unsigned)sy>=1u<<sub || (unsigned)sz>=1u<<sub || !vox_valid(m)) return 0;
    int n=1<<v.scale;
    if (v.depth) {
        if (!vox_buffers(v.image,v.depth)) return 0;
        if (v.brush) {
            const VoxBrush *b=v.brush;
            if (!vox_dimensions(b,v.scale)) return 0;
            for (int i=0;i<=min(v.scale,b->levels);i++) {
                const Buf *layer=b->layer+i;
                if (!valid(layer) || layer->bits!=32 || layer->w!=(b->width<<i)
                    || layer->h!=(b->height<<i)) return 0;
            }
            if (controls) {
                int w=b->width*n,h=b->height*n,step=h>>sub;
                buf2d_rect_by_size(v.image,v.x+w,v.y,b->width,h,edge);
                buf2d_filled_rect_by_size(v.image,v.x+w,v.y+(((1<<sub)-1)-sz)*step,b->width,step,edge);
                vox_slider(v.image,v.x,v.y+h,w/2,b->height,sx,sub,edge);
                vox_slider(v.image,v.x+w/2,v.y+h,w/2,b->height,sy,sub,edge);
            }
        }
    } else {
        if (v.size<1 || v.size>32768/n || (unsigned)v.plane>=(unsigned)n) return 0;
        int w=n*v.size;
        buf2d_rect_by_size(v.image,v.x,v.y,w,w,edge);
        vox_slider(v.image,v.x,v.y+w,w,v.size,v.plane,v.scale,edge);
        for (int r=1;r<n;r++) for (int c=1;c<n;c++)
            put(v.image,v.x+c*v.size,v.y+r*v.size,edge);
    }
    unsigned pos=12;
    for (int bit=sub-1;bit>=0;bit--) {
        int oct=((sx>>bit)&1)|(((sy>>bit)&1)<<1)|(((sz>>bit)&1)<<2);
        unsigned mask=m->data[pos+3];
        if (!mask) break;
        pos+=4;
        int k=0;
        for (;m->data[4+k]!=oct;k++)
            if (mask&(1u<<k)) pos=vox_next(m,pos,0);
        if (!(mask&(1u<<k))) return 1;
    }
    vox_walk(&v,m,pos,0,0,0,v.scale);
    return 1;
}

int buf2d_vox_obj_draw_1g(Buf *i,Buf *d,const VoxModel *m,int x,int y,int k) {
    return d && vox_render((VoxView){i,d,0,x,y,0,k,0,0},m,0,0,0,0,0,0);
}
int buf2d_vox_obj_draw_3g(Buf *i,Buf *d,const VoxBrush *b,const VoxModel *m,int x,int y,int z,int k) {
    return b && d && vox_render((VoxView){i,d,b,x,y,z,k,0,0},m,0,0,0,0,0,0);
}
int buf2d_vox_obj_draw_3g_scaled(Buf *i,Buf *d,const VoxBrush *b,const VoxModel *m,int x,int y,int z,int k,
                                 int sx,int sy,int sz,int sub,Color edge) {
    return b && d && vox_render((VoxView){i,d,b,x,y,z,k,0,0},m,sx,sy,sz,sub,edge,1);
}
int buf2d_vox_obj_draw_pl(Buf *i,const VoxModel *m,int x,int y,int size,int k,int plane,Color edge) {
    return vox_render((VoxView){i,0,0,x,y,0,k,size,plane},m,0,0,0,0,edge,0);
}
int buf2d_vox_obj_draw_pl_scaled(Buf *i,const VoxModel *m,int x,int y,int size,int k,int plane,Color edge,
                                 int sx,int sy,int sz,int sub) {
    return vox_render((VoxView){i,0,0,x,y,0,k,size,plane},m,sx,sy,sz,sub,edge,0);
}
int buf2d_vox_obj_draw_3g_shadows(Buf *i,Buf *d,const VoxBrush *b,int x,int y,Color color,int k,int prop) {
    if (!vox_buffers(i,d) || !vox_dimensions(b,k) || !bounds(x,y,0,0) || (unsigned)prop>31) return 0;
    int shift=8-k-prop;
    int right=min(i->w,x+(b->width<<k)),bottom=min(i->h,y+(b->height<<k));
    for (int r=max(y,0);r<bottom;r++) for (int c=max(x,0);c<right;c++) {
        unsigned z=get(d,c,r);
        if (!z) continue;
        unsigned a=shift>=0 ? z<<shift : shift<=-31 ? 0 : z>>(1-shift);
        put(i,c,r,vox_mix(get(i,c,r),color,a&255));
    }
    return 1;
}
