// Shared bounded BJS/geometry input and resize code. The freestanding C++
// viewer and C11 host checks both use this exact implementation.
// The BJS input is a declarative subset. No JavaScript is executed.
#include <GL/gl.h>
#include <stddef.h>
typedef unsigned int U;
typedef unsigned char Byte;
typedef struct { const char *name; float *v,*n; U count,list; } Block;
typedef struct { Block *block; U color,step,level; float xyz[6]; } Piece;
typedef struct { const char *name; U len,rgb; } Color;
enum { INITIAL_W=640,INITIAL_H=480,MIN_W=450,MIN_H=109,RESIZE=4096,TOP=29, GEOM=4*1024*1024, ARENA=12*1024*1024 };
#ifdef __cplusplus
extern "C" {
#endif
extern long native_call(long,long,long,long,long),load_bounded(const char *,void *,long);
extern unsigned long block_pointer(void);
extern int key_event(void);
extern void present(int,int),tgl_open(U *,int,int,void *,size_t);
extern const Byte *glyphs(void);
extern const char *choose_model(void);
extern __attribute__((visibility("hidden"))) U fallback_frame[];
U *frame;
#ifdef __cplusplus
}
#endif
static int W,H,retry_resize,drag;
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
