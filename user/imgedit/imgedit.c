// Based on C-- imgedit/imgedit.c and data.h. The native window manager
// owns the title, minimize, maximize and close controls.
#include "../lib/gui.h"
#include "../lib/keyboard.h"
#include "../lib/mouse.h"
#include "../lib/strings.h"
#include "../lib/gui/checkbox.h"
#include "../lib/obj/libimg.h"
#include "../lib/obj/box_lib.h"
#include "../lib/obj/proc_lib.h"

char default_dir[4096]="/sys";
od_filter filter2={80,"BMP\0PNG\0PNM\0PPM\0PGM\0GIF\0JPG\0JPEG\0JPE\0ICO\0CUR\0TGA\0WBMP\0TIF\0TIFF\0XBM\0XCF\0Z80\0\0"};
#include "../lib/patterns/simple_open_dialog.h"

#define PAD 13
#define CANVASX 162
#define CANVASY 42
#define STATUSBAR_H 20
#define COL_WORK 0x242424
#define COL_WORK_TEXT 0xbebebe
#define COL_LIGHT 0x424242
#define COL_DARK 0x1d1d1d
#define COL_LINE 0x010101
#define COL_BUTTON 0x181818
#define COL_BUTTON_TEXT 0x18a2cc

enum { OPEN_IMAGE=10,TOOL_EXPORT,TOOL_COLOR_DEPTH,TOOL_FLIP_ROTATE,TOOL_SCALE,TOOL_CROP,CANCEL_CROP,
       FLIP_H,FLIP_V,TURN_L,TURN_R,APPLY,SAVE_PNG,SAVE_PNM,SAVE_BMP,EXPORT_FILE,PREVIOUS_FRAME,PLAY_PAUSE,NEXT_FRAME,DEPTH=40 };
libimg_image icons18,icons18a,main_image;
int active_tool,saving_type;
// data.h's TOOL_CROP. Store the inclusive endpoints in image coordinates,
// so scrolling and resizing never move the selected source pixels.
int crop_start_x,crop_start_y,crop_x,crop_y,crop_w,crop_h;
bool crop_drag;
int frame_index,frame_count;
bool playing;
qword frame_deadline;
addr first_frame,last_frame;

