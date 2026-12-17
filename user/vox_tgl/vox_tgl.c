// Native port of IgorA's TinyGL voxel viewer.
#include <GL/gl.h>
#include <stddef.h>
#include "tree.h"
#include "mesh.h"
extern long native_call(long,long,long,long,long),load_bounded(const char *,void *,long),clock_ticks(void);
extern unsigned long block_pointer(void);
extern int key_event(void);
extern void present(int,int),tgl_open(U *,int,int,void *,size_t);
extern const Byte *glyphs(void),*toolbar_pixels(void);
extern const char *choose_model(int);
enum { W=800,H=545,N=512 };
typedef struct {
    Tree tree;
    Mesh mesh;
    Byte file[CAP];
    U canvas[W*H],pixels[N*N];
    _Alignas(16) Byte arena[2*1024*1024];
} Viewer;
static Viewer *v;
U *frame;
static int loaded,light,box=1,spin,stats,thumb=8;
static float pitch=-30,yaw=180;
static const char *notice="F3: Open VOX";
static void text_at(int x,int y,const char *s) {
    for(;*s && x+6<W;s++,x+=6) {
        const Byte *g=glyphs()+9*(Byte)*s;
        for(int j=0;j<9;j++) for(int i=0;i<6;i++)
            if(g[j]&(1<<i)) frame[(y+j)*W+x+i]=0x181818;
    }
}
static void digits(int x,U n) {
    char b[12];int i=11;
    b[i]=0;
    do {b[--i]='0'+n%10;n/=10;} while(n);
    text_at(x,11,b+i);
}
static int tool_x(int i) {return 5+25*i+(i>=3?5:0);}
static void toolbar(void) {
    for(int i=0;i<W*30;i++) frame[i]=0xc8c8c8;
    const Byte *p=toolbar_pixels();
    for(int k=0;k<10;k++) {
        int left=tool_x(k);
        int gray=(k==5 && !light)||(k==6 && !box)||(k==7 && !spin);
        for(int y=0;y<21;y++) for(int x=0;x<21;x++) frame[(y+5)*W+left+x]=0xe7e7e7;
        for(int y=0;y<16;y++) for(int x=0;x<16;x++,p+=3)
            frame[(y+7)*W+left+2+x]=gray?((p[0]+p[1]+p[2])/3)*0x010101u:
                (U)((p[0]<<16)|(p[1]<<8)|p[2]);
    }
    if(loaded) {text_at(270,11,"Zoom");digits(301,v->tree.header[0]);}
    if(stats) {
        text_at(333,11,"Voxels:");digits(382,v->mesh.count);
        text_at(434,11,"Facets displayed:");digits(542,v->mesh.facets);
    }
    text_at(stats?602:333,11,notice);
}
static void lighting(void) {
    static float pos[]={0,0,2,1},white[]={.8f,.8f,.8f,1},gray[]={.3f,.3f,.3f,1};
    glLightfv(GL_LIGHT0,GL_POSITION,pos);
    glLightfv(GL_LIGHT0,GL_DIFFUSE,white);
    glLightfv(GL_LIGHT0,GL_SPECULAR,white);
    glColorMaterial(GL_FRONT,GL_AMBIENT_AND_DIFFUSE);
    glMaterialfv(GL_FRONT,GL_SPECULAR,gray);
    glMaterialf(GL_FRONT,GL_SHININESS,3);
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT,gray);
    glEnable(GL_COLOR_MATERIAL);glEnable(GL_LIGHT0);glEnable(GL_LIGHTING);
}
// Source (x,y,z) maps to (x,-z,-y) in the original vox_3d.inc.
static void vertex(U b,float x,float y,float z,float w) {
    glVertex3f(x+((b&1)?w:0),y-((b&4)?w:0),z-((b&2)?w:0));
}
static void render(float rx,float ry) {
    static const Byte corners[6][4]={{0,2,6,4},{1,5,7,3},{0,4,5,1},
                                        {2,3,7,6},{0,1,3,2},{4,6,7,5}};
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    if(!loaded) return;
    glLoadIdentity();
    glDisable(GL_LIGHTING);glDisable(GL_LIGHT0);
    glScalef(1.41421356f,1.41421356f,.70710678f);
    glRotatef(rx,1,0,0);glRotatef(ry,0,1,0);glRotatef(180,0,0,1);
    if(box) {
        glColor3f(.502f,.502f,.502f);
        glBegin(GL_LINES);
        for(U a=1;a<=4;a*=2) for(U b=0;b<8;b++) if(!(a&b)) {
            vertex(b,-.5f,.5f,.5f,1);vertex(b|a,-.5f,.5f,.5f,1);
        }
        glEnd();
    }
    if(light) {
        glPushMatrix();glLoadIdentity();lighting();glPopMatrix();
    }
    float scale=1.f/(1u<<v->tree.header[0]);
    glBegin(GL_QUADS);
    for(U i=0;i<v->mesh.count;i++) {
        const Cell *p=v->mesh.cells+i;
        if(!p->faces) continue;
        float x=p->x*scale-.5f,y=.5f-p->z*scale,z=.5f-p->y*scale,w=p->width*scale;
        glColor3f((p->color>>16)/255.f,((p->color>>8)&255)/255.f,(p->color&255)/255.f);
        for(U f=0;f<6;f++) if(p->faces&(1u<<f)) {
            for(int j=0;j<4;j++) {
                U b=corners[f][j];
                if(light) glNormal3f(normal_component(p,f,b,0),-normal_component(p,f,b,2),
                                    -normal_component(p,f,b,1));
                vertex(b,x,y,z,w);
            }
        }
    }
    glEnd();
}
static void main_view(void) {
    render(pitch,yaw);
    for(int y=0;y<N;y++) for(int x=0;x<N;x++) frame[(30+y)*W+5+x]=v->pixels[y*N+x];
}
static void next_thumbnail(void) {
    render(-30,(180+45*thumb)%360);
    int left=530+(thumb%2)*128,top=30+(thumb/2)*128;
    for(int y=0;y<128;y++) for(int x=0;x<128;x++) {
        U r=0,g=0,b=0;
        for(int j=0;j<4;j++) for(int i=0;i<4;i++) {
            U c=v->pixels[(y*4+j)*N+x*4+i];
            r+=(c>>16)&255;g+=(c>>8)&255;b+=c&255;
        }
        frame[(top+y)*W+left+x]=((r>>4)<<16)|((g>>4)<<8)|(b>>4);
    }
    thumb++;
}
static void rebuild(void) {
    mesh_build(&v->tree,&v->mesh);
    thumb=0;
    for(int y=30;y<542;y++) for(int x=530;x<786;x++) frame[y*W+x]=0;
}
static void open_model(const char *path) {
    if(!path || !*path) return;
    long bytes=load_bounded(path,v->file,CAP);
    if(bytes<0 || !decode_tree(&v->tree,v->file,bytes)) {notice="Invalid VOX";return;}
    int n=0;
    while(path[n]) n++;
    if(n>62) {path+=n-62;n=62;}
    native_call(13,35,(long)path,n,0);
    loaded=1;pitch=-30;yaw=180;notice="";rebuild();
}
static void tool(int k) {
    notice="";
    if(k==0) {pitch=-30;yaw=180;}
    if(k==1) open_model(choose_model(0));
    if(k==2 && loaded) {
        const char *path=choose_model(1);
        if(path) {
            U n=encode_tree(&v->tree,v->file);
            notice=native_call(11,0,(long)path,(long)v->file,n)?"Save failed":"Saved";
        }
    }
    if((k==3 || k==4) && loaded) {
        int z=v->tree.header[0]+(k==3?1:-1);
        if(z>=1 && z<=VOX_LEVELS) {v->tree.header[0]=z;rebuild();}
    }
    if(k==5) light^=1;
    if(k==6) box^=1;
    if(k==7) spin^=1;
    if(k==8) stats^=1;
    if(k==9 && loaded) thumb=0;
}
static int drag,old_x,old_y;
static int pointer(void) {
    unsigned long e=block_pointer();
    U buttons=e>>32;
    int x=e&65535,y=(e>>16)&65535;
    if((U)e==~0u) {drag=0;return 0;}
    if(buttons&256) {
        drag=0;
        if(y>=5 && y<26) for(int k=0;k<10;k++)
            if(x>=tool_x(k) && x<tool_x(k)+21) {tool(k);return 1;}
        if(x>=5 && x<517 && y>=30 && y<542) {drag=1;old_x=x;old_y=y;}
    }
    if(!drag) return 0;
    if(!(buttons&1)) drag=0;
    if(x==old_x && y==old_y) return 0;
    pitch+=(old_y-y)*180.f/N;yaw+=(old_x-x)*180.f/N;
    old_x=x;old_y=y;
    return 1;
}
void voxel_main(const char *arg) {
    long base=native_call(13,57,sizeof(Viewer),0,0);
    if(base<0) return;
    v=(Viewer *)base;frame=v->canvas;
    for(int i=0;i<W*H;i++) frame[i]=0xc8c8c8;
    tgl_open(v->pixels,N,N,v->arena,sizeof v->arena);
    glViewport(0,0,N,N);glEnable(GL_DEPTH_TEST);glEnable(GL_NORMALIZE);
    glClearColor(0,0,0,0);glShadeModel(GL_SMOOTH);
    open_model(arg);
    int redraw=1;
    long last=clock_ticks();
    for(;;) {
        if(redraw) main_view();
        else if(thumb<8) next_thumbnail();
        toolbar();present(W,H);
        long delay=last+50-clock_ticks();
        long e=native_call(15,3,drag?1:thumb<8?0:spin?(delay>0?delay:0):-1,0,0);
        if(e<0) return;
        redraw=0;
        if(e&1) {
            int k=(key_event()>>8)&255;
            if(k==1) return;
            if(k==60 || k==61) tool(k==60?2:1);
            if(k==72 || k==80) pitch+=k==72?3:-3;
            if(k==75 || k==77) yaw+=k==75?3:-3;
            if(k==13 || k==12) tool(k==13?3:4);
            redraw=1;
        }
        if((e&2) || drag) redraw|=pointer();
        long now=clock_ticks();
        if(!spin) last=now;
        else if(now-last>=50) {yaw-=3;last=now;redraw=1;}
    }
}
