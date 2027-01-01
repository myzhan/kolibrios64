// Native BoxLib ABI. The caller owns text[max+1] and the drawing surface.
typedef struct {
    void (*fill)(int,int,int,int,unsigned);
    void (*glyph)(int,int,int,unsigned,const char *);
} BoxCanvas;
enum {
    ed_pass=1, ed_focus=2, ed_select=4, ed_shift=4, ed_shift_on=8,
    ed_drawn=16, ed_insert=128, ed_mouse_on=256, ed_disabled=2048,
    ed_always_focus=16384, ed_figure_only=32768, ed_utf8=65536
};
// The KTCC clayer spelling shares offsets with the native module. Keep
// the two original packed coordinate words and native-width pointers.
#ifdef K64_BOX_CLAYER
#define BOX_MEMBER(type,field,alias) union { type field; type alias; }
#else
#define BOX_MEMBER(type,field,alias) type field
#endif
typedef struct edit_box_t {
    unsigned width,left,top;
    BOX_MEMBER(unsigned,bg_color,color);
    BOX_MEMBER(unsigned,selec_color,shift_color);
    unsigned focus_border_color;
    BOX_MEMBER(unsigned,border_color,blur_border_color);
    unsigned text_color,max;
#ifdef K64_BOX_CLAYER
    char *text;
    void *mouse_variable;
#else
    unsigned long text,mouse_variable;
#endif
    unsigned flags,size,pos,offset;
    unsigned short cl_curs_x,cl_curs_y,shift,shift_old;
    unsigned height,char_width;
} edit_box;
typedef struct {
    unsigned value,left,top,width,height,style,min,max,back_color,progress_color,frame_color;
} progress_bar;

// lib/obj/box_lib.h. No pointers, so the original 88-byte layout is retained.
typedef struct {
    BOX_MEMBER(unsigned short,size_x,xsize);
    BOX_MEMBER(unsigned short,start_x,xpos);
    BOX_MEMBER(unsigned short,size_y,ysize);
    BOX_MEMBER(unsigned short,start_y,ypos);
    unsigned btn_height,type,max_area,cur_area,position;
    BOX_MEMBER(unsigned,bckg_col,back_color);
    BOX_MEMBER(unsigned,frnt_col,front_color);
    BOX_MEMBER(unsigned,line_col,line_color);
    unsigned redraw;
    unsigned short delta,delta2,r_size_x,r_start_x,r_size_y,r_start_y;
    unsigned m_pos;
    BOX_MEMBER(unsigned,m_pos_2,m_pos2);
    unsigned m_keys,run_size,position2,work_size,all_redraw,ar_offset;
} scroll_bar;

enum { PATHSHOW_UTF8=1 };
// C-- PathShow_data with native pointers and a checked output capacity.
typedef struct {
    unsigned type;
    unsigned short start_y,start_x,font_w,area_size_x;
    unsigned font_number,background_flag,font_color,background_color;
    unsigned long text_pointer,work_area_pointer;
    unsigned temp_text_length,work_capacity;
} PathShow_data;

// box_lib/checkbox.asm v2. The text pointer is native-width.
enum { ch_flag_en=2, ch_flag_top=0, ch_flag_middle=4, ch_flag_bottom=8 };
typedef struct {
#ifdef K64_BOX_CLAYER
    union {
        struct { unsigned left_s,top_s; };
        unsigned short rect[4];
    };
#else
    unsigned short rect[4]; // width, left, height, top
#endif
    BOX_MEMBER(unsigned,text_margin,ch_text_margin);
    unsigned color,border_color,text_color;
    const char *text;
    unsigned flags,size_of_str;
} check_box;
#undef BOX_MEMBER

// A null-terminated list may contain several groups. Each group shares
// a pointer to its selected option, owned by the application.
typedef struct option_box_t {
    struct option_box_t **selected;
    unsigned short posx,posy;
    unsigned text_margin,size,color,border_color,text_color;
    const char *text;
    unsigned text_len,flags;
} option_box;

// High words hold left/top, low words hold width/height. Raw images use
// function 65 pixel formats and a signed byte adjustment after each row.
typedef struct {
    unsigned type,x_w,y_h,mouse_pos,mouse_keys,mouse_keys_old;
    const void *active_raw,*passive_raw,*click_raw;
    unsigned resolution_raw;
    const void *palette_raw;
    unsigned offset_raw,select,click;
} pict_button;

enum fr_flags_t {
    FR_CAPTION=1, FR_DOUBLE=0, FR_RAISED=2, FR_SUNKEN=4, FR_ETCHED=6,
    FR_RIDGED=8, FR_RINGED=FR_RIDGED, FR_FILLED=16
};
enum fr_text_position_t {
    FR_TEXT_POS_TOP=0, FR_TEXT_POS_BOTTOM=1, FR_TOP=0, FR_BOTTON=1
};
typedef struct {
    unsigned type,x_w,y_h,ext_col,int_col,flags;
    const char *text_pointer;
    unsigned text_position,font_number,font_size_y,font_color,font_bg_color;
} box_frame;

#ifndef K64_BOXLIB_DIRECT
void edit_box_draw(edit_box *,const BoxCanvas *);
void edit_box_set_text(edit_box *,const BoxCanvas *,const char *);
int edit_box_replace(edit_box *,const BoxCanvas *,const char *,unsigned);
void edit_box_key(edit_box *,const BoxCanvas *,unsigned,unsigned,unsigned);
void edit_box_mouse(edit_box *,const BoxCanvas *,int,int,unsigned);
void progressbar_draw(progress_bar *,const BoxCanvas *);
void progressbar_progress(progress_bar *,const BoxCanvas *);
void scrollbar_v_draw(scroll_bar *,const BoxCanvas *);
void scrollbar_h_draw(scroll_bar *,const BoxCanvas *);
void scrollbar_v_mouse(scroll_bar *,const BoxCanvas *,int,int,unsigned);
void scrollbar_h_mouse(scroll_bar *,const BoxCanvas *,int,int,unsigned);
void PathShow_prepare(PathShow_data *);
void PathShow_draw(PathShow_data *,const BoxCanvas *);
void init_checkbox2(check_box *);
void check_box_draw2(check_box *,const BoxCanvas *);
void check_box_mouse2(check_box *,const BoxCanvas *,int,int,unsigned);
void option_box_draw(option_box **,const BoxCanvas *);
void option_box_mouse(option_box **,const BoxCanvas *,int,int,unsigned);
void dbutton_draw(pict_button *,const BoxCanvas *);
void dbutton_mouse(pict_button *,const BoxCanvas *,int,int,unsigned,void (*delay)(unsigned));
void frame_draw(box_frame *,const BoxCanvas *);
#endif
