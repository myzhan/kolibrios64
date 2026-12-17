// Native port of IgorA's KolibriOS Voxel editor.
#define VOX_SETTINGS "/KOLIBRIOS/3D/VOXEL_EDITOR/VOX_EDITOR.INI"
#define VOX_NAME "Voxel editor"
enum { WRAP_WIDTH=686,FOOTER=70 };
#include "viewport.h"
static int bw=5,bh=5;
static U brush[32*32],scratch[32*32];
static int tool_x(int i) {
    return W<686 && i>=17?5+25*(i-17):5+25*i+(i>=3?5:0);
}
static int tool_y(int i) {return W<686 && i>=17?30:5;}
static void draw(void) {
    static int active_tool;
    if(active_tool!=mode) {
        tool_cursor(mode-PENCIL);
        active_tool=mode;
    }
    int n=span();
    rect(0,0,W,H,0xc8c8c8);
    for(int k=0;k<27;k++)
        draw_icon(k,tool_x(k),tool_y(k),k==mode || (k==15 && light) || (k==16 && quality));
    int status=GY-14;
    text_at(5,status,"Color");rect(42,status-2,15,13,pen);digits(61,status,pen,1);
    text_at(118,status,"Cursor");digits(164,status,cursor_x,0);text_at(193,status,"x");digits(205,status,cursor_z,0);
    text_at(243,status,"Brush");digits(284,status,bw,0);text_at(301,status,"x");digits(312,status,bh,0);
    text_at(344,status,"Zoom");digits(380,status,tree->header[0],0);
    text_at(425,status,"Plane");digits(466,status,plane,0);
    text_at(W<686?270:525,W<686?35:status,mode==BRUSH?"Brush":mode==ERASER?"Erase":mode==PALETTE?"Palette":"Pencil");
    if(modified) text_at(W<686?327:585,W<686?35:status,"*");
    text_at(W<686?340:600,W<686?35:status,message);
    preview();
    int w=n*tile;
    rect(GX,GY,w,w,backdrop);
    for(int z=1;z<n;z++) for(int x=1;x<n;x++)
        frame[W*(GY+z*tile)+GX+x*tile]=0x7c838a;
    draw_slice(1,0,0,0,size3());
    int cw=mode==BRUSH?bw:1,ch=mode==BRUSH?bh:1;
    int u=cursor_x-panx,v=panz+n-1-cursor_z;
    if(u>=0 && u<n && v>=0 && v<n) {
        if(cw>n-u) cw=n-u;
        if(ch>n-v) ch=n-v;
        int left=GX+u*tile,top=GY+v*tile;
        if(mode==BRUSH) {
            outline(left,top,cw*tile,ch*tile,0x272727);
            for(int by=0;by<ch;by++) for(int bx=0;bx<cw;bx++) {
                U c=brush[by*32+bx];
                if(c!=EMPTY) outline(left+bx*tile+tile/4,top+by*tile+tile/4,3,3,c==PEN?pen:c);
            }
        } else {
            outline(left+1,top+1,tile-2,tile-2,0x727272);
            rect(GX,top+tile/2,left-GX,1,0x808080);
            rect(left+tile,top+tile/2,GX+w-left-tile,1,0x808080);
        }
    }
    outline(GX-1,GY-1,w+2,w+2,0x737373);
    int slider=GY+view_h+1;
    text_at(7,slider+11,view_w<250?"PgUp/PgDn: plane  Arrows: pan":"Wheel or PgUp/PgDn: plane     Arrows: pan");
    text_at(7,slider+28,view_w<300?"RMB: pick   F2: save   F3: open":"Right click: pick color     F2: save     F3: open");
    text_at(7,slider+45,"Brush: select, copy, move, paste");
    draw_sliders();
    draw_grip();
    present(W,H);
}
static void stamp(int cmd) {
    if(cmd==18 && tree->live+tree->header[0]*bw*bh>LIMIT) {
        message="Insufficient room for brush";return;
    }
    for(int y=0;y<bh;y++) for(int x=0;x<bw;x++) {
        U *c=brush+y*32+x;
        if(cmd==17) {
            U value=voxel(tree,cursor_x+x,plane,cursor_z-y,0,0);
            *c=value==pen?PEN:value;
        } else if(cmd==19 || *c!=EMPTY) {
            U value=cmd==19?EMPTY:*c==PEN?pen:*c;
            if(voxel(tree,cursor_x+x,plane,cursor_z-y,value,1)!=EMPTY) modified=1;
        }
    }
    mode=BRUSH;
}
static void transform(int cmd) {
    for(int y=0;y<bh;y++) for(int x=0;x<bw;x++) {
        int i=cmd==24?bw-x-1:cmd==26?bh-y-1:x;
        int j=cmd==25?bh-y-1:cmd==26?x:y;
        scratch[j*32+i]=brush[y*32+x];
    }
    if(cmd==26) {int tmp=bw;bw=bh;bh=tmp;}
    for(int y=0;y<bh;y++) for(int x=0;x<bw;x++) brush[y*32+x]=scratch[y*32+x];
}
static void tool(int k) {
    message="";
    if(k<2 && modified==1) {modified=2;message="Repeat to discard changes";return;}
    if(modified==2) modified=1;
    if(k==0) blank();
    else if(k==1) open_model(choose_model(0));
    else if(k==2) save_as();
    else if(k==3) side^=1;
    else if(k==4 || k==5) {
        int delta=k==4?1:-1;
        if(tree->header[0]+delta<0 || tree->header[0]+delta>VOX_LEVELS) return;
        zoom_view(delta);
        modified=1;
    } else if(k<=8) {rotate_tree(tree,k-6);modified=1;}
    else if(k<=10) plane=clamp(plane+(k==9?1:-1),size3()-1);
    else if(k<=14) mode=k;
    else if(k==15) light^=1;
    else if(k==16) quality^=1;
    else if(k<=19) stamp(k);
    else if(k<=23) {
        int *dim=k<22?&bw:&bh;
        *dim=1+clamp(*dim-1+((k&1)?1:-1),31);
        mode=BRUSH;
    } else transform(k);
}
static void paint(int x,int z) {
    if(mode==BRUSH || mode==PALETTE) {cursor_x=x;cursor_z=z;return;}
    int dx=x-cursor_x,dz=z-cursor_z;
    int ax=dx<0?-dx:dx,az=dz<0?-dz:dz,n=ax>az?ax:az;
    if(!n) n=1;
    int shift=tree->header[0] && shift_held()?1:0;
    for(int i=1;i<=n;i++) {
        U color=mode==ERASER?EMPTY:pen;
        if(at_level(tree,(cursor_x+i*dx/n)>>shift,plane>>shift,(cursor_z+i*dz/n)>>shift,
                    color,1,tree->header[0]-shift)!=EMPTY) modified=1;
        else if(mode==PENCIL) message="Model is full";
    }
    cursor_x=x;cursor_z=z;
}
static int pointer(void) {
    unsigned long event=block_pointer();
    U flags=event>>32;
    int x=event&65535,y=event>>16&65535;
    if((flags&768) || (U)event==~0u) dragging=0;
    if((U)event==~0u) return 0;
    if(flags&256) {
        for(int i=0;i<27;i++) if(y>=tool_y(i) && y<tool_y(i)+21 &&
                x>=tool_x(i) && x<tool_x(i)+21) {tool(i);return 1;}
        if(y>=GY-16 && y<GY-2 && x>=40 && x<100) {mode=PALETTE;return 1;}
        if(mode==PALETTE && x>=5 && x<5+view_w && y>=GY && y<GY+view_h) {
            pen=frame[y*W+x]&0xffffff;
            mode=PENCIL;return 1;
        }
    }
    if((flags&512) && x>=5 && x<5+view_w && y>=GY && y<GY+view_h) {
        pen=frame[y*W+x]&0xffffff;mode=PENCIL;return 1;
    }
    int scroll=scroll_view(x,y,flags);
    if(scroll>=0) return scroll;
    int n=span();
    if(x<GX || y<GY || x>=GX+n*tile || y>=GY+n*tile) return 0;
    x=panx+(x-GX)/tile;
    int z=panz+n-1-(y-GY)/tile;
    if((flags&512) || ((flags&256) && mode==PALETTE)) {
        pen=frame[((event>>16)&65535)*W+(event&65535)]&0xffffff;
        mode=PENCIL;return 1;
    }
    if(flags&256) {cursor_x=x;cursor_z=z;dragging=flags&1;}
    else if(!dragging || (cursor_x==x && cursor_z==z)) return 0;
    paint(x,z);return 1;
}
void voxel_main(const char *arg) {
    long address=native_call(13,57,sizeof(Memory)+8192,0,0);
    if(address<0) return;
    mem=(Memory *)address;tree=&mem->model;
    for(int y=0;y<32;y++) for(int x=0;x<32;x++)
        brush[y*32+x]=x<5 && y<5 && !((x==0 || x==4) && (y==0 || y==4))?PEN:EMPTY;
    make_brushes();
    settings();
    if(create_canvas(sizeof(Memory)+file_capacity,initial_w,initial_h,MIN_W,MIN_H)<0) return;
    layout();
    blank();
    open_model(arg);
    int refresh=1;
    for(;;) {
        if(refresh) draw();
        long e=native_call(15,15|(retry_resize?0:RESIZE_EVENT),dragging?1:retry_resize?25:-1,0,0);
        refresh=e&9;
        if(e<0) break;
        if(((e&RESIZE_EVENT) || retry_resize) && resize_canvas()) {
            dragging=0;
            layout();
            refresh=1;
        }
        if(e&1) {
            int scan=key_event()>>8&255;
            if(scan==1) break;
            if(scan==60) tool(2);
            if(scan==61) tool(1);
            if(scan==73 || scan==81) tool(scan==73?9:10);
            if(scan==13 || scan==12) tool(scan==13?4:5);
            if(scan==75 || scan==77) pan_to(clamp(panx+(scan==75?-limit:limit),size3()-span()),panz);
            if(scan==72 || scan==80) pan_to(panx,clamp(panz+(scan==72?limit:-limit),size3()-span()));
        }
        if(e&8) tool((int)native_call(13,50,0,0,0)<0?9:10);
        if((e&6) || dragging) refresh|=pointer();
    }
}
