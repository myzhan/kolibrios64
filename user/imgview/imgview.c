/* ImageView 0.08, port of programs/other/outdated/imgview/main.cpp.
 * The original gfx.cpp tables are used directly. The canvas and image
 * are native BGRX, with the decoded image preceding the resizable canvas. */
typedef unsigned char Byte;
typedef unsigned Pixel;
enum { PATH=4096, MAX_SIDE=8192 };
extern long native_call(long,long,long,long,long);
extern const Byte *glyphs(void);
extern const char *pick_image(void);
extern void present(int,int);
extern int key_event(void);
extern unsigned long pointer_event(void);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
#include "resize.h"
#define W client_width
#define H client_height
#define AREA_W (W-21)
#define AREA_H (H-67)
static int min(int a,int b) { return a<b?a:b; }
static int clamp(int n,int lo,int hi) { return n<lo?lo:n>hi?hi:n; }
#include "raster-bmp.h"
#define RGB static const Pixel
#include "gfx.h"

static int image_width,image_height,scale,opened,cur_image,count;
static Pixel *image;
static char params[PATH],directory[PATH];
static int prefix;
static int length(const char *s) { int i=0; while(s[i]) ++i; return i; }
static char *copy(char *p,const char *s) { while(*s) *p++=*s++; *p=0; return p; }
static int lower(int c) { return c>='A' && c<='Z'?c+32:c; }
static int same(const char *p,const char *q) {
    while(*p && lower(*p)==lower(*q)) { ++p; ++q; }
    return !*p && !*q;
}
enum { BMP=1,TGA,PCX };
static int image_format(const char *s) {
    int n=length(s);
    if(n<5) return 0;
    s+=n-4;
    return same(s,".bmp")?BMP:same(s,".tga")?TGA:same(s,".pcx")?PCX:0;
}

// Scan in filesystem order. Keep just the requested name instead of the
// original 64 KiB directory snapshot and 8-bit file count.
static int scan(int target) {
    Byte entry[1024];
    int fd=OS(4,directory,0,0,0);
    if(fd<0) return 0;
    int i=0,selected=0;
    while(OS(13,105,fd,entry,sizeof entry)==sizeof entry) {
        if(entry[0]&16) continue;
        char *name=(char*)entry+32;
        char alias[13];
        if(!*name) {
            char *p=alias;
            for(int j=16;j<24 && entry[j]!=' ';++j) *p++=entry[j];
            if(entry[24]!=' ') *p++='.';
            for(int j=24;j<27 && entry[j]!=' ';++j) *p++=entry[j];
            *p=0;
            name=alias;
        }
        if(!image_format(name) || prefix+length(name)>=PATH) continue;
        ++i;
        if(target==i || (!target && same(params+prefix,name))) {
            if(target) copy(params+prefix,name);
            selected=i;
        }
    }
    OS(6,fd,0,0,0);
    count=i;
    cur_image=selected;
    return selected;
}
static void load_folder(const char *s) {
    if(!s || !*s || length(s)>=PATH) return;
    copy(params,s);
    prefix=0;
    for(int i=0;params[i];i++) if(params[i]=='/') prefix=i+1;
    if(!prefix) copy(directory,"/");
    else {
        for(int i=0;i<prefix;i++) directory[i]=params[i];
        directory[prefix]=0;
    }
    count=cur_image=0;
    scan(0);
}

