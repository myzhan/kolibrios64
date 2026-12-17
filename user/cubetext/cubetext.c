// Native port of programs/demos/cubetext by iadn. Original logo by Lrz.
#include <GL/gl.h>
#include <GL/glu.h>
#include <stddef.h>
enum { ACTIVITY=41 };
typedef unsigned char Byte;
typedef unsigned Pixel;
extern long native_call(long,long,long,long,long);
extern long acquire(void),show_full(int,Pixel *),present(int,int);
extern unsigned long clock_ticks(void);
extern int key_event(void);
extern void header_text(Pixel *,int,unsigned);
extern void tgl_open(Pixel *,int,int,void *,size_t);

static const float vertices[8][3]={
    {-1,1,1},{-1,-1,1},{1,-1,1},{1,1,1},
    {-1,1,-1},{-1,-1,-1},{1,-1,-1},{1,1,-1}
};
static const float uv[4][2]={{0,0},{1,0},{1,1},{0,1}};
static const Byte faces[6][8]={
    {0,1,2,3,3,0,1,2},{0,3,7,4,1,2,3,0},{4,7,6,5,2,3,0,1},
    {5,6,2,1,3,0,1,2},{7,3,2,6,3,0,1,2},{5,1,0,4,3,0,1,2}
};
static Byte pixels[256*256*3];

// Decode the embedded 256x256 RLE8 logo in bottom-up texture order.
// Its BMP file-size field contains the uncompressed size.
static int decode(const Byte *bmp,unsigned size) {
    if(size<1078) return 0;
    unsigned x=0,y=0,p=1078;
    while(p+2<=size) {
        unsigned run=bmp[p++],code=bmp[p++];
        if(!run && code==1) return y==256 || (y==255 && x==256);
        if(y>=256) return 0;
        if(!run && code==0) {x=0;y++;continue;}
        if(!run && code==2) {
            if(p+2>size) return 0;
            x+=bmp[p++];y+=bmp[p++];
            if(x>256 || y>=256) return 0;
            continue;
        }
        unsigned count=run?run:code;
        if(x+count>256 || (!run && p+count+(count&1)>size)) return 0;
        for(unsigned i=0;i<count;i++) {
            unsigned index=run?code:bmp[p++];
            const Byte *entry=bmp+54+index*4;
            Byte *dest=pixels+(y*256+x++)*3;
            dest[0]=entry[2];dest[1]=entry[1];dest[2]=entry[0];
        }
        if(!run) p+=count&1;
    }
    return 0;
}

static Pixel *setup(int w,int h,int top) {
    size_t frame_bytes=((size_t)w*h*4+15)&~15UL;
    size_t arena_bytes=(size_t)w*h*2+1048576;
    long address=native_call(13,57,frame_bytes+arena_bytes,0,0);
    if(address<=0) return NULL;
    Pixel *buffer=(Pixel *)address;
    tgl_open(buffer+w*top,w,h-top,(void *)(address+frame_bytes),arena_bytes);
    glEnable(GL_CULL_FACE);
    glEnable(GL_DEPTH_TEST);
    glClearDepth(1);
    glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_DECAL);
    glHint(GL_PERSPECTIVE_CORRECTION_HINT,GL_FASTEST);
    GLuint id;
    glGenTextures(1,&id);
    glBindTexture(GL_TEXTURE_2D,id);
    glTexImage2D(GL_TEXTURE_2D,0,3,256,256,0,GL_RGB,GL_UNSIGNED_BYTE,pixels);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_REPEAT);
    glEnable(GL_TEXTURE_2D);
    glViewport(0,0,w,h-top);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(50,(double)w/h,1,300);
    glMatrixMode(GL_MODELVIEW);
    return buffer;
}
static void render(float angle) {
    glLoadIdentity();
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    glTranslatef(0,0,-6);
    glRotatef(angle,1,0,0);
    glRotatef(2*angle,0,1,0);
    glRotatef(3*angle,0,0,1);
    for(unsigned i=0;i<6;i++) {
        glBegin(GL_QUADS);
        for(unsigned j=0;j<4;j++) {
            const float *t=uv[faces[i][j+4]],*v=vertices[faces[i][j]];
            glTexCoord2f(t[0],t[1]);
            glVertex3f(v[0],v[1],v[2]);
        }
        glEnd();
    }
}
int cube_main(const char *args,const Byte *bmp,unsigned size) {
    if(!decode(bmp,size)) return 1;
    int saver=args && args[0]=='@' && (args[1]|32)=='s' && (args[2]|32)=='s' && !args[3];
    long activity=-1;
    float angle=0;
    int full=saver;
    for(;;) {
        int w=400,h=400,top=saver?0:20;
        if(full) {
            long dim=acquire();
            if(dim<0) {if(saver) return 1;full=0;continue;}
            w=dim&65535;h=dim>>16;
        }
        Pixel *buffer=setup(w,h,top);
        if(!buffer) {
            if(!full || saver) return 1;
        } else {
            unsigned fps=0,count=0;
            unsigned long last=clock_ticks(),start=last;
            for(;;) {
                unsigned long now=clock_ticks();
                angle+=.001f+.1f*(now-last);
                if(angle>=360) angle-=360;
                last=now;
                if(now-start>=100) {fps=count*100/(now-start);start=now;count=0;}
                count++;
                render(angle);
                if(!saver) {
                    for(int i=0;i<w*top;i++) buffer[i]=0;
                    header_text(buffer,w,fps);
                }
                if(saver && activity==-1)
                    activity=native_call(13,ACTIVITY,0,0,0);
                if(full) {if(show_full(h,buffer)<0) break;}
                else present(w,h);
                long events=native_call(15,1,1,0,0);
                if(events&1) {
                    int scan=(key_event()>>8)&255;
                    if(saver) {
                        if(!(scan&128)) return 0;
                        // Enter may still be releasing after the Run dialog.
                        if(scan==0x9c) activity=native_call(13,ACTIVITY,0,0,0);
                    }
                    if(scan==1) return 0;
                    if(scan==33) break;
                }
                if(saver && native_call(13,ACTIVITY,0,0,0)!=activity) return 0;
            }
            glClose();
        }
        if(full) native_call(13,28,3,0,0);
        if(saver) return 1;
        full=!full;
    }
}
