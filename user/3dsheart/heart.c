/* Caritas, Maciej Guba and Madis Kalme. Native port of the 3dsheart
 * rotation, lighting and software triangle routines. */
typedef struct { float x,y,z; } Vec;
typedef struct { unsigned short a,b,c; } Face;
typedef struct { float x,y,z,light,u,v,s,t; } Vertex;
#define HIDDEN __attribute__((visibility("hidden")))
extern HIDDEN const Vec mesh_points[];
extern HIDDEN const Face mesh_faces[];
extern HIDDEN unsigned frame[];
extern void heart_angle(int,float *,float *),present(int,int);
extern long native_call(long,long,long,long,long);
extern int click_event(void),key_event(void);
extern const unsigned char *glyphs(void);

enum { SIDE=350, WIDTH=430, TEX=512, MASK=TEX*TEX-1 };
static Vec normals[POINTS];
static Vertex world[POINTS],screen[POINTS];
static float depth[SIDE*SIDE],distance[FACES];
static int order[FACES],work[FACES];
static unsigned char bump[MASK+1],env[MASK+1];
static int axis,mode,fast,catmull,red,green,blue,move_x,move_y,move_z;
static float scale,sine,cosine;

static Vec difference(Vec a,Vec b) {
    return (Vec){a.x-b.x,a.y-b.y,a.z-b.z};
}
static Vec unit(Vec v) {
    float d=__builtin_sqrtf(v.x*v.x+v.y*v.y+v.z*v.z);
    return d>0?(Vec){v.x/d,v.y/d,v.z/d}:v;
}
static Vec model(int i) {
    Vec p=mesh_points[i];
    return (Vec){p.y,-p.z,-p.x};
}
static Vec rotate(Vec p) {
    if (axis==1) return (Vec){p.x*cosine+p.y*sine,p.y*cosine-p.x*sine,p.z};
    if (axis==2) return (Vec){p.x,p.y*cosine+p.z*sine,p.z*cosine-p.y*sine};
    return (Vec){p.x*cosine-p.z*sine,p.y,p.x*sine+p.z*cosine};
}
static void prepare(void) {
    for (int i=0;i<FACES;i++) {
        Face f=mesh_faces[i];
        Vec a=difference(model(f.b),model(f.a)),b=difference(model(f.c),model(f.b));
        Vec n=unit((Vec){a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x});
        int indices[]={f.a,f.b,f.c};
        for (int k=0;k<3;k++) {
            Vec *p=&normals[indices[k]];
            p->x+=n.x; p->y+=n.y; p->z+=n.z;
        }
    }
    for (int i=0;i<POINTS;i++) normals[i]=unit(normals[i]);
    unsigned short seed=0;
    for (int i=0;i<=MASK;i++) {
        seed+=0x9248;
        seed=(seed>>3)|(seed<<13);
        bump[i]=(seed*255)>>16;
        int x=i%TEX-256,y=i/TEX-256;
        int light=(int)((254-__builtin_sqrtf(x*x+y*y))*1.2f+0.5f);
        env[i]=light<0?0:light>254?254:light;
    }
    for (int pass=0;pass<4;pass++)
        for (int i=0;i<=MASK;i++)
            bump[i]=(bump[(i-1)&MASK]+bump[(i+1)&MASK]+
                     bump[(i-TEX)&MASK]+bump[(i+TEX)&MASK])/4;
}
enum { NEAR_Z=-499 };
static Vertex perspective(Vertex p) {
    float k=500.0f/(500+p.z);
    p.x=175-p.x*k;
    p.y=175+p.y*k;
    return p;
}
static void project(int angle) {
    heart_angle(angle,&sine,&cosine);
    for (int i=0;i<POINTS;i++) {
        Vec p=model(i),n=rotate(normals[i]);
        Vec q=rotate((Vec){p.x*scale,70+p.y*scale,p.z*scale});
        float z=q.z+move_z;
        world[i]=(Vertex){q.x+move_x-25,q.y+move_y-75,z,
            n.z<0?-n.z:0,255+255*n.x,255+255*n.y,170+p.y*8,p.z*8};
        screen[i]=z>=NEAR_Z?perspective(world[i]):world[i];
    }
}
static void sort_faces(void) {
    for (int i=0;i<FACES;i++) {
        Face f=mesh_faces[i];
        distance[i]=screen[f.a].z+screen[f.b].z+screen[f.c].z;
        order[i]=i;
    }
    for (int step=1;step<FACES;step*=2) {
        for (int l=0;l<FACES;l+=2*step) {
            int mid=l+step<FACES?l+step:FACES;
            int end=l+2*step<FACES?l+2*step:FACES;
            int a=l,b=mid;
            for (int j=l;j<end;j++)
                work[j]=(b==end || (a<mid && distance[order[a]]>=distance[order[b]]))
                        ?order[a++]:order[b++];
        }
        for (int i=0;i<FACES;i++) order[i]=work[i];
    }
}
static int min(int a,int b) { return a<b?a:b; }
static int max(int a,int b) { return a>b?a:b; }
static unsigned colour(int light) {
    return (light*red>>8)<<16 | (light*green>>8)<<8 | (light*blue>>8);
}
static void triangle(const Vertex *a,const Vertex *b,const Vertex *c) {
    if (!(a->light+b->light+c->light)) return;
    float x1=b->x-a->x,x2=c->x-a->x,y1=b->y-a->y,y2=c->y-a->y;
    float det=x1*y2-y1*x2;
    if (__builtin_fabsf(det)<0.001f) return;
    float db=y2/det,dc=-y1/det;
    int left=max(0,min(a->x,min(b->x,c->x)));
    int right=min(SIDE-1,max(a->x,max(b->x,c->x)));
    int top=max(0,min(a->y,min(b->y,c->y)));
    int bottom=min(SIDE-1,max(a->y,max(b->y,c->y)));
    unsigned flat=colour((a->light+b->light+c->light)*85);
    for (int y=top;y<=bottom;y++) {
        float px=left+0.5f-a->x,py=y+0.5f-a->y;
        float wb=(px*y2-py*x2)/det,wc=(py*x1-px*y1)/det;
        for (int x=left;x<=right;x++,wb+=db,wc+=dc) {
            float wa=1-wb-wc;
            if (wa<0 || wb<0 || wc<0) continue;
#define BLEND(field) (wa*a->field+wb*b->field+wc*c->field)
            if (catmull) {
                float z=BLEND(z);
                if (z>=depth[y*SIDE+x]) continue;
                depth[y*SIDE+x]=z;
            }
            unsigned rgb=flat;
            if (mode==1) rgb=colour(BLEND(light)*255);
            if (mode>=2) {
                int u=BLEND(u),v=BLEND(v);
                if (mode==3) {
                    int k=(int)BLEND(s)+TEX*(int)BLEND(t);
                    u+=bump[(k-1)&MASK]-bump[(k+1)&MASK];
                    v+=bump[(k-TEX)&MASK]-bump[(k+TEX)&MASK];
                }
                rgb=(unsigned)u<TEX && (unsigned)v<TEX?colour(env[v*TEX+u]):0;
            }
            frame[y*WIDTH+x]=rgb;
#undef BLEND
        }
    }
}
static void draw_face(Face f) {
    if (world[f.a].z>=NEAR_Z && world[f.b].z>=NEAR_Z && world[f.c].z>=NEAR_Z) {
        triangle(&screen[f.a],&screen[f.b],&screen[f.c]);
        return;
    }
    // Clip before perspective division. A single plane leaves at most four vertices.
    int indices[]={f.a,f.b,f.c},count=0;
    Vertex out[4];
    const Vertex *a=&world[f.c];
    for (int i=0;i<3;i++) {
        const Vertex *b=&world[indices[i]];
        if ((a->z<NEAR_Z)!=(b->z<NEAR_Z)) {
            float k=(NEAR_Z-a->z)/(b->z-a->z);
#define MIX(field) (a->field+k*(b->field-a->field))
            out[count++]=perspective((Vertex){MIX(x),MIX(y),NEAR_Z,MIX(light),
                                               MIX(u),MIX(v),MIX(s),MIX(t)});
#undef MIX
        }
        if (b->z>=NEAR_Z) out[count++]=screen[indices[i]];
        a=b;
    }
    for (int i=2;i<count;i++) triangle(out,out+i-1,out+i);
}
static void draw(int angle) {
    project(angle);
    for (int y=0;y<SIDE;y++) for (int x=0;x<SIDE;x++) {
        frame[y*WIDTH+x]=0;
        if (catmull) depth[y*SIDE+x]=1e6f;
    }
    if (!catmull) sort_faces();
    for (int i=0;i<FACES;i++) {
        Face f=mesh_faces[catmull?i:order[i]];
        draw_face(f);
    }
    present(WIDTH,SIDE);
}