void schedule_frame() {
    frame_deadline=cmm_ticks()+(main_image.delay ? main_image.delay : 10);
}
void index_animation() {
    first_frame=last_frame=main_image.image;
    frame_index=1;
    while (((libimg_image *)first_frame)->previous) {
        first_frame=((libimg_image *)first_frame)->previous;
        frame_index++;
    }
    frame_count=frame_index;
    while (((libimg_image *)last_frame)->next) {
        last_frame=((libimg_image *)last_frame)->next;
        frame_count++;
    }
}
void advance_frame(bool forward) {
    if (forward) {
        main_image.image=main_image.next ? main_image.next : first_frame;
        frame_index=main_image.next ? frame_index+1 : 1;
    } else {
        main_image.image=main_image.previous ? main_image.previous : last_frame;
        frame_index=main_image.previous ? frame_index-1 : frame_count;
    }
    main_image.set_vars();
    schedule_frame();
}
proc_info Form;
int win_w,win_h,canvas_w,canvas_h,scroll_x,scroll_y;
scroll_bar scroll_v={15,0,0,CANVASY,15,2,0,0,0,COL_DARK,COL_LIGHT,COL_LINE};
scroll_bar scroll_h={0,163,15,0,15,2,0,0,0,COL_DARK,COL_LIGHT,COL_LINE};
char text_w[16],text_h[16],info[128],current_path[4096];
const char *message;
edit_box edit_w={56,252,10,0xeeeeee,0x94aece,0x18a2cc,0xeeeeee,0,5,#text_w,0,ed_focus+ed_figure_only};
edit_box edit_h={56,336,10,0xeeeeee,0x94aece,0x18a2cc,0xeeeeee,0,5,#text_h,0,ed_figure_only};
checkbox keep_ratio={"Keep ratio",true};

int bound(int n,int maximum) {
    if (maximum<0 || n<0) return 0;
    return n>maximum ? maximum : n;
}
void draw_tool_btn(int id,int x,int y,int icon,const char *text,bool active) {
    int w=text ? (int)strlen(text)*8+15+(icon>=0 ? 26 : 0) : 32;
    DrawBar(x,y,w,27,active ? COL_BUTTON : COL_LIGHT);
    PutPixel(x,y,COL_WORK);
    PutPixel(x,y+26,COL_WORK);
    PutPixel(x+w-1,y,COL_WORK);
    PutPixel(x+w-1,y+26,COL_WORK);
    DefineHiddenButton(x,y,w,26,id);
    if (icon>=0) {
        addr img_ptr=active ? icons18a.image : icons18.image;
        img_draw stdcall(img_ptr,x+7,y+4,18,18,0,icon*18);
        x+=33;
    } else x+=7;
    if (text) WriteText(x,y+6,0x90,active ? COL_BUTTON_TEXT : COL_WORK_TEXT,text);
}
void panel_text(int x,const char *text) {
    WriteText(x,13,0x90,COL_WORK_TEXT,text);
}
void draw_active_panel() {
    switch (active_tool) {
    case TOOL_EXPORT:
        panel_text(175,"Format");
        draw_tool_btn(SAVE_PNG,236,7,-1,"PNG",saving_type==SAVE_PNG);
        draw_tool_btn(SAVE_PNM,288,7,-1,"PNM",saving_type==SAVE_PNM);
        draw_tool_btn(SAVE_BMP,340,7,-1,"BMP",saving_type==SAVE_BMP);
        if (saving_type) draw_tool_btn(EXPORT_FILE,405,7,53,"Export",false);
        break;
    case TOOL_CROP:
        panel_text(175,"Crop");
        if (crop_w) {
            strcpy(#info,itoa(crop_x));
            strcat(#info,",");
            strcat(#info,itoa(crop_y));
            strcat(#info,"  ");
            strcat(#info,itoa(crop_w));
            strcat(#info,"x");
            strcat(#info,itoa(crop_h));
            panel_text(226,info);
            draw_tool_btn(APPLY,545,7,-1,"Apply",false);
        } else panel_text(226,"Drag to select pixels");
        draw_tool_btn(CANCEL_CROP,451,7,-1,"Cancel",false);
        break;
    case TOOL_COLOR_DEPTH:
        panel_text(175,"Color depth");
        draw_tool_btn(DEPTH+IMAGE_BPP24,276,7,-1,"24",main_image.type==IMAGE_BPP24);
        draw_tool_btn(DEPTH+IMAGE_BPP32,313,7,-1,"32",main_image.type==IMAGE_BPP32);
        draw_tool_btn(DEPTH+IMAGE_BPP1,350,7,-1,"mono",main_image.type==IMAGE_BPP1);
        draw_tool_btn(DEPTH+IMAGE_BPP8g,403,7,-1,"8gray",main_image.type==IMAGE_BPP8g);
        break;
    case TOOL_FLIP_ROTATE:
        panel_text(175,"Flip");
        draw_tool_btn(FLIP_H,215,7,34,NULL,false);
        draw_tool_btn(FLIP_V,255,7,35,NULL,false);
        panel_text(317,"Rotate");
        draw_tool_btn(TURN_L,375,7,37,NULL,false);
        draw_tool_btn(TURN_R,415,7,36,NULL,false);
        break;
    case TOOL_SCALE:
        panel_text(175,"New size");
        panel_text(318,"x");
        edit_box_draw stdcall(#edit_w);
        edit_box_draw stdcall(#edit_h);
        keep_ratio.draw(408,13);
        draw_tool_btn(APPLY,545,7,-1,"Apply",false);
        break;
    default:
        if (!main_image.image) panel_text(175,"Welcome to ImageEditor Pro! Try to open a file.");
    }
}
void draw_status_bar() {
    if (active_tool==TOOL_CROP && !message) {
        WriteText(166,win_h-18,0x90,COL_WORK_TEXT,"Enter applies. Right-click moves the far corner.");
        return;
    }
    if (message) {
        WriteText(166,win_h-18,0x90,COL_BUTTON_TEXT,message);
        return;
    }
    if (!main_image.image) return;
    strcpy(#info,itoa(main_image.w));
    strcat(#info,"x");
    strcat(#info,itoa(main_image.h));
    strcat(#info,"@");
    strcat(#info,main_image.type==IMAGE_BPP1 ? "mono" : main_image.type==IMAGE_BPP8g ? "8gray" :
        main_image.type==IMAGE_BPP24 ? "24" : "32");
    WriteText(166,win_h-18,0x90,COL_WORK_TEXT,info);
    DrawPathUTF8(326,win_h-18,win_w-334,1,COL_BUTTON_TEXT,current_path);
}

void draw_crop() {
    if (active_tool!=TOOL_CROP || !crop_w) return;
    int x=crop_x-scroll_x,y=crop_y-scroll_y;
    int last_x=x+crop_w-1,last_y=y+crop_h-1;
    if (x>=canvas_w || y>=canvas_h || last_x<0 || last_y<0) return;
    int left=bound(x,canvas_w-1),top=bound(y,canvas_h-1);
    int w=bound(last_x,canvas_w-1)-left+1,h=bound(last_y,canvas_h-1)-top+1;
    if (x>=0) DrawBar(163+x,CANVASY+top,1,h,COL_BUTTON_TEXT);
    if (last_x<canvas_w) DrawBar(163+last_x,CANVASY+top,1,h,COL_BUTTON_TEXT);
    if (y>=0) DrawBar(163+left,CANVASY+y,w,1,COL_BUTTON_TEXT);
    if (last_y<canvas_h) DrawBar(163+left,CANVASY+last_y,w,1,COL_BUTTON_TEXT);
}

void draw_canvas() {
    canvas_w=win_w-CANVASX-2;
    canvas_h=win_h-CANVASY-STATUSBAR_H-1;
    bool vertical=(int)main_image.h>canvas_h;
    if (vertical) canvas_w-=16;
    if ((int)main_image.w>canvas_w) canvas_h-=16;
    if (!vertical && (int)main_image.h>canvas_h) canvas_w-=16;
    scroll_x=bound(scroll_x,(int)main_image.w-canvas_w);
    scroll_y=bound(scroll_y,(int)main_image.h-canvas_h);
    DrawBar(163,CANVASY,canvas_w,canvas_h,COL_DARK);
    if (!main_image.image) return;
    img_draw stdcall(main_image.image,163,CANVASY,canvas_w,canvas_h,scroll_x,scroll_y);
    draw_crop();
    if ((int)main_image.w>canvas_w) {
        scroll_h.max_area=main_image.w;
        scroll_h.cur_area=scroll_h.size_x=canvas_w;
        scroll_h.start_y=CANVASY+canvas_h;
        scroll_h.position=scroll_x;
        scrollbar_h_draw stdcall (#scroll_h);
    } else scroll_h.delta2=0;
    if ((int)main_image.h>canvas_h) {
        scroll_v.max_area=main_image.h;
        scroll_v.cur_area=scroll_v.size_y=canvas_h;
        scroll_v.start_x=163+canvas_w;
        scroll_v.position=scroll_y;
        scrollbar_v_draw stdcall (#scroll_v);
    } else scroll_v.delta2=0;
}
void draw_window() {
    DefineAndDrawWindow((screen.w-win_w)/2,(screen.h-win_h-skin_h)/2,win_w,win_h,
        WINDOW_NORMAL,COL_WORK,"ImageEditor Pro",0);
    GetProcessInfo(#Form,SelfInfo);
    if (win_w!=Form.width || win_h!=Form.height) {
        win_w=Form.width;
        win_h=Form.height;
        scroll_v.delta2=scroll_h.delta2=0;
    }
    DrawBar(2,2,160,39,COL_DARK);
    WriteText(18,13,0x90,COL_WORK_TEXT,"ImageEditor Pro");
    DrawBar(CANVASX,0,1,win_h,COL_LINE);
    DrawBar(163,41,win_w-163,1,COL_LINE);
    draw_tool_btn(OPEN_IMAGE,PAD,53,0,"Open image  ",false);
    if (main_image.image) {
        draw_tool_btn(TOOL_EXPORT,PAD,87,5,"Export image",active_tool==TOOL_EXPORT);
        draw_tool_btn(TOOL_COLOR_DEPTH,PAD,136,52,"Color depth ",active_tool==TOOL_COLOR_DEPTH);
        draw_tool_btn(TOOL_FLIP_ROTATE,PAD,170,36,"Flip/Rotate ",active_tool==TOOL_FLIP_ROTATE);
        draw_tool_btn(TOOL_SCALE,PAD,204,6,"Scale       ",active_tool==TOOL_SCALE);
        draw_tool_btn(TOOL_CROP,PAD,238,46,"Crop  Ctrl+K",active_tool==TOOL_CROP);
    }
    if (frame_count>1) {
        char label[40];
        strcpy(#label,itoa(frame_index));
        strcat(#label," / ");
        strcat(#label,itoa(frame_count));
        WriteText(18,268,0x90,COL_WORK_TEXT,label);
        draw_tool_btn(PREVIOUS_FRAME,13,287,-1,"<",false);
        draw_tool_btn(PLAY_PAUSE,44,287,-1,playing ? "Pause" : "Play ",playing);
        draw_tool_btn(NEXT_FRAME,108,287,-1,">",false);
    }
    draw_active_panel();
    draw_canvas();
    draw_status_bar();
}

void open_image(const char *path) {
    if (!main_image.load(path)) {
        message="Unable to load image";
        return;
    }
    index_animation();
    playing=false;
    strcpy(#current_path,path);
    strcpy(#openfile_path,path);
    OpenDialog_init stdcall(#o_dialog);
    int last=-1;
    for (int i=0;current_path[i];i++) if (current_path[i]=='/') last=i;
    if (last>=0 && last+1<(int)sizeof(opendir_path)) {
        memmov(#opendir_path,#current_path,last+1);
        opendir_path[last+1]=0;
    }
    active_tool=scroll_x=scroll_y=scroll_v.delta2=scroll_h.delta2=0;
    message=NULL;
}
void event_open() {
    o_dialog.type=0;
    OpenDialog_start stdcall(#o_dialog);
    if (o_dialog.status) open_image(openfile_path);
}

bool write_output(addr bytes,dword count) {
    if (cmm_call(11,6,#openfile_path,0,0)) return false;
    while (count) {
        dword n=count>16384 ? 16384 : count;
        if (cmm_call(11,7,bytes,n,0)) break;
        bytes+=n;
        count-=n;
    }
    if (!count && !cmm_call(11,8,0,0,0)) return true;
    cmm_call(11,9,0,0,0);
    return false;
}
void event_save() {
    if (!saving_type) return;
    int start=0,end=0;
    for (int i=0;current_path[i];i++) {
        if (current_path[i]=='/') start=i+1;
        if (current_path[i]=='.') end=i;
    }
    if (end<=start) end=(int)strlen(#current_path);
    if (end-start>240) end=start+240;
    memmov(#filename_area,#current_path+start,end-start);
    filename_area[end-start]=0;
    int format=LIBIMG_FORMAT_PNG;
    if (saving_type==SAVE_PNG) strcat(#filename_area,"_IEP.png");
    if (saving_type==SAVE_BMP) { format=LIBIMG_FORMAT_BMP; strcat(#filename_area,"_IEP.bmp"); }
    if (saving_type==SAVE_PNM) { format=LIBIMG_FORMAT_PNM; strcat(#filename_area,"_IEP.pnm"); }
    o_dialog.type=1;
    OpenDialog_start stdcall(#o_dialog);
    if (!o_dialog.status) return;
    addr encoded;
    dword length;
    img_encode stdcall(main_image.image,format,0);
    encoded=EAX;
    length=ECX;
    if (!encoded) { message="Unable to encode image"; return; }
    bool saved=write_output(encoded,length);
    free(encoded);
    if (saved) strcpy(#current_path,#openfile_path);
    else message="Unable to save image";
}

int dimension(const char *text) {
    int value=0;
    while (*text) {
        if (*text<'0' || *text>'9') return 0;
        value=value*10+*text++-'0';
        if (value>65535) return 0;
    }
    return value;
}
void set_text_scale_edits() {
    edit_box_set_text stdcall(#edit_w,itoa(main_image.w));
    edit_box_set_text stdcall(#edit_h,itoa(main_image.h));
}
void adjust_ratio() {
    if (!keep_ratio.checked) return;
    bool width=(edit_w.flags&ed_focus)!=0;
    int n=dimension(width ? text_w : text_h);
    if (!n) return;
    unsigned from=width ? main_image.w : main_image.h;
    unsigned to=width ? main_image.h : main_image.w;
    unsigned other=(to*n+from/2)/from;
    edit_box_set_text stdcall(width ? #edit_h : #edit_w,other>65535 ? "" : itoa(other ? other : 1));
}
void event_scale() {
    bool crop=active_tool==TOOL_CROP;
    if (crop && !crop_w) return;
    int w=crop ? crop_w : dimension(text_w),h=crop ? crop_h : dimension(text_h);
    if (!w || !h) { message="Invalid dimensions"; return; }
    addr scaled;
    // libimg maps the rectangle over every frame. A 1:1 pixel copy
    // must not interpolate, even when an edge is only one pixel wide.
    img_scale stdcall(main_image.image,crop ? crop_x : 0,crop ? crop_y : 0,
        crop ? crop_w : main_image.w,crop ? crop_h : main_image.h,0,
        LIBIMG_SCALE_STRETCH,crop ? LIBIMG_INTER_NONE : LIBIMG_INTER_DEFAULT,w,h);
    scaled=EAX;
    if (!scaled) { message=crop ? "Unable to crop image" : "Unable to scale image"; return; }
    img_destroy stdcall(main_image.image);
    main_image.image=scaled;
    index_animation();
    main_image.set_vars();
    scroll_x=scroll_y=0;
    if (crop) active_tool=0;
}
void command(int id) {
    message=NULL;
    crop_drag=false;
    if (id==1) ExitProcess();
    if (frame_count>1 && id==PLAY_PAUSE) {
        playing=!playing;
        schedule_frame();
        return;
    }
    playing=false;
    if (frame_count>1 && (id==PREVIOUS_FRAME || id==NEXT_FRAME)) {
        advance_frame(id==NEXT_FRAME);
        return;
    }
    if (id==OPEN_IMAGE) { event_open(); return; }
    if (!main_image.image) return;
    if (id==CANCEL_CROP) { active_tool=0;return; }
    if (id>=TOOL_EXPORT && id<=TOOL_CROP) {
        crop_w=crop_h=0;
        active_tool=id;
        if (id==TOOL_SCALE) set_text_scale_edits();
    } else if (id==FLIP_H || id==FLIP_V) {
        img_flip stdcall(main_image.image,id==FLIP_H ? FLIP_HORIZONTAL : FLIP_VERTICAL);
    } else if (id==TURN_L || id==TURN_R) {
        if (!img_rotate(main_image.image,id==TURN_L ? ROTATE_270_CW : ROTATE_90_CW)) {
            message="Unable to rotate image";
            return;
        }
        main_image.set_vars();
        scroll_x=scroll_y=0;
        if (active_tool==TOOL_SCALE) set_text_scale_edits();
    } else if (id>DEPTH) {
        if (!main_image.convert_into(id-DEPTH)) message="Unable to convert image";
        else index_animation();
    } else if (id==APPLY) event_scale();
    else if (id>=SAVE_PNG && id<=SAVE_BMP) saving_type=id;
    else if (id==EXPORT_FILE) event_save();
    else if (active_tool==TOOL_SCALE && keep_ratio.click(id)) adjust_ratio();
}

void keyboard() {
    GetKeys();
    int k=key_scancode;
    if (k==SCAN_CODE_ESC && active_tool==TOOL_CROP) {command(CANCEL_CROP);return;}
    if (k==SCAN_CODE_ESC) ExitProcess();
    if (active_tool==TOOL_CROP && k==SCAN_CODE_ENTER) {command(APPLY);return;}
    if (frame_count>1) {
        if (k==57) { command(PLAY_PAUSE); return; }
        if (k==73 || k==81) { command(k==73 ? PREVIOUS_FRAME : NEXT_FRAME); return; }
    }
    if (key_modifier&(KEY_LCTRL|KEY_RCTRL)) {
        if (k==24) { command(OPEN_IMAGE); return; }
        if (k==37) { command(TOOL_CROP); return; }
        if (k==31) { command(TOOL_EXPORT); return; }
        if (active_tool==TOOL_FLIP_ROTATE) {
            if (k==35) command(FLIP_H);
            if (k==47) command(FLIP_V);
            if (k==38) command(TURN_L);
            if (k==19) command(TURN_R);
            return;
        }
    }
    if (active_tool==TOOL_SCALE && ((edit_w.flags|edit_h.flags)&ed_focus)) {
        if (k==15) {
            edit_w.flags^=ed_focus;
            edit_h.flags^=ed_focus;
        } else if (k==SCAN_CODE_ENTER) command(APPLY);
        else {
            edit_box_key stdcall((edit_w.flags&ed_focus) ? #edit_w : #edit_h);
            adjust_ratio();
        }
        return;
    }
    if (k==SCAN_CODE_ENTER && active_tool==TOOL_EXPORT) command(EXPORT_FILE);
    if (k==72) scroll_y-=25;
    if (k==80) scroll_y+=25;
    if (k==75) scroll_x-=25;
    if (k==77) scroll_x+=25;
}
bool crop_pointer() {
    int x=mouse.x-163,y=mouse.y-CANVASY;
    if (mouse.down) {
        crop_drag=false;
        if (x<0 || x>=canvas_w || y<0 || y>=canvas_h) return false;
        if (x+scroll_x>=(int)main_image.w || y+scroll_y>=(int)main_image.h) return false;
        // Right-click sets the far corner after panning a large image.
        if (mouse.lkm) {
            crop_drag=true;
            crop_start_x=x+scroll_x;
            crop_start_y=y+scroll_y;
        } else if (!mouse.pkm || !crop_w) return false;
        playing=false;
        message=NULL;
    } else {
        // Only motion needs an active drag. A right press updates the
        // opposite corner once without arming a new drag.
        if (!crop_drag) return false;
        if (!(mouse.buttons&1)) {crop_drag=false;return true;}
    }
    x=bound(scroll_x+bound(x,canvas_w-1),(int)main_image.w-1);
    y=bound(scroll_y+bound(y,canvas_h-1),(int)main_image.h-1);
    crop_x=x<crop_start_x ? x : crop_start_x;
    crop_y=y<crop_start_y ? y : crop_start_y;
    crop_w=x+crop_start_x-2*crop_x+1;
    crop_h=y+crop_start_y-2*crop_y+1;
    draw_window();
    return true;
}

void pointer() {
    mouse.get();
    if (active_tool==TOOL_CROP && crop_pointer()) return;
    if (active_tool==TOOL_SCALE) {
        edit_box_mouse stdcall(#edit_w);
        edit_box_mouse stdcall(#edit_h);
    }
    if (mouse.vert || mouse.hor) {
        scroll_x+=mouse.hor*25;
        scroll_y+=mouse.vert*25;
        draw_canvas();
    }
    if ((int)main_image.w>canvas_w) {
        scrollbar_h_mouse stdcall (#scroll_h);
        scroll_x=scroll_h.position;
    }
    if ((int)main_image.h>canvas_h) {
        scrollbar_v_mouse stdcall (#scroll_v);
        scroll_y=scroll_v.position;
    }
    if (scroll_h.redraw || scroll_v.redraw) {
        scroll_h.redraw=scroll_v.redraw=0;
        draw_canvas();
    }
}
void main() {
    load_dll(libimg,#libimg_init,1);
    load_dll(boxlib,#box_lib_init,0);
    load_dll(Proc_lib,#OpenDialog_init,0);
    OpenDialog_init stdcall(#o_dialog);
    icons18.load("/sys/icons18.png");
    icons18.replace_2colors(0xffffffff,COL_LIGHT,0xffcacbd6,COL_LIGHT-0x080808);
    icons18a.load("/sys/icons18.png");
    icons18a.replace_2colors(0xffffffff,COL_BUTTON,0xffcacbd6,0);
    win_w=bound(screen.w/6*5,800);
    win_h=bound(screen.h/6*5,600);
    sc.work=COL_WORK;
    sc.work_text=COL_WORK_TEXT;
    sc.light=COL_LIGHT;
    sc.dark=COL_DARK;
    sc.line=COL_LINE;
    if (param[0]) open_image(param);
    if (win_w<640) win_w=640;
    if (win_h<320) win_h=320;
    EnableWindowResize(640,320);
    SetEventMask(EVM_REDRAW+EVM_KEY+EVM_BUTTON+EVM_MOUSE);
    loop() {
        long timeout=-1;
        if (playing) {
            qword now=cmm_ticks();
            timeout=frame_deadline>now ? (long)(frame_deadline-now) : 0;
        }
        switch(WaitEventTimeout(timeout)) {
        case evReDraw: draw_window(); break;
        case evButton: command(GetButtonID()); draw_window(); break;
        case evKey: keyboard(); draw_window(); break;
        case evMouse: pointer(); break;
        }
        if (playing && cmm_ticks()>=frame_deadline) {
            advance_frame(true);
            draw_window();
        }
    }
}
