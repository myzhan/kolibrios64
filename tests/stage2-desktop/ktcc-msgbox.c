#include <clayer/msgbox.h>
#include <sys/ksys.h>
#include <stdio.h>
#include <assert.h>

static volatile int result;
static void first(void) { result=1; }
static void second(void) { result=2; }

int main(void)
{
    char too_long[2048];
    memset(too_long,'x',sizeof(too_long));
    too_long[2047]=0;
    assert(!kolibri_new_msgbox("a",too_long,1,"A",NULL));
    assert(!kolibri_new_msgbox("a","b",0,NULL));
    assert(!kolibri_new_msgbox("a","b",2,"A",NULL));
    assert(!kolibri_new_msgbox("a","b",0,"1","2","3","4","5","6","7","8","9",NULL));
    msgbox *box=kolibri_new_msgbox("Choose","First or second?",1,"First","Second",NULL);
    msgbox_callback actions[]={first,second,NULL};
    assert(box && kolibri_start_msgbox(box,actions)>0);
    assert(kolibri_start_msgbox(box,actions)<0);
    assert(kolibri_wait_msgbox(box)==2 && result==2);
    assert(kolibri_wait_msgbox(box)<0);
    memcpy(box->texts,"Reopen",6);
    assert(kolibri_start_msgbox(box,actions)>0);
    assert(kolibri_wait_msgbox(box)==0 && result==2);
    free(box);

    unsigned palette[]={0x112233,0x336699};
    unsigned char bits[]={0x40,0,0x80,0};
    _ksys_start_draw();
    _ksys_create_window(50,50,200,100,"Callback OK",0xdddddd,0x34);
    ksys_draw_bitmap_palette(bits,10,10,2,2,1,palette,1);
    ksys_draw_bitmap_palette(bits+2,14,10,2,2,1,palette,-3);
    _ksys_end_draw();
    while(_ksys_get_event()!=KSYS_EVENT_BUTTON) {}
    return 0;
}
