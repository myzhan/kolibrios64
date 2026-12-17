// Run the actual Files input and paint callbacks without a guest disk.
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../../user/files/files.c"

static char clipboard[PATH_BYTES+1], visible_text[PATH_BYTES];
static unsigned frame_pixels[640*320], pushes;
static int reject;

long text_clip_push(const char *s,unsigned long bytes) {
    if (reject) return -1;
    assert(bytes<sizeof clipboard);
    memcpy(clipboard,s,bytes);
    clipboard[bytes]=0;
    ++pushes;
    return 0;
}

long text_clip_read(void *dest,unsigned long cap) {
    unsigned n=strlen(clipboard);
    if (reject || n>cap) return -1;
    memcpy(dest,clipboard,n);
    return n;
}

void draw_text(int x,int y,unsigned color,const char *value) {
    assert(x==12 && (y==68 || y==298));
    if (y==68) {
        assert(color==0xe9edf2 && strlen(value)<sizeof visible_text);
        strcpy(visible_text,value);
    }
}

int main(void) {
    assert(od_edit_begin("0:/folder/中文.txt",0)==10 && caret!=anchor);
    od_paint_edit(frame_pixels,0);
    assert(!strcmp(visible_text,"中文.txt") && frame_pixels[68*640+12]==0x304b65);
    assert(od_edit_key(0x2e,3,1)==10 && pushes==1);
    od_edit_click((72u<<16)|28);
    assert(caret==3 && caret==anchor);
    od_paint_edit(frame_pixels,0);
    assert(frame_pixels[68*640+28]==0xade8f4);
    assert(od_edit_key(0x2d,'x',0)==11 && !strcmp(prompt,"中x文.txt"));
    assert(od_edit_key(0x153,0,0)==8 && !strcmp(prompt,"中x.txt"));
    assert(od_edit_key(0x147,0,0)==8);
    assert(od_edit_key(0x14d,0,0)==8 && od_edit_key(0xe,8,0)==5);
    assert(!strcmp(prompt,"x.txt"));
    assert(od_edit_begin(NULL,0)==0 && od_edit_key(0x2f,22,1)==10);
    assert(!strcmp(prompt,"中文.txt"));
    reject=1;
    assert(od_edit_key(0x2d,24,1)==10 && edit_error && !strcmp(prompt,"中文.txt"));
    reject=0;
    assert(od_edit_key(0x2d,24,1)==0 && !*prompt);
    strcpy(clipboard,"/tmp1/资料/file name.txt");
    assert(od_edit_key(0x2f,22,1)==strlen(clipboard) && !strcmp(clipboard,prompt));
    assert(!od_edit_begin(NULL,1));
    assert(!od_edit_key(0x2f,22,1) && edit_error && !*prompt);
    for (const char *s="bad/name"; *s; ++s) od_edit_key(0,*s,0);
    assert(!strcmp(prompt,"bad/name")); // save_name_valid must see the slash
    od_edit_key(0x1e,1,1);
    assert(od_edit_key(0x1e,0x444,0)==2 && !strcmp(prompt,"ф"));
    assert(od_edit_key(0x10,0x1f30d,0)==6 && !strcmp(prompt,"ф🌍"));
    strcpy(clipboard,"a\nb");
    assert(od_edit_key(0x2f,22,1)==6 && edit_error);
    memset(clipboard,'z',PATH_BYTES-1);
    clipboard[PATH_BYTES-1]=0;
    od_edit_key(0x1e,1,1);
    assert(od_edit_key(0x2f,22,1)==PATH_BYTES-1);
    assert(od_edit_key(0x1e,0x444,0)==PATH_BYTES-1 && edit_error);
    od_paint_edit(frame_pixels,1);
    assert(strlen(visible_text)==NAME_CELLS && !edit_error);
    od_edit_begin("0:/文档/图纸.txt",0);
    od_edit_key(0x147,0,0);
    od_edit_key(0x14d,0,2);
    od_edit_key(0x14d,0,2);
    unsigned left;
    assert(selection_columns(&left)==4 && left==0);
    assert(od_edit_key(0x2e,3,1)==10 && !strcmp(clipboard,"图纸"));
    assert(od_edit_key(0x1e,'a',0)==5 && !strcmp(prompt,"a.txt"));
    od_edit_key(0x14b,0,2);
    assert(od_edit_key(0x2f,22,1)==10 && !strcmp(prompt,"图纸.txt"));
    od_edit_key(0x14b,0,2);
    assert(selection_columns(&left)==2 && left==2);
    assert(od_edit_key(0x2d,24,1)==7 && !strcmp(clipboard,"纸") && !strcmp(prompt,"图.txt"));
    od_edit_key(0x14f,0,2);
    assert(od_edit_key(0x0e,8,0)==3 && !strcmp(prompt,"图"));
    puts("PASS Files UTF-8 caret, selection, save-name restrictions, clipboard and path limits");
}
