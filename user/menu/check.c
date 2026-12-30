// clang -O2 -fsanitize=address,undefined check.c -o /tmp/check-menu && /tmp/check-menu
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "menu.c"

static Menu m;
static unsigned char mask[MASK_SIZE];

// Every client pixel accepted by the OS shape must map to exactly one item.
// The native caption and all gaps between the cascading panels pass through.
static void check_shape(void) {
    make_shape(&m,mask,0);
    for (int i=0; i<TITLE*WIDTH/4; ++i) assert(!mask[i]);
    int row;
    for (unsigned y=0; y<HEIGHT; ++y)
        for (unsigned x=0; x<WIDTH; ++x)
            assert(mask[(y+TITLE)/2*(WIDTH/2)+x/2]==(hit(&m,x|(y<<16),&row)>=0));
}

static unsigned pixels[WIDTH*HEIGHT], icons[75*324];
static unsigned char font[256*16];
static char source[65537], buffer[65537];

static void read_data(const char *path, void *data, size_t size) {
    FILE *f=fopen(path,"rb");
    assert(f);
    size_t n=fread(data,1,size,f);
    assert(n>0 && (n==size || data==source) && fgetc(f)==EOF);
    fclose(f);
}

static int parse(const char *s) {
    return parse_menu(&m,strcpy(buffer,s));
}

