#include "trace.h"
#include <clayer/tree_list.h>
#include <string.h>

#define VERIFY(expr) do { if (!(expr)) { printf("TreeList failed at %d\n",__LINE__); return 1; } } while (0)

/* Only the GUI boundary is simulated in this console client. The library
   supplies traversal, geometry, hit testing, keyboard and storage logic. */
enum { LEFT=3, TOP=5, WIDTH=136, HEIGHT=48, BG=0xffffff, INK=0x123456 };
static unsigned pixels[HEIGHT][WIDTH], invalid_draw, presses;
static unsigned text_x[3], buttons, wheels;
static char lines[3][16];
static ksys_pos_t pointer;
static ksys_key_input_mode_t input_mode;

void _ksys_draw_bar(unsigned x,unsigned y,unsigned w,unsigned h,ksys_color_t color)
{
    x-=LEFT;
    y-=TOP;
    if (x>=WIDTH || w>WIDTH-x || y>=HEIGHT || h>HEIGHT-y) { ++invalid_draw; return; }
    if (w==WIDTH && h==HEIGHT) memset(lines,0,sizeof(lines));
    for (unsigned r=y;r<y+h;r++)
        for (unsigned c=x;c<x+w;c++) pixels[r][c]=color&0xffffff;
}

void _ksys_draw_text(const char *text,unsigned x,unsigned y,unsigned n,ksys_color_t color)
{
    unsigned r=(y-TOP)/16;
    if (r>=3 || (y-TOP)%16 || n>=sizeof(lines[0]) || x<LEFT || x+8*n>LEFT+WIDTH ||
        color!=(0x10000000|INK)) { ++invalid_draw; return; }
    text_x[r]=x-LEFT;
    memcpy(lines[r],text,n);
    lines[r][n]=0;
}

void _ksys_delay(unsigned ticks) { (void)ticks; }
ksys_key_input_mode_t _ksys_get_key_input_mode(void) { return input_mode; }
ksys_pos_t _ksys_get_mouse_pos(int origin)
{
    if (origin!=KSYS_MOUSE_WINDOW_POS) ++invalid_draw;
    return pointer;
}
unsigned _ksys_get_mouse_eventstate(void) { return buttons; }
unsigned _ksys_get_mouse_wheels(void) { return wheels; }
static void pressed(void) { ++presses; }

static void append(treelist *t,unsigned options,const char *label)
{
    char bytes[8]={0};
    strcpy(bytes,label);
    CALL(tl_node_add)(t,options,bytes);
    CALL(tl_cur_next)(t);
}

/* Byte layout written by the 32-bit tree_list.asm tl_save_mem. Indices
   stay 32 bits even when the caller's own node pointers are 64 bits. */
static const unsigned char saved[] = {
    't','r','e','e',8,0,3,0,0,0, 0,0,0,0, 1,0,0,0, 0,0,0,0, 0,0,0,0,
    2,0,0,0,0x21,0x43,0,1, 'R','o','o','t',0,0,0,0,
    3,0,0,0,1,0,1,0, 'L','e','a','f',0,0,0,0,
    4,0,0,0,2,0,0,0, 'O','t','h','e','r',0,0,0,
    0
};

