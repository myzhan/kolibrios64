// Image transform 21.05.25, programs/media/img_transform
#include "../common/media.h"
#include "../common/resize.h"
#include "transform.h"
typedef unsigned char Byte;
typedef unsigned Pixel,U;
extern const Byte *toolbar_pixels(void);
extern const char *choose_image(int);
extern int modifiers(void),decode_png(int,long,U *,unsigned,unsigned),encode_png(U *,int,int);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
enum {MAX_SIDE=4096,AREA=8*1024*1024};
static unsigned min(unsigned a,unsigned b) {return a<b?a:b;}
#include "../common/raster-bmp.h"
#include "../common/raster-image.h"
#include "../common/decode-raster.h"

#define W client_width
#define H client_height
#define VW (W-19)
#define VH (H-40)
static Texture t;
static int sx,sy,zoom,selected=-1,preview,full,dirty,drag,mx,my,guide_x=-1,guide_y=-1,about;
static unsigned sc[10];
static const char *notice;
static const int tools[]={5,30,60,85,110};

static int clamp(int v,int max) {return v<0?0:v>max?max:v;}
static int pad(int v) {int n=8;while(n<v) n*=2;return n;}
static void pan(int x,int y) {
    sx=VW>t.w?(t.w-VW)/2:clamp(x,t.w-VW);
    sy=VH>t.h?(t.h-VH)/2:clamp(y,t.h-VH);
    zoom=2;
    while(t.w/zoom>100 || t.h/zoom>32) zoom*=2;
}
static void open_image(const char *path) {
    if(!path || !*path) return;
    int fd=OS(4,path,0,0,0);
    if(fd<0) {notice="Cannot open image";return;}
    long before=client_prefix+4L*W*H;
    struct k64_decoded_image image;
    int ok=decode_raster(fd,before,0,&image);
    OS(6,fd,0,0,0);
    if(!ok) {k64_image_resize(before);notice="Cannot decode image";return;}
    int w=pad(image.width),h=pad(image.height);
    long prefix=4L*(w*h+image.width*image.height);
    if(k64_install_image(&image,prefix+4L*W*H,before)) {notice="Not enough memory";return;}
    client_prefix=prefix;frame=(U *)(image.heap+prefix);
    int l=(w-image.width)/2,u=(h-image.height)/2;
    t=(Texture){w,h,image.width,image.height,l,u,{{l,u},{w-l,u},{w-l,h-u},{l,h-u}},
                (U *)image.heap,(U *)image.heap+image.width*image.height};
    selected=guide_x=guide_y=-1;
    dirty=1;preview=drag=0;notice=0;
    pan(l-VW/2,u-VH/2);
}
static void update(void) {
    if(dirty) {transform(&t,full);dirty=0;}
}
static void tool(int i) {
    notice=0;about=0;drag=0;
    if(i==0) open_image(choose_image(0));
    else if(i==4) about=1;
    else if(!t.w) notice="Open an image first";
    else if(i==1) {
        const char *path=choose_image(1);
        if(!path) return;
        update();
        notice="Save failed";
        if(OS(11,6,path,0,0)<0) return;
        if(!encode_png(t.dst,t.w,t.h) && !OS(11,8,0,0,0)) notice="PNG saved";
        else OS(11,9,0,0,0);
    } else if(i==2) {preview^=1;selected=-1;}
    else if(i==3) {full^=1;dirty=1;}
}
static int text(int x,int y,const char *s,U ink) {
    for(;*s;s++,x+=6) {
        const Byte *p=glyphs()+9*(Byte)*s;
        if(x<0 || x+6>W || y<0 || y+9>H) continue;
        for(int j=0;j<9;j++) for(int i=0;i<6;i++)
            if(p[j]&(1<<i)) frame[(y+j)*W+x+i]=ink;
    }
    return x;
}
static int draw_number(int x,int y,int n,U ink) {
    char s[12];int i=11;s[i]=0;
    do {s[--i]='0'+n%10;n/=10;} while(n);
    return text(x,y,s+i,ink);
}
static void dot(int x,int y,U color) {
    x-=sx;y-=sy;
    if((U)x<(U)VW && (U)y<(U)VH) frame[(35+y)*W+5+x]=color;
}
static void line(Point a,Point b) {
    int dx=__builtin_abs(a.x-b.x),dy=-__builtin_abs(a.y-b.y),err=dx+dy;
    for(;;) {
        dot(a.x,a.y,0x808000);
        if(a.x==b.x && a.y==b.y) return;
        int e=2*err;
        if(e>=dy) {err+=dy;a.x+=a.x<b.x?1:-1;}
        if(e<=dx) {err+=dx;a.y+=a.y<b.y?1:-1;}
    }
}
static void marker(Point q,int index) {
    for(int j=-3;j<=3;j++) for(int x=-3;x<=3;x++)
        dot(q.x+x,q.y+j,__builtin_abs(x)==3 || __builtin_abs(j)==3?0x808000:
            index==4 || (!preview && selected==index)?0xff0000:0xffff00);
    int x=q.x-sx+2,y=q.y-sy+40;
    if(x<6 || y<36 || x+25>=5+VW || y+27>=35+VH) return;
    for(int n=0;n<3;n++) {
        int v=n==0?index+1:n==1?q.x:q.y;
        draw_number(x-1,y,v,0xffffff);draw_number(x+1,y,v,0xffffff);
        draw_number(x,y-1,v,0xffffff);draw_number(x,y+1,v,0xffffff);
        draw_number(x,y,v,0);
        y+=9;
    }
}
static void render(void) {
    OS(13,120,sc,sizeof(sc),0);
    rect(W,0,0,W,H,sc[5]);
    const Byte *p=toolbar_pixels();
    for(int i=0;i<5;i++) {
        button(W,tools[i],5,20,20,sc[6]);
        for(int y=0;y<16;y++) for(int x=0;x<16;x++,p+=3)
            frame[(7+y)*W+tools[i]+2+x]=(p[0]<<16)|(p[1]<<8)|p[2];
    }
    if(t.w>VW && t.h>VH) {
        rect(W,145,1,t.w/zoom,t.h/zoom,0);
        rect(W,145+sx/zoom,1+sy/zoom,VW/zoom,VH/zoom,0x404080);
        for(int i=0;i<4;i++) frame[(1+t.p[i].y/zoom)*W+145+t.p[i].x/zoom]=0xffff00;
    }
    int n=3*t.src_w*t.src_h,k=0;
    while(n>=1024) {n>>=10;k++;}
    text(draw_number(text(275,4,"Size: ",sc[8]),4,n,sc[8]),4,k==0?" b":k==1?" Kb":" Mb",sc[8]);
    draw_number(text(275,13,"Width: ",sc[8]),13,t.w,sc[8]);
    draw_number(text(275,22,"Height: ",sc[8]),22,t.h,sc[8]);
    if(preview) update();
    for(int y=0;y<VH;y++) for(int x=0;x<VW;x++) {
        int a=x+sx,b=y+sy;
        frame[(35+y)*W+5+x]=(U)a>=(U)t.w || (U)b>=(U)t.h?0x808080:
            preview?t.dst[b*t.w+a]:sample(&t,a,b);
    }
    if(t.w) {
        Point q[5];
        if(preview) target(&t,full,q);
        else {
            for(int i=0;i<4;i++) q[i]=t.p[i];
            q[4]=center(&t);
        }
        for(int i=0;i<4;i++) line(q[i],q[(i+1)%4]);
        for(int i=0;i<4;i+=preview?2:1) marker(q[i],i);
        marker(q[4],4);
    }
    if(guide_x>=0) for(int y=sy;y<sy+VH;y++) {dot(guide_x,y,0xffffff);dot(guide_x+1,y,0);}
    if(guide_y>=0) for(int x=sx;x<sx+VW;x++) {dot(x,guide_y,0xffffff);dot(x,guide_y+1,0);}
    if(notice) {rect(W,5,35,150,14,sc[5]);text(9,38,notice,sc[8]);}
    if(about) {
        rect(W,W/2-125,H/2-21,250,57,sc[6]);
        text(W/2-117,H/2-14,"Image transform 21.05.25 by IgorA",sc[7]);
        text(W/2-117,H/2,"Place corners 1-4, then switch view.",sc[7]);
        text(W/2-117,H/2+14,"Ctrl+O open   Ctrl+S save   H/V guides",sc[7]);
    }
    draw_grip();present(W,H);
}
static void set_point(int i,int x,int y) {
    t.p[i]=(Point){clamp(x,t.w),clamp(y,t.h)};
    dirty=1;
}
static int pointer(void) {
    unsigned long event=block_pointer();
    int x=event&65535,y=event>>16&65535,flags=event>>32;
    if(flags&256) {
        drag=0;notice=0;
        if(about) {about=0;return 1;}
        if(y>=5 && y<25) for(int i=0;i<5;i++)
            if(x>=tools[i] && x<tools[i]+20) {tool(i);return 1;}
        if(t.w>VW && t.h>VH && x>=145 && x<145+t.w/zoom && y>=1 && y<1+t.h/zoom) {
            pan((x-145)*zoom-VW/2,(y-1)*zoom-VH/2);
            return 1;
        }
        if(!t.w || x<5 || x>=5+VW || y<35 || y>=35+VH) return 1;
        selected=-1;
        if(!preview) for(int i=0;i<4;i++)
            if(__builtin_abs(t.p[i].x-x+5-sx)<=5 && __builtin_abs(t.p[i].y-y+35-sy)<=5) {
                selected=i;break;
            }
        mx=x;my=y;drag=flags&1;
        return 1;
    }
    if(!drag) return 0;
    if(!(flags&1)) drag=0;
    if(x>=W || y>=H || (x==mx && y==my)) return 0;
    if(selected>=0) set_point(selected,x-5+sx,y-35+sy);
    else pan(sx+mx-x,sy+my-y);
    mx=x;my=y;
    return 1;
}
static int key(void) {
    int k=key_event(),scan=(k>>8)&255,ch=k&255;
    if(about) {about=0;return 1;}
    notice=0;
    if(scan==1) return 0;
    if((modifiers()&4) || ch==15 || ch==19) {
        if(scan==24) tool(0);
        if(scan==31) tool(1);
    } else if(t.w) {
        int dx=(scan==77)-(scan==75),dy=(scan==80)-(scan==72);
        if(dx || dy) {
            if(selected>=0) set_point(selected,t.p[selected].x+dx,t.p[selected].y+dy);
            else pan(sx+dx*VW/2,sy+dy*VH/2);
        } else if((scan>=2 && scan<=5) || scan==35 || scan==47) {
            unsigned long p=block_pointer();
            int x=(p&65535)-5,y=((p>>16)&65535)-35;
            if((U)x<(U)VW && (U)y<(U)VH) {
                x+=sx;y+=sy;
                if(scan==35) guide_y=guide_y==y?-1:clamp(y,t.h);
                else if(scan==47) guide_x=guide_x==x?-1:clamp(x,t.w);
                else if(!preview) set_point(scan-2,x,y);
            }
        }
    }
    return 1;
}
void raster_main(const char *path) {
    if(create_canvas(0,410,495,270,95)<0) return;
    open_image(path);
    int redraw=1;
    for(;;) {
        if(redraw) render();
        long e=OS(15,3|2048|(retry_resize?0:RESIZE_EVENT),drag?1:retry_resize?25:-1,0,0);
        if(e<0) return;
        redraw=e&2049;
        if(((e&RESIZE_EVENT)||retry_resize) && resize_canvas()) {
            drag=0;pan(sx,sy);redraw=1;
        }
        if((e&1) && !key()) return;
        if((e&2) || drag) redraw|=pointer();
    }
}
