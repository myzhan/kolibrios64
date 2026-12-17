// Native md2View. Config syntax follows iadn's md2.cfg in the distribution.
#include <GL/gl.h>
#include <stddef.h>
typedef unsigned char Byte;
typedef unsigned int U;
typedef struct {float x,y,z;} Vec;
typedef struct {
    Byte *file,*skin;
    U step,verts,texcoords,faces,frames,st,tris,poses,sw,sh,texture;
} Model;
enum { MAX_MODELS=8, PATH=512, STORAGE=8*1024*1024, SKIN=256*256*3 };
extern long native_call(long,long,long,long,long),clock_ticks(void),acquire_screen(void);
extern long upload_band(void *,int,int);
extern int key_event(void);
extern void present(int,int),tgl_open(U *,int,int,void *,size_t);
extern const Byte *glyphs(void);
extern __attribute__((visibility("hidden"))) U frame[];
static Model models[MAX_MODELS];
static char config[8193],base[PATH],path[PATH],skinpath[PATH];
static Byte *heap;
static U used,count,*pixels;
static int width,height,full,mode,yaw,pitch,show,paused;
static float center[3],radius;
static Vec points[4096];
static Byte row[4096];

static U word(const Byte *p) {return p[0]|p[1]<<8;}
static U dword(const Byte *p) {return word(p)|(word(p+2)<<16);}
static float real(const Byte *p) {
    union {U i;float f;} v={dword(p)};
    return v.f;
}
static int join(char *out,const char *folder,const char *name) {
    U n=0;
    while (*folder && n<PATH-1) out[n++]=*folder++;
    while (*name=='/') name++;
    while (*name && n<PATH-1) {
        out[n++]=*name=='\\'?'/':*name;
        name++;
    }
    out[n]=0;
    return !*name && !*folder;
}
static char *leaf(char *path) {
    char *s=path;
    for (;*path;path++) if (*path=='/' || *path=='\\') s=path+1;
    return s;
}
static U readfile(const char *name,void *out,U cap) {
    long fd=native_call(4,(long)name,0,0,0);
    if(fd<0) return 0;
    long n=native_call(7,fd,0,2,0);
    if(n<=0 || n>cap || native_call(7,fd,0,0,0)!=0 ||
       native_call(5,fd,(long)out,n,0)!=n) n=0;
    native_call(6,fd,0,0,0);
    return n;
}
// Decode one 8-bit plane. Respect row padding and the trailing VGA palette.
static int pcx(Byte *out,const Byte *b,U n) {
    if(n<897 || b[0]!=10 || b[2]!=1 || b[3]!=8 || b[65]!=1 || b[n-769]!=12) return 0;
    U w=word(b+8)+1-word(b+4),h=word(b+10)+1-word(b+6),stride=word(b+66);
    if(!w || w>stride || stride>sizeof row || !h || h>4096) return 0;
    const Byte *palette=b+n-768;
    U cursor=128,dy=0;
    for (U y=0;y<h;y++) {
        for(U x=0;x<stride;) {
            if(cursor>=n-769) return 0;
            U c=b[cursor++],run=1;
            if(c>=192) {
                run=c&63;
                if(!run || run>stride-x || cursor>=n-769) return 0;
                c=b[cursor++];
            }
            while(run--) row[x++]=c;
        }
        while(dy<256 && dy*h/256==y) {
            for(U x=0;x<256;x++) {
                const Byte *rgb=palette+3*row[x*w/256];
                for(int k=0;k<3;k++) *out++=rgb[k];
            }
            dy++;
        }
    }
    return 1;
}
static int span(U n,U off,U num,U stride) {
    return off>=68 && off<=n && stride && num<=(n-off)/stride;
}
static int load_md2(const char *name,const char *texture) {
    if(count==MAX_MODELS || !join(path,base,name)) return 0;
    Model *m=&models[count];
    Byte *b=m->file=heap+used;
    U n=readfile(path,b,STORAGE-used);
    if(n<68 || dword(b)!=0x32504449 || dword(b+4)!=8) return 0;
    U end=dword(b+64);
    if(end>n || end<68) return 0;
    m->sw=dword(b+8);m->sh=dword(b+12);m->step=dword(b+16);
    m->verts=dword(b+24);m->texcoords=dword(b+28);m->faces=dword(b+32);
    m->frames=dword(b+40);m->st=dword(b+48);m->tris=dword(b+52);m->poses=dword(b+56);
    if(!m->sw || !m->sh || !m->verts || m->verts>4096 || !m->frames ||
       !m->faces || m->faces>8192 || m->step<40+4*m->verts ||
       !span(end,m->poses,m->frames,m->step) || !span(end,m->st,m->texcoords,4) ||
       !span(end,m->tris,m->faces,12)) return 0;
    for(U i=0;i<m->faces;i++) for(U j=0;j<3;j++) {
        const Byte *t=b+m->tris+i*12+2*j;
        if(word(t)>=m->verts || word(t+6)>=m->texcoords) return 0;
    }
    for(U f=0;f<m->frames;f++) for(U i=0;i<6;i++) {
        float x=real(b+m->poses+f*m->step+4*i);
        if(!(x>=-100000 && x<=100000)) return 0;
    }
    used+=(n+15)&~15u;
    if(used>STORAGE-SKIN) return 0;
    int explicit_skin=texture!=NULL;
    char embedded[65];
    if(!texture && dword(b+20)) {
        U offset=dword(b+44);
        if(!span(end,offset,dword(b+20),64)) return 0;
        for(int i=0;i<64;i++) embedded[i]=b[offset+i];
        embedded[64]=0;
        texture=leaf(embedded);
    }
    if(texture && *texture) {
        *leaf(path)=0;
        if(!join(skinpath,leaf((char *)texture)==texture?path:base,texture)) return 0;
        Byte *raw=heap+used+SKIN;
        U bytes=readfile(skinpath,raw,STORAGE-used-SKIN);
        if(bytes && pcx(heap+used,raw,bytes)) {
            m->skin=heap+used;
            used+=SKIN;
        } else if(explicit_skin || bytes) return 0;
    }
    count++;
    return 1;
}
static char *token(char **line) {
    char *p=*line;
    while(*p==' ' || *p=='\t') p++;
    if(!*p || *p=='#') return NULL;
    char *s=p;
    while(*p && *p!=' ' && *p!='\t' && *p!='#') p++;
    if(*p=='#') *p=0;
    if(*p) *p++=0;
    *line=p;
    return s;
}
static int scene(const char *arg) {
    const char *folder="/KOLIBRIOS/3D/MD2VIEW/";
    if(!*arg) arg="md2.cfg";
    if(!join(base,*arg=='/'?"/":folder,arg)) return 0;
    char *file=leaf(base);
    U len=0;
    while(file[len]) len++;
    if(len>=4 && file[len-4]=='.' && (file[len-3]|32)=='m' &&
       (file[len-2]|32)=='d' && file[len-1]=='2') {
        if(!join(config,"",file)) return 0;
        *file=0;
        return load_md2(config,NULL);
    }
    U n=readfile(base,config,sizeof config-1);
    if(!n) return 0;
    *file=0;
    config[n]=0;
    for(char *p=config;*p;) {
        char *line=p;
        while(*p && *p!='\r' && *p!='\n') p++;
        if(*p) *p++=0;
        char *model=token(&line);
        if(model && !load_md2(model,token(&line))) return 0;
    }
    return count!=0;
}
static void fit(void) {
    float lo[]={1e9f,1e9f,1e9f},hi[]={-1e9f,-1e9f,-1e9f};
    for(U i=0;i<count;i++) {
        Model *m=models+i;
        Byte *p=m->file+m->poses;
        for(U j=0;j<m->verts;j++) for(U k=0;k<3;k++) {
            float v=p[40+4*j+k]*real(p+4*k)+real(p+12+4*k);
            if(v<lo[k]) lo[k]=v;
            if(v>hi[k]) hi[k]=v;
        }
    }
    radius=.001f;
    for(U k=0;k<3;k++) {
        center[k]=(lo[k]+hi[k])*.5f;
        if(hi[k]-lo[k]>radius) radius=hi[k]-lo[k];
    }
}
static int setup(int w,int h,int fullscreen) {
    long area=(long)w*h;
    long arena_bytes=area*2+count*262144+524288;
    long extra=fullscreen?area*4:0;
    if(w<=0 || h<=0 || STORAGE+extra+arena_bytes>64*1024*1024) return 0;
    long address=native_call(13,57,STORAGE+extra+arena_bytes,0,0);
    if(address!=(long)heap) return 0;
    full=fullscreen;
    width=w;height=h;
    pixels=full?(U *)(heap+STORAGE):frame;
    tgl_open(pixels,w,h,heap+STORAGE+extra,arena_bytes);
    glViewport(0,0,w,h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    double ratio=(double)w/h;
    glFrustum(-ratio,ratio,-1,1,2.5,24);
    glMatrixMode(GL_MODELVIEW);
    glEnable(GL_DEPTH_TEST);
    glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_DECAL);
    for(U i=0;i<count;i++) if(models[i].skin) {
        glGenTextures(1,&models[i].texture);
        glBindTexture(GL_TEXTURE_2D,models[i].texture);
        glTexImage2D(GL_TEXTURE_2D,0,3,256,256,0,GL_RGB,GL_UNSIGNED_BYTE,models[i].skin);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
    }
    return 1;
}
static void toggle(void) {
    if(full) {
        native_call(13,28,3,0,0);
        setup(480,400,0);
    } else {
        long size=acquire_screen();
        if(size>=0 && !setup(size&65535,size>>16,1)) native_call(13,28,3,0,0);
    }
}
static void mesh(Model *m,U tick) {
    U index=tick/10%m->frames,next=(index+1)%m->frames;
    Byte *a=m->file+m->poses+index*m->step,*b=m->file+m->poses+next*m->step;
    float t=(tick%10)*.1f,sa[3],sb[3],offset[3];
    for(int k=0;k<3;k++) {
        sa[k]=(1-t)*real(a+k*4)/radius;
        sb[k]=t*real(b+k*4)/radius;
        offset[k]=((1-t)*real(a+12+4*k)+t*real(b+12+4*k)-center[k])/radius;
    }
    for(U i=0;i<m->verts;i++) {
        float v[3];
        for(int k=0;k<3;k++) {
            float x=sa[k]*a[40+4*i+k]+sb[k]*b[40+4*i+k]+offset[k];
            if(x>8 || x< -8) return;
            v[k]=x;
        }
        points[i]=(Vec){v[0],v[1],v[2]};
    }
    if(!mode && m->skin) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D,m->texture);
    } else glDisable(GL_TEXTURE_2D);
    glColor3f(1,1,1);
    glBegin(GL_TRIANGLES);
    for(U i=0;i<m->faces;i++) for(int k=0;k<3;k++) {
        Byte *f=m->file+m->tris+i*12+k*2;
        Vec *v=points+word(f);
        Byte *st=m->file+m->st+4*word(f+6);
        float u=(short)word(st)/(float)m->sw,s=(short)word(st+2)/(float)m->sh;
        if (u<0 || u>1) u=0;
        if (s<0 || s>1) s=0;
        glTexCoord2f(u,s);
        glVertex3f(v->x,v->y,v->z);
    }
    glEnd();
}
static void text(int x,int y,const char *s) {
    for(;*s && x+6<=width;s++,x+=6) {
        const Byte *g=glyphs()+9*(Byte)*s;
        for(int j=0;j<9 && y+j<height;j++) for(int i=0;i<6;i++)
            if(g[j]&(1<<i)) pixels[(y+j)*width+x+i]=0xffffff;
    }
}
static void draw(U tick,U fps) {
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    glTranslatef(0,0,-4);
    glRotatef(pitch-90,1,0,0);
    glRotatef(yaw-90,0,0,1);
    glScalef(2.35f,2.35f,2.35f);
    glPolygonMode(GL_FRONT_AND_BACK,mode==1?GL_LINE:mode==2?GL_POINT:GL_FILL);
    for(U i=0;i<count;i++) mesh(models+i,tick);
    if(show) {
        char value[]="FPS: 000";
        for(int i=7;i>=5;i--) {value[i]='0'+fps%10;fps/=10;}
        text(6,5,value);
        text(6,16,"ESC - exit");
        text(6,27,"<-/->,Up/Down camera, F full screen, T text, S/L/P render mode");
    }
    if(!full) present(width,height);
    else {
        for(int y=0;y<height;y+=128)
            if(upload_band(pixels+y*width,y,height-y<128?height-y:128)<0) {toggle();return;}
        if(native_call(13,28,2,0,0)<0) toggle();
    }
}
void md2_main(const char *arg) {
    heap=(Byte *)native_call(13,57,STORAGE,0,0);
    if((long)heap<0 || !scene(arg) || !setup(480,400,0)) {
        pixels=frame;width=480;height=400;
        text(10,12,"Unable to load MD2 model, configuration or PCX skin.");
        present(width,height);
        while(native_call(15,1,-1,0,0)>0 && ((key_event()>>8)&255)!=1) {}
        return;
    }
    fit();
    show=1;
    U last=clock_ticks(),start=last,tick=0,fps=0,frames=0;
    for(;;) {
        draw(tick,fps);
        frames++;
        long e=native_call(15,1,paused?-1:4,0,0);
        if(e<0) break;
        U now=clock_ticks();
        if(!paused) tick+=now-last;
        last=now;
        if(!paused && now-start>=100) {fps=frames*100/(now-start);frames=0;start=now;}
        if(e&1) {
            int key=key_event(),scan=(key>>8)&255,ch=(key&255)|32;
            if(scan==1) break;
            if(scan==75) yaw=(yaw+5)%360;
            if(scan==77) yaw=(yaw-5)%360;
            if(scan==72) pitch=(pitch+5)%360;
            if(scan==80) pitch=(pitch-5)%360;
            if(ch=='f') toggle();
            if(ch=='t') show^=1;
            if(ch=='s') mode=0;
            if(ch=='l') mode=1;
            if(ch=='p') mode=2;
            if(scan==57) {paused^=1;start=now;frames=0;}
        }
    }
    if(full) native_call(13,28,3,0,0);
}
