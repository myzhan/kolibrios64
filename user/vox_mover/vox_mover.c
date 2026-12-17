// Native Voxel mover. Offsets are always relative to the original tree.
#define VOX_MOVER
#define VOX_SETTINGS "/KOLIBRIOS/3D/VOXEL_EDITOR/UTILITES/VOX_MOVER.INI"
#define VOX_NAME "Voxel mover"
enum { WRAP_WIDTH=470,FOOTER=10 };
#include "../voxel/viewport.h"
#include "translate.h"

static int offset[3],ready;
static int tool_x(int i) {return 5+25*i+(i>=3?5:0);}
static void signed_number(int x,int y,int value) {
    if(value<0) text_at(x,y,"-");
    digits(x+6,y,value<0?-value:value,0);
}
static void draw(void) {
    rect(0,0,W,H,0xc8c8c8);
    for(int i=0;i<18;i++)
        draw_icon(i,tool_x(i),5,(i==9 && light) || (i==10 && quality) || (i==11 && ready));
    text_at(469,11,ready?"Result":"Source");
    text_at(5,31,"Color");rect(42,29,15,13,pen);digits(61,31,pen,1);
    text_at(111,31,"Cursor");digits(154,31,cursor_x,0);text_at(180,31,"x");digits(190,31,cursor_z,0);
    if(!*message || GY+span()*tile+92<H) for(int i=0;i<3;i++) {
        int x=224+44*i;
        text_at(x,31,i==0?"X":i==1?"Y":"Z");
        signed_number(x+7,31,offset[i]);
    }
    text_at(365,31,"Zoom");digits(397,31,tree->header[0],0);
    text_at(425,31,"Plane");digits(466,31,plane,0);
    preview();
    int n=span(),w=n*tile;
    rect(GX,GY,w,w,backdrop);
    for(int z=1;z<n;z++) for(int x=1;x<n;x++)
        frame[W*(GY+z*tile)+GX+x*tile]=0x7c838a;
    draw_slice(1,0,0,0,size3());
    int x=GX+(cursor_x-panx)*tile,z=GY+(panz+n-1-cursor_z)*tile;
    outline(x+1,z+1,tile-2,tile-2,0x727272);
    outline(GX-1,GY-1,w+2,w+2,0x737373);
    draw_sliders();
    if(n==size3()) {
        rect(GX,GY+w+2,w,6,0xffffff);
        rect(GX+plane*tile,GY+w+2,tile,6,0x4266a0);
    }
    int y=GY+w+13;
    if(y+10<H) text_at(GX,y,"X-/+   Y-/+   Z-/+");
    if(y+27<H) text_at(GX,y+17,"Enter: move    F2: save");
    if(y+44<H) text_at(GX,y+34,"PgUp/PgDn: plane");
    if(y+61<H) text_at(GX,y+51,"Right click: pick color");
    if(y+79<H) text_at(GX,y+69,message);
    else text_at(220,31,message);
    draw_grip();
    present(W,H);
}
static void source_view(void) {
    ready=0;tree=&mem->model;
}
static int apply_move(void) {
    source_view();
    if(!translate_tree(tree,&mem->translated,offset)) {
        message="Model exceeds node limit";return 0;
    }
    tree=&mem->translated;
    ready=1;message="Moved";
    return 1;
}
static void action(int i) {
    message="";
    if(i==0 || i==1) {
        const char *path=i?choose_model(0):0;
        if(i && !path) return;
        source_view();
        if(i) open_model(path);else blank();
        if(!*message) for(int j=0;j<3;j++) offset[j]=0;
    } else if(i==2) {
        if(ready || apply_move()) save_as();
    } else if(i<=4) {
        source_view();zoom_view(i==3?1:-1);
    } else if(i<=6) {
        source_view();rotate_tree(tree,i-5);
    } else if(i<=8) plane=(plane+(i==7?1:-1))&(size3()-1);
    else if(i==9) light^=1;
    else if(i==10) quality^=1;
    else if(i==11) apply_move();
    else {
        source_view();
        int *d=offset+(i-12)/2;
        *d=bounded(*d+((i&1)?1:-1),-1024,1024);
    }
}
static int pointer(void) {
    unsigned long e=block_pointer();
    U flags=e>>32;
    int x=e&65535,y=e>>16&65535;
    if((flags&768) || (U)e==~0u) dragging=0;
    if((U)e==~0u) return 0;
    if((flags&256) && y>=5 && y<26)
        for(int i=0;i<18;i++) if(x>=tool_x(i) && x<tool_x(i)+21) {action(i);return 1;}
    int scroll=scroll_view(x,y,flags);
    if(scroll>=0) return scroll;
    int n=span(),w=n*tile;
    int grid=x>=GX && x<GX+w && y>=GY && y<GY+w;
    if((flags&512) && (grid || (x>=5 && x<5+view_w && y>=GY && y<GY+view_h))) {
        pen=frame[y*W+x]&0xffffff;return 1;
    }
    if((flags&256) && n==size3() && x>=GX && x<GX+w && y>=GY+w+2 && y<GY+w+8) {
        plane=(x-GX)/tile;return 1;
    }
    if(!grid || !(flags&257)) return 0;
    cursor_x=panx+(x-GX)/tile;cursor_z=panz+n-1-(y-GY)/tile;
    return 1;
}
void voxel_main(const char *arg) {
    long address=native_call(13,57,sizeof(Memory)+8192,0,0);
    if(address<0) return;
    mem=(Memory *)address;source_view();
    make_brushes();settings();
    if(create_canvas(sizeof(Memory)+file_capacity,initial_w,initial_h,MIN_W,MIN_H)<0) return;
    layout();blank();open_model(arg);
    int refresh=1;
    for(;;) {
        if(refresh) draw();
        long e=native_call(15,15|(retry_resize?0:RESIZE_EVENT),dragging?1:retry_resize?25:-1,0,0);
        if(e<0) break;
        refresh=e&9;
        if(((e&RESIZE_EVENT) || retry_resize) && resize_canvas()) {
            dragging=0;layout();refresh=1;
        }
        if(e&1) {
            int scan=key_event()>>8&255;
            if(scan==1) break;
            if(scan==60) action(2);
            if(scan==61) action(1);
            if(scan==28) action(11);
            if(scan==73 || scan==81) action(scan==73?7:8);
            if(scan==13 || scan==12) action(scan==13?3:4);
            if(scan==75 || scan==77) pan_to(clamp(panx+(scan==75?-limit:limit),size3()-span()),panz);
            if(scan==72 || scan==80) pan_to(panx,clamp(panz+(scan==72?limit:-limit),size3()-span()));
        }
        if(e&8) action((int)native_call(13,50,0,0,0)<0?7:8);
        if((e&6) || dragging) refresh|=pointer();
    }
}
