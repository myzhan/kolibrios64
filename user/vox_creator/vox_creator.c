// Native x86-64 port of IgorA's three-texture voxel builder.
#include "../voxel/tree.h"
#include "../voxel/projection.h"
#include "sections.h"
extern long native_call(long,long,long,long,long),load_bounded(const char *,void *,long);
extern const char *choose_image(int);
extern const Byte *glyphs(void),*toolbar_pixels(void);
extern int key_event(void),click_event(void),decode_png(int,long,U *,unsigned,unsigned);
extern void present(int,int);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
typedef U Pixel;
enum { W=410,H=495,PW=384,PH=448,MAX_SIDE=1024,AREA=MAX_SIDE*MAX_SIDE };
static unsigned min(unsigned a,unsigned b) {return a<b?a:b;}
#include "../common/raster-bmp.h"
#include "../common/raster-image.h"
typedef struct {
    Tree tree;
    U canvas[W*H],image[PW*PH],depth[PW*PH];
    U decoded[AREA];
    U storage[];
} Memory;
static Memory *mem;
static Tree *tree;
U *frame;
static Sections input;
static int running,show_inputs;
static const char *notice="Load top, side and front textures";
enum { quality=0,light=0,side=0,limit=0,plane=0,panx=0,panz=0 };
static int size3(void) {return 64;}
static int span(void) {return 64;}
#include "../voxel/render.h"

