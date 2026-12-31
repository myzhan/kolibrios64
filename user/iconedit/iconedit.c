// Icon Editor for KolibriOS, Leency and Nicolas, GPL v2.
// Native adaptation of cmm_apps/iconedit, using the shared C-- bindings.
#include "../lib/gui.h"
#include "../lib/keyboard.h"
#include "../lib/mouse.h"
#include "../lib/patterns/rgb.h"
#include "../lib/strings.h"
#include "../lib/fs.h"
#include "../lib/cursor.h"
#include "../lib/obj/libimg.h"
#include "../lib/obj/box_lib.h"
#include "../lib/obj/proc_lib.h"

char default_dir[4096]="/sys";
od_filter filter2={80,"BMP\0PNG\0PNM\0PPM\0PGM\0GIF\0JPG\0JPEG\0JPE\0ICO\0CUR\0TGA\0WBMP\0TIF\0TIFF\0XBM\0XCF\0Z80\0\0"};
#include "../lib/patterns/simple_open_dialog.h"

dword default_palette[] = {
0x330000,0x331900,0x333300,0x193300,0x003300,0x003319,0x003333,0x001933,0x000033,0x190033,
0x330033,0x330019,0x000000,0x660000,0x663300,0x666600,0x336600,0x006600,0x006633,0x006666,
0x003366,0x000066,0x330066,0x660066,0x660033,0x202020,0x990000,0x994C00,0x999900,0x4C9900,
0x009900,0x00994C,0x009999,0x004C99,0x000099,0x4C0099,0x990099,0x99004C,0x404040,0xCC0000,
0xCC6600,0xCCCC00,0x66CC00,0x00CC00,0x00CC66,0x00CCCC,0x0066CC,0x0000CC,0x6600CC,0xCC00CC,
0xCC0066,0x606060,0xFF0000,0xFF8000,0xFFFF00,0x80FF00,0x00FF00,0x00FF80,0x00FFFF,0x0080FF,
0x0000FF,0x7F00FF,0xFF00FF,0xFF007F,0x808080,0xFF3333,0xFF9933,0xFFFF33,0x99FF33,0x33FF33,
0x33FF99,0x33FFFF,0x3399FF,0x3333FF,0x9933FF,0xFF33FF,0xFF3399,0xA0A0A0,0xFF6666,0xFFB266,
0xFFFF66,0xB2FF66,0x66FF66,0x66FFB2,0x66FFFF,0x66B2FF,0x6666FF,0xB266FF,0xFF66FF,0xFF66B2,
0xC0C0C0,0xFF9999,0xFFCC99,0xFFFF99,0xCCFF99,0x99FF99,0x99FFCC,0x99FFFF,0x99CCFF,0x9999FF,
0xCC99FF,0xFF99FF,0xFF99CC,0xE0E0E0,0xFFCCCC,0xFFE5CC,0xFFFFCC,0xE5FFCC,0xCCFFCC,0xCCFFE5,
0xCCFFFF,0xCCE5FF,0xCCCCFF,0xE5CCFF,0xFFCCFF,0xFFCCE5,0xFFFFFF
};

#define LAST_USED_MAX 13
dword last_used_colors[LAST_USED_MAX] = {
0xFFFFFF,0xFFFFFF,0xFFFFFF,0xFFFFFF,0xFFFFFF,0xFFFFFF,0xFFFFFF,0xFFFFFF,0xFFFFFF,0xFFFFFF,
0xFFFFFF,0xFFFFFF,0xFFFFFF
};

#include "tools.cmm"
#include "colors.cmm"

dword CursorBar = FROM "cursors/bar.cur";
dword CursorFill = FROM "cursors/fill.cur";
dword CursorLine = FROM "cursors/line.cur";
dword CursorPencil = FROM "cursors/pencil.cur";
dword CursorPipette = FROM "cursors/pipette.cur";
dword CursorRectangle = FROM "cursors/rectangle.cur";
dword CursorSelect = FROM "cursors/select.cur";

CustomCursor cursors[7];
int editing,testing;
int active_cursor=-1;
int sidebar,area_w,area_h,preferred_zoom=11;
proc_info Form;
void select_cursor() {
    int id=tool<CAPTURE && !editing && !testing && mouse.x>=34 && mouse.x<34+area_w &&
           mouse.y>=32 && mouse.y<32+area_h ? tool : -1;
    if (id==active_cursor) return;
    if (id>=0) cursors[id].Set();
    else cursors[active_cursor].Restore();
    active_cursor=id;
}