int main(void) {
    read_data("menu.dat",source,65536);
    read_data("../../kernel/desktop/assets/classic-menu.bgrx",icons,sizeof icons);
    read_data("../charsets/fonts/cp866-8x16.raw",font,sizeof font);
    assert(taskbar_argument(&m,"000a002D0000001C001c0001"));
    assert(!anchor_menu(&m,32));
    assert(taskbar_argument(&m,"000a002d0000002300230000"));
    assert(anchor_menu(&m,0));
    assert(!taskbar_argument(&m,"000a002d0000002300230002"));
    assert(!taskbar_argument(&m,"000a002d0000002300230001.dat"));
    assert(!taskbar_argument(&m,"000a002d000000230023"));
    assert(!taskbar_argument(&m,"/menu.dat"));
    assert(!anchor_menu(&m,0));
    assert(original_path(&m,"2:/docs/x y") && same(installed(&m),"2:/docs/x y"));
    memset(buffer,'x',4091);
    buffer[4091]=0;
    assert(!resolve(&m,buffer));
    buffer[4090]=0;
    assert(original_path(&m,buffer) && strlen(installed(&m))==4095);
    assert(same(resolve(&m,"develop/pipet"),"/SYS/DEVELOP/PIPET"));
    assert(same(resolve(&m,"pipet"),"/PROGRAMS/pipet.BIN"));
    assert(parse(source)==16);
    for (int i=0; i<15; ++i) {
        Page *page=&m.pages[i];
        assert(page->count);
        m.path[0]=i;
        for (int j=0; j<page->count; ++j) {
            page->selected=j;
            draw_menu(&m,pixels,icons,font,0);
            assert(pixels[(VISIBLE-page->count+j)*BH*WIDTH+WIDTH+BW-2]==0xf7f1e9);
            Item *item=&m.rows[page->first+j];
            if (item->child<0) assert(navigate(&m,0x1c,0));
        }
    }
    assert(parse(source)==16);
    assert(same(navigate(&m,0x1c,0),"/PROGRAMS/WEBVIEW.BIN"));
    assert(same(arguments(&m),"/sys/welcome.htm"));
    navigate(&m,0x48,0);
    assert(same(navigate(&m,0x1c,0),"/PROGRAMS/end.BIN"));
    navigate(&m,0x50,0);
    navigate(&m,0x50,0);
    check_shape();
    assert(!navigate(&m,0x100,BH<<16));
    check_shape();
    const unsigned size=WIDTH|(HEIGHT<<16);
    assert(pointer_move(&m,BW,0,size,0,0)==0);     // above the submenu
    assert(pointer_move(&m,BW,0,size,1,0)==-1);    // click through the gap
    assert(pointer_move(&m,0,0,size,0,0)==0);      // cross the parent
    assert(pointer_move(&m,0,1,size,1,0)==-1);     // left of the root
    assert(pointer_move(&m,0,0,0,1,0)==-1);        // hidden client
    assert(pointer_move(&m,BW+(2*BH<<16),0,size,0,0)==1);
    assert(m.pages[1].selected==1);
    assert(pointer_move(&m,BW+(2*BH<<16),0,size/2,0,0)==0);
    assert(pointer_move(&m,BW+(BH<<16),0,size,0,0)==1);
    assert(same(navigate(&m,0x100,(BH<<16)+BW),"/PROGRAMS/tinyfrac.BIN"));
    assert(m.depth==1 && m.path[1]==1);
    navigate(&m,0x4b,0);
    assert(!m.depth && m.pages[0].selected==1);
    assert(parse("#0\r\n00 More |@99\r\n#99\r\n74 Test |/my app\r\n##")==1);
    navigate(&m,0x4d,0);
    assert(same(navigate(&m,0x1c,0),"/my app"));
    assert(parse("#0\n00 Resources |/sys/@reshare\n##")==1);
    assert(same(navigate(&m,0x1c,0),"/PROGRAMS/RESHARE.BIN"));
    assert(parse("#0\n00 KFM2 |File Managers/kfm2\n##")==1);
    assert(same(navigate(&m,0x1c,0),"/PROGRAMS/KFM2.BIN"));
    assert(parse("#0\n00 Files |File Managers/Eolite\n##")==1);
    assert(same(navigate(&m,0x1c,0),"/PROGRAMS/EOLITE.BIN"));
    assert(same(installed(&m),"/SYS/File Managers/Eolite"));
    assert(parse("#0\n00 Files |File Managers/kfar\n##")==1);
    assert(same(navigate(&m,0x1c,0),"/PROGRAMS/KFAR.BIN"));
    assert(parse("#0\n00 A |@1\n#1\n00 B |@2\n#2\n00 C |@3\n"
                 "#3\n00 D |@4\n#4\n00 E |run\n##")==1);
    for (int i=0; i<4; ++i) {
        assert(!navigate(&m,0x4d,0));
        check_shape();
    }
    assert(!at_root(&m) && m.depth==4);
    anchor_menu(&m,35);
    check_shape();
    assert(same(navigate(&m,0x100,3*BW),"/PROGRAMS/run.BIN"));
    anchor_menu(&m,0);
    set_width(&m,320);
    check_shape();
    assert(same(navigate(&m,0x100,(HEIGHT-1)<<16),"/PROGRAMS/run.BIN"));
    set_width(&m,WIDTH);
    assert(same(navigate(&m,0x100,(3*BW)+((HEIGHT-1)<<16)),"/PROGRAMS/run.BIN"));
    navigate(&m,1,0);
    assert(m.depth==3);
    navigate(&m,0x100,(HEIGHT-1)<<16);
    assert(m.depth==1);
    navigate(&m,1,0);
    assert(at_root(&m));
    assert(!parse("#0\n00 Bad |@1\n##"));
    assert(!parse("#0\n75 Bad |a\n##"));
    assert(!parse("#0\n00 Bad |a\n"));
    assert(!parse("#0\n00 Bad |a\n#0\n##"));
    assert(!parse("#0\n00 Bad |@100\n##"));
    assert(parse("#0\n00 Loop |@0\n##")==1);
    assert(!navigate(&m,0x4d,0) && m.error && !m.depth);
    assert(!navigate(&m,0x100,~0u));
    for (size_t n=0; n<strlen(source)-3; ++n) {
        memcpy(buffer,source,n);
        buffer[n]=0;
        assert(!parse_menu(&m,buffer));
    }
}
