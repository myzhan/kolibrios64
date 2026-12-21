#include <assert.h>
#include <string.h>
#include "box.h"

static char visible[16];
static unsigned count,progress;
static void fill(int x,int y,int width,int height,unsigned color) {
    if (color==0xabcdef) progress=width;
}
static void glyph(int x,int y,int style,unsigned ink,const char *s) {
    assert(count+1<sizeof visible);
    visible[count++]=*s;
    visible[count]=0;
}
int main(void) {
    const BoxCanvas canvas={fill,glyph};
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
}
