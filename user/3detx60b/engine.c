// SPDX-License-Identifier: NOASSERTION
// Pavlushin Evgeni's 3DETX60B (2004-05), based on Mikolaj Felix's tex3.
// K64 port of the fixed-point terrain, models and textured scan converter.
typedef unsigned char Byte;
typedef unsigned int Pixel;
typedef struct { int x,y,z; } Vec;
typedef struct { int a,b,c,t; } Face;
typedef struct { int vertices,faces; Vec v[20]; Face f[22]; } Mesh;
typedef struct { Vec origin,rotation; const Mesh *mesh; } Model;
#include "models.h"
enum { W=800,H=600, SIDE=64, PITCH=65, TILE=100, MAP=128, PERIOD=MAP*TILE,
       ONE=65536, END_UV=32*ONE-1, MIP_PIXELS=1365, COUNT=40 };
typedef struct {
    Pixel palette[256];
    Byte height[129*129],material[128*128],index[256],tiles[];
} Assets;
typedef struct {
    Pixel texture[256][MIP_PIXELS],water[1024];
    unsigned short depth[W*H];
    Vec ground[PITCH*PITCH],camera,view,world;
    Model model[COUNT];
    int phase,autorotate,mipmap,bias,paused,hud,triangles;
    Byte held[128],pressed[128];
} Scene;
static Scene *s;
static Pixel *screen;
static const Assets *art;

static inline int min(int a,int b) {return a<b?a:b;}
static inline int max(int a,int b) {return a>b?a:b;}
static inline int wrap(int x) {return x<0?x+PERIOD:x>=PERIOD?x-PERIOD:x;}
static int delta(int x) {return wrap(x+PERIOD/2)-PERIOD/2;}
static void texgen(Pixel *p) {
    // Each level follows its parent in a 32,16,8,4,2,1 chain.
    for(int side=32;side>1;side/=2) {
        Pixel *q=p+side*side;
        for(int y=0;y<side;y+=2) for(int x=0;x<side;x+=2) {
            Pixel *b=p+y*side+x;
            Pixel rb=0,g=0;
            for(int i=0;i<4;i++) {
                Pixel v=b[(i/2)*side+i%2];
                rb+=v&0xff00ff;g+=v&0xff00;
            }
            *q++=((rb>>2)&0xff00ff)|((g>>2)&0xff00);
        }
        p+=side*side;
    }
}
static void wave(void) {
    static const int amplitude[32]={0,0,1,1,1,1,1,1,2,1,1,1,1,1,1,0,
                                    0,0,-1,-1,-1,-1,-1,-1,-2,-1,-1,-1,-1,-1,-1,0};
    Pixel *p=s->texture[1];
    for(int y=0;y<32;++y) for(int x=0;x<32;++x) {
        int u=(amplitude[(s->phase+y)&31]-x)&31;
        int v=(amplitude[(s->phase+x)&31]-y)&31;
        p[32*y+x]=s->water[32*v+u];
    }
    s->phase=(s->phase+1)&31;
    texgen(p);
}
static int random_tile(unsigned *seed) {
    *seed=*seed*1664525u+1013904223u;
    return ((int)((*seed>>16)%20)-10)*TILE+TILE/2;
}
static void init(Scene *state,Pixel *canvas,const Assets *source) {
    s=state;screen=canvas;art=source;
    s->camera.z=-400;s->hud=1;
    for(int i=0;i<256;i++) {
        const Byte *p=art->tiles+art->index[i]*1024;
        for(int j=0;j<1024;j++) s->texture[i][j]=art->palette[p[j]];
        texgen(s->texture[i]);
    }
    for(int j=0;j<1024;j++) s->water[j]=s->texture[1][j];
    unsigned seed=0x3de60b;
    for(int i=0;i<COUNT;i++) {
        if(i<12) s->model[i]=initial[i];
        else {
            int x=random_tile(&seed),y=random_tile(&seed);
            s->model[i]=(Model){{x,y,-170},{0,0,0},&tree};
        }
    }
}

// Preserve GetSinCos's 256 steps and signed arithmetic shifts.
static inline void turn(int *a,int *b,int angle) {
    int sn=sine[angle&255],cs=sine[(angle+64)&255];
    int x=(*a*cs-*b*sn)>>8;
    *b=(*a*sn+*b*cs)>>8;
    *a=x;
}
static Vec rotate(Vec p,Vec a) {
    turn(&p.y,&p.z,a.x);
    turn(&p.x,&p.z,a.y);
    turn(&p.x,&p.y,a.z);
    return p;
}
static Vec project(Vec p) {
    turn(&p.x,&p.y,s->view.z);
    turn(&p.y,&p.z,s->view.x);
    turn(&p.x,&p.z,s->view.y);
    p=rotate(p,s->world);
    if(p.z>=10) {
        p.x=W/2+p.x*256/p.z;
        p.y=H/2+p.y*256/p.z;
    }
    return p;
}

