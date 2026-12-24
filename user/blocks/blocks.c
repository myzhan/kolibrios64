// K64 port of programs/bcc32/games/blocks/blocks.cpp.
// The BJS input is a declarative subset. No JavaScript is executed.
#include <GL/gl.h>
#include <stddef.h>
typedef unsigned int U;
typedef unsigned char Byte;
typedef struct { const char *name; float *v,*n; U count,list; } Block;
typedef struct { Block *block; U color,step,level; float xyz[6]; } Piece;
typedef struct { const char *name; U len,rgb; } Color;
enum { INITIAL_W=640,INITIAL_H=480,MIN_W=450,MIN_H=109,RESIZE=4096,TOP=29, GEOM=4*1024*1024, ARENA=12*1024*1024 };
extern long native_call(long,long,long,long,long),load_bounded(const char *,void *,long);
extern unsigned long block_pointer(void);
extern int key_event(void);
extern void present(int,int),tgl_open(U *,int,int,void *,size_t);
extern const Byte *glyphs(void);
extern const char *choose_model(void);
extern __attribute__((visibility("hidden"))) U fallback_frame[];
U *frame;
static int W,H,retry_resize;
static Block blocks[128];
static Piece scene[2][2048];
static char source[131073];
static Color colors[32];
static U nblocks,active,count,step,last,single;
static float angle_x,az,shift,scale;
static const char *error;
static int equal(const char *a,const char *b,U n) {
    for(U i=0;i<n;i++) if(a[i]!=b[i]) return 0;
    return 1;
}
static U length(const char *s) {U i=0;while(s[i])i++;return i;}
static int geometry(Byte *data) {
    long size=load_bounded("/KOLIBRIOS/3D/BLOCKS/BLOCK.BIN",data,GEOM);
    if(size<4) return 0;
    U pos=0;
    while(pos+4<=size && data[pos]) {
        if(nblocks==128) return 0;
        Block *b=&blocks[nblocks++];
        b->name=(char *)data+pos;
        while(pos<size && data[pos]) pos++;
        pos=(pos+4)&~3u;
        if(pos+4>size) return 0;
        b->count=*(U *)(data+pos);
        pos+=4;
        if(!b->count || b->count%3 || b->count>(size-pos)/24) return 0;
        b->v=(float *)(data+pos);
        b->n=b->v+3*b->count;
        for(U i=0;i<b->count*6;i++) if(!(b->v[i]>=-4096 && b->v[i]<=4096)) return 0;
        pos+=b->count*24;
    }
    return nblocks && pos+4<=size && !*(U *)(data+pos);
}
static void compile(Block *b) {
    if(b->list) return;
    b->list=glGenLists(1);
    glNewList(b->list,GL_COMPILE);
    glBegin(GL_TRIANGLES);
    for(U i=0;i<b->count;i++) {
        glNormal3fv(b->n+3*i);
        glVertex3fv(b->v+3*i);
    }
    glEnd();
    glEndList();
}
static const char *cursor;
static void spaces(void) {
    for(;;) {
        while(*cursor && (Byte)*cursor<=32) cursor++;
        if(cursor[0]!='/' || cursor[1]!='/') break;
        while(*cursor && *cursor!='\n' && *cursor!='\r') cursor++;
    }
}
static int take(char ch) {
    spaces();
    if(*cursor!=ch) return 0;
    cursor++;
    return 1;
}
static int literal(const char *s) {
    spaces();
    U n=length(s);
    if(!equal(cursor,s,n)) return 0;
    cursor+=n;
    return 1;
}
static U ident(void) {
    spaces();
    const char *start=cursor;
    while((*cursor>='0' && *cursor<='9') || ((*cursor|32)>='a' && (*cursor|32)<='z') || *cursor=='_') cursor++;
    return cursor-start;
}
static int number(U *out) {
    spaces();
    U base=10;
    if(cursor[0]=='0' && (cursor[1]|32)=='x') {base=16;cursor+=2;}
    const char *begin=cursor;
    unsigned long v=0;
    for(;;) {
        U d=(U)(*cursor-'0');
        if(d>9) {
            U a=(U)((*cursor|32)-'a');
            if(a>5) break;
            d=10+a;
        }
        if(d>=base) break;
        v=v*base+d;
        if(v>0xffffffffu) return 0;
        cursor++;
    }
    *out=v;
    return cursor!=begin;
}
static int decimal(float *out) {
    int neg=take('-');
    if(!neg) take('+');
    U digits=0;
    float v=0;
    while(*cursor>='0' && *cursor<='9') {
        v=v*10+(*cursor++-'0');
        digits++;
    }
    if(*cursor=='.') {
        cursor++;
        float k=.1f;
        while(*cursor>='0' && *cursor<='9') {
            v+=k*(*cursor++-'0');
            digits++;
            k*=.1f;
        }
    }
    *out=neg?-v:v;
    return digits && v<=100000;
}
static int parse(const char *input) {
    cursor=input;
    U palette=0,n=0,maxstep=0,prev=0;
    float low=0,high=0;
    while(literal("const")) {
        if(palette==32) return 0;
        Color *c=&colors[palette++];
        c->len=ident();
        c->name=cursor-c->len;
        if(!c->len || !take('=') || !number(&c->rgb) || !take(';')) return 0;
    }
    if(!literal("model_list") || !take('=') || !take('[')) return 0;
    while(!take(']')) {
        if(n==2048 || !take('[') || !take(39)) return 0;
        Piece *p=&scene[1-active][n];
        const char *name=cursor;
        while(*cursor && *cursor!=39) cursor++;
        U len=cursor-name;
        if(!take(39) || !take(',')) return 0;
        p->block=NULL;
        for(U i=0;i<nblocks;i++) if(length(blocks[i].name)==len && equal(name,blocks[i].name,len))
            p->block=blocks+i;
        if(!p->block) return 0;
        if(!number(&p->color)) {
            U size=ident(),i=0;
            while(i<palette && (colors[i].len!=size || !equal(cursor-size,colors[i].name,size))) i++;
            if(i==palette) return 0;
            p->color=colors[i].rgb;
        }
        if(!take(',') || !number(&p->step) || p->step>9999) return 0;
        if(p->step>maxstep) maxstep=p->step;
        for(int i=0;i<6;i++) if(!take(',') || !decimal(p->xyz+i)) return 0;
        p->level=0;
        if(take(',') && !number(&p->level)) return 0;
        if(!take(']') || p->level>28 || p->level>(n?prev+1:0)) return 0;
        prev=p->level;
        if(!prev) {
            if(p->xyz[2]<low) low=p->xyz[2];
            if(p->xyz[2]>high) high=p->xyz[2];
        }
        n++;
        if(!take(',')) {if(!take(']')) return 0;break;}
    }
    if(!n || !take(';')) return 0;
    active=1-active;
    count=n;
    step=last=maxstep;
    shift=(high-low)*.5f;
    scale=shift>0?.5f/shift:.1f;
    angle_x=135;az=-45;
    return 1;
}
static void open_model(const char *path) {
    if(!path || !*path) return;
    long n=load_bounded(path,source,sizeof source-1);
    if(n<1) {error="Cannot read model";return;}
    source[n]=0;
    if(!parse(source)) {error="Invalid BJS model";return;}
    error=NULL;
    U len=length(path);
    while(len && path[len-1]!='/') len--;
    native_call(13,35,(long)(path+len),length(path+len),0);
}
static void light(void) {
    float pos[]={-30,80,-50,1},dir[]={0,0,0},white[]={1,1,1,1},gray[]={.3f,.3f,.3f,1};
    glLightfv(GL_LIGHT0,GL_POSITION,pos);
    glLightfv(GL_LIGHT0,GL_SPOT_DIRECTION,dir);
    glLightfv(GL_LIGHT0,GL_DIFFUSE,white);
    glLightfv(GL_LIGHT0,GL_SPECULAR,white);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT,GL_AMBIENT_AND_DIFFUSE);
    glMaterialfv(GL_FRONT,GL_SPECULAR,gray);
    glMaterialf(GL_FRONT,GL_SHININESS,3);
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT,gray);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
}
static void rect(int x,int y,int w,int h,U rgb) {
    for(int j=y;j<y+h;j++) for(int i=x;i<x+w;i++) frame[j*W+i]=rgb;
}
static void label_text(int x,int y,U rgb,const char *s) {
    for(;*s && x+6<W;s++,x+=6) {
        const Byte *p=glyphs()+9*(Byte)*s;
        for(int j=0;j<9;j++) for(int i=0;i<6;i++)
            if(p[j]&(1<<i)) frame[(j+y)*W+x+i]=rgb;
    }
}
static void panel(void) {
    rect(0,0,W,TOP,0x333333);
    rect(10,4,50,19,0xf0f0f0);
    label_text(21,10,0,"Open");
    char num[5];
    num[4]=0;
    U n=step,i=4;
    do {num[--i]='0'+n%10;n/=10;} while(n);
    label_text(70,9,0xffffff,num+i);
    rect(100,4,200,19,0x808080);
    rect(101,5,198,17,0xffffff);
    label_text(106,9,0,"<");
    label_text(289,9,0,">");
    int thumb=last?152*step/last:0;
    rect(116+thumb,5,last?16:168,17,0x808080);
    rect(310,6,16,16,0x808080);
    rect(311,7,14,14,0xffffff);
    if(single) rect(314,10,8,8,0);
    label_text(332,10,0xffffff,"Show active level");
    if(error) label_text(462,10,0xff9988,error);
}
static void render(void) {
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    glPushMatrix();
    glTranslatef(0,0,.5f);
    glScalef(scale*(H-TOP)/W,-scale,scale*.25f);
    glTranslatef(0,shift,0);
    glRotatef(angle_x,1,0,0);
    glRotatef(az,0,0,1);
    U depth=0;
    for(U i=0;i<count;i++) {
        Piece *p=&scene[active][i];
        while(depth>p->level) {glPopMatrix();depth--;}
        glPushMatrix();depth++;
        glTranslatef(p->xyz[0],p->xyz[1],p->xyz[2]);
        if(p->xyz[3]) glRotatef(p->xyz[3],1,0,0);
        if(p->xyz[4]) glRotatef(p->xyz[4],0,1,0);
        if(p->xyz[5]) glRotatef(p->xyz[5],0,0,1);
        if(single?p->step==step:p->step<=step) {
            compile(p->block);
            glColor3f(((p->color>>16)&255)/255.f,((p->color>>8)&255)/255.f,(p->color&255)/255.f);
            glCallList(p->block->list);
        }
    }
    while(depth) {glPopMatrix();depth--;}
    if(!count && nblocks) {
        compile(blocks);
        glColor3f(1,1,0);
        glCallList(blocks->list);
    }
    glPopMatrix();
    panel();
    for(int y=0;y<3;y++) for(int x=0;x<3-y;x++) {
        int pos=(H-3-3*y)*W+W-3-3*x;
        frame[pos]=0x788690;
        frame[pos-1]=0xc0c8cf;
    }
    present(W,H);
}
static void zoom(int direction) {
    if(direction<0 && scale<.5f) scale*=1.414213562f;
    if(direction>0 && scale>.005f) scale/=1.414213562f;
}
static int drag,old_x,old_y;
static int pointer(void) {
    unsigned long event=block_pointer();
    U flags=event>>32;
    int x=event&65535,y=(event>>16)&65535;
    if((U)event==~0u) {drag=0;return 0;}
    if(flags&256) {
        drag=0;
        if(y>=TOP) {drag=1;old_x=x;old_y=y;return 0;}
        if(x>=10 && x<60) open_model(choose_model());
        else if(x>=310 && x<440) single^=1;
        else if(x>=100 && x<116) {if(step) step--;}
        else if(x>=284 && x<300) {if(step<last) step++;}
        else if(x>=116 && x<284) drag=2;
        else return 0;
        if(!drag) return 1;
    }
    if(!(flags&1)) {drag=0;return 0;}
    if(drag==2) {
        U value=x<=124?0:x>=276?last:((x-124)*last+76)/152;
        if(step==value) return 0;
        step=value;
        return 1;
    }
    if(drag==1 && (x!=old_x || y!=old_y)) {
        angle_x+=(y-old_y)*180.f/W;
        az+=(x-old_x)*180.f/(H-TOP);
        old_x=x;old_y=y;
        return 1;
    }
    return 0;
}
// Layout: persistent geometry, BGRX frame, and a fresh TinyGL arena
// including a 16-bit depth buffer for each pixel below the toolbar.
static long frame_bytes(int w,int h) {return (4L*w*h+15)&~15L;}
static long heap_bytes(int w,int h) {
    return GEOM+frame_bytes(w,h)+ARENA+2L*w*(h-TOP);
}
static void viewport(void) {
    long bytes=frame_bytes(W,H);
    for(U i=0;i<nblocks;i++) blocks[i].list=0;
    tgl_open(frame+W*TOP,W,H-TOP,(Byte *)frame+bytes,ARENA+2L*W*(H-TOP));
    glViewport(0,0,W,H-TOP);
    glEnable(GL_DEPTH_TEST);
    glClearColor(.2f,.2f,.2f,0);
    glEnable(GL_NORMALIZE);
    light();
}
static int resize(void) {
    long target=native_call(13,99,8,0,0);
    retry_resize=0;
    if(target<=0) return 0;
    int w=target&65535,h=(target>>16)&65535;
    if(w<MIN_W || h<MIN_H) return 0;
    long before=heap_bytes(W,H),after=heap_bytes(w,h);
    if(after>before && native_call(13,57,after,0,0)<0) {
        retry_resize=1;
        return 0;
    }
    // The pointer may have moved again while the heap was growing.
    if(native_call(13,99,8,0,target)!=target) {
        if(after>before) native_call(13,57,before,0,0);
        retry_resize=1;
        return 0;
    }
    if(after<before) native_call(13,57,after,0,0);
    W=w;H=h;drag=0;
    viewport();
    return 1;
}
void blocks_main(const char *arg) {
    W=INITIAL_W;H=INITIAL_H;
    long mem=native_call(13,57,heap_bytes(W,H),0,0);
    frame=mem<0?fallback_frame:(U *)(mem+GEOM);
    if(mem<0 || !geometry((Byte *)mem)) {
        error=mem<0?"Cannot allocate renderer":"Cannot read block.bin";
        panel();
        present(W,H);
        while(native_call(15,1,-1,0,0)>0 && ((key_event()>>8)&255)!=1) {}
        return;
    }
    viewport();
    native_call(13,99,7,0,MIN_W|(MIN_H<<16));
    angle_x=135;scale=.1f;
    open_model(arg);
    int dirty=1;
    for(;;) {
        if(dirty) render();
        dirty=0;
        long e=native_call(15,11|(retry_resize?0:RESIZE),drag?1:retry_resize?25:-1,0,0);
        if(e<0) break;
        if((e&RESIZE)||retry_resize) dirty|=resize();
        if(e&1) {
            int k=key_event(),scan=(k>>8)&255;
            if(scan==1) break;
            if(scan==75) az+=3;
            else if(scan==77) az-=3;
            else if(scan==72) angle_x+=3;
            else if(scan==80) angle_x-=3;
            else if(scan==13) zoom(-1);
            else if(scan==12) zoom(1);
            else if(scan==71) step=0;
            else if(scan==79) step=last;
            else if(scan==57) single^=1;
            else if(scan==61 || (k&255)=='o') open_model(choose_model());
            else continue;
            dirty=1;
        }
        if((e&2) || drag) dirty|=pointer();
        if(e&8) {zoom(native_call(13,50,0,0,0));dirty=1;}
    }
}
