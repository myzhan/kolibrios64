/* Native port of programs/other/planet_v/{planet_v.asm,tile_fun.inc}.
 * SAS.Planet numbers the single root tile z1. Coordinates in the original
 * marker tree refer to tiles, not geographical degrees or screen pixels.
 */
typedef unsigned char Byte;
typedef unsigned Pixel;
typedef unsigned U;
enum { TILE=256, MAX_SIDE=TILE, PATH=4096, CAP=256,
       RECORD=40, HEADER=26 };
extern long native_call(long,long,long,long,long);
extern const Byte *glyphs(void);
extern void present(int,int);
extern int key_event(void), click_event(void);
extern const char *pick_folder(void);
extern int decode_png(int,long,Pixel *,int,int);
extern int decode_tile_gif(int,long,const Byte *,Pixel *);
#include "resize.h"
#define W client_width
#define H client_height
// Original 485x325 outer window, with a 24-pixel K64 title bar.
// At minimum size the map is exactly one SAS.Planet 256x256 tile.
#define SIDEBAR (W-220)
#define RIGHT (SIDEBAR-4)
#define BOTTOM (H-10)
#define CACHE_W min(190,W-333)
#define ROWS ((H<400 ? H-189 : H<504 ? 208 : H-296)/16)
#define NAME_Y (121+16*ROWS)
#define ACTION_Y (NAME_Y+28)
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
static int min(int a,int b) { return a<b?a:b; }
#include "raster-bmp.h"
#include "raster-image.h"

enum { MAP, CACHE, NAME, LIST };
static int zoom, mx, my, parent, children, focus, count, cur, top, selected, ntypes, type;
static char cache[PATH], filename[PATH], name[20], ext[10][10];
static const char *status;
static Pixel tile[TILE*TILE];
static Byte tree[HEADER+CAP*RECORD+1];
static Byte *node(int i) { return tree+HEADER+i*RECORD; }
static int length(const char *p) { int n=0; while(p[n]) n++; return n; }
static char *copy(char *p,const char *s) {
    while (*s) *p++=*s++;
    *p=0;
    return p;
}
static char *number(char *p,unsigned v) {
    if (v>=10) p=number(p,v/10);
    *p++='0'+v%10;
    *p=0;
    return p;
}
static int read_file(const char *path,Byte *out,int cap) {
    long fd=OS(4,path,0,0,0);
    if (fd<0) return -1;
    long size=OS(7,fd,0,2,0);
    int ok=size>=0 && size<=cap && !OS(7,fd,0,0,0) && read_exact(fd,out,size);
    OS(6,fd,0,0,0);
    return ok?(int)size:-1;
}
static void settings(void) {
    static Byte data[8192];
    int n=read_file("/SETTINGS/PLANET_V.INI",data,sizeof data-1);
    if (n<0) n=read_file("/SYS/PLANET_V.INI",data,sizeof data-1);
    int map=0;
    for(int i=0;i<n;) {
        int a=i;
        while(i<n && data[i]!=10 && data[i]!=13 && data[i]) ++i;
        data[i++]=0;
        int len=i-a-1;
        Byte *p=data+a;
        if (!len) continue;
        if (*p=='[') {
            map=len==5 && get32(p)==0x70614d5b && p[4]==']';
        } else if (map && len>=7 && get32(p)==0x68636143 && get16(p+4)==0x3d65 && len-6<PATH) {
            copy(cache,(char *)p+6);
        } else if (map && len>=7 && len<15 && p[0]=='e' && p[1]=='x' && p[2]=='t' &&
                   p[3]>='0' && p[3]<='9' && p[4]=='=' && p[5]=='.') {
            copy(ext[p[3]-'0'],(char *)p+5);
        }
    }
    for (int i=0;i<10;i++) if (*ext[i]) {
        if (ntypes!=i) copy(ext[ntypes],ext[i]);
        ++ntypes;
    }
    if (!ntypes) copy(ext[ntypes++],".jpg");
}

