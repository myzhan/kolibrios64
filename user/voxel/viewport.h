// Shared VOX document, projection, slice, window and paging controls.
#include "tree.h"
enum {MIN_W=550,MIN_H=390,
      PENCIL=11,BRUSH=12,ERASER=13,PALETTE=14};
extern long native_call(long,long,long,long,long),load_bounded(const char *,void *,long);
extern unsigned long block_pointer(void);
extern int key_event(void),shift_held(void);
extern void tool_cursor(int);
extern void present(int,int);
extern const Byte *glyphs(void),*toolbar_pixels(void);
extern const char *choose_model(int);
typedef struct {
    Tree model;
#ifdef VOX_MOVER
    Tree translated;
#endif
    U image[390*455*4],depth[390*455*4];
    Byte file[];
} Memory;
static int file_capacity;
static Memory *mem;
static Tree *tree;
#include "../common/resize.h"
#define W client_width
#define H client_height
static int initial_w,initial_h,buf_w,buf_h,preferred_tile;
static int PW,PH,GX,GY,view_w,view_h;
static int plane,panx,panz,cursor_x,cursor_z,mode=PENCIL,light=1,side,quality,modified;
static U pen=255;
static const char *message="";
static int size3(void) {return 1<<tree->header[0];}
static int limit=64,tile=8;
static U backdrop=0xefffff;
static int span(void) {return size3()>limit?limit:size3();}
extern int get_setting(const char *,const char *,Byte *,int,char *,int);
static int option(int n,const char *section,const char *key,int fallback,int rgb) {
    char text[64];
    if(n<=0 || !get_setting(section,key,mem->file,n,text,sizeof text)) return fallback;
    int result=0;
    const char *p=text;
    for(int i=0;i<(rgb?3:1);i++) {
        while(*p==' ' || *p=='\t') p++;
        if(*p<'0' || *p>'9') return fallback;
        int c=0;
        while(*p>='0' && *p<='9') {
            c=10*c+*p++-'0';
            if(c>(rgb?255:65535)) return fallback;
        }
        result=result*256+c;
        while(*p==' ' || *p=='\t') p++;
        if(rgb && i!=2 && *p++!=',') return fallback;
    }
    return *p && *p!=';' && *p!='#'?fallback:result;
}
static int clamp(int i,int hi) {return i<0?0:i>hi?hi:i;}
static int bounded(int i,int lo,int hi) {return lo+clamp(i-lo,hi-lo);}
static void settings(void) {
    int n=load_bounded(VOX_SETTINGS,mem->file,8192);
    U screen=native_call(13,9,0,0,0);
    int sw=screen&65535,sh=screen>>16;
    if(sw<1024) sw=1024;
    if(sh<768) sh=768;
    initial_w=bounded(option(n,"Window","w",550,0),MIN_W,sw);
    initial_h=bounded(option(n,"Window","h",415,0)-25,MIN_H,sh-24);
    int x=clamp(option(n,"Window","l",10,0),sw-initial_w);
    int y=clamp(option(n,"Window","t",10,0),sh-initial_h-24);
    if(native_call(13,31,initial_w|(initial_h<<16),x|(y<<16),0)<0) {
        initial_w=930;initial_h=570;
    }
    buf_w=bounded(option(n,"Window","buf_w",198,0),190,initial_w-32);
    buf_h=bounded(option(n,"Window","buf_h",231,0),206,initial_h-45-FOOTER);
    backdrop=option(n,"Window","c_background",0xffffff,1);
    int z=option(n,"Options","s_zoom",5,0);
    limit=1<<bounded(z,1,6);
    file_capacity=bounded(option(n,"Options","file_size",64,0)*1024,1024,CAP);
    preferred_tile=bounded(option(n,"Options","tile_size",10,0),4,255);
}
// Keep the section origin, the plane slider and hit testing in sync.
// Render at the stock depth-table resolution even on a compact desktop.
static void layout(void) {
    GY=W<WRAP_WIDTH?70:45;
    view_w=bounded(buf_w*W/initial_w,190,W-28-limit*4);
    view_h=bounded(buf_h*(H-GY)/(initial_h-(initial_w<WRAP_WIDTH?70:45)),206,H-GY-FOOTER);
    GX=view_w+15;
    tile=bounded(preferred_tile*W/initial_w,4,(W-GX-13)/limit);
    tile=clamp(tile,(H-GY-13)/limit);
    PW=bounded(view_w,6*limit,390);
    PH=bounded(view_h,7*limit,455);
}
static void reset_view(void) {
    plane=panx=panz=cursor_x=cursor_z=0;
    mode=PENCIL;modified=0;message="";
}
static void blank(void) {
    static const Byte initial[]={2,0,0,0,0,1,2,3,4,5,6,7,0,0,0,0};
    decode_tree(tree,initial,sizeof initial);
    reset_view();
    native_call(13,35,(long)VOX_NAME,sizeof(VOX_NAME)-1,0);
}
static void caption_path(const char *path) {
    U len=0;
    while(path[len]) len++;
    if(len>60) path+=len-60,len=60;
    native_call(13,35,(long)path,len,0);
}
// An aligned viewport is one subtree. Count only the nodes at the
// requested editing depth so coarser levels do not bias the initial view.
static U best_count,layers[64];
static U locate(U i,int x,int y,int z,int width,int window) {
    if(width==window) for(int j=0;j<window;j++) layers[j]=0;
    if(width==1) {layers[y%window]++;return 1;}
    U total=0;
    int step=width/2;
    for(U j=tree->pool[i].child;j;j=tree->pool[j].next) {
        U b=tree->header[4+(tree->pool[j].color>>24)];
        total+=locate(j,x+((b&1)?step:0),y+((b&2)?step:0),z+((b&4)?step:0),step,window);
    }
    if(width==window && total>best_count) {
        best_count=total;
        cursor_x=panx=x;cursor_z=panz=z;
        int peak=0;
        for(int j=1;j<window;j++) if(layers[j]>layers[peak]) peak=j;
        plane=y+peak;
    }
    return total;
}
// Encoded bytes sit between the persistent model and the disposable canvas.
// Open and Save always redraw, so only the canvas pointer needs to move.
static int reserve_file(unsigned long bytes) {
    if(bytes>CAP) return 0;
    if(bytes<=(unsigned)file_capacity) return 1;
    long prefix=(sizeof(Memory)+bytes+15)&~15L;
    long base=native_call(13,57,prefix+4L*W*H,0,0);
    if(base<0) return 0;
    client_prefix=prefix;
    frame=(U *)(base+prefix);
    file_capacity=bytes;
    return 1;
}
static void open_model(const char *path) {
    if(!path || !*path) return;
    unsigned long stat[8];
    if(native_call(8,(long)path,(long)stat,0,0)<0) {message="Cannot read VOX";return;}
    if(!reserve_file(stat[0])) {message="VOX too large or no memory";return;}
    long n=load_bounded(path,mem->file,file_capacity);
    if(n<0 || !decode_tree(tree,mem->file,n)) {message="Invalid VOX or read error";return;}
    reset_view();caption_path(path);
    if(size3()>span()) {
        best_count=0;
        locate(1,0,0,0,size3(),span());
    }
}
static void save_as(void) {
    const char *path=choose_model(1);
    if(!path) return;
    if(!reserve_file(12+4L*tree->live)) {message="No memory for VOX";return;}
    U n=encode_tree(tree,mem->file);
    if(native_call(11,0,(long)path,(long)mem->file,n)) message="Unable to save";
    else {modified=0;caption_path(path);message="Saved";}
}
static void rect(int x,int y,int w,int h,U rgb) {
    for(int j=y;j<y+h;j++) for(int i=x;i<x+w;i++) frame[j*W+i]=rgb;
}
static void text_at(int x,int y,const char *s) {
    for(;*s && x+6<W;s++,x+=6) {
        const Byte *p=glyphs()+9*(Byte)*s;
        for(int j=0;j<9;j++) for(int i=0;i<6;i++)
            if(p[j]&(1<<i)) frame[(j+y)*W+x+i]=0x181818;
    }
}
static void digits(int x,int y,U n,int hex) {
    char buf[12];
    int i=11;
    buf[i]=0;
    U base=hex?16:10;
    do {buf[--i]="0123456789ABCDEF"[n%base];n/=base;} while(n || (hex && i>5));
    text_at(x,y,buf+i);
}
#include "projection.h"
#include "render.h"
static U palette_color(U cell) {
    U i=512-cell;
    i^=i>>1; // Original palette walks the Gray code in reverse order.
    return ((i&7)*32+31)|(((i>>3&7)*32+31)<<8)|(((i>>6&7)*32+31)<<16);
}
static void preview(void) {
    rect(5,GY,view_w,view_h,backdrop);
    if(mode==PALETTE) {
        for(int i=0;i<512;i++) rect(10+i%18*10,GY+3+i/18*7,9,6,palette_color(i));
        return;
    }
    int q=quality+1;
    for(int i=0;i<PW*PH*q*q;i++) {mem->image[i]=backdrop;mem->depth[i]=0;}
    render_nodes(1,0,0,0,size3()*q);
    int dw=PW,dh=PH;
    if(dw>view_w) {dw=view_w;dh=PH*dw/PW;}
    if(dh>view_h) {dh=view_h;dw=PW*dh/PH;}
    int left=5+(view_w-dw)/2,top=GY+(view_h-dh)/2;
    for(int y=0;y<dh;y++) for(int x=0;x<dw;x++) {
        U *p=mem->image+(y*PH/dh)*q*PW*q+(x*PW/dw)*q;
        U rgb=*p;
        if(quality) {
            U a=0,b=0;
            for(int k=0;k<4;k++) {
                U c=p[(k&1)+(k>>1)*PW*2];
                a+=c&0xff00ff;b+=c&0xff00;
            }
            rgb=((a>>2)&0xff00ff)|((b>>2)&0xff00);
        }
        frame[(top+y)*W+left+x]=rgb;
    }

}
static void outline(int x,int y,int w,int h,U c) {
    rect(x,y,w,1,c);rect(x,y+h-1,w,1,c);
    rect(x,y,1,h,c);rect(x+w-1,y,1,h,c);
}
// Coarser leaves occupy a square on the section. A node with finer
// descendants is an outline at the current level, not a solid cell.
static void draw_slice(U i,int x,int y,int z,int length) {
    int n=span();
    if(plane<y || plane>=y+length || x+length<=panx || x>=panx+n ||
       z+length<=panz || z>=panz+n) return;
    Node *node=tree->pool+i;
    if(length==1 || !node->child) {
        if(i==1 && !node->color && !node->child) return;
        if(length>n) {x=panx;z=panz;length=n;}
        int left=GX+(x-panx)*tile,top=GY+(panz+n-z-length)*tile,w=tile*length;
        U c=node->color&0xffffff;
        if(node->child) outline(left,top,w,w,c);
        else {
            rect(left,top,w,w,c);
            if(length>1) outline(left+1,top+1,w-2,w-2,
                                 shade_mix(c,backdrop));
        }
        return;
    }
    length/=2;
    for(U j=node->child;j;j=tree->pool[j].next) {
        U bits=tree->header[4+(tree->pool[j].color>>24)];
        draw_slice(j,x+((bits&1)?length:0),y+((bits&2)?length:0),
                z+((bits&4)?length:0),length);
    }
}
static int dragging;
static void pan_to(int x,int z) {
    cursor_x+=x-panx;cursor_z+=z-panz;
    panx=x;panz=z;
}
static int scroll_view(int x,int y,U flags) {
    int n=span(),w=n*tile,pages=size3()/n;
    if(flags&256) {
        if(x>=5 && x<5+view_w && y>=GY+view_h+1 && y<GY+view_h+9) dragging=2;
        else if(pages>1 && x>=GX && x<GX+w && y>=GY+w+2 && y<GY+w+9) dragging=3;
        else if(pages>1 && y>=GY && y<GY+w && x>=GX+w+2 && x<GX+w+9) dragging=4;
    }
    if(dragging>=2) {
        // Capture one axis until release, even if the pointer crosses the grid.
        int axis=dragging;
        if(!(flags&1)) dragging=0;
        int old_x=panx,old_z=panz,old_plane=plane;
        if(axis==2) plane=clamp(x-5,view_w-1)*size3()/view_w;
        if(axis==3) pan_to(clamp(x-GX,w-1)*pages/w*n,panz);
        if(axis==4) pan_to(panx,(pages-1-clamp(y-GY,w-1)*pages/w)*n);
        return old_x!=panx || old_z!=panz || old_plane!=plane;
    }
    if(!(flags&1)) dragging=0;
    return -1;
}
static void draw_sliders(void) {
    int n=span(),w=n*tile,slider=GY+view_h+1;
    if(n<size3()) {
        text_at(7,slider-19,"X");digits(22,slider-19,panx,0);
        text_at(70,slider-19,"Z");digits(85,slider-19,panz,0);
    }
    rect(5,slider,view_w,7,0xffffff);
    rect(5+plane*(view_w-6)/size3(),slider,6,7,0x4266a0);
    if(size3()>n) {
        int pages=size3()/n;
        rect(GX,GY+w+2,w,7,0xffffff);
        rect(GX+w+2,GY,7,w,0xffffff);
        rect(GX+panx/n*w/pages,GY+w+2,w/pages,7,0x4266a0);
        rect(GX+w+2,GY+(pages-1-panz/n)*w/pages,7,w/pages,0x4266a0);
    }
}
static void zoom_view(int delta) {
    int next=tree->header[0]+delta;
    if(next<0 || next>VOX_LEVELS) return;
    tree->header[0]=next;
    if(delta>0) {cursor_x*=2;cursor_z*=2;plane*=2;}
    else {cursor_x/=2;cursor_z/=2;plane/=2;}
    panx=cursor_x/span()*span();panz=cursor_z/span()*span();
}
static void draw_icon(int k,int x,int y,int active) {
    const Byte *icons=toolbar_pixels();
    rect(x,y,21,21,0xe7e7e7);
    for(int j=0;j<16;j++) for(int i=0;i<16;i++) {
        const Byte *p=icons+((k*16+j)*16+i)*3;
        frame[(j+y+2)*W+x+2+i]=(p[0]<<16)|(p[1]<<8)|p[2];
    }
    if(active) outline(x,y,21,21,0x2457a4);
}