// Decoders adapted from formats/{pcx,tga,bmp}.cpp. Validate layout and
// runs before accessing the palette, destination or next input packet.
static Pixel rgb555(const Byte *p) {
    unsigned n=get16(p);
    return ((n&31)<<3)|((n&992)<<6)|((n&31744)<<9);
}
static Pixel bgr(const Byte *p) { return p[0]|p[1]<<8|p[2]<<16; }
static int LoadTGAFile(const Byte *h,long size) {
    int type=h[2],bits=h[16],step=bits/8;
    long offset=18+h[0];
    int origin=get16(h+3),colors=get16(h+5),stride=h[7]/8;
    if((h[17]&192) || h[1]!=(type==1)) return 0;
    if(type==1) {
        if(bits!=8 || !colors || (h[7]!=24 && h[7]!=32)) return 0;
        offset+=colors*stride;
    } else if(type==2) {
        if(bits!=16 && bits!=24 && bits!=32) return 0;
    } else if(type!=3 || bits!=8) return 0;
    if(offset+(long)image_width*image_height*step>size) return 0;
    const Byte *pImg=h+offset, *pPal=h+18+h[0];
    for(int y=0;y<image_height;y++) {
        Pixel *row=image+((h[17]&32)?y:image_height-1-y)*image_width;
        for(int x=0;x<image_width;x++,pImg+=step) {
            Pixel c;
            if(type==1) {
                int index=*pImg-origin;
                if(index<0 || index>=colors) return 0;
                c=bgr(pPal+index*stride);
            } else if(type==3) c=*pImg*0x010101;
            else c=bits==16?rgb555(pImg):bgr(pImg);
            row[(h[17]&16)?image_width-1-x:x]=c;
        }
    }
    return 1;
}
static int LoadPCXFile(const Byte *h,long size) {
    int planes=h[65],pitch=get16(h+66);
    if(h[0]!=10 || h[1]!=5 || h[2]>1 || h[3]!=8 ||
       (planes!=1 && planes!=3) || pitch<image_width || pitch>MAX_SIDE) return 0;
    if(planes==1 && (size<897 || h[size-769]!=12)) return 0;
    const Byte *pImg=h+128,*end=h+size-(planes==1?769:0);
    for(int y=0;y<image_height;y++) {
        int cWidth=pitch*planes;
        Byte *out=row_bytes;
        while(cWidth!=0) {
            if(pImg==end) return 0;
            Byte cur_byte=*pImg++;
            int counter=1;
            if(h[2] && cur_byte>=192) {
                counter=cur_byte&63;
                if(!counter || pImg==end || counter>cWidth) return 0;
                cur_byte=*pImg++;
            }
            for(int i=0;i<counter;i++) *out++=cur_byte;
            cWidth-=counter;
        }
        Pixel *row=image+y*image_width;
        for(int x=0;x<image_width;++x) {
            const Byte *p=planes==1?end+1+row_bytes[x]*3:row_bytes+x;
            int step=planes==1?1:pitch;
            row[x]=p[0]<<16|p[step]<<8|p[step*2];
        }
    }
    return 1;
}
static int LoadBMPFile(int fd,const Byte *h,long size) {
    if(get16(h+28)!=16) return read_bmp(fd,h,image_width,image_height,image,size);
    long offset=get32(h+10),dib=get32(h+14);
    int pitch=(image_width*2+3)&~3;
    if(dib<40 || offset<14+dib || get16(h+26)!=1 || get32(h+30) ||
       offset+pitch*image_height>size || OS(7,fd,offset,0,0)<0) return 0;
    for(int y=0;y<image_height;y++) {
        if(!read_exact(fd,row_bytes,pitch)) return 0;
        Pixel *row=image+((int)get32(h+22)>0?image_height-1-y:y)*image_width;
        for(int x=0;x<image_width;x++) row[x]=rgb555(row_bytes+x*2);
    }
    return 1;
}
static int reserve(long bytes) {
    bytes=(bytes+15)&~15L;
    long base=OS(13,57,bytes+4L*W*H,0,0);
    if(base<=0) return 0;
    image=(Pixel*)base;
    frame=(Pixel*)(base+bytes);
    client_prefix=bytes;
    return 1;
}
static int decode(int fd,int kind) {
    Byte h[128];
    long size=OS(7,fd,0,2,0);
    int header=kind==BMP?54:kind==TGA?18:128;
    if(!kind || size<header || size>64L*1024*1024 ||
       OS(7,fd,0,0,0) || !read_exact(fd,h,header)) return 0;
    if(kind==BMP) {
        if(get16(h)!=0x4d42) return 0;
        image_width=get32(h+18);
        image_height=get32(h+22);
        if(image_height<0 && image_height>=-MAX_SIDE) image_height=-image_height;
    } else if(kind==TGA) {
        image_width=get16(h+12);
        image_height=get16(h+14);
    } else {
        image_width=(int)get16(h+8)-get16(h+4)+1;
        image_height=(int)get16(h+10)-get16(h+6)+1;
    }
    if(image_width<1 || image_width>MAX_SIDE || image_height<1 || image_height>MAX_SIDE) return 0;
    long bytes=4L*image_width*image_height;
    if(!reserve(bytes+(kind==BMP?0:size))) return 0;
    if(kind==BMP) return LoadBMPFile(fd,h,size);
    Byte *filebuff=(Byte*)image+bytes;
    int ok=!OS(7,fd,0,0,0) && read_exact(fd,filebuff,size) &&
           (kind==TGA?LoadTGAFile(filebuff,size):LoadPCXFile(filebuff,size));
    reserve(bytes);
    return ok;
}

