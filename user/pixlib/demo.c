// Native ports of programs/develop/sdk/pixlib/demo1.asm through demo3.asm.
#include "pixlib.h"
extern long native_call(long,long,long,long,long);
extern int read_scan(void);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
enum { black=0xff000000u,white=0xffffffffu,work=0xffd4d0c8u };
static unsigned seed;
static unsigned roll(unsigned max) {
    seed=seed*69069+1;
    return seed%max;
}

static void rectangles(int w,int h) {
    for (int i=0;i<24;i++) {
        unsigned r=roll(255),g=roll(255),b=roll(255);
        int x=roll(w),y=roll(h),u=roll(w),v=roll(h);
        if (x>u) {int tmp=x;x=u;u=tmp;}
        if (y>v) {int tmp=y;y=v;v=tmp;}
        DrawRect(SCR_PIXMAP,x,y,u-x+1,v-y+1,black|(r<<16)|(g<<8)|b,black);
    }
}
static void hatches(int w,int h) {
    static const unsigned char order[]={HS_FDIAGONAL,HS_CROSS,HS_HORIZONTAL,
                                        HS_BDIAGONAL,HS_DIAGCROSS,HS_VERTICAL};
    int dx=(w-40)/3,dy=(h-30)/2;
    for (int i=0;i<6;i++) {
        brush_t *pattern=CreateHatch(order[i],white,black);
        int x=(w-dx*3-20)/2+(i%3)*(dx+10);
        int y=(h-dy*2-10)/2+(i/3)*(dy+10);
        FillRect(SCR_PIXMAP,x,y,dx,dy,pattern,black);
        DestroyBrush(pattern);
    }
}

static int read_all(long fd,void *data,long size) {
    unsigned char *out=data;
    while (size>0) {
        long n=OS(5,fd,out,size,0);
        if (n<=0) return 0;
        out+=n;size-=n;
    }
    return 1;
}
// The original demo reads 60 64x64 tiles from a 32-bit DDS atlas.
static int read_atlas(pixmap_t *p,const char *name) {
    long fd=OS(4,name,0,0,0);
    if (fd<0) return 0;
    unsigned h[32];
    int ok=read_all(fd,h,sizeof h) && h[0]==0x20534444 && h[1]==124 &&
           h[3]==384 && h[4]==640 && h[19]==32 && !h[21] && h[22]==32 &&
           h[23]==0xff0000 && h[24]==0xff00 && h[25]==255;
    if (ok) {
        color_t *data=LockPixmap(p);
        ok=read_all(fd,data,640*384*4);
        UnlockPixmap(p);
    }
    OS(6,fd,0,0,0);
    return ok;
}

// No donut.dds is bundled upstream. Rotate and light a 3D torus in its
// place. Generate one tile per tick and use the same transparent blit.
static short depth[64*64];
static void torus(pixmap_t *p,unsigned frame) {
    unsigned pitch=GetPixmapPitch(p)/4;
    color_t *tile=(color_t *)LockPixmap(p)+(frame/10)*64*pitch+(frame%10)*64;
    for (int y=0;y<64;y++) for (int x=0;x<64;x++) {
        tile[y*pitch+x]=black;depth[y*64+x]=-32768;
    }
    double ca=1,sa=0;
    for (unsigned k=0;k<frame;k++) {
        double t=ca*.9945218953682733-sa*.10452846326765347;
        sa=sa*.9945218953682733+ca*.10452846326765347; ca=t;
    }
    double u=1,v=0;
    for (int j=0;j<256;j++) {
        double a=1,b=0;
        for (int i=0;i<80;i++) {
            double radius=20+7*a,yy=radius*v*ca-7*b*sa,zz=radius*v*sa+7*b*ca;
            double scale=108/(108-zz);
            int x=(int)(32+radius*u*scale),y=(int)(32+yy*scale),z=(int)(zz*256);
            if ((unsigned)x<64 && (unsigned)y<64 && depth[y*64+x]<z) {
                double ny=a*v*ca-b*sa,nz=a*v*sa+b*ca;
                double light=-.36*a*u-.48*ny+.8*nz;
                unsigned shade=light<=0?0:(unsigned)(light*200);
                tile[y*pitch+x]=black|((48+shade)<<16)|((24+shade*3/4)<<8)|(12+shade/3);
                depth[y*64+x]=z;
            }
            double t=a*.996917333733128-b*.078459095727845;
            b=b*.996917333733128+a*.078459095727845; a=t;
        }
        double t=u*.999698818696204-v*.024541228522912;
        v=v*.999698818696204+u*.024541228522912; u=t;
    }
    UnlockPixmap(p);
}

int demo_main(const char *args,int id) {
    int w=id==3?216:320,h=id==3?76:216,pos=id==3?200:100;
    const char *title=id==1?"Draw rect demo":id==2?"Hatches":"Transparent blit";
    unsigned n=0;
    while (title[n]) n++;
    if (OS(13,31,w|(h<<16),pos|(pos<<16),0)<0 || !START(1)) return 1;
    OS(13,35,title,n,0);
    OS(13,72,1,0,0);
    if (id!=3) OS(13,99,7,0,100|(80<<16));
    seed=(unsigned)-365387184;
    pixmap_t *atlas=0,*back=0,*temp=0;
    int dds=0,paused=0,clear=1,frame=0,result=0;
    if (id==3) {
        atlas=CreatePixmap(640,384,ARGB32,PX_MEM_LOCAL);
        back=CreatePixmap(64,64,ARGB32,PX_MEM_LOCAL);
        temp=CreatePixmap(64,64,ARGB32,PX_MEM_LOCAL);
        if (!atlas || !back || !temp) { result=1;goto done; }
        dds=read_atlas(atlas,args && *args?args:"donut.dds");
    }
    for (;;) {
        LockPixmap(SCR_PIXMAP);
        if (clear) {
            ClearPixmap(SCR_PIXMAP,work);
            if (back) Blit(back,0,0,SCR_PIXMAP,0,0,64,64);
            clear=0;
        }
        if (id==1 && !paused) rectangles(w,h);
        if (id==2) hatches(w,h);
        if (id==3) {
            if (!dds) torus(atlas,frame);
            Blit(temp,0,0,back,0,0,64,64);
            TransparentBlit(temp,0,0,atlas,frame%10*64,frame/10*64,64,64,black);
            Blit(SCR_PIXMAP,0,0,temp,0,0,64,64);
        }
        UnlockPixmap(SCR_PIXMAP);
        long ev=OS(15,1|16|2048|4096,paused||id==2?-1:2,0,0);
        if (ev<0 || (ev&16)) break;
        if (ev&1) {
            int scan=read_scan();
            if (scan==1) break;
            if (scan==57) paused=!paused;
        }
        if ((ev&4096) && id!=3) {
            long size=OS(13,99,8,0,0);
            if (size>0 && OS(13,99,8,0,size)==size) {
                if (!START(1)) {result=1;break;}
                w=size&65535;h=size>>16;clear=1;
            }
        }
        if (id==3 && !paused && !ev) frame=(frame+1)%60;
    }
done:
    if (temp) DestroyPixmap(temp);
    if (back) DestroyPixmap(back);
    if (atlas) DestroyPixmap(atlas);
    return result;
}
