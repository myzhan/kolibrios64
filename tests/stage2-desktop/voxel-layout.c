// Exercise the actual editor layout and rasterizer with synthetic INI values.
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../user/voxel/voxel.c"

static int deny_growth;
static const char model_path[]="user/voxel/models/home_19_et.vox";
static unsigned long model_bytes;
static Byte icons[27*16*16*3],font[256*9];
static long placed,origin;
static int config;

long native_call(long sys,long op,long value,long pos,long flags) {
    if(sys==8) {
        assert(!strcmp((const char *)op,model_path));
        unsigned long *stat=(unsigned long *)value;
        stat[0]=model_bytes;
        return 0;
    }
    if(sys==11) {
        assert(op==0 && !strcmp((const char *)value,model_path));
        assert(pos==(long)mem->file && (unsigned long)flags==12+4UL*tree->live);
        assert((unsigned long)flags>model_bytes && flags<=file_capacity);
        assert(decode_tree(tree,mem->file,flags));
        return 0;
    }
    assert(sys==13);
    if(op==57) return deny_growth?-1:(long)mem;
    if(op==9) return 1920|(1080<<16);
    if(op==31) {placed=value;origin=pos;}
    return 0;
}
long load_bounded(const char *name,void *dest,long capacity) {
    if(!strcmp(name,model_path)) {
        FILE *f=fopen(name,"rb");
        assert(f && capacity>=(long)model_bytes);
        size_t n=fread(dest,1,capacity,f);
        assert(n==model_bytes);
        fclose(f);
        return n;
    }
    return config;
}
int get_setting(const char *section,const char *key,Byte *data,int n,char *out,int cap) {
    (void)section;(void)data;(void)n;
    const char *s=NULL;
    if(!strcmp(key,"file_size")) s="256";
    if(!strcmp(key,"w")) s="1100";
    if(!strcmp(key,"h")) s="735";
    if(!strcmp(key,"l")) s="365";
    if(!strcmp(key,"buf_w")) s="460";
    if(!strcmp(key,"buf_h")) s="550";
    if(!strcmp(key,"s_zoom")) s="6";
    if(!strcmp(key,"tile_size")) s="9";
    if(!strcmp(key,"c_background")) s="256,0,0";
    if(!s) return 0;
    assert((int)strlen(s)<cap);
    strcpy(out,s);
    return 1;
}
int key_event(void) {return 0;}
int shift_held(void) {return 0;}
static unsigned long event;
unsigned long block_pointer(void) {return event;}
static void mouse(int x,int y,unsigned flags) {
    event=((unsigned long)flags<<32)|(y<<16)|x;
    pointer();
}
void tool_cursor(int id) {(void)id;}
void present(int w,int h) {assert(w==W && h==H);}
const Byte *glyphs(void) {return font;}
const Byte *toolbar_pixels(void) {return icons;}
const char *choose_model(int save) {return save?model_path:NULL;}

static void check(int w,int h) {
    W=w;H=h;
    layout();
    assert(tile>=4 && GX+limit*tile+9<=W && GY+limit*tile+9<=H);
    assert(view_h+GY+55<H && view_w+5<GX);
    for(int k=0;k<27;k++) assert(tool_x(k)+21<=w && tool_y(k)+21<GY);
    frame=malloc((size_t)W*H*sizeof *frame);
    assert(frame);
    blank();
    tree->header[0]=config?6:5;
    tree->pool[1].color=0x123456;
    light=0;
    for(side=0;side<2;side++) for(quality=0;quality<2;quality++) {
        draw();
        assert(frame[(GY+view_h/2)*W+5+view_w/2]==0x123456);
    }
    side=quality=0;
    tree->header[0]+=2;
    int grid=tile*limit;
    mouse(GX,GY+grid+4,257);
    mouse(GX+grid-1,GY+10,1);
    mouse(GX+grid-1,GY+10,0);
    assert(panx==3*limit && cursor_x==panx && !dragging && !modified);
    mouse(GX+grid+4,GY,257);
    mouse(GX+5,GY+grid/2,0);
    assert(panz==limit && cursor_z==panz && !dragging && !modified);
    draw();
    assert(frame[(GY+view_h/2)*W+5+view_w/2]==0x123456);
    assert(frame[(GY+grid/2)*W+GX+grid/2]==0x123456);
    mode=PALETTE;
    mouse(GX+1,GY+1,0);
    assert(mode==PALETTE);
    draw();
    assert(frame[(GY+3)*W+10]==palette_color(0));
    free(frame);
}
int main(void) {
    mem=calloc(1,sizeof(Memory)+CAP+1920*1030*4L+16);
    assert(mem);
    tree=&mem->model;
    make_brushes();
    settings();
    assert(placed==(550|(390<<16)) && limit==32 && preferred_tile==10);
    assert(file_capacity==65536);
    check(550,390);
    config=1;
    settings();
    assert(placed==(1100|(710<<16)) && origin==(365|(10<<16)));
    assert(buf_w==460 && buf_h==550 && backdrop==0xffffff);
    assert(limit==64 && preferred_tile==9);
    check(550,390);
    check(685,390);
    check(686,390);
    check(1100,710);
    assert(GX==475 && view_h==550 && tile==9);
    check(1920,1030);
    assert(file_capacity==262144);
    FILE *f=fopen(model_path,"rb");
    assert(f && !fseek(f,0,SEEK_END));
    model_bytes=ftell(f);
    fclose(f);
    assert(model_bytes>262144);
    frame=NULL;
    deny_growth=1;
    open_model(model_path);
    assert(file_capacity==262144 && !frame && tree->pool[1].color==0x123456);
    deny_growth=0;
    open_model(model_path);
    assert((unsigned long)file_capacity==model_bytes && 12+4UL*tree->live==model_bytes);
    assert((Byte *)frame>=mem->file+file_capacity && !((long)frame&15));
    assert(!reserve_file(CAP+1) && (unsigned long)file_capacity==model_bytes);
    draw();
    // Add a previously absent point and verify that Save grows the buffer again.
    int x=0;
    while(x<size3() && voxel(tree,x,0,0,0,0)!=EMPTY) x++;
    assert(x<size3() && voxel(tree,x,0,0,0x556677,1)==0x556677);
    modified=1;
    save_as();
    assert(!modified && voxel(tree,x,0,0,0,0)==0x556677);
    draw();
    free(mem);
    puts("PASS VoxelEditor settings, tool bounds and coarse projection and large edits");
}