typedef struct { int pos,max,start,travel; } Scroll;
static Scroll hor,ver,*drag;
static int grab;
static void open_imgfile(void) {
    drag=0;
    hor.pos=ver.pos=opened=0;
    int fd=OS(4,params,0,0,0);
    if(fd>=0) {
        opened=decode(fd,image_format(params));
        OS(6,fd,0,0,0);
    }
    if(!opened) { image_width=image_height=0; reserve(0); return; }
    // As in open_imgfile(), size the window for the file up to the
    // current logical screen. Keep the old canvas if placement fails.
    int screen=OS(13,9,0,0,0);
    int w=clamp(image_width+31,150,screen&65535);
    int h=clamp(image_height+72,136,(screen>>16)-56);
    if(w>=150 && h>=136 && (w*h<=W*H || OS(13,57,client_prefix+4L*w*h,0,0)>0)) {
        if(OS(13,31,w|(h<<16),0,0)>=0) {
            W=w; H=h; retry_resize=0;
            OS(13,99,7,0,150|(136<<16));
        }
        reserve(client_prefix);
    }
}
static void choose(const char *s) {
    if(!s || !*s || length(s)>=PATH) return;
    load_folder(s);
    open_imgfile();
}
static void navigate(int dir) {
    int next=cur_image+dir;
    if(next<1) next=count;
    if(next>count) next=1;
    if(next && scan(next)) open_imgfile();
}
static void box(int x,int y,int w,int h,Pixel color) {
    for(int j=0;j<h;j++) for(int i=0;i<w;i++) frame[(y+j)*W+x+i]=color;
}
static void put(int x,int y,int w,int h,const Pixel *sprite) {
    for(int j=0;j<h;j++) for(int i=0;i<w;i++) frame[(y+j)*W+x+i]=*sprite++;
}
static char *number(char *s,unsigned x) {
    if(x>=10) s=number(s,x/10);
    *s++='0'+x%10; *s=0;
    return s;
}
static void status(void) {
    char text[PATH+40];
    char *p=copy(text,*params?params+prefix:"Open BMP, PCX or TGA");
    if(opened) {
        p=number(copy(p,"... ["),cur_image);
        p=number(copy(p,"/"),count);
        copy(p,"]");
    } else if(*params) copy(p," - unsupported or damaged image");
    const Byte *font=glyphs();
    int skip=length(text)-(W-4)/6;
    p=text+(skip>0?skip:0);
    for(int x=2;*p && x<=W-6;x+=6,p++) {
        const Byte *c=font+9*(Byte)*p;
        for(int j=0;j<9;j++) for(int i=0;i<6;i++)
            if(c[j]&(1<<i)) frame[(H-12+j)*W+x+i]=0;
    }
}
static int thumb(Scroll *s,int start,int travel,int span) {
    s->max=opened && !scale && span>0?span:0;
    s->start=start;
    s->travel=travel;
    s->pos=clamp(s->pos,0,s->max);
    return start+(s->max?s->pos*travel/s->max:0);
}
static void draw_image(void) {
    int w=image_width,h=image_height;
    if(!scale) {
        w=min(w,AREA_W); h=min(h,AREA_H);
        for(int y=0;y<h;y++) {
            Pixel *src=image+(y+ver.pos)*image_width+hor.pos;
            Pixel *dst=frame+(33+y)*W+2;
            for(int x=0;x<w;x++) dst[x]=src[x];
        }
        return;
    }
    // ResizeImage: round scaled source coordinates and center without
    // enlarging a smaller image. Bound both axes for very narrow images.
    if(w>AREA_W || h>AREA_H) {
        if(AREA_W*h<=AREA_H*w) {
            h=clamp((h*AREA_W+w/2)/w,1,AREA_H);
            w=AREA_W;
        } else {
            w=clamp((w*AREA_H+h/2)/h,1,AREA_W);
            h=AREA_H;
        }
    }
    int left=2+AREA_W/2-w/2,top=33+AREA_H/2-h/2;
    for(int y=0;y<h;y++) {
        Pixel *src=image+((y*image_height+h/2)/h)*image_width;
        Pixel *dst=frame+(top+y)*W+left;
        for(int x=0;x<w;x++) dst[x]=src[(x*image_width+w/2)/w];
    }
}
static void draw_window(void) {
    box(0,0,W,H,0xefebef);
    put(2,4,21,21,tbOpen);
    put(25,4,21,21,tbPrev);
    put(48,4,21,21,tbNext);
    put(71,4,21,21,tbFit);
    box(2,30,W-3,1,0x94aece);
    box(W-16,33,15,H-79,0xdadada);
    box(2,H-31,W-18,15,0xdadada);
    put(W-16,33,15,15,arrow_up);
    put(W-16,H-46,15,15,arrow_down);
    put(2,H-31,15,15,arrow_left);
    put(W-31,H-31,15,15,arrow_right);
    put(W-16,thumb(&ver,48,H-129,image_height-AREA_H),15,35,scroll_v);
    put(thumb(&hor,17,W-83,image_width-AREA_W),H-31,35,15,scroll_h);
    if(opened) draw_image();
    status();
    draw_grip();
    present(W,H);
}
static void scroll_press(Scroll *s,int coord) {
    if(!s->max) return;
    if(coord<s->start) s->pos-=32;
    else if(coord>=s->start+s->travel+35) s->pos+=32;
    else {
        drag=s;
        grab=coord-s->start-s->pos*s->travel/s->max;
        if(grab<0 || grab>=35) grab=17;
    }
}
static void mouse(unsigned long event) {
    int x=event&65535,y=(event>>16)&65535,buttons=event>>32;
    if((buttons&256) || !(buttons&1)) drag=0;
    if(x>=W || y>=H) return;
    if(buttons&256) {
        if(y>=4 && y<25 && x>=2 && x<92 && (x-2)%23<21) {
            switch((x-2)/23) {
                case 0: choose(pick_image()); break;
                case 1: navigate(-1); break;
                case 2: navigate(1); break;
                case 3: scale=!scale; break;
            }
        } else if(x>=W-16 && y>=33 && y<H-31) scroll_press(&ver,y);
        else if(y>=H-31 && y<H-16 && x>=2 && x<W-16) scroll_press(&hor,x);
    }
    if(drag) {
        int n=(drag==&hor?x:y)-drag->start-grab;
        drag->pos=clamp(n,0,drag->travel)*drag->max/drag->travel;
    }
}
void imgview_main(const char *arg) {
    if(OS(13,31,450|(326<<16),0,0)<0 || create_canvas(0,450,326,150,136)<0) return;
    choose(arg);
    for(;;) {
        draw_window();
        long events=OS(15,1|2|8|2048|(retry_resize?0:RESIZE_EVENT),retry_resize?25:-1,0,0);
        if(events<0) return;
        if(((events&RESIZE_EVENT) || retry_resize) && resize_canvas()) drag=0;
        if(events&1) {
            int key=(key_event()>>8)&255;
            if(key==1) return;
            if(key==61 || key==24) choose(pick_image());
            if(key==73 || key==81) navigate(key==73?-1:1);
            if(key==33 || key==57) scale=!scale;
            if(key==75 || key==77) hor.pos+=key==75?-32:32;
            if(key==72 || key==80) ver.pos+=key==72?-32:32;
        }
        if(events&2) mouse(pointer_event());
        if(events&8) ver.pos-=32*clamp(OS(13,50,0,0,0),-127,127);
    }
}
