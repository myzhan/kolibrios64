// Native BoxLib ABI. The caller owns text[max+1] and the drawing surface.
typedef struct {
    void (*fill)(int,int,int,int,unsigned);
    void (*glyph)(int,int,int,unsigned,const char *);
} BoxCanvas;
enum {
    ed_pass=1, ed_focus=2, ed_select=4, ed_shift=4, ed_shift_on=8,
    ed_drawn=16, ed_insert=128, ed_mouse_on=256, ed_disabled=2048,
    ed_always_focus=16384, ed_figure_only=32768
};
typedef struct {
    unsigned width,left,top,bg_color,selec_color,focus_border_color,border_color,text_color,max;
    unsigned long text,mouse_variable;
    unsigned flags,size,pos,offset;
    unsigned short cl_curs_x,cl_curs_y,shift,shift_old;
    unsigned height,char_width;
} edit_box;
typedef struct {
    unsigned value,left,top,width,height,style,min,max,back_color,progress_color,frame_color;
} progress_bar;
void edit_box_draw(edit_box *,const BoxCanvas *);
void edit_box_set_text(edit_box *,const BoxCanvas *,const char *);
int edit_box_replace(edit_box *,const BoxCanvas *,const char *,unsigned);
void edit_box_key(edit_box *,const BoxCanvas *,unsigned,unsigned,unsigned);
void edit_box_mouse(edit_box *,const BoxCanvas *,int,int,unsigned);
void progressbar_draw(progress_bar *,const BoxCanvas *);
void progressbar_progress(progress_bar *,const BoxCanvas *);