/* get_tile_path: group both coordinates into directories of 1024 tiles. */
static int tile_path(int z,int x,int y) {
    int len=length(cache);
    if (!len || len>PATH-64) return 0;
    char *p=copy(filename,cache);
    if(p[-1]!='/') *p++='/';
    p=number(copy(p,"z"),z);
    p=number(copy(p,"/"),x>>10);
    p=number(copy(p,"/x"),x);
    p=number(copy(p,"/"),y>>10);
    copy(number(copy(p,"/y"),y),ext[type]);
    return 1;
}
static int load_tile(int z,int x,int y) {
    if(!tile_path(z,x,y)) return 0;
    int fd=OS(4,filename,0,0,0);
    if(fd<0) return 0;
    Byte h[54];
    long bytes=OS(7,fd,0,2,0);
    int ok=0;
    if (bytes>=54 && !OS(7,fd,0,0,0) && read_exact(fd,h,54)) {
        if (get16(h)==0xd8ff) {
            struct k64_decoded_image image;
            // resize.h and JPEG share a private heap. The active client
            // stays below all decoder scratch, even on malformed JPEGs.
            long preserve=4L*W*H;
            if(!k64_jpeg_file(fd,bytes,preserve,&image,TILE,TILE*TILE) &&
               image.width==TILE && image.height==TILE) {
                for(int i=0;i<TILE*TILE;i++) tile[i]=image.pixels[i];
                ok=1;
            }
            k64_image_resize(preserve);
        } else if (get32(h)==0x474e5089 && get32(h+4)==0x0a1a0a0d)
            ok=!decode_png(fd,bytes,tile,TILE,TILE);
        else if (get32(h)==0x38464947) ok=decode_tile_gif(fd,bytes,h,tile);
        else if (get16(h)==0x4d42 && get32(h+18)==TILE &&
                 (get32(h+22)==TILE || get32(h+22)==0u-TILE))
            ok=read_bmp(fd,h,TILE,TILE,tile,bytes);
    }
    OS(6,fd,0,0,0);
    return ok;
}
static void box(int x,int y,int w,int h,Pixel color) {
    for(int j=0;j<h;j++) for(int i=0;i<w;i++) frame[(j+y)*W+x+i]=color;
}
static void text(int x,int y,int cells,Pixel color,const char *p) {
    const Byte *font=glyphs();
    for(;cells-->0 && *p && x<=W-6;x+=6,p++) {
        const Byte *c=font+9*(Byte)*p;
        for(int j=0;j<9;j++) for(int i=0;i<6;i++)
            if(c[j]&(1<<i)) frame[(y+j)*W+x+i]=color;
    }
}
static void draw_tile(int x,int y,int px,int py) {
    int limit=1<<(zoom-1);
    int w=min(TILE,RIGHT-px),h=min(TILE,BOTTOM-py);
    box(px,py,w,h,0xffffd0);
    if(x>=limit || y>=limit) return;
    int found=0;
    // The nearest parent is sampled using the low coordinate bits as
    // successive quadrants. No intermediate resampling buffer is needed.
    for(int level=0;level<(parent?min(zoom,6):1);level++) {
        if(!load_tile(zoom-level,x>>level,y>>level)) continue;
        int mask=(1<<level)-1;
        int ox=(x&mask)*TILE, oy=(y&mask)*TILE;
        for(int j=0;j<h;j++) for(int i=0;i<w;i++)
            frame[(py+j)*W+px+i]=tile[((oy+j)>>level)*TILE+((ox+i)>>level)];
        if(!level) return;
        found=1;
        break;
    }
    // Fractional tiles override only the quadrants actually present.
    if(children && zoom<24) for(int dy=0;dy<2;dy++) for(int dx=0;dx<2;dx++) {
        int cw=min(128,w-dx*128),ch=min(128,h-dy*128);
        if(cw<=0 || ch<=0 || !load_tile(zoom+1,2*x+dx,2*y+dy)) continue;
        found=1;
        for(int j=0;j<ch;j++) for(int i=0;i<cw;i++)
            frame[(py+dy*128+j)*W+px+dx*128+i]=tile[2*j*TILE+i*2];
    }
    if(!found) {
        const char *p=tile_path(zoom,x,y)?filename:"Invalid cache path";
        for(int j=0;*p && j<24 && 12+10*j<=h;j++,p+=40) {
            text(px+3,py+3+10*j,min(40,(w-3)/6),0xff,p);
            if(length(p)<=40) break;
        }
    }
}
// Retain the overlapping map pixels when an arrow moves the grid one
// tile. Traverse in memmove order so each source is read before reuse.
// A clipped trailing tile is decoded again if it becomes fully visible.
static void render_map(int dx,int dy) {
    for(int j=0;j<BOTTOM-35;j++) {
        int y=dy<0?BOTTOM-1-j:35+j,sy=y+dy*TILE;
        if(sy<35 || sy>=BOTTOM) continue;
        if(dx<0) {
            for(int x=RIGHT-1;x>=5+TILE;--x) frame[y*W+x]=frame[sy*W+x-TILE];
        } else if(dx || dy) {
            for(int x=5;x<RIGHT-dx*TILE;++x) frame[y*W+x]=frame[sy*W+x+dx*TILE];
        }
    }
    for(int y=35;y<BOTTOM;y+=TILE) for(int x=5;x<RIGHT;x+=TILE) {
        int sx=x+dx*TILE,sy=y+dy*TILE;
        if((dx || dy) && sx>=5 && sy>=35 &&
           sx+min(TILE,RIGHT-x)<=RIGHT && sy+min(TILE,BOTTOM-y)<=BOTTOM) continue;
        draw_tile(mx+(x-5)/TILE,my+(y-35)/TILE,x,y);
    }
}
static void repaint(void) {
    box(0,0,W,H,0xcbd7dd);
    render_map(0,0);
}
static void refresh(void) {
    status=0;
    focus=MAP;
    render_map(0,0);
}