// All three texture slots use the largest loaded area. Ring sections and
// decoder scratch follow the slots and never overlap a live source.
static unsigned slot;
static unsigned long resident(void) {return sizeof(Memory)+12UL*slot;}
static int reserve_slots(unsigned area) {
    if(area<=slot) return 1;
    if(k64_image_resize(sizeof(Memory)+12UL*area)<0) return 0;
    for(int k=2;k>=0;k--) {
        U *dst=mem->storage+area*k;
        for(int i=input.width[k]*input.width[k];i>0;i--)
            dst[i-1]=input.texture[k][i-1];
        input.texture[k]=dst;
    }
    slot=area;
    return 1;
}
#include "../common/decode-raster.h"
static int read_texture(int fd) {
    struct k64_decoded_image image;
    int n=0;
    if(decode_raster(fd,resident(),mem->decoded,&image) && image.width==image.height) {
        n=image.width;
        if(mem->decoded!=image.pixels)
            for(int i=0;i<n*n;i++) mem->decoded[i]=image.pixels[i];
    }
    k64_image_resize(resident());
    return n;
}
static void load_texture(int index) {
    const char *path=choose_image(0);
    if(!path) return;
    int fd=OS(4,path,0,0,0);
    int n=fd<0?0:read_texture(fd);
    if(fd>=0) OS(6,fd,0,0,0);
    if(n<3) {notice="Use a square texture, 3 to 1024 pixels";return;}
    if(!reserve_slots(n*n)) {notice="Out of memory";return;}
    input.width[index]=n;
    for(int i=0;i<n*n;i++) input.texture[index][i]=mem->decoded[i]&0xffffff;
    notice="Build or add to the current model";
    show_inputs=1;
}
static void blank(void) {
    static const Byte empty[]={2,0,0,0,0,1,2,3,4,5,6,7,0,0,0,0};
    decode_tree(tree,empty,sizeof empty);
    show_inputs=1;
}
static void open_vox(const char *path) {
    if(!path || !*path) return;
    long bytes=load_bounded(path,mem->decoded,CAP);
    if(bytes<0 || !decode_tree(tree,(Byte *)mem->decoded,bytes)) {
        notice="Invalid VOX file";return;
    }
    show_inputs=0;notice="Opened";
}
static void finish(const char *msg) {
    running=show_inputs=0;
    notice=msg;
    k64_image_resize(resident());
}
static void action(int k) {
    if(running) {
        if(k==8) finish("Stopped");
        return;
    }
    if(k==0) {blank();notice="New model";}
    if(k==1) open_vox(choose_image(0));
    if(k==2) {
        const char *path=choose_image(1);
        if(!path) return;
        U bytes=encode_tree(tree,(Byte *)mem->decoded);
        notice=OS(11,0,path,mem->decoded,bytes)?"Save failed":"Saved";
    }
    if(k>=3 && k<=5) load_texture(k-3);
    if(k==6 || k==7) {
        int n=input.width[0];
        if(k64_image_resize(resident()+12L*n*n)<0) {notice="Out of memory";return;}
        if(!prepare_sections(&input,tree,k==7,mem->storage+3*slot)) {
            finish("Three square textures of equal size required");
            show_inputs=1;return;
        }
        running=1;notice="Building";
    }
    if(k==9) {rotate_tree(tree,0);show_inputs=0;notice="Rotated around Z";}
}
static void text_at(int x,int y,const char *s) {
    for(;*s && x+6<W;s++,x+=6) {
        const Byte *g=glyphs()+9*(Byte)*s;
        for(int j=0;j<9;j++) for(int i=0;i<6;i++)
            if(g[j]&(1<<i)) frame[(y+j)*W+x+i]=0x181818;
    }
}
static void creator_number(int x,int y,U v) {
    char buf[12];int i=11;buf[i]=0;
    do {buf[--i]='0'+v%10;v/=10;} while(v);
    text_at(x,y,buf+i);
}
static int tool_x(int k) {return 5+k*25+(k>=3?5:0);}
static void thumbnail(U *src,int n,int left,int top,int w) {
    for(int y=0;y<w;y++) for(int x=0;x<w;x++)
        frame[(top+y)*W+left+x]=src[(y*n/w)*n+x*n/w];
}
static void draw(void) {
    for(int i=0;i<W*H;i++) frame[i]=0xc8c8c8;
    const Byte *icon=toolbar_pixels();
    for(int k=0;k<10;k++) {
        int left=tool_x(k);
        for(int y=0;y<21;y++) for(int x=0;x<21;x++)
            frame[(5+y)*W+left+x]=running && k==8?0x95bfff:0xe7e7e7;
        for(int y=0;y<16;y++) for(int x=0;x<16;x++,icon+=3)
            frame[(7+y)*W+left+2+x]=(icon[0]<<16)|(icon[1]<<8)|icon[2];
    }
    text_at(275,9,"Size");
    creator_number(307,9,12+tree->live*4);
    for(int i=0;i<PW*PH;i++) {mem->image[i]=0xffffff;mem->depth[i]=0;}
    if(!running && !show_inputs) render_nodes(1,0,0,0,64);
    for(int y=0;y<PH;y++) for(int x=0;x<PW;x++) frame[(35+y)*W+5+x]=mem->image[y*PW+x];
    if(running || show_inputs) {
        for(int k=0;k<3;k++) {
            int n=input.width[k],x=5+128*k;
            text_at(x+3,166,k==0?"Top":k==1?"Side":"Front");
            if(n) {thumbnail(input.texture[k],n,x,35,min(n,126));creator_number(x+48,166,n);}
        }
        if(running && input.y) {
            thumbnail(input.ring[(input.y-1)%3],input.size,5,182,min(input.size,288));
            creator_number(305,200,input.y);
        }
    }
    text_at(5,485,notice);
    present(W,H);
}
void raster_main(const char *arg) {
    long base=k64_image_resize(resident());
    if(base<0) return;
    mem=(Memory *)base;tree=&mem->tree;frame=mem->canvas;
    make_brushes();blank();open_vox(arg);
    for(;;) {
        draw();
        long e=OS(15,3,running?1:-1,0,0);
        if(e<0) return;
        if(e&1) {
            int k=key_event()>>8&255;
            if(k==1) {if(!running) return;action(8);}
            if(k==60 || k==61) action(k==60?2:1);
            if(k==28) action(6);
        }
        if(e&2) {
            int p=click_event(),x=p&65535,y=(unsigned)p>>16;
            if(y>=5 && y<26) for(int i=0;i<10;i++)
                if(x>=tool_x(i) && x<tool_x(i)+21) {action(i);break;}
        }
        if(running) {
            int result=next_section(&input,tree);
            if(result<=0) finish(result<0?"Model full, partial result":"Complete");
        }
    }
}
