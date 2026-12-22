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

enum { OPEN_IMAGE=10,TOOL_EXPORT,TOOL_COLOR_DEPTH,TOOL_FLIP_ROTATE,TOOL_SCALE,
       FLIP_H,FLIP_V,TURN_L,TURN_R,APPLY,SAVE_PNG,SAVE_PNM,SAVE_BMP,EXPORT_FILE,PREVIOUS_FRAME,PLAY_PAUSE,NEXT_FRAME,DEPTH=40 };
libimg_image icons18,icons18a,main_image;
int active_tool,saving_type;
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
int win_w,win_h,canvas_w,canvas_h,scroll_x,scroll_y,drag_axis,drag_offset;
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
    int n=(int)strlen(#current_path),room=(win_w-334)/8;
    WriteText(326,win_h-18,0x90,COL_BUTTON_TEXT,current_path+(n>room ? n-room : 0));
}

int thumb_length(int extent,int total) {
    int size=extent*extent/total;
    return size<15 ? 15 : size;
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
    if ((int)main_image.w>canvas_w) {
        int len=thumb_length(canvas_w,main_image.w);
        DrawBar(163,CANVASY+canvas_h,canvas_w,15,COL_DARK);
        DrawBar(163+scroll_x*(canvas_w-len)/(main_image.w-canvas_w),CANVASY+canvas_h,len,15,COL_LIGHT);
    }
    if ((int)main_image.h>canvas_h) {
        int len=thumb_length(canvas_h,main_image.h);
        DrawBar(163+canvas_w,CANVASY,15,canvas_h,COL_DARK);
        DrawBar(163+canvas_w,CANVASY+scroll_y*(canvas_h-len)/(main_image.h-canvas_h),15,len,COL_LIGHT);
    }
}
void draw_window() {
    DefineAndDrawWindow((screen.w-win_w)/2,(screen.h-win_h-skin_h)/2,win_w,win_h,
        WINDOW_NORMAL,COL_WORK,"ImageEditor Pro",0);
    GetProcessInfo(#Form,SelfInfo);
    if (win_w!=Form.width || win_h!=Form.height) {
        win_w=Form.width;
        win_h=Form.height;
        drag_axis=0;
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
    }
    if (frame_count>1) {
        char label[40];
        strcpy(#label,itoa(frame_index));
        strcat(#label," / ");
        strcat(#label,itoa(frame_count));
        WriteText(18,246,0x90,COL_WORK_TEXT,label);
        draw_tool_btn(PREVIOUS_FRAME,13,270,-1,"<",false);
        draw_tool_btn(PLAY_PAUSE,44,270,-1,playing ? "Pause" : "Play ",playing);
        draw_tool_btn(NEXT_FRAME,108,270,-1,">",false);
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
    active_tool=scroll_x=scroll_y=drag_axis=0;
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
    int w=dimension(text_w),h=dimension(text_h);
    if (!w || !h) { message="Invalid dimensions"; return; }
    addr scaled;
    img_scale stdcall(main_image.image,0,0,main_image.w,main_image.h,0,
        LIBIMG_SCALE_STRETCH,LIBIMG_INTER_DEFAULT,w,h);
    scaled=EAX;
    if (!scaled) { message="Unable to scale image"; return; }
    img_destroy stdcall(main_image.image);
    main_image.image=scaled;
    index_animation();
    main_image.set_vars();
    scroll_x=scroll_y=0;
}
void command(int id) {
    message=NULL;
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
    if (id>=TOOL_EXPORT && id<=TOOL_SCALE) {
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
    if (k==SCAN_CODE_ESC) ExitProcess();
    if (frame_count>1) {
        if (k==57) { command(PLAY_PAUSE); return; }
        if (k==73 || k==81) { command(k==73 ? PREVIOUS_FRAME : NEXT_FRAME); return; }
    }
    if (key_modifier&(KEY_LCTRL|KEY_RCTRL)) {
        if (k==24) { command(OPEN_IMAGE); return; }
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
int move_thumb(int pos,int coordinate,int extent,int total) {
    int len=thumb_length(extent,total);
    int start=pos*(extent-len)/(total-extent);
    if (mouse.down) drag_offset=coordinate>=start && coordinate<start+len ? coordinate-start : len/2;
    return bound(coordinate-drag_offset,extent-len)*(total-extent)/(extent-len);
}
void pointer() {
    mouse.get();
    if (active_tool==TOOL_SCALE) {
        edit_box_mouse stdcall(#edit_w);
        edit_box_mouse stdcall(#edit_h);
    }
    if (mouse.vert || mouse.hor) {
        scroll_x+=mouse.hor*25;
        scroll_y+=mouse.vert*25;
        draw_canvas();
    }
    if (mouse.down) {
        drag_axis=0;
        if (mouse.x>=163 && mouse.x<163+canvas_w && mouse.y>=CANVASY+canvas_h && mouse.y<CANVASY+canvas_h+15 &&
            (int)main_image.w>canvas_w) drag_axis=1;
        if (mouse.x>=163+canvas_w && mouse.x<163+canvas_w+15 && mouse.y>=CANVASY && mouse.y<CANVASY+canvas_h &&
            (int)main_image.h>canvas_h) drag_axis=2;
    }
    if (!mouse.held) drag_axis=0;
    if (drag_axis==1 && (int)main_image.w>canvas_w) scroll_x=move_thumb(scroll_x,mouse.x-163,canvas_w,main_image.w);
    if (drag_axis==2 && (int)main_image.h>canvas_h) scroll_y=move_thumb(scroll_y,mouse.y-CANVASY,canvas_h,main_image.h);
    if (drag_axis) draw_canvas();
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