/* box_lib tree_list.asm tl_save_mem. Keep every node's metadata, level,
 * icon, caption and original coordinate fields when round-tripping. */
static void load_marks(void) {
    int n=read_file("/SETTINGS/PL_METKI.LST",tree,sizeof tree);
    if(n<0) n=read_file("/SYS/PL_METKI.LST",tree,sizeof tree);
    if(n<HEADER+1 || get32(tree)!=0x65657274 || get16(tree+4)!=32 ||
       get16(tree+18)!=12 || get32(tree+6)>CAP ||
       n!=HEADER+1+RECORD*(int)get32(tree+6)) return;
    count=get32(tree+6);
    if(get32(tree+14)<(U)count) cur=get32(tree+14);
    if(get32(tree+22)<(U)count) top=get32(tree+22);
    for(int i=0;i<count;i++) node(i)[39]=0;
}
static void save_marks(void) {
    put32(tree,0x65657274);
    tree[4]=32; tree[5]=0;
    put32(tree+6,count);
    put32(tree+10,2);
    put32(tree+14,cur);
    put32(tree+18,12);
    put32(tree+22,top);
    *node(count)=0;
    status=OS(11,0,"/SETTINGS/PL_METKI.LST",tree,HEADER+count*RECORD+1)?"Save failed":"Markers saved";
}
static void add_mark(void) {
    if(!name[0]) { focus=NAME; return; }
    if(count==CAP) { status="Marker list full"; return; }
    cur=count++;
    Byte *m=node(cur);
    for(int i=0;i<RECORD;i++) m[i]=0;
    put32(m,cur+2); put32(m+8,mx); put32(m+12,my);
    m[16]=zoom;
    copy((char *)m+20,name);
    name[0]=0; focus=LIST; status="Marker added";
}
static void delete_mark(void) {
    if(!count) return;
    int depth=node(cur)[6];
    for(int i=cur+1;i<count && node(i)[6]>depth;i++) node(i)[6]--;
    for(int i=cur;i+1<count;i++) {
        for(int k=0;k<RECORD;k++) node(i)[k]=node(i+1)[k];
        put32(node(i),i+2);
    }
    if(cur==--count && cur) --cur;
    status="Marker deleted";
}
// As in tl_node_move_up/down, the toolbar arrows move the selected
// marker. Keyboard arrows move only the cursor through the tree.
static void move_mark(int delta) {
    int to=cur+delta;
    if(to<0 || to>=count) return;
    Byte *a=node(cur), *b=node(to);
    for(int i=8;i<RECORD;i++) {
        Byte t=a[i]; a[i]=b[i]; b[i]=t;
    }
    cur=to; focus=LIST;
    status="Marker moved";
}
static void go_mark(void) {
    if(!count) return;
    Byte *m=node(cur);
    int z=m[16];
    if(z<1 || z>24 || get32(m+8)>=1u<<(z-1) || get32(m+12)>=1u<<(z-1)) {
        status="Invalid marker";
        return;
    }
    zoom=z; mx=get32(m+8); my=get32(m+12);
    refresh();
}