typedef struct {Vec p;int u,v;} Vertex;
typedef struct {long x;int z,u,v;} Scan;
typedef struct {Scan pos,step;} Edge;
static Edge edge(Vertex a,Vertex b,int start) {
    int dy=b.p.y-a.p.y;
    Scan step={(long)(b.p.x-a.p.x)*ONE/dy,(b.p.z-a.p.z)*ONE/dy,
               (b.u-a.u)/dy,(b.v-a.v)/dy};
    int skip=start-a.p.y;
    Scan pos={(long)a.p.x*ONE+step.x*skip,a.p.z*ONE+step.z*skip,
              a.u+step.u*skip,a.v+step.v*skip};
    return (Edge){pos,step};
}
static void advance(Edge *e) {
    e->pos.x+=e->step.x;e->pos.z+=e->step.z;
    e->pos.u+=e->step.u;e->pos.v+=e->step.v;
}
static inline void horizontal(int y,Scan a,Scan b,const Pixel *texture,int level) {
    if(a.x>b.x) {Scan tmp=a;a=b;b=tmp;}
    int x0=a.x>>16,x1=b.x>>16;
    if(x0>=W || x1<0 || x1==x0) return;
    int n=x1-x0,du=(b.u-a.u)/n,dv=(b.v-a.v)/n,dz=(b.z-a.z)/n;
    int skip=max(0,-x0);
    int u=a.u+du*skip,v=a.v+dv*skip,z=a.z+dz*skip;
    int first=y*W+max(x0,0),last=y*W+min(x1,W-1);
    for(int i=first;i<=last;i++,u+=du,v+=dv,z+=dz) {
        if((z>>16)>s->depth[i]) continue;
        s->depth[i]=z>>16;
        // The original Y texture coordinate is the contiguous one.
        screen[i]=texture[((u>>(16+level))<<(5-level))+(v>>(16+level))];
    }
}
static void half_triangle(Vertex first,Vertex last,Vertex a,Vertex b,
                          const Pixel *tex,int level) {
    int y=max(a.p.y,0),stop=min(b.p.y,H);
    if(y>=stop) return;
    Edge l=edge(first,last,y),r=edge(a,b,y);
    for(;y<stop;y++,advance(&l),advance(&r))
        horizontal(y,l.pos,r.pos,tex,level);
}
static void triangle(Vec p,Vec q,Vec r,int material,int flip) {
    if(p.z<10 || q.z<10 || r.z<10) return;
    int x0=min(p.x,min(q.x,r.x)),x1=max(p.x,max(q.x,r.x));
    int y0=min(p.y,min(q.y,r.y)),y1=max(p.y,max(q.y,r.y));
    if(x1<0 || x0>=W || y1<=0 || y0>=H || x0==x1 || y0==y1) return;
    Vertex a={p,0,0},b={q,flip?END_UV:0,flip?0:END_UV},c={r,END_UV,END_UV};
    if(a.p.y>c.p.y) {Vertex t=a;a=c;c=t;}
    if(b.p.y>c.p.y) {Vertex t=b;b=c;c=t;}
    if(a.p.y>b.p.y) {Vertex t=a;a=b;b=t;}
    int level=0;
    const Pixel *tex=s->texture[material];
    if(s->mipmap) {
        int span=max(x1-x0,y1-y0);
        while(level<5 && span<(32>>level)) level++;
        level=max(0,min(5,level+s->bias));
        for(int i=0;i<level;i++) tex+=1024>>(2*i);
    }
    s->triangles++;
    half_triangle(a,c,a,b,tex,level);
    half_triangle(a,c,b,c,tex,level);
}

static void render(void) {
    __builtin_memset(screen,0,W*H*sizeof *screen);
    __builtin_memset(s->depth,255,sizeof s->depth);
    s->triangles=0;
    Vec cam=s->camera;
    int ox=(cam.x+TILE/2)/TILE,oy=(cam.y+TILE/2)/TILE;
    int dx=cam.x-ox*TILE,dy=cam.y-oy*TILE;
    // Keep the 129th endpoint on each edge and wrap subsequent sectors.
    for(int j=0;j<PITCH;j++) for(int i=0;i<PITCH;i++) {
        int x=ox+i,y=oy+j;
        if(x>MAP) x-=MAP;
        if(y>MAP) y-=MAP;
        Vec p={(i-SIDE/2)*TILE-dx,(j-SIDE/2)*TILE-dy,art->height[y*129+x]-cam.z};
        s->ground[j*PITCH+i]=project(p);
    }
    for(int j=0;j<SIDE;j++) for(int i=0;i<SIDE;i++) {
        int id=art->material[((oy+j)&127)*128+((ox+i)&127)];
        Vec *p=s->ground+j*PITCH+i;
        triangle(p[0],p[1],p[PITCH+1],id,0);
        triangle(p[0],p[PITCH],p[PITCH+1],id,1);
    }
    for(int i=COUNT-1;i>=0;i--) {
        const Model *model=&s->model[i];
        const Mesh *mesh=model->mesh;
        Vec points[20];
        for(int j=0;j<mesh->vertices;j++) {
            Vec p=rotate(mesh->v[j],model->rotation);
            p.x=delta(p.x-model->origin.x-cam.x);
            p.y=delta(p.y-model->origin.y-cam.y);
            p.z-=model->origin.z+cam.z;
            points[j]=project(p);
        }
        for(int j=0;j<mesh->faces;j++) {
            Face f=mesh->f[j];
            triangle(points[f.a],points[f.b],points[f.c],(f.t<0?-f.t:f.t)-1,f.t<0);
        }
    }
}