typedef struct { unsigned char row,col,id; char title[11]; } Button;
static const Button controls[]={
    {0,0,2,"rotary"},{1,0,3,"shd. mode"},{2,0,4,"speed"},
    {3,0,5,"zoom out"},{4,0,6,"zoom in"},{5,0,0,"add vector"},
    {6,1,7,"y -"},{6,2,8,"z +"},{7,0,9,"x -"},{7,2,10,"x +"},
    {8,0,11,"z -"},{8,1,12,"y +"},{9,0,0,"main color"},
    {10,0,13,"r +"},{10,1,14,"g +"},{10,2,15,"b +"},
    {11,0,16,"r -"},{11,1,17,"g -"},{11,2,18,"b -"},
    {12,0,0,"catmull"},{13,0,19,"on/off"}
};
static int panel(int mouse) {
    int px=mouse&65535,py=(unsigned)mouse>>16;
    for (unsigned i=0;i<sizeof controls/sizeof *controls;i++) {
        const Button *b=controls+i;
        int x=360+20*b->col+(b->col==2),y=25+15*b->row;
        int w=(b->id>=7 && b->id<=18)?20:62;
        if (mouse>=0) {
            if (px>=x && px<x+w && py>=y && py<y+12) return b->id;
            continue;
        }
        if (b->id)
            for (int j=0;j<12;j++) for (int k=0;k<w;k++) frame[(y+j)*WIDTH+x+k]=0x6688dd;
        for (const char *s=b->title;*s;s++,x+=6) {
            const unsigned char *g=glyphs()+9*(unsigned char)*s;
            for (int j=0;j<9;j++) for (int k=0;k<6;k++)
                if (g[j]&(1<<k)) frame[(y+j+3)*WIDTH+x+k+2]=0xddeeff;
        }
    }
    return 0;
}
static void control(int id) {
    if (id==2) axis=(axis+1)%3;
    if (id==3) mode=(mode+1)%4;
    if (id==4) fast^=1;
    if (id==5 && scale>0.1f) scale*=0.7f;
    if (id==6 && scale<48) scale*=1.3f;
    if (id==7) move_y=max(-2000,move_y-10);
    if (id==8) move_z=min(2000,move_z+10);
    if (id==9) move_x=max(-2000,move_x-10);
    if (id==10) move_x=min(2000,move_x+10);
    if (id==11) move_z=max(-490,move_z-10);
    if (id==12) move_y=min(2000,move_y+10);
    if (id>=13 && id<=18) {
        int channel=(id-13)%3;
        int *value=channel==0?&red:channel==1?&green:&blue;
        if (id<16 && *value<245) *value+=10;
        if (id>=16 && *value>10) *value-=10;
    }
    if (id==19) catmull^=1;
}
void heart_main(void) {
    red=255; green=25; blue=35;
    scale=8; mode=2; catmull=1;
    prepare();
    panel(-1);
    int angle=0;
    for (;;) {
        draw(angle);
        angle=(angle+1)%360;
        long events=native_call(15,3,fast?0:4,0,0);
        if (events<0) return;
        if ((events&1) && (key_event()>>8)==1) return;
        if (events&2) control(panel(click_event()));
    }
}