static void button(int x,int y,int w,const char *label) {
    box(x,y,w,20,0x8a949c); box(x,y,w-1,19,0xdee6ea);
    text(x+(w-6*length(label))/2,y+5,w/6,0,label);
}
static void field(int x,int y,int w,const char *str,int id) {
    int len=length(str), cells=(w-10)/6;
    if(len>cells) str+=len-cells;
    box(x,y,w,20,id==focus && selected?0xa0c8f0:0xd0ffff);
    text(x+4,y+5,cells,0,str);
    if(id==focus && !selected) box(x+4+6*min(cells,len),y+4,1,12,0xff);
}
static void draw(void) {
    char buf[64];
    box(0,0,W,35,0xcbd7dd);
    box(RIGHT,35,W-RIGHT,H-35,0xcbd7dd);
    box(5,5,12,12,0xffffd0); box(5,20,12,12,0xffffd0);
    if(parent) text(8,6,1,0,"x");
    if(children) text(8,21,1,0,"x");
    text(21,6,12,0x800000,"Use parent");
    text(21,21,12,0x800000,"Use children");
    button(99,8,20,"-"); button(145,8,20,"+");
    number(buf,zoom);
    text(125,13,2,0,buf);
    text(175,13,6,0,"Cache:");
    field(215,8,CACHE_W,cache,CACHE);
    button(220+CACHE_W,8,26,"...");
    button(252+CACHE_W,8,75,"Refresh");
    if(SIDEBAR>=526) text(SIDEBAR,13,12,0,"Map type");
    for(int i=0;i<ntypes;i++) {
        int x=SIDEBAR+(i%5)*44,y=32+(i/5)*16;
        box(x,y,43,15,i==type?0x54768e:0xeeeeee);
        text(x+3,y+3,6,i==type?0xffffff:0,ext[i]);
    }
    char *p=number(copy(buf,"x "),mx);
    number(copy(p,"   y "),my);
    text(SIDEBAR,71,35,0,buf);
    text(SIDEBAR,92,25,0,"Markers");
    button(W-105,86,28,"^"); button(W-70,86,28,"v"); button(W-35,86,28,"*");
    if(top>count-ROWS) top=count-ROWS;
    if(cur<top) top=cur;
    if(cur>=top+ROWS) top=cur-ROWS+1;
    if(top<0) top=0;
    box(SIDEBAR,111,219,ROWS*16,0xfffff0);
    for(int i=0;i<ROWS && i+top<count;i++) {
        int index=i+top,y=111+i*16;
        Byte *m=node(index);
        int indent=min(m[6],6)*10;
        if(index==cur) box(SIDEBAR,y,219,16,focus==LIST?0x5073a1:0xb1ccdf);
        if(indent) text(SIDEBAR+indent-5,y+4,1,0x808080,"-");
        text(SIDEBAR+6+indent,y+4,19,index==cur&&focus==LIST?0xffffff:0,(char *)m+20);
        number(buf,m[16]);
        text(W-31,y+4,2,index==cur&&focus==LIST?0xffffff:0x455568,buf);
    }
    field(SIDEBAR,NAME_Y,219,name,NAME);
    button(SIDEBAR,ACTION_Y,106,"Add marker");
    button(SIDEBAR+113,ACTION_Y,106,"Save markers");
    const char *hints[]={"Arrows: move    +/-: zoom", "F2: save   F3: choose folder",
                         "Enter: go   Del: remove marker","F5: refresh   Tab: switch focus"};
    for(int i=0;i<4;i++) {
        int y=ACTION_Y+33+i*16;
        if(y+12<=H-20) text(SIDEBAR,y,36,0x365268,hints[i]);
    }
    if(status) text(SIDEBAR,H-20,33,0x800000,status);
    draw_grip();
    present(W,H);
}
static void choose(void) {
    const char *folder=pick_folder();
    if(folder && *folder) { copy(cache,folder); refresh(); }
}
static void scale(int delta) {
    if(delta>0 && zoom<24) { ++zoom; mx*=2; my*=2; }
    else if(delta<0 && zoom>1) { --zoom; mx/=2; my/=2; }
    else return;
    refresh();
}
static void select_marker(int offset) {
    focus=LIST;
    if(count) { cur=min(cur+offset,count-1); if(cur<0) cur=0; }
}
static void click(int x,int y) {
    status=0;
    if(y>=5 && y<32 && x>=5 && x<96) {
        if(y<18) parent=!parent; else children=!children;
        refresh();
    } else if(y>=8 && y<28) {
        if(x>=99 && x<119) scale(-1);
        if(x>=145 && x<165) scale(1);
        if(x>=215 && x<215+CACHE_W) { focus=CACHE; selected=1; }
        if(x>=220+CACHE_W && x<246+CACHE_W) choose();
        if(x>=252+CACHE_W && x<327+CACHE_W) refresh();
    } else if(x>=SIDEBAR && x<W) {
        if(y>=32 && y<64) {
            int i=(y-32)/16*5+(x-SIDEBAR)/44;
            if(i<ntypes) { type=i; refresh(); }
        } else if(y>=86 && y<106) {
            if(x>=W-35) go_mark();
            else if(x>=W-70) move_mark(1);
            else if(x>=W-105) move_mark(-1);
        } else if(y>=111 && y<111+ROWS*16) {
            int index=top+(y-111)/16;
            if(index<count) { cur=index; focus=LIST; }
        } else if(y>=NAME_Y && y<NAME_Y+20) { focus=NAME; selected=1; }
        else if(y>=ACTION_Y && y<ACTION_Y+20) { if(x<SIDEBAR+106) add_mark(); else if(x>=SIDEBAR+113) save_marks(); }
    } else if(y>=35) focus=MAP;
}
static int key(int raw) {
    int scan=(raw>>8)&255,ch=raw&255;
    if(scan&128) return 1;
    if(scan==1) { if(focus==MAP) return 0; focus=MAP; return 1; }
    if(scan==0x3c) { save_marks(); return 1; }
    if(scan==0x3d) { choose(); return 1; }
    if(scan==0x3f) { refresh(); return 1; }
    if(scan==15) { focus=(focus+1)%4; selected=1; return 1; }
    if(focus==CACHE || focus==NAME) {
        if(scan==28) {
            if(focus==CACHE) refresh(); else add_mark();
            return 1;
        }
        char *s=focus==CACHE?cache:name;
        int len=length(s),max=focus==CACHE?PATH-1:19;
        if(scan==14 || scan==83) {
            if(selected) s[0]=0;
            else if(len) {
                --len;
                if(focus==CACHE) while(len && ((Byte)s[len]&192)==128) --len;
                s[len]=0;
            }
        } else if(ch>=32 && ch!=127 && (focus==NAME || ch<128)) {
            if(selected) len=0;
            if(len<max) { s[len]=ch; s[len+1]=0; }
        } else return 1;
        selected=0;
        return 1;
    }
    if(focus==LIST) {
        if(scan==28) go_mark();
        if(scan==83) delete_mark();
        if(scan==72 || scan==80) select_marker(scan==72?-1:1);
        if(scan==73 || scan==81) select_marker(scan==73?-ROWS:ROWS);
        return 1;
    }
    int limit=(1<<(zoom-1))-1;
    if(ch=='+' || ch=='=' || scan==78) scale(1);
    else if(ch=='-' || scan==74) scale(-1);
    else {
        int old_x=mx,old_y=my;
        if(scan==75 && mx>0) --mx;
        else if(scan==77 && mx<limit) ++mx;
        else if(scan==72 && my>0) --my;
        else if(scan==80 && my<limit) ++my;
        else return 1;
        status=0;
        render_map(mx-old_x,my-old_y);
    }
    return 1;
}
void planet_main(const char *arg) {
    if(create_canvas(0,485,301,485,301)<0) return;
    zoom=1;
    parent=children=1;  // ch_flag_en on both original check_box2 objects
    settings();
    if(*arg) copy(cache,arg);
    load_marks();
    repaint();
    for(;;) {
        draw();
        long events=OS(15,1|2|8|2048|(retry_resize?0:RESIZE_EVENT),retry_resize?25:-1,0,0);
        if(events<0) return;
        if(((events&RESIZE_EVENT) || retry_resize) && resize_canvas()) repaint();
        if((events&1) && !key(key_event())) return;
        if(events&2) {
            int p=click_event();
            if(p>=0) click(p&65535,p>>16);
        }
        if(events&8) {
            int delta=OS(13,50,0,0,0);
            if(focus==LIST) select_marker(delta>0?-1:1);
            else scale(delta);
        }
    }
}