int main(void)
{
    const unsigned *version=DATA(version_tree_list);
    VERIFY(sizeof(*version)==4 && *version==1 && sizeof(treelist_node)==20);
    treelist tree={0};
    treelist *t=&tree;
    void *focus=t;
    t->el_focus=&focus;
    t->left=LEFT;
    t->top=TOP;
    t->height=HEIGHT;
    t->img_cx=t->img_cy=16;
    t->col_txt=0x10000000|INK;
    t->col_bkg=BG;
    t->on_press=pressed;
    t->info_size=8;
    t->info_max_count=1;
    CALL(tl_data_init)(t);
    VERIFY(!t->data_info && !t->data_nodes);
    t->info_max_count=8;
    CALL(tl_data_init)(t);
    VERIFY(t->data_info && t->data_nodes && t->data_nodes[0].next==1);
    append(t,0x43210000,"Root");
    append(t,0x00010001,"Leaf");
    append(t,0x00020000,"Other");
    VERIFY(!CALL(tl_node_get_data)(t));
    CALL(tl_cur_beg)(t);
    treelist_node *root=CALL(tl_node_poi_get_info)(t,0);
    treelist_node *leaf=CALL(tl_node_poi_get_info)(t,1);
    treelist_node *last=CALL(tl_node_poi_get_info)(t,2);
    VERIFY(root && leaf && last && root->type==0x4321 && leaf->lev==1);
    VERIFY(!CALL(tl_node_poi_get_info)(t,-1) && !CALL(tl_node_poi_get_info)(t,3));
    VERIFY(!CALL(tl_node_poi_get_data)(t,t->data_nodes));
    VERIFY(!CALL(tl_node_poi_get_next_info)(t,last));
    t->width=WIDTH;
    CALL(tl_draw)(t);
    VERIFY(!invalid_draw && !strcmp(lines[0],"Root") && !strcmp(lines[1],"Leaf"));
    VERIFY(!strcmp(lines[2],"Other") && text_x[0]==51 && text_x[1]==67);
    VERIFY(pixels[8][5]==INK && pixels[24][5]==BG && pixels[3][24]==BG);

    CALL(tl_node_close_open)(t);
    VERIFY(root->clo && !strcmp(lines[1],"Other") && !lines[2][0] && pixels[3][24]==INK);
    VERIFY(CALL(tl_node_poi_get_info)(t,1)==last);
    VERIFY(CALL(tl_node_poi_get_next_info)(t,root)==leaf);
    VERIFY(!strcmp(CALL(tl_node_poi_get_data)(t,leaf),"Leaf"));
    CALL(tl_cur_next)(t);
    VERIFY(t->cur_pos==1 && !strcmp(CALL(tl_node_get_data)(t),"Other"));
    unsigned char bytes[150];
    memset(bytes,0xab,sizeof(bytes));
    VERIFY(CALL(tl_save_mem)(t,0,bytes,74)==TL_ERR_SAVE_MEMORY_SIZE && bytes[0]==0xab);
    VERIFY(!CALL(tl_save_mem)(t,0,bytes,75) && !memcmp(bytes,saved,sizeof(saved)));
    VERIFY(CALL(tl_get_mem_size)(t,bytes)==74 && bytes[75]==0xab);
    CALL(tl_node_set_data)(t,"12345678");
    VERIFY(!strcmp(CALL(tl_node_get_data)(t),"1234567"));
    VERIFY(CALL(tl_save_mem)(t,1,bytes,148)==TL_ERR_SAVE_MEMORY_SIZE);
    VERIFY(!CALL(tl_save_mem)(t,1,bytes,149));
    VERIFY(CALL(tl_get_mem_size)(t,bytes)==148 && !bytes[148] && bytes[149]==0xab);
    VERIFY(CALL(tl_load_mem)(t,1,bytes,147)==TL_ERR_LOAD_CAPTION);
    bytes[4]=7;
    VERIFY(CALL(tl_load_mem)(t,0,bytes,sizeof(bytes))==TL_ERR_LOAD_INFO_SIZE);
    bytes[4]=8;
    VERIFY(!strcmp(CALL(tl_node_get_data)(t),"1234567") && t->ch_tim==3);
    CALL(tl_info_clear)(t);
    VERIFY(!t->cur_pos && !t->ch_tim && !CALL(tl_node_get_data)(t));
    VERIFY(!CALL(tl_load_mem)(t,1,bytes,149));
    VERIFY(!strcmp(CALL(tl_node_get_data)(t),"1234567"));
    CALL(tl_cur_next)(t);
    VERIFY(!CALL(tl_load_mem)(t,TL_LOAD_MODE_ADD,saved,sizeof(saved)));
    VERIFY(CALL(tl_load_mem)(t,TL_LOAD_MODE_ADD,saved,sizeof(saved))==TL_ERR_SAVE_MEMORY_SIZE);
    CALL(tl_cur_perv)(t);
    VERIFY(t->cur_pos==3 && t->ch_tim==6 && !strcmp(CALL(tl_node_get_data)(t),"Other"));
    VERIFY(!CALL(tl_load_mem)(t,0,saved,sizeof(saved)));
    VERIFY(t->cur_pos==1 && !strcmp(CALL(tl_node_get_data)(t),"Other"));

    /* The fold icon has a separate hit area from text. A click outside
       the list takes focus away and a click inside restores it. */
    buttons=0x101;
    pointer.x=LEFT-1; pointer.y=TOP+8;
    CALL(tl_mouse)(t);
    VERIFY(!focus);
    CALL(tl_key)(t,13<<8);
    VERIFY(!presses);
    pointer.x=LEFT+24;
    CALL(tl_mouse)(t);
    VERIFY(focus==t && !t->cur_pos && !strcmp(lines[1],"Leaf"));
    pointer.x=LEFT+72; pointer.y=TOP+24;
    CALL(tl_mouse)(t);
    VERIFY(t->cur_pos==1 && pixels[24][5]==INK && pixels[8][5]==BG);
    buttons=0x01000000;
    CALL(tl_mouse)(t);
    VERIFY(presses==1);
    buttons=0;
    wheels=1;
    CALL(tl_mouse)(t);
    VERIFY(t->cur_pos==2);
    wheels=0xffff0000;
    CALL(tl_mouse)(t);
    VERIFY(t->cur_pos==1);

    CALL(tl_key)(t,13<<8);
    VERIFY(presses==2);
    CALL(tl_key)(t,80<<8); /* ASCII P */
    VERIFY(t->cur_pos==1);
    input_mode=KSYS_KEY_INPUT_MODE_SCANC;
    CALL(tl_key)(t,0xb1<<8); /* release byte, not ASCII Down */
    CALL(tl_key)(t,0xe0<<8);
    VERIFY(t->cur_pos==1);
    CALL(tl_key)(t,80<<8);
    VERIFY(t->cur_pos==2);
    CALL(tl_key)(t,0xd0<<8);
    VERIFY(t->cur_pos==2);
    CALL(tl_key)(t,72<<8);
    VERIFY(t->cur_pos==1);
    input_mode=KSYS_KEY_INPUT_MODE_ASCII;
    CALL(tl_key)(t,177<<8);
    VERIFY(t->cur_pos==2);
    CALL(tl_key)(t,72<<16);
    VERIFY(t->cur_pos==1);
    CALL(tl_node_lev_dec)(t);
    leaf=CALL(tl_node_poi_get_info)(t,1);
    VERIFY(leaf && !leaf->lev);
    CALL(tl_node_lev_inc)(t);
    CALL(tl_node_lev_inc)(t);
    VERIFY(leaf->lev==1);
    CALL(tl_node_delete)(t);
    VERIFY(!strcmp(CALL(tl_node_get_data)(t),"Other"));
    CALL(tl_info_undo)(t);
    VERIFY(t->tim_undo==1 && !strcmp(CALL(tl_node_get_data)(t),"Leaf"));
    CALL(tl_info_redo)(t);
    VERIFY(!t->tim_undo && !strcmp(CALL(tl_node_get_data)(t),"Other"));
    CALL(tl_node_move_up)(t);
    VERIFY(!t->cur_pos && !strcmp(CALL(tl_node_get_data)(t),"Other"));
    CALL(tl_node_move_down)(t);
    VERIFY(t->cur_pos==1 && !strcmp(CALL(tl_node_get_data)(t),"Other"));
    CALL(tl_info_undo)(t);
    CALL(tl_node_add)(t,0,"Replace");
    CALL(tl_info_redo)(t);
    VERIFY(t->ch_tim==4 && !t->tim_undo && !strcmp(CALL(tl_node_get_data)(t),"Replace"));
    CALL(tl_data_clear)(t);
    VERIFY(!t->data_info && !t->data_nodes && !focus && !invalid_draw);
    return 0;
}