libimg_image icons18;
char path[4096]="/WRITE.BMP",input_text[4096],info[96];
edit_box entry={0,380,0,0xffffff,0x94aece,0x808080,0x808080,0,
                sizeof(input_text)-1,#input_text,0,ed_utf8+ed_focus+ed_always_focus};
enum {NEW_ICON=10,OPEN_ICON,SAVE_ICON,LEFT,RIGHT,UP,DOWN,FLIP_H,FLIP_V,TURN_L,TURN_R,
      CLEAR,UNDO,REDO,TEST,TILE,MINUS,PLUS,RESIZE,COUNT_COLORS,REPLACE=40,TOOL=50};
#include "selection.cmm"
int top_x[]={7,38,69,113,144,175,206,250,281,312,343,387};
int top_icons[]={2,0,5,30,31,32,33,34,35,37,36,46};
int tool_keys[]={25,23,33,38,19,48,31,16};

void read_icon(const char *name) {
    addr source=img_from_file(name);
    if (!source) { message="Cannot open image"; return; }
    libimg_image *src=(libimg_image *)source;
    addr image=0;
    if (valid_canvas(src->w,src->h)) image=img_convert_layer(source,0,IMAGE_BPP32,0,0);
    img_destroy(source);
    if (!image) { message="Cannot open (2 MP limit)"; return; }
    replace_image(image);
    for (int i=0;i<w*h;i++) pixels[i]&=0xffffff;
    if (name!=path) strcpy(#path,name);
    info[0]=0;
    preferred_zoom=11;
    view_x=view_y=0;
    message="Loaded";
}
bool save_icon(const char *name,bool png,bool create_only) {
    addr rgb=img_convert_layer(picture,0,IMAGE_BPP24,0,0);
    if (!rgb) { message="Not enough memory"; return false; }
    dword count;
    addr bytes=img_encode(rgb,png ? LIBIMG_FORMAT_PNG : LIBIMG_FORMAT_BMP,0,count);
    img_destroy(rgb);
    if (!bytes) { message="Encoding failed"; return false; }
    bool ok=!cmm_call(11,6,(addr)name,create_only,0);
    if (ok) {
        for (unsigned i=0;i<count;i+=16384) {
            if (cmm_call(11,7,bytes+i,smaller(16384,count-i),0)) { ok=false; break; }
        }
        if (ok) ok=!cmm_call(11,8,0,0,0);
        if (!ok) cmm_call(11,9,0,0,0);
    }
    cmm_release((void *)bytes);
    message=ok ? "Saved" : "Save failed";
    return ok;
}

char save_path[4096];
opendialog save_dialog={1,#pr_inf,#communication_area_name,0,0,#default_dir,
    #open_dialog_path,#draw_window,0,#save_path,0,0,420,200,320,120};

void save_named(bool choose) {
    info[0]=0;
    if (choose) {
        strcpy(#save_path,#path);
        int status=OpenDialog_start(#save_dialog);
        if (status==NativeProc::UNAVAILABLE) message="Save dialog unavailable";
        if (status!=NativeProc::SUCCESS) return;
    }
    const char *name=choose ? save_path : path;
    int n=(int)strlen(name);
    bool png=n>=4 && !strcmpi(name+n-4,".png");
    bool bmp=n>=4 && !strcmpi(name+n-4,".bmp");
    if (!png && !bmp) { message="Use .bmp or .png"; return; }
    if (save_icon(name,png,false) && choose) strcpy(#path,#save_path);
}
void export_icon() {
    char name[64];
    for (int n=1;n<=9999;n++) {
        strcpy(#name,real_dir_exists("/tmp0/1") ? "/tmp0/1/icon_" : "/icon_");
        strcat(#name,itoa(n));
        strcat(#name,".png");
        if (!file_exists(name)) {
            if (save_icon(name,true,true)) strcpy(#info,#name);
            return;
        }
    }
    message="No free icon filename";
}
int hex_digit(int i) { return i<10 ? '0'+i : 'A'+i-10; }
void swatch(int x,dword color) {
    char label[7];
    for (int j=0;j<6;j++) label[j]=hex_digit((color>>(20-4*j))&15);
    label[6]=0;
    DrawBar(x,42,42,22,color);
    DrawRectangle(x,42,42,22,sc.line);
    DrawRectangle(x+46,42,62,22,sc.line);
    WriteText(x+53,46,0x90,sc.work_text,#label);
}
void icon_button(int id,int x,int y,int icon,bool active) {
    DrawBar(x,y,26,25,active ? sc.dark : sc.work);
    if (icons18.image) img_draw(icons18.image,x+4,y+3,18,18,0,icon*18);
    DrawRectangle(x,y,26,25,active ? sc.work_text : sc.line);
    DefineHiddenButton(x,y,26,25,id);
}
void label_button(int id,int x,int y,int width,const char *label) {
    DrawRectangle(x,y,width,22,sc.line);
    WriteText(x+5,y+6,0x80,sc.work_text,label);
    DefineHiddenButton(x,y,width,22,id);
}
// ShowWindow_TestIcon from the C-- editor. The secondary swatch is the
// transparency key. Reduce only oversized images to fit each 128px tile.
void draw_test_icon() {
    int size=128;
    int left=34+area_w/2-size, top=32+area_h/2-size;
    int step=larger(1,(larger(w,h)+size-1)/size);
    dword background[]={0x000000,0xffffff,GetPixelColorFromScreen(0,0),sc.work};
    for (int i=0;i<4;i++) {
        int x=left+(i%2)*size, y=top+(i/2)*size;
        DrawBar(x,y,size,size,background[i]);
        x+=(size-(w+step-1)/step)/2;
        y+=(size-(h+step-1)/step)/2;
        for (int j=0;j<h;j+=step) for (int k=0;k<w;k+=step) {
            dword pixel=pixels[j*w+k];
            if (pixel!=color2) PutPixel(x+k/step,y+j/step,pixel);
        }
    }
}

void draw_window() {
    DefineAndDrawWindow(100,100,700,516,WINDOW_NORMAL,sc.work,"Icon Editor 0.70 Beta",0);
    GetProcessInfo(#Form,SelfInfo);
    sidebar=Form.width-244;
    area_w=sidebar-44;
    area_h=Form.height-67;
    select_cursor();
    for (int i=0;i<12;i++) icon_button(i==11 ? CROP : NEW_ICON+i,top_x[i],3,top_icons[i],false);
    if (Form.width>=692) {
        label_button(UNDO,428,4,43,"Undo");
        label_button(REDO,476,4,43,"Redo");
        label_button(CLEAR,524,4,46,"Clear");
        label_button(TEST,575,4,46,"Test");
        label_button(TILE,626,4,61,"Set BGR");
    } else {
        label_button(UNDO,418,4,18,"Z");
        label_button(REDO,438,4,18,"Y");
        label_button(CLEAR,458,4,28,"Clr");
        label_button(TEST,488,4,36,"Test");
        label_button(TILE,526,4,28,"BG");
    }
    for (int i=0;i<8;i++) icon_button(TOOL+i,4,40+i*28,38+i,tool==i);
    DrawBar(34,32,area_w,area_h,0xc0c0c0);
    zoom=larger(1,smaller(preferred_zoom,smaller((area_w-2)/w,(area_h-2)/h)));
    // Keep 1:1 cells on oversized canvases. Screen coordinates refer
    // to this viewport, never to an offscreen or scaled drawing surface.
    visible_w=smaller(w,(area_w-2)/zoom);
    visible_h=smaller(h,(area_h-2)/zoom);
    view_x=clamp(view_x,w-visible_w);
    view_y=clamp(view_y,h-visible_h);
    canvas_x=34+(area_w-visible_w*zoom)/2;
    canvas_y=32+(area_h-visible_h*zoom)/2;
    DrawRectangle(canvas_x-1,canvas_y-1,visible_w*zoom+1,visible_h*zoom+1,0x808080);
    dword *displayed=tool==CAPTURE && capture_valid ? data_of(screen_copy) : pixels;
    int side=zoom-(zoom>=5);
    int x1=smaller(start_x,end_x),x2=larger(start_x,end_x);
    int y1=smaller(start_y,end_y),y2=larger(start_y,end_y);
    for (int y=view_y;y<view_y+visible_h;y++) for (int x=view_x;x<view_x+visible_w;x++) {
        dword c=displayed[y*w+x];
        if (selected && x>=x1 && x<=x2 && y>=y1 && y<=y2) c=MixColors(c,0xaae5ef,64);
        DrawBar(canvas_x+(x-view_x)*zoom,canvas_y+(y-view_y)*zoom,side,side,c);
    }
    swatch(sidebar,color1); swatch(sidebar+117,color2);
    draw_palette(sidebar);
    label_button(COUNT_COLORS,sidebar,306,88,"Count colors");
    label_button(REPLACE,sidebar+93,306,78,"Replace 1>2");
    label_button(RESIZE,sidebar+176,306,58,"Resize");
    int preview_h=Form.height-374;
    int scale=larger(1,larger((w+219)/220,(h+preview_h-1)/preview_h));
    for (int y=0;y<h;y+=scale) for (int x=0;x<w;x+=scale)
        PutPixel(sidebar+6+x/scale,340+y/scale,displayed[y*w+x]);
    preview_scale=scale;
    if (visible_w<w || visible_h<h) {
        DrawRectangle(sidebar+6+view_x/scale,340+view_y/scale,
                      (visible_w-1)/scale,(visible_h-1)/scale,0xff6800);
        if (!message) message="Arrows / click preview";
    }
    label_button(MINUS,35,Form.height-29,22,"-");
    label_button(PLUS,62,Form.height-29,22,"+");
    char label[64];
    strcpy(#label,itoa(zoom)); strcat(#label,"x   ");
    strcat(#label,itoa(w)); strcat(#label," x "); strcat(#label,itoa(h));
    WriteText(92,Form.height-23,0x80,sc.work_text,#label);
    WriteText(199,Form.height-23,0x80,sc.work_text,editing==1 ? "Path" : editing==2 ? "W x H" : message ? message : "F4 Path");
    if (editing) {
        entry.width=Form.width-400;
        entry.top=Form.height-25;
        edit_box_draw stdcall (#entry);
    } else if (info[0]) {
        int n=(int)strlen(info),room=(Form.width-400)/6;
        WriteText(380,Form.height-23,0x80,sc.work_text,info+(n>room ? n-room : 0));
    } else DrawPathUTF8(380,Form.height-23,Form.width-400,0,sc.work_text,path);
    if (testing) draw_test_icon();
}
void command(int id) {
    message=NULL;
    info[0]=0;
    dragging=0;
    if (id==1) {
        for (int i=0;i<7;i++) cursors[i].Delete();
        ExitProcess();
    }
    if (testing) { testing=0; return; }
    if (editing) return;
    if (tool==CAPTURE) finish_capture(false);
    if (id==TOOL+CAPTURE) { start_capture(); return; }
    if (id>=TOOL && id<TOOL+8) { tool=id-TOOL; finish_selection(); return; }
    if (id==NEW_ICON) { new_canvas(32,32,false); preferred_zoom=11; }
    if (id==OPEN_ICON) {
        o_dialog.type=0;
        OpenDialog_start stdcall(#o_dialog);
        if (o_dialog.status) read_icon(openfile_path);
    }
    if (id==SAVE_ICON) export_icon();
    if (id==CLEAR && snapshot()) for (int i=0;i<w*h;i++) pixels[i]=color2;
    if (id==UNDO || id==REDO) undo(id==REDO);
    if (id==MINUS || id==PLUS) preferred_zoom=larger(1,smaller(zoom+(id==PLUS ? 1 : -1),40));
    if (selected && id>=LEFT && id<=TURN_R) { transform_selection(id); return; }
    if (id>=LEFT && id<=DOWN) shift((id==RIGHT)-(id==LEFT),(id==DOWN)-(id==UP));
    if (id>=FLIP_H && id<=TURN_R && snapshot()) {
        if (id==FLIP_H || id==FLIP_V) img_flip(picture,id==FLIP_H ? FLIP_HORIZONTAL : FLIP_VERTICAL);
        else img_rotate(picture,id==TURN_L ? ROTATE_90_CCW : ROTATE_90_CW);
        adopt(picture);
    }
    if (id>=CROP && id<=PASTE_NEW) region(id);
    if (id==TEST) testing=1;
    if (id==TILE) message=cmm_call(13,34,(addr)pixels,w|(h<<16),1) ? "Background failed" : "Background set";
    if (id==REPLACE && snapshot())
        for (int i=0;i<w*h;i++) if (pixels[i]==color1) pixels[i]=color2;
    if (id==COUNT_COLORS) {
        ImgBuffer bits(1<<21);
        if (!bits.p) { message="Not enough memory"; return; }
        for (int i=0;i<(1<<21);i++) bits.p[i]=0;
        int unique=0;
        for (int i=0;i<w*h;i++) {
            dword c=pixels[i],mask=1<<(c&7);
            if (!(bits.p[c>>3]&mask)) { bits.p[c>>3]|=mask; unique++; }
        }
        message="Unique colors";
        strcpy(#info,itoa(unique));
    }
    if (id==RESIZE) {
        editing=2;
        entry.max=15;
        edit_box_set_text stdcall (#entry,"");
    }
}
void finish_entry() {
    if (editing==1 && entry.size) strcpy(#path,#input_text);
    if (editing==2) {
        int width=0,height=0,sep=0;
        for (unsigned i=0;i<entry.size;i++) {
            int c=input_text[i];
            if ((c=='x' || c=='X') && !sep) sep=1;
            else if (c<'0' || c>'9') { width=0; break; }
            else if (sep) height=clamp(height*10+c-'0',MAX_SIDE+1);
            else width=clamp(width*10+c-'0',MAX_SIDE+1);
        }
        if (valid_canvas(width,height)) new_canvas(width,height,true);
        else message="Max side 4096, 2 MP";
    }
    editing=0;
}
void keyboard() {
    GetKeys();
    int k=key_scancode;
    if (editing) {
        if (k==1) editing=0;
        else if (k==28) finish_entry();
        else edit_box_key_c stdcall (#entry,key_editbox);
        return;
    }
    if (testing) { if (k==1) testing=0; return; }
    if (tool==CAPTURE) {
        if (k==1 || (k==28 && capture_valid)) finish_capture(k==28);
        return;
    }
    if (k==1) {
        if (selected) finish_selection();
        else if (tool!=PENCIL) { tool=PENCIL; dragging=0; }
        else command(1);
        return;
    }
    // Keep the source image stable until the pointer gesture ends.
    if (dragging) return;
    if (k==44 || k==21) { command(k==44 ? UNDO : REDO); return; }
    if (k==12 || k==13) { command(k==12 ? MINUS : PLUS); return; }
    if (k==83 && (key_modifier&(KEY_LSHIFT|KEY_RSHIFT))) { command(CLEAR); return; }
    if (k==83 && selected) { delete_selection(); return; }
    if (k==60) { save_named(false); return; }
    if (k==61) { read_icon(path); return; }
    if (k==62) {
        editing=1;
        info[0]=0;
        entry.max=sizeof(input_text)-1;
        edit_box_set_text stdcall (#entry,path);
        entry.flags|=ed_select;
        entry.shift=0;
        return;
    }
    if (key_modifier&(KEY_LCTRL|KEY_RCTRL)) {
        if (k==30) {
            finish_selection();
            tool=SELECT;
            start_x=start_y=0;
            end_x=w-1; end_y=h-1;
            selected=1;
        }
        if (k==49) command(NEW_ICON);
        if (k==24) command(OPEN_ICON);
        if (k==31) {
            if (key_modifier&(KEY_LSHIFT|KEY_RSHIFT)) save_named(true);
            else command(SAVE_ICON);
        }
        if (k==38 || k==19) command(k==38 ? TURN_L : TURN_R);
        if (k==20) command(TEST);
        if (k==37) command(CROP);
        if (k==46 || k==45) command(k==46 ? COPY : CUT);
        if (k==47) command((key_modifier&(KEY_LSHIFT|KEY_RSHIFT)) ? PASTE_NEW : PASTE);
        if (k==75 || k==77) command(k==75 ? LEFT : RIGHT);
        if (k==72 || k==80) command(k==72 ? UP : DOWN);
        return;
    }
    if (k==71) view_x=view_y=0;
    if (k==79) { view_x=w-visible_w; view_y=h-visible_h; }
    if (k==75 || k==77) view_x=clamp(view_x+(k==75 ? -32 : 32),w-visible_w);
    if (k==72 || k==80) view_y=clamp(view_y+(k==72 ? -32 : 32),h-visible_h);
    if (k==47 && selected && !dragging) {
        cut_source=false;
        move_selection(0,0);
        dragging=0;
    }
    for (int i=0;i<8;i++) if (k==tool_keys[i]) command(TOOL+i);
}
bool pointer() {
    mouse.get();
    if (mouse.move) select_cursor();
    if (editing) { edit_box_mouse stdcall (#entry); return false; }
    if (testing) { if (mouse.down) testing=0; return !testing; }
    if (tool==CAPTURE) {
        if (mouse.move) sample_screen();
        if (mouse.down && capture_valid) finish_capture(true);
        return mouse.move || mouse.down;
    }
    if (!dragging && mouse.vert) { command(mouse.vert==1 ? MINUS : PLUS); return true; }
    int x=mouse.x,y=mouse.y;
    if (mouse.down && !mouse.mkm) {
        message=NULL;
        info[0]=0;
        dragging=0;
        if (x>=sidebar && x<sidebar+STRIP_WIDTH) {
            int px=(x-sidebar-6)*preview_scale,py=(y-340)*preview_scale;
            if (px>=0 && py>=0 && px<w && py<h) {
                view_x=px-visible_w/2;
                view_y=py-visible_h/2;
            } else palette_click(x-sidebar,y,mouse.pkm);
            return true;
        }
        if (x<canvas_x || y<canvas_y || x>=canvas_x+zoom*visible_w || y>=canvas_y+zoom*visible_h) return false;
        int column=view_x+(x-canvas_x)/zoom,row=view_y+(y-canvas_y)/zoom;
        if (tool==SELECT && inside_selection(column,row)) {
            grab_selection(column,row);
            return true;
        }
        finish_selection();
        start_x=end_x=column; start_y=end_y=row;
        ink=mouse.pkm ? color2 : color1;
        if (tool==PICK) { pick_color(pixels[start_y*w+start_x],mouse.pkm); tool=PENCIL; return true; }
        if (tool==SELECT) selected=1;
        else if (!snapshot()) return true;
        if (tool==FILL) { flood(start_x,start_y); return true; }
        dragging=DRAWING;
    }
    if (!dragging) return false;
    int column=view_x+clamp((x-canvas_x)/zoom,visible_w-1);
    int row=view_y+clamp((y-canvas_y)/zoom,visible_h-1);
    if (dragging==DRAWING) shape(column,row);
    else move_selection(column-grab_x,row-grab_y);
    if (!mouse.held) {
        dragging=0;
        if (selected) normalize_selection();
    }
    return true;
}
void main() {
    load_dll(libimg,#libimg_init,1);
    load_dll(boxlib,#box_lib_init,0);
    load_dll(Proc_lib,#OpenDialog_init,0);
    OpenDialog_init stdcall(#o_dialog);
    picker.draw_window=draw_window;
    ColorDialog_init stdcall(#picker);
    pick_color(color1,false);
    sc.get();
    if (icons18.load("/sys/icons18.png")) icons18.replace_2colors(0xffffffff,sc.work,0xffcacbd6,sc.dark);
    cursors[0].Load(#CursorPencil,sizeof(CursorPencil));
    cursors[1].Load(#CursorPipette,sizeof(CursorPipette));
    cursors[2].Load(#CursorFill,sizeof(CursorFill));
    cursors[3].Load(#CursorLine,sizeof(CursorLine));
    cursors[4].Load(#CursorRectangle,sizeof(CursorRectangle));
    cursors[5].Load(#CursorBar,sizeof(CursorBar));
    cursors[6].Load(#CursorSelect,sizeof(CursorSelect));
    if (param[0]=='"') {
        int n=strlen(#param);
        if (n>2 && param[n-1]=='"') {
            param[n-1]=0;
            read_icon(param+1);
        }
    } else if (param[0]) read_icon(param);
    else if (file_exists(path)) read_icon(path);
    if (!picture) new_canvas(32,32,false);
    if (!picture) ExitProcess();
    EnableWindowResize(560,406);
    SetEventMask(EVM_REDRAW+EVM_KEY+EVM_BUTTON+EVM_MOUSE);
    loop() {
        switch(WaitEvent()) {
        case evReDraw: draw_window(); break;
        case evButton: command(GetButtonID()); draw_window(); break;
        case evKey: keyboard(); draw_window(); break;
        case evMouse: if (pointer()) draw_window(); break;
        }
    }
}