static int down(int key) {return s->held[key] || s->pressed[key];}
static int axis(int plus,int minus) {return down(plus)-down(minus);}
static void key(unsigned scan) {
    int k=scan&127;
    if(scan&128) s->held[k]=0;
    else {
        if(!s->held[k]) s->pressed[k]=1;
        s->held[k]=1;
    }
}
static void controls(void) {
    if(s->pressed[30]) s->autorotate^=1; // A
    if(s->pressed[23]) s->mipmap^=1; // I
    if(s->pressed[57]) s->paused^=1;
    if(s->pressed[35]) s->hud^=1;
    s->bias=max(-5,min(5,s->bias+axis(20,21)));
    int auto_step=s->autorotate && !s->paused;
    s->world.x=(s->world.x+axis(31,32)+auto_step)&255;
    s->world.y=(s->world.y+axis(18,45)+auto_step)&255;
    s->world.z=(s->world.z+axis(44,46)+auto_step)&255;
    if(down(22)) s->world=(Vec){0,0,0};
    s->view.z=(s->view.z+axis(75,77))&255;
    s->view.x=(s->view.x+axis(79,81))&255;
    s->view.y=(s->view.y+axis(71,73))&255;
    int move=axis(80,72);
    s->camera.x=wrap(s->camera.x+axis(26,27)+move*(sine[s->view.z]>>4));
    s->camera.y=wrap(s->camera.y+move*(sine[(s->view.z+64)&255]>>4));
    s->camera.z=max(-3200,min(200,s->camera.z+25*axis(17,19)));
    __builtin_memset(s->pressed,0,sizeof s->pressed);
}
static void animate(void) {
    if(s->paused) return;
    s->model[0].rotation.z=(s->model[0].rotation.z+1)&255;
    wave();
}

#ifndef HOST_PROBE
extern const Assets scene_data __attribute__((visibility("hidden")));
extern long etx_call(long,long,long,long,long);
extern unsigned long etx_ticks(void);
extern void draw_text(int,int,Pixel,const char *),present_canvas(void);
static void number(int x,int y,int n) {
    char buf[16];
    char *p=buf+15;
    *p=0;
    int v=n<0?-n:n;
    do {*--p='0'+v%10;v/=10;} while(v);
    if(n<0) *--p='-';
    draw_text(x,y,0xffffff,p);
}
static void overlay(int fps) {
    __builtin_memset(screen,0,W*20*4);
    draw_text(8,2,0x00ff00,"FPS      Triangles        Camera");
    number(40,2,fps);
    number(160,2,s->triangles);
    number(272,2,s->camera.x);
    number(328,2,s->camera.y);
    number(384,2,s->camera.z);
    draw_text(448,2,0x00ff00,s->autorotate?"Auto on":"Auto off");
    draw_text(536,2,0x00ff00,s->mipmap?"Mip on":"Mip off");
    number(608,2,s->bias);
    draw_text(648,2,0xffffff,s->paused?"Paused":"Running");
    draw_text(728,2,0x00ff00,"H hide");
    __builtin_memset(screen+W*(H-36),0,W*36*4);
    draw_text(8,H-35,0xdddddd,"Arrows move/turn   W/R height   [ ] slide   Num 1/3 7/9 tilt   A auto   Space pause   Esc quit");
    draw_text(8,H-18,0x00ff00,"S/D E/X Z/C rotate   U reset angles   I mipmaps   T/Y mip bias   H hide controls");
}
void engine(void) {
    long heap=etx_call(13,57,sizeof(Scene),0,0);
    if(heap<=0) return;
    init((Scene *)heap,(Pixel *)0x100600000UL,&scene_data);
    int fps=0,frames=0;
    unsigned long since=etx_ticks(),next=since;
    for(;;) {
        unsigned long now=etx_ticks();
        // Drain queued transitions before advancing the camera. Even a
        // press and release arriving in one slow frame counts as a step.
        long e=etx_call(15,1|2048|(1<<25),now<next?next-now:0,0,0);
        if(e<0) return;
        if(e&(1<<25)) {
            __builtin_memset(s->held,0,sizeof s->held);
            __builtin_memset(s->pressed,0,sizeof s->pressed);
        }
        if(e&1) {
            unsigned scan=etx_call(2,0,0,0,0);
            if(scan==1) return;
            key(scan);
            continue;
        }
        now=etx_ticks();
        if(now<next && !(e&2048)) continue;
        next=now+3;
        if(now-since>=100) {
            fps=frames*100/(now-since);
            frames=0;since=now;
        }
        controls();
        render();
        if(s->hud) overlay(fps);
        present_canvas();
        animate();
        frames++;
    }
}
#endif
