// Native port of examples/nnp_points.asm, 28.05.22.
#define NNP_CLIENT
#include "nnp.h"
typedef unsigned uint;
enum { W=590,H=516,X=5,Y=31,PW=570,PH=480,COUNT=8 };
extern long native_call(long,long,long,long,long);
extern __attribute__((visibility("hidden"))) uint frame[];
extern __attribute__((visibility("hidden"))) const uint toolbar[];
extern const char *load_model(const char *,unsigned long *);
extern const char *choose_model(int);
extern void present(int,int);
extern int key_event(void),click_event(void);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
static long library;
static NeuralNetwork nn;
static double points[COUNT][2];
static uint seed,cycles;
static const uint buttons[]={5,30,55,85,110};
static const char title[]="NNP example 28.05.22";
static int load_library(void) {
    library=OS(10,23,"/LIB/NNP.K64",0,0);
    if (library<0) return 0;
#define LOAD(name) do { \
    long symbol=OS(10,29,library,#name,0); \
    if (symbol<=0) return 0; \
    name=(__typeof__(name))symbol; \
} while (0)
    LOAD(lib_init);
    LOAD(NNP_Create);
    LOAD(NNP_Reset);
    LOAD(NNP_FeedForward);
    LOAD(NNP_BackPropagation);
    LOAD(NNP_GetMemData);
    LOAD(NNP_SetMemData);
    LOAD(NNP_Destroy);
#undef LOAD
    return lib_init()==0;
}
static void caption(const char *s) {
    int len=0;
    while (s[len] && len<52) ++len;
    OS(13,35,s,len,0);
}
static void new_points(void) {
    for (int i=0;i<COUNT;i++) for (int j=0;j<2;j++) points[i][j]=nnp_random(&seed);
}
static void train(void) {
    caption("Training...");
    for (int k=0;k<50000;k++) {
        uint i=(uint)(nnp_random(&seed)*COUNT);
        double x[]={points[i][0]-.5,points[i][1]-.5};
        double target[]={i&1,1-(i&1)};
        NNP_FeedForward(&nn,x);
        NNP_BackPropagation(&nn,target);
    }
    cycles+=50000;
}
static void progress(void) {
    char s[24]="Cycles = ",digits[10];
    uint v=cycles;
    int j=0,n=9;
    do {digits[j++]='0'+v%10;v/=10;} while(v);
    while (j) s[n++]=digits[--j];
    s[n]=0;
    caption(s);
}
static uint channel(double v) {
    if (!(v>0)) return 0;
    return v>=1 ? 255 : (uint)(255*v);
}
static void render(void) {
    for (int y=0;y<PH;y++) for (int x=0;x<PW;x++) {
        double input[]={(double)x/PW-.5,(double)y/PH-.5};
        double *out=NNP_FeedForward(&nn,input);
        frame[(Y+y)*W+X+x]=(channel(out[0])<<8)|channel(out[1]);
    }
    for (int i=0;i<COUNT;i++) {
        int left=(int)(PW*points[i][0])-4,top=(int)(PH*points[i][1])-4;
        for (int y=0;y<7;y++) for (int x=0;x<7;x++) {
            if ((uint)(left+x)>=PW || (uint)(top+y)>=PH) continue;
            uint ink=(x==0 || y==0 || x==6 || y==6)?0xffffff:(i&1?0xff00:0xff);
            frame[(Y+top+y)*W+X+left+x]=ink;
        }
    }
    present(W,H);
}
static void chrome(void) {
    uint colors[10];
    if (OS(13,120,colors,sizeof colors,0)!=sizeof colors) return;
    for (int i=0;i<W*H;i++) frame[i]=colors[5];
    for (int i=0;i<5;i++) for (int y=0;y<20;y++) for (int x=0;x<20;x++) {
        uint color=colors[7];
        if (x>=2 && x<18 && y>=2 && y<18) color=toolbar[i*256+(y-2)*16+x-2];
        frame[(5+y)*W+buttons[i]+x]=color;
    }
    present(W,H);
}
static int open_file(const char *path) {
    unsigned long size=0;
    const char *src=load_model(path,&size);
    if (!src) {caption("Cannot read model");return 0;}
    const char *error=NNP_SetMemData(&nn,NNP_FF_JSON,src,size);
    OS(10,49,src,0,0);
    if (error) {caption(error);return 0;}
    caption(path);
    cycles=0;
    return 1;
}
static void save_file(const char *path) {
    char buf[4096];
    long n=NNP_GetMemData(&nn,NNP_FF_JSON,buf,sizeof buf);
    if (n<=0 || OS(11,0,path,buf,n)) caption("Cannot save model");
    else caption(path);
}
static void run(const char *arg) {
    caption(title);
    new_points();
    if (*arg) open_file(arg);
    render();
    for (;;) {
        long e=OS(15,1|2|16|2048,-1,0,0);
        if (e<0 || e&16) return;
        int action=-1;
        if (e&1) {
            int k=key_event()>>8;
            if (k==1) return;
            if (k==0x31) action=0; // N
            if (k==0x18) action=1; // O
            if (k==0x1f) action=2; // S
            if (k==0x13) action=3; // R
            if (k==0x39 || k==0x1c) action=4;
        }
        if (e&2) {
            uint p=click_event(),x=p&65535,y=p>>16;
            if (y>=5 && y<25) for (int i=0;i<5;i++)
                if (x-buttons[i]<20) action=i;
        }
        if (e&2048) present(W,H);
        if (action<0) continue;
        if (action==1 || action==2) {
            const char *path=choose_model(action==2);
            if (!path) continue;
            if (action==2) {save_file(path);continue;}
            if (!open_file(path)) continue;
        } else if (action==4) train();
        else {
            cycles=0;
            if (!action) NNP_Reset(&nn);
            else new_points();
            caption(title);
        }
        render();
        if (action==4) progress();
    }
}
void points_main(const char *arg) {
    static const uint sizes[]={2,3,3,2};
    chrome();
    if (load_library() && !NNP_Create(&nn,.01,0,0,sizes,4)) {
        run(arg);
        NNP_Destroy(&nn);
    } else {
        caption("Cannot initialize /LIB/NNP.K64");
        OS(15,1|16,-1,0,0);
    }
    if (library>=0) OS(10,25,library,0,0);
}
