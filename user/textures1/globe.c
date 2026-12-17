// Native port of TinyGL asm_fork/examples/textures1.asm and gluSphere.
#define HIDDEN __attribute__((visibility("hidden")))
enum { W=450, H=400, TOP=30 };
extern HIDDEN unsigned frame[];
extern HIDDEN const unsigned palette[],toolbar[];
extern HIDDEN const unsigned char earth[],font[];
extern void sincos_turn(float,float *,float *),present(int,int);
extern long native_call(long,long,long,long,long);
extern int key_event(void),click_event(void);
typedef struct { float x,y,z,u,v; } Point;
static float depth[W*H];
static Point rows[2][65];
static float sx,cos_x,sy,cy,scale;

static void plot(int x,int y,float z,unsigned rgb) {
    if ((unsigned)x>=W || (unsigned)y>=H) return;
    int p=y*W+x;
    if (z>=depth[p]) {
        depth[p]=z;
        frame[TOP*W+p]=rgb;
    }
}
static int smaller(int a,int b) {return a<b?a:b;}
static int larger(int a,int b) {return a>b?a:b;}
static void fill(const Point *a,const Point *b,const Point *c) {
    float dx=b->x-a->x,dy=b->y-a->y,ex=c->x-a->x,ey=c->y-a->y;
    float area=dx*ey-dy*ex;
    if (__builtin_fabsf(area)<0.0001f) return;
    int l=larger(0,smaller(a->x,smaller(b->x,c->x)));
    int r=smaller(W-1,larger(a->x,larger(b->x,c->x)));
    int t=larger(0,smaller(a->y,smaller(b->y,c->y)));
    int end=smaller(H-1,larger(a->y,larger(b->y,c->y)));
    for(int y=t;y<=end;y++) for(int x=l;x<=r;x++) {
        float px=x+.5f-a->x,py=y+.5f-a->y;
        float j=(px*ey-py*ex)/area,k=(py*dx-px*dy)/area,i=1-j-k;
        if (i<0 || j<0 || k<0) continue;
#define INTERP(f) (i*a->f+j*b->f+k*c->f)
        int u=(int)INTERP(u)&1023,v=(int)INTERP(v)&511;
        plot(x,y,INTERP(z),palette[earth[v*1024+u]]);
#undef INTERP
    }
}
static void line(const Point *a,const Point *b) {
    float dx=b->x-a->x,dy=b->y-a->y;
    int n=1+larger(__builtin_fabsf(dx),__builtin_fabsf(dy));
    for(int i=0;i<=n;i++) {
        float t=(float)i/n;
        plot((int)(a->x+t*dx),(int)(a->y+t*dy),a->z+t*(b->z-a->z),0x0000ff);
    }
}
static void sphere(int slices,int stacks,float radius,int wire) {
    for(int i=0;i<=stacks;i++) {
        float sr,cr;
        sincos_turn(.5f*i/stacks,&sr,&cr);
        Point *p=rows[i&1],*prev=rows[1-(i&1)];
        for(int j=0;j<=slices;j++) {
            float st,ct;
            sincos_turn(j==slices?0:(float)j/slices,&st,&ct);
            float x=-st*sr,y=ct*sr*cos_x-cr*sx,z=ct*sr*sx+cr*cos_x;
            float size=radius*scale;
            p[j]=(Point){225+225*size*(x*cy+z*sy),200-200*size*y,
                         radius*(z*cy-x*sy),1024.f*j/slices,512.f*(stacks-i)/stacks};
            if (wire) {
                if (i) line(&prev[j],&p[j]);
                if (j) line(&p[j-1],&p[j]);
            } else if (i && j) {
                fill(&prev[j-1],&p[j-1],&prev[j]);
                fill(&prev[j],&p[j-1],&p[j]);
            }
        }
    }
}
static void readout(int y,const char *name,int value,int fraction) {
    char buf[24];
    int n=0;
    while (*name) buf[n++]=*name++;
    if (value<0) {buf[n++]='-';value=-value;}
    int d=1;
    while (d<=value/10) d*=10;
    do {buf[n++]='0'+value/d;value%=d;d/=10;} while(d);
    buf[n++]='.';
    if (fraction<0) {buf[n++]='0';buf[n++]='0';}
    else for(int place=100;place;place/=10) buf[n++]='0'+fraction/place%10;
    for(int k=0;k<n;k++) for(int j=0;j<9;j++) {
        unsigned ch=buf[k],bits=font[(ch/16*9+j)*16+ch%16];
        for(int i=0;i<8;i++) if (!(bits&(128>>i)))
            frame[(TOP+y+j)*W+5+k*8+i]=0xffff00;
    }
}
static void render(int x,int y,int zoom,int grid) {
    sincos_turn((x%360)/360.f,&sx,&cos_x);
    sincos_turn((y%360)/360.f,&sy,&cy);
    scale=zoom/20.f;
    for(int i=0;i<W*H;i++) {depth[i]=-2; frame[TOP*W+i]=0;}
    if (grid) {sphere(24,18,1,1);sphere(18,24,.995f,0);}
    else sphere(64,64,1,0);
    readout(5,"Scale: ",zoom/20,zoom%20*50);
    readout(15,"Rotate y: ",y,-1);
    readout(25,"Rotate x: ",x,-1);
    present(W,H+TOP);
}
void globe_main(void) {
    for(int i=0;i<W*TOP;i++) frame[i]=0xffffff;
    for(int b=0;b<4;b++) for(int i=0;i<441;i++)
        frame[(5+i/21)*W+5+30*b+i%21]=toolbar[b*441+i];
    int x=90,y=0,zoom=19,grid=1;
    render(x,y,zoom,grid);
    for(;;) {
        long e=native_call(15,3,-1,0,0);
        if (e<0) return;
        int button=-1;
        if (e&2) {
            unsigned click=click_event(),px=click&65535,py=click>>16;
            if (py>=5 && py<=25 && px>=5 && px<=115 && (px-5)%30<21)
                button=(px-5)/30;
        }
        if (e&1) {
            int scan=(key_event()>>8)&255;
            if (scan==1) return;
            else if (scan==75) y+=3;
            else if (scan==77) y-=3;
            else if (scan==72) x+=3;
            else if (scan==80) x-=3;
            else if (scan==13 || scan==78) button=2;
            else if (scan==12 || scan==74) button=3;
            else continue;
        } else if (button<0) continue;
        if (button==0 || button==1) grid=button==0;
        if (button==2 && zoom<100) zoom++;
        if (button==3 && zoom>2) zoom--;
        render(x,y,zoom,grid);
    }
}
