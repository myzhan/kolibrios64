#include <assert.h>
#include <string.h>
#include "box.h"
#include "../common/utf8-cell.h"

static char visible[16];
static unsigned count,progress;
static int width_limit,height_limit;
static void fill(int x,int y,int width,int height,unsigned color) {
    if (width_limit) {
        assert(x>=10 && y>=20 && width>0 && height>0);
        assert(x+width<=10+width_limit && y+height<=20+height_limit);
    }
    if (color==0xabcdef) progress=width;
}
static void glyph(int x,int y,int style,unsigned ink,const char *s) {
    assert(count+1<sizeof visible);
    visible[count++]=*s;
    visible[count]=0;
}
static unsigned utf8_count;
static void utf8_glyph(int x,int y,int style,unsigned ink,const char *s) {
    assert(y==20 && style==16);
    if (!utf8_count) assert(x==10 && !strcmp(s,"中"));
    else assert(utf8_count==1 && x==26 && !strcmp(s,"я"));
    ++utf8_count;
}
int main(void) {
    const BoxCanvas canvas={fill,glyph};
    char name[]="/sys/apps/large/example.txt",work[16];
    work[15]='!';
    PathShow_data path={0,20,10,8,112,1,1,0,0xabcdef,
                     (unsigned long)name,(unsigned long)work,0,15};
    PathShow_prepare(&path);
    assert(!strcmp(work,"/sys/a...e.txt") && work[15]=='!' && path.temp_text_length==strlen(name));
    PathShow_draw(&path,&canvas);
    assert(!strcmp(visible,work) && progress==112);
    count=progress=0;
    path.area_size_x=16;
    PathShow_prepare(&path);
    assert(!strcmp(work,"xt"));
    path.area_size_x=4096;
    path.work_capacity=6;
    work[6]='!';
    PathShow_prepare(&path);
    assert(!strcmp(work,"...xt") && work[6]=='!');
    path.work_capacity=1;
    PathShow_prepare(&path);
    assert(!work[0]);
    path.work_capacity=15;
    path.area_size_x=8*12;
    path.text_pointer=(unsigned long)"123456789012";
    PathShow_prepare(&path);
    assert(!strcmp(work,"123456...012"));
    path.area_size_x++;
    PathShow_prepare(&path);
    assert(!strcmp(work,"123456789012"));
    path.text_pointer=(unsigned long)work;
    path.area_size_x=8*10;
    PathShow_prepare(&path);
    assert(!strcmp(work,"123456...2"));
    path.font_w=0;
    PathShow_prepare(&path);
    assert(!*work && !path.temp_text_length);
    unsigned scalar;
    assert(utf8_cell("中",3,&scalar)==3 && scalar==0x4e2d && utf8_cell_width(scalar)==2);
    assert(utf8_cell("中",2,&scalar)==1 && scalar=='?');
    assert(utf8_cell("\xf0\x9f\x98\x80",4,&scalar)==4 && scalar==0x1f600);
    assert(utf8_cell("\xed\xa0\x80",3,&scalar)==1 && scalar=='?');
    assert(utf8_cell("\xc0\x80",2,&scalar)==1 && scalar=='?');
    const BoxCanvas unicode={fill,utf8_glyph};
    path.type=PATHSHOW_UTF8;
    path.font_w=8;
    path.area_size_x=24;
    path.text_pointer=(unsigned long)"中я";
    PathShow_prepare(&path);
    assert(path.temp_text_length==5 && !strcmp(work,"中я"));
    PathShow_draw(&path,&unicode);
    assert(utf8_count==2);
    path.area_size_x=160;
    path.work_capacity=3;
    PathShow_prepare(&path);
    assert(!strcmp(work,"я"));
    path.text_pointer=(unsigned long)"/sys/目录/abcdefgh/文件.txt";
    path.area_size_x=17*8;
    path.work_capacity=12;
    work[12]='!';
    PathShow_prepare(&path);
    assert(!strcmp(work,"...件.txt") && work[12]=='!');
    progress=0;
    char text[6]={0,0,0,0,0,'!'};
    edit_box e={.width=16,.max=4,.text=(unsigned long)text,.flags=ed_focus|ed_figure_only};
    edit_box_set_text(&e,&canvas,"123456");
    assert(!strcmp(text,"1234") && text[5]=='!' && e.offset==2 && !strcmp(visible,"34"));
    edit_box_key(&e,&canvas,0,0x1e,4);
    edit_box_key(&e,&canvas,'a',30,0);
    assert(!strcmp(text,"1234") && (e.flags&ed_select));
    assert(!edit_box_replace(&e,&canvas,"12a",3));
    assert(!edit_box_replace(&e,&canvas,"12345",5));
    assert(!edit_box_replace(&e,&canvas,"1\n",2));
    assert(!strcmp(text,"1234") && (e.flags&ed_select) && text[5]=='!');
    assert(edit_box_replace(&e,&canvas,"78",2));
    e.pos=1;
    assert(edit_box_replace(&e,&canvas,"12",2));
    assert(!strcmp(text,"7128") && e.pos==3 && text[5]=='!');
    e.flags|=ed_select;
    e.pos=1;
    e.shift=3;
    assert(edit_box_replace(&e,&canvas,0,0));
    assert(!strcmp(text,"78") && e.pos==1 && text[5]=='!');
    edit_box_key(&e,&canvas,0,0x1e,4);
    edit_box_key(&e,&canvas,'7',8,0);
    assert(!strcmp(text,"7") && e.offset==0);
    edit_box_key(&e,&canvas,8,14,0);
    assert(!*text && e.pos==0);
    count=0;
    e.flags=ed_pass|ed_focus;
    edit_box_set_text(&e,&canvas,"abcd");
    assert(!strcmp(visible,"**") && !strcmp(text,"abcd"));
    edit_box_mouse(&e,&canvas,30,1,0x101);
    assert(!(e.flags&ed_focus));
    progress_bar p={.width=102,.height=10,.value=5,.min=5,.max=5,.progress_color=0xabcdef};
    progressbar_draw(&p,&canvas);
    assert(!progress);
    p.value=0xffffffffu;
    p.max=0xfffffffeu;
    progressbar_draw(&p,&canvas);
    assert(progress==100);
    p.value=0x80000000u;
    p.min=0;
    progressbar_draw(&p,&canvas);
    assert(progress==50);

    scroll_bar s={.start_x=10,.start_y=20,.size_x=15,.size_y=120,.btn_height=10,
                  .max_area=100,.cur_area=20,.position=30,.ar_offset=7};
    width_limit=15;
    height_limit=120;
    scrollbar_v_draw(&s,&canvas);
    assert(s.work_size==100 && s.run_size==20 && s.position2==30);
    assert(s.r_start_x==10 && s.r_start_y==60 && s.r_size_y==20);
    scrollbar_v_mouse(&s,&canvas,12,78,0x101);
    assert(s.position==30 && s.delta2 && !s.redraw);
    scrollbar_v_mouse(&s,&canvas,-50,82,1);
    assert(s.position==34 && s.redraw);
    scrollbar_v_mouse(&s,&canvas,10,1000,1);
    assert(s.position==80 && s.r_start_y==110);
    scrollbar_v_mouse(&s,&canvas,10,10,0);
    assert(!s.delta2 && s.position==80);
    scrollbar_v_mouse(&s,&canvas,12,24,0x101);
    assert(s.position==73);
    scrollbar_v_mouse(&s,&canvas,12,139,0x101);
    assert(s.position==80);
    scrollbar_v_mouse(&s,&canvas,12,40,0x101);
    assert(s.position==0 && s.delta2);
    scrollbar_v_mouse(&s,&canvas,12,40,0);
    s.size_x=width_limit=120;
    s.size_y=height_limit=15;
    s.type=2;
    s.max_area=0xffffffffu;
    s.cur_area=1;
    scrollbar_h_draw(&s,&canvas);
    assert(s.run_size==10 && s.r_start_x==20 && s.r_size_x==10);
    scrollbar_h_mouse(&s,&canvas,21,25,0x101);
    scrollbar_h_mouse(&s,&canvas,200,50,1);
    assert(s.position==0xfffffffeu && s.r_start_x==110);
    scrollbar_h_mouse(&s,&canvas,-1,50,1);
    assert(s.position==0);
    s.cur_area=s.max_area;
    scrollbar_h_draw(&s,&canvas);
    assert(!s.delta2 && s.run_size==100 && !s.position);
    s.size_x=width_limit=5;
    s.type=1;
    s.btn_height=0xffffffffu;
    s.cur_area=0;
    scrollbar_h_draw(&s,&canvas);
    assert(s.run_size==1 && s.work_size==1);
    s.max_area=0;
    s.size_y=0;
    scrollbar_h_draw(&s,&canvas);
}
