// IgorA's four-triangle mapping from img_transform/select_points.inc.
// Coordinates refer to pixel edges. Evaluate barycentric weights at pixel
// centers, rounding the final texture coordinates down for nearest sampling.
typedef struct { int x,y; } Point;
typedef struct {
    int w,h,src_w,src_h,left,top;
    Point p[4];
    unsigned *src,*dst;
} Texture;
static unsigned sample(Texture *t,int x,int y) {
    x-=t->left;y-=t->top;
    if((unsigned)x>=(unsigned)t->src_w || (unsigned)y>=(unsigned)t->src_h) return 0;
    return t->src[y*t->src_w+x]&0xffffff;
}
static Point center(Texture *t) {
    Point *p=t->p;
    return (Point){(p[0].x+p[1].x+p[2].x+p[3].x)/4,(p[0].y+p[1].y+p[2].y+p[3].y)/4};
}
static void target(Texture *t,int full,Point q[5]) {
    Point *p=t->p;
    int l=full?0:(p[0].x+p[3].x)/2,r=full?t->w:(p[1].x+p[2].x)/2;
    int u=full?0:(p[0].y+p[1].y)/2,b=full?t->h:(p[2].y+p[3].y)/2;
    q[0]=(Point){l,u};q[1]=(Point){r,u};
    q[2]=(Point){r,b};q[3]=(Point){l,b};
    // For odd spans averaging the four input coordinates before
    // truncation can differ from averaging the rounded edge positions.
    q[4]=full?(Point){t->w/2,t->h/2}:center(t);
}
static int edge(Point a,Point b,int x2,int y2) {
    return (b.x-a.x)*(y2-2*a.y)-(b.y-a.y)*(x2-2*a.x);
}
static void transform(Texture *t,int full) {
    Point q[5],c=center(t);
    target(t,full,q);
    for(int i=0;i<t->w*t->h;i++) t->dst[i]=0;
    if(q[0].x>=q[2].x || q[0].y>=q[2].y) return;
    for(int i=0;i<4;i++) {
        int j=(i+1)%4;
        Point a=q[i],b=q[j],m=q[4];
        int den=edge(a,b,2*m.x,2*m.y);
        if(!den) continue;
        int l=i==1?m.x:q[0].x,r=i==3?m.x:q[2].x;
        int u=i==2?m.y:q[0].y,v=i==0?m.y:q[2].y;
        for(int y=u;y<v;y++) for(int x=l;x<r;x++) {
            long wi=edge(b,m,2*x+1,2*y+1),wj=edge(m,a,2*x+1,2*y+1);
            long wc=den-wi-wj;
            if(wi<0 || wj<0 || wc<0) continue;
            int sx=(wi*t->p[i].x+wj*t->p[j].x+wc*c.x)/den;
            int sy=(wi*t->p[i].y+wj*t->p[j].y+wc*c.y)/den;
            t->dst[y*t->w+x]=sample(t,sx,sy);
        }
    }
}
