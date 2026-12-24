#!/usr/bin/env python3
"""Exercise KFar's native panel, mask, sort, viewer and dialog code on a fixture."""
from pathlib import Path
import runpy
import subprocess
from tempfile import TemporaryDirectory

APP = Path(__file__).resolve().parents[2] / 'user/kfar'
HOST = r'''
#include <assert.h>
#include <stdio.h>
#include "app.c"
#include <string.h>
#undef paint
#undef on_key
#undef on_click
#undef read_icons
#undef update_media

static unsigned generation=42;
static unsigned long memory[8*1024*1024/8];
static unsigned extracted,arc_closed,zip_error;
int far_zip_open(const char *path,const char *output,unsigned long gen,ZipMember **table) {
    assert(!strcmp(path,"0:/test.ZIP") && !strcmp(output,"0:/") && gen==generation);
    static const char *names[]={"src/main.c","src/lib/test.c","src/","readme.txt","src2/file.c"};
    long addr=far_zip_space(5*sizeof(ZipMember));
    assert(addr>0 && (void*)(addr+5*sizeof(ZipMember))==frame);
    if (zip_error) return -1;
    *table=(ZipMember *)addr;
    memset(*table,0,5*sizeof(ZipMember));
    for (int i=0;i<5;i++) {
        ZipMember *m=*table+i;
        m->path_length=strlen(names[i]);
        strcpy(m->path,names[i]);
        m->directory=i==2;
    }
    return 5;
}
void far_zip_forget(void){}
int far_zip_check(unsigned i,const char *pw){assert(i==1);return strcmp(pw,"ok");}
void far_zip_close(void){arc_closed++;}
int far_zip_extract(unsigned i){assert(i<5);extracted|=1u<<i;return zip_error?-1:0;}
static unsigned char sample[EDIT_CAP],saved_as[EDIT_CAP],scratch[FT_CAP];
static unsigned length=5000,saved_size,writes;
static int fail_read,fail_write,fail_workspace;
static unsigned pos,listed,paints,closed,spawned;
static int mock_keys(const char *path,const char *section,Key cb) {
    assert(!strcmp(path,settings_path) && !strcmp(section,"Associations"));
    assert(cb(path,section,"other","bad"));
    assert(!cb(path,section,"INC"," /PROGRAMS/DEFAULT.BIN ; Broken, Missing, One, Two"));
    return 0;
}
static int mock_get(const char *path,const char *section,const char *key,char *out,unsigned n,const char *def) {
    assert(!strcmp(path,settings_path) && !strcmp(section,"Menu"));
    if (!strcmp(key,"Missing")) return -1;
    const char *value=!strcmp(key,"Broken")?"no comma":!strcmp(key,"One")?
        " &First , /PROGRAMS/ONE.BIN ": "S&econd && last,/PROGRAMS/TWO.BIN";
    copy_text(out,n,value);
    return 0;
}
long native_call(long n,long a,long b,long c,long d) {
    if (n==SYS_SYSTEM && a==57) {assert(b<=sizeof memory);return (long)memory;}
    if (n==SYS_SYSTEM && a==99) return 0;
    if (n==SYS_SYSTEM && (a==73 || a==74)) return 0;
    if (n==SYS_PROCESS && a==23) return -1;
    if (n==SYS_PROCESS && a==26) {
        assert(!strcmp((char*)c,"0:/b.inc"));
        if (!strcmp((char*)b,"/PROGRAMS/ONE.BIN")) spawned=1;
        else if (!strcmp((char*)b,"/PROGRAMS/TWO.BIN")) spawned=2;
        else {assert(!strcmp((char*)b,"/PROGRAMS/DEFAULT.BIN"));spawned=3;}
        return 100;
    }
    if (n==SYS_WAIT) return -1;
    if (n==SYS_OPEN) {
        if (!strcmp((char*)a,"0:/")) {listed=0;return 5;}
        if (!strcmp((char*)a,"0:/folder")) {listed=0;return 7;}
        assert(!strcmp((char*)a,"0:/b.inc") || !strcmp((char*)a,"0:/folder/deep.inc"));
        pos=0;return 6;
    }
    if (n==SYS_CLOSE) {closed+=a==6;return 0;}
    if (n==SYS_SYSTEM && a==105) {
        if (b==7) {
            if (listed++) return 0;
            Dirent child={.name="deep.inc",.size=length};
            memcpy((void*)c,&child,sizeof child);
            return sizeof child;
        }
        assert(b==5);
        if (listed++) return 0;
        Dirent list[]={
            {.name="b.inc",.size=length,.modified=3,.created=9,.create_fraction=4,.accessed=3},
            {.name="x.asm",.size=8,.modified=7,.created=9,.create_fraction=5,.accessed=1},
            {.name="folder",.attr=16},
            {.name="a.txt",.size=60,.modified=5,.created=2,.accessed=2}
        };
        assert(d>=sizeof list);
        memcpy((void*)c,list,sizeof list);
        return sizeof list;
    }
    if (n==7) {assert(a==6 && c==0);return pos=b;}
    if (n==SYS_READ) {
        assert(a==6 && pos<=length);
        if (fail_read) return -1;
        if (c>length-pos) c=length-pos;
        if (c>213) c=213;
        memcpy((void*)b,sample+pos,c);
        pos+=c;
        return c;
    }
    assert(0);return -1;
}

unsigned kfm_media(unsigned long *gen){*gen=generation;return 1;}
unsigned kfm_modifiers(void){return 0;}
unsigned long kfm_key_event(void){return 0;}
unsigned long nav_pointer(void){return 0;}
int kfm_scroll(unsigned *p){return 0;}
int kfm_hscroll(unsigned *p){return 0;}
long clock_ticks(void){return 42;}
long load_bounded(const char *p,void *b,long c) {
    assert(!strcmp(p,"0:/b.inc"));
    if (fail_read) return -1;
    if (length>c) return -10;
    memcpy(b,sample,length);
    return length;
}
long kfar_save(unsigned op,const char *p,const void *b,unsigned long n,unsigned long gen) {
    ++writes;
    if (fail_write || gen!=generation) return -1;
    assert(n<=EDIT_CAP);
    if (op==CREATE_FILE) {
        if (strcmp(p,"0:/copy.txt")) return FILE_EXISTS;
        memcpy(saved_as,b,n);saved_size=n;
    } else {
        assert(!op && !strcmp(p,"0:/b.inc"));
        memcpy(sample,b,n);length=n;
    }
    return 0;
}
long kfm_open(const char *p){assert(0);return -1;}
long kfm_mutate(unsigned n,const char *a,const char *b,unsigned long g){assert(0);return -1;}
static char clip[EDIT_CAP];
static unsigned clip_size,fail_clip;
long text_clip_read(void *p,unsigned long n){
    if (fail_clip || clip_size>n) return -1;
    memcpy(p,clip,clip_size);return clip_size;
}
long text_clip_push(const char *p,unsigned long n){
    if (fail_clip || n>sizeof clip) return -1;
    memcpy(clip,p,n);clip_size=n;return 0;
}
long ft_workspace(unsigned n){assert(n==FT_CAP);return fail_workspace?-1:(long)scratch;}
long ft_push(void *p,unsigned n){return -1;}
long ft_read(void *p,unsigned n,unsigned long *g){return -1;}
long ft_pop_at(unsigned long g){return -1;}
unsigned long ft_revision(void){return 0;}
long ft_stat(const char *p,unsigned long *i){
    if (dialog!=FIND_RESULTS || strcmp(p,"0:/b.inc")) return -1;
    i[0]=length;i[1]=0;return 0;
}
long ft_mutate(unsigned n,const char *a,const char *b,unsigned long g){return -1;}
long kfm_stream(unsigned n,const void *p,unsigned long z,unsigned long g){return -1;}
long kfm_move_stream(const char *p,unsigned long z,long fd,unsigned long g){return -1;}
const unsigned char *glyphs(void){static unsigned char font[4096];return font;}
const unsigned char *compact_unicode_glyph(unsigned c){return 0;}
const unsigned char *text_cjk_glyph(unsigned c){return 0;}
const unsigned char *kfm_icons(void){assert(0);return 0;}
const unsigned char *kfm_toolbar(void){assert(0);return 0;}
void kfm_text(int x,int y,unsigned ink,const char *s) {
    assert(x>=0 && x<WIDTH && y>=0 && y+16<=HEIGHT);
    assert(strlen(s)<PATH_LIMIT+1);
}
void present(int w,int h){assert(w==WIDTH && h==HEIGHT);paints++;}
static void key(unsigned k){assert(!far_key(k,0,0));}
static void type_char(unsigned ch){assert(!far_key(0x20,ch,0));}
static void check_quick(void) {
    Pane *p=panes;
    Item backup[4];
    memcpy(backup,p->items,sizeof backup);
    p->count=80;
    for (int i=0;i<80;i++) p->items[i]=(Item){.name="file"};
    assert(!far_key(2,0,CTRL) && panel_columns(p)==3 && panes[1].layout==2);
    assert(pane_track(p).limit==80-3*VISIBLE_ROWS);
    key(0x151);assert(p->selected==3*VISIBLE_ROWS);
    key(0x147);assert(!p->first);
    int stride=(PANE_WIDTH-TRACK-4)/3;
    assert(!far_click(((LIST_TOP+ROW_HEIGHT)<<16)+12+stride*2));
    assert(p->selected==2*VISIBLE_ROWS+1);
    assert(!far_key(3,0,CTRL) && panel_columns(p)==2 && p->first==2);
    key(0x14f);assert(p->selected==79 && p->first==80-2*VISIBLE_ROWS);
    assert(!far_key(4,0,CTRL) && p->selected==79 && p->first==80-VISIBLE_ROWS);
    p->items[79].modified=0x56e55555;
    far_paint();assert(!far_key(5,0,CTRL));far_paint();
    key(0x147);p->layout=0;
    p->items[0].name="Alpha";
    p->items[41].name="albatross";
    p->items[79].name="ALPINE";
    p->selected=5;
    assert(!far_key(0x1e,'a',ALT) && quick_active && p->selected==41);
    assert(p->first==41-VISIBLE_ROWS/2 && !strcmp(prompt,"a"));
    type_char('L');type_char('z');
    assert(!strcmp(prompt,"aL") && p->selected==41);
    type_char('p');assert(p->selected==79 && p->first==80-VISIBLE_ROWS);
    key(0x1d);assert(quick_active);
    assert(!far_key(0x1c,0,CTRL) && !p->selected && !p->first);
    assert(!far_key(0x11c,0,CTRL|SHIFT) && p->selected==79);
    key(0x0e);assert(!strcmp(prompt,"aL"));
    assert(!far_key(0x1c,0,CTRL|SHIFT) && p->selected==41);
    far_paint();key(1);assert(!quick_active && p->selected==41);
    p->items[7].name="Ёж中文";
    assert(!far_key(0x29,0x451,ALT));type_char(0x436);type_char(0x4e2d);
    assert(p->selected==7 && quick_chars==3 && !strcmp(prompt,"ёж中"));
    key(0x0e);assert(!strcmp(prompt,"ёж"));
    key(0x150);assert(!quick_active && p->selected==8);
    char name[74];memset(name,'g',73);name[73]=0;p->items[72].name=name;
    assert(!far_key(0x22,'g',ALT));
    for (int i=0;i<80;i++) type_char('g');
    assert(quick_chars==64 && strlen(prompt)==64 && p->selected==72);
    far_paint();
    key(0x0f);assert(!quick_active && active==1);
    assert(!far_key(0x2c,'z',ALT) && quick_active && !quick_chars);
    key(0x0e);type_char('x');assert(!strcmp(current()->name,"x.asm"));
    assert(!far_click((LIST_TOP<<16)+16) && !active && !quick_active);
    p->count=p->first=p->selected=0;
    assert(!far_key(0x1e,'a',ALT) && !quick_chars);key(1);
    p->count=4;
    memcpy(p->items,backup,sizeof backup);
}
static void check_view_find(void) {
    key(0x147);
    view.used=0;
    memcpy(sample,"ababa AB aba!a",14);
    memcpy(sample+4094," Ёж ",6);
    length=view.size=FIND_CHUNK+19;
    memcpy(sample+FIND_CHUNK+8," ЁЖ  Ёж",11);
    key(0x41);assert(vf.editing);far_paint();
    key(0x1c);assert(vf.editing && edit_error);
    type_char('a');type_char('b');type_char('a');key(0x1c);
    assert(vf.running && far_tick() && view.top==0 && view.end==3);
    far_paint();assert(frame[22*WIDTH+8]==BLUE_BG && frame[22*WIDTH+32]==0);
    assert(!far_key(0x41,0,SHIFT) && far_tick() && view.top==2);
    key(0x41);key(0x3d);key(0x11c);
    assert(far_tick() && vf.flags==FIND_WORD && view.top==9);
    key(0x41);type_char(0x451);type_char(0x436);key(0x1c);
    assert(!far_tick() && vf.running);key(1);
    assert(!vf.running && dialog==VIEW_FILE && view.top==9);
    key(0x41);key(0x3c);key(1);
    assert(vf.flags==FIND_WORD);
    key(0x41);key(0x3c);key(0x1c);
    assert(far_tick() && view.top==4095 && view.end==4099);
    key(0x3e);far_paint();
    assert(frame[22*WIDTH+8+8*18]==BLUE_BG && frame[22*WIDTH+8+8*66]==BLUE_BG);
    key(0x41);begin_edit("\xc1\x81",0);key(0x1c);
    assert(vf.editing && edit_error && !strcmp(vf.text,"ёж"));key(1);
    sample[4094]='x';view.used=0;key(0x147);view.top=10;
    assert(!far_key(0x41,0,SHIFT) && !far_tick() && vf.matched==1);
    assert(far_tick() && view.top==FIND_CHUNK+9);
    key(0x147);view.top=4099;
    assert(!far_key(0x41,0,SHIFT) && far_tick() && view.top==FIND_CHUNK+9);
    assert(!far_key(0x41,0,SHIFT) && far_tick() && view.end==length);
    assert(!far_key(0x41,0,SHIFT) && far_tick() && !view.end && !strcmp(status,"Text not found."));
    key(0x147);view.used=0;fail_read=1;
    assert(!far_key(0x41,0,SHIFT) && far_tick() && view.failed && !vf.running);
    assert(!strcmp(status,"File changed or read failed."));
    fail_read=0;
}
static void check_editor_find(void) {
    // The viewer left a whole-word, case-insensitive Russian query.
    const char initial[]="xЁж xёж!\r\nЁЖ\tёж";
    length=current()->bytes=sizeof initial-1;
    memcpy(sample,initial,length);
    key(0x3e);assert(dialog==EDIT_FILE);
    assert(!far_key(0x41,0,SHIFT) && vf.running);
    assert(far_tick() && ed.point==14 && ed.hit_end==18 && !ed.dirty);
    far_paint();
    assert(frame[38*WIDTH+16]==BLUE_BG && frame[38*WIDTH+24]==0);
    key(0x41);assert(vf.editing);key(0x3c);key(1);
    assert(vf.flags==(FIND_FOLD|FIND_WORD) && ed.point==14);
    assert(!far_key(0x41,0,SHIFT) && far_tick() && ed.point==19 && ed.hit_end==length);
    assert(!far_key(0x14f,0,CTRL) && !ed.hit_end);
    assert(!far_key(0x41,0,SHIFT) && far_tick() && status && !ed.dirty);
    assert(!far_key(0x147,0,CTRL));
    key(0x41);key(0x3c);key(0x1c);
    assert(far_tick() && ed.point==19 && vf.flags==FIND_WORD);
    key(0x14d);key(0x0e);type_char(0x4e2d);
    assert(ed.dirty && !ed.hit_end && ed.gap==22);
    assert(!far_key(0x147,0,CTRL));
    key(0x41);type_char(0x4e2d);type_char(0x436);key(0x1c);
    assert(far_tick() && ed.point==19 && ed.hit_end==ed.size && ed.gap==22);
    assert(!memcmp(ed.snapshot,initial,length));
    key(1);key(0x31);
    assert(dialog==BROWSE && !writes && !memcmp(sample,initial,length));
    length=current()->bytes=FIND_CHUNK+16;memset(sample,'x',length);
    key(0x3e);key(0x41);type_char('q');key(0x1c);
    assert(!far_tick() && vf.running);
    type_char('z');far_click((22<<16)+100);key(1);
    assert(!vf.running && !ed.point && !ed.dirty && dialog==EDIT_FILE);
    key(1);
}
static void check_editor(void) {
    fail_workspace=1;key(0x3e);assert(dialog==BROWSE && status);fail_workspace=0;
    check_editor_find();
    fail_read=1;key(0x3e);assert(dialog==BROWSE && status);fail_read=0;
    sample[0]=0;key(0x3e);assert(dialog==BROWSE && status);
    current()->bytes=EDIT_CAP+1;key(0x3e);assert(dialog==BROWSE && status);
    current()->bytes=length=EDIT_CAP;
    memset(sample,'x',length);
    key(0x3e);type_char('a');assert(ed.size==EDIT_CAP && !ed.dirty && status);key(1);
    const char initial[]="fi\r\nsecond\r\nthird line";
    length=sizeof initial-1;memcpy(sample,initial,length);
    key(0x3e);assert(dialog==EDIT_FILE && ed.size==length && !ed.dirty);
    far_paint();key(0x14f);assert(ed.point==2);
    key(0x150);assert(ed.point==6);
    key(0x148);assert(ed.point==2);
    key(0x14d);assert(ed.point==4);
    key(0x14b);assert(ed.point==2);
    type_char(0x4e2d);assert(ed.point==5);key(0x0e);assert(ed.point==2);
    type_char('r');type_char('s');type_char('t');key(0x1c);
    assert(ed.point==7 && ed.dirty);key(0x153);
    key(0x152);type_char('S');key(0x152);
    key(0x41);key(0x3d);key(0x3c);type_char('L');type_char('I');key(0x1c);
    assert(far_tick());
    assert(ed.point==21 && ed.mode==EDIT_NORMAL);
    assert(!far_key(0x41,0,SHIFT) && far_tick() && status);
    key(0x44);assert(dialog==EDIT_FILE && ed.mode==EDIT_CONFIRM);
    far_paint();key(1);assert(ed.dirty && ed.mode==EDIT_NORMAL);
    fail_write=1;
    assert(!far_key(0x44,0,SHIFT) && ed.dirty && dialog==EDIT_FILE);
    assert(writes==1 && !memcmp(initial,sample,length));
    fail_write=0;key(0x3c);assert(!ed.dirty && writes==2);
    const char after[]="first\r\nSecond\r\nthird line";
    assert(length==sizeof after-1 && !memcmp(sample,after,length));
    assert(!far_key(0x14f,0,CTRL));type_char(0x4e2d);
    assert(!far_key(0x44,0,SHIFT) && dialog==BROWSE);
    assert(writes==3 && !memcmp(sample+length-3,"中",3));
    key(0x3e);type_char('X');key(1);key(0x31);
    assert(dialog==BROWSE && writes==3 && sample[0]=='f');
    key(0x3e);type_char('!');sample[0]='Z';
    key(0x3c);assert(ed.dirty && writes==3 && status);
    ++generation;
    assert(far_media() && ed.mismatch && dialog==EDIT_FILE);
    key(1);key(0x15);assert(ed.dirty && writes==3 && dialog==EDIT_FILE);
    assert(!far_key(0x3c,0,SHIFT));far_paint();key(0x1c);
    assert(ed.mode==EDIT_SAVE_AS && ed.dirty);
    for (const char *s="0:/copy.txt";*s;s++) type_char(*s);
    key(0x1c);assert(saved_size==length+1 && !ed.dirty && saved_as[0]=='!');
    key(1);assert(dialog==BROWSE && sample[0]=='Z' && media_generation==generation);
    length=0;
    key(0x3e);type_char('a');key(0x0e);key(1);key(0x15);
    assert(dialog==BROWSE && !length);
}
static void check_view_encoding(void) {
    static const unsigned char pairs[][2]={{0xf0,0xa6},{0xa8,0xe6},{0xb3,0xd6}};
    char line[4100];
    current()->name="b.inc";current()->directory=0;
    length=current()->bytes=4099;
    memset(sample,' ',length);
    for (unsigned i=0;i<3;i++) {
        memcpy(sample+4095,pairs[i],2);
        key(0x3d);assert(view.encoding==NATIVE_UTF8);
        key(0x42);assert(view.encoding==WIN_1251);
        if (i==0) key(0x42);
        if (i==2) {
            assert(!far_key(0x42,0,SHIFT) && view.menu);far_paint();
            key(0x150);key(1);assert(!view.menu && view.encoding==WIN_1251);
            assert(!far_key(0x42,0,SHIFT));key(0x26);
        }
        assert(view.encoding==i && text_row(4095,line)==4099 && !strcmp(line,"Ёж  "));
        key(0x41);type_char(0x401);type_char(0x436);key(0x1c);
        assert(far_tick() && view.hit==4095 && view.end==4097);
        key(0x3e);far_paint();key(1);
    }
    for (unsigned be=0;be<2;be++) {
        static const unsigned short units[]={0xfeff,'A',13,10,0x401,0x436,32,0xd83d,0xde00,10,'B'};
        for (unsigned i=0;i<sizeof units/2;i++) {
            sample[2*i+be]=units[i];
            sample[2*i+1-be]=units[i]>>8;
        }
        length=current()->bytes=sizeof units;
        key(0x3d);assert(view.encoding==UNICODE_16 && view.big_endian==be);
        assert(text_row(0,line)==8 && !strcmp(line,"A"));
        assert(text_row(8,line)==20 && !strcmp(line,"Ёж 😀"));
        key(0x150);assert(view.top==8);key(0x148);assert(!view.top);
        if (!be) assert(!far_key(0x41,0,SHIFT));
        else {key(0x41);type_char(0x401);type_char(0x436);key(0x1c);}
        assert(far_tick() && view.hit==8 && view.end==12);
        key(0x41);type_char(0x1f600);key(0x1c);
        assert(far_tick() && view.hit==14 && view.end==18);
        key(0x3e);key(0x14d);key(0x3e);assert(view.top==14);
        assert(!far_key(0x42,0,SHIFT));far_click(((dialog_y()+124)<<16)+(dialog_x()+20));
        assert(!view.menu && view.encoding==NATIVE_UTF8);
        key(1);
    }
    length=current()->bytes=4099;
    memset(sample,0,length);
    memcpy(sample,"\xff\xfe",2);
    memcpy(sample+4094,"\x3d\xd8\0\xde!",5);
    key(0x3d);
    assert(text_row(4094,line)==4099 && !strcmp(line,"😀?"));
    assert(!far_key(0x41,0,SHIFT) && far_tick() && view.hit==4094 && view.end==4098);
    key(1);
}
static void check_archive(void) {
    unsigned *canvas=frame;
    long prefix=client_prefix;
    current()->name="test.ZIP";
    current()->directory=0;
    zip_error=1;
    key(0x1c);
    assert(dialog==BROWSE && arc_closed==1 && frame==canvas && client_prefix==prefix);
    zip_error=0;
    key(0x1c);assert(dialog==ZIP_BROWSER && arc.used==3 && arc.count==5);
    key(0x4e);assert(arc.mask_mode==SELECT_MASK);
    for (const char *s="SRC*,*.txt|src2";*s;s++) type_char(*s);
    far_paint();key(0x1c);
    assert(!arc.mask_mode && arc.rows[0].mark && !arc.rows[1].mark && arc.rows[2].mark);
    key(0x4a);key(1);assert(arc.rows[0].mark && !arc.mask_mode);
    key(0x4a);key(0x1c);assert(!arc.rows[0].mark && !arc.rows[2].mark);
    key(0x150);key(0x1c);assert(!strcmp(arc.path,"src2/"));
    key(0x0e);assert(!arc.prefix && arc.at==1);
    key(0x147);
    far_paint();
    assert(!far_key(0x1f,'S',ALT) && !arc.at && quick_active);
    assert(!far_key(0x1c,0,CTRL) && arc.at==1);
    type_char('r');type_char('c');type_char('/');assert(!strcmp(prompt,"Src"));
    assert(!far_key(0x1c,0,CTRL|SHIFT) && !arc.at);
    far_paint();
    key(0x1c);assert(!quick_active && !strcmp(arc.path,"src/") && arc.used==2);
    key(0x1c);assert(!strcmp(arc.path,"src/lib/") && arc.used==1);
    key(0x0e);key(0x0e);key(0x3f);assert(arc.confirm);
    far_paint();key(1);assert(!arc.confirm && !extracted);
    arc.table[1].flags=1;
    key(0x3f);assert(arc.locked);
    far_key(0x1e,0x4e2d,0);assert(arc.entered==3 && arc.chars==1);
    key(0x0e);assert(!arc.entered && !arc.chars);
    far_key(0x1e,'x',0);key(0x1c);assert(far_tick());
    assert(arc.confirm && arc.retry && !arc.secret[0] && !extracted);
    far_key(0x18,'o',0);far_key(0x25,'k',0);key(0x1c);assert(far_tick());
    assert(arc.checking && !extracted);key(1);assert(!arc.secret[0] && !arc.pending);
    arc.table[1].flags=0;
    key(0x152);key(0x150);key(0x152);key(0x3f);key(0x1c);
    assert(arc.pending);far_paint();
    for (int n=0;n<5;n++) assert(far_tick());
    assert(!arc.pending && arc.done==4 && extracted==15);
    key(0x147);key(0x3f);key(0x1c);assert(far_tick());key(1);
    assert(!arc.pending && arc.done==1);
    zip_error=1;
    key(0x3f);key(0x1c);
    assert(far_tick() && !arc.pending && status && !arc.done);
    zip_error=0;
    key(1);assert(dialog==BROWSE && frame==canvas && client_prefix==prefix);
    current()->name="test.ZIP"; current()->directory=0;
    key(0x1c);key(0x3f);key(0x1c);++generation;
    assert(far_tick() && dialog==BROWSE && arc_closed==3 && !arc.bytes);
}
static void check_edit_block(void) {
    const char *src="one 中文\r\ntwo";
    length=strlen(src);memcpy(sample,src,length);
    reload_at(panes,"b.inc",0);
    long prefix=client_prefix;
    key(0x3e);assert(!far_key(0x14d,0,CTRL) && ed.point==4);
    assert(!far_key(0x14d,0,SHIFT) && ed.point==7);
    assert(!far_key(0x14d,0,SHIFT) && ed.point==10);
    assert(!far_key(0x14d,0,SHIFT) && ed.point==12);
    assert(!far_key(0x2e,0,CTRL) && clip_size==8 && !memcmp(clip,"中文\r\n",8));
    fail_clip=1;
    assert(!far_key(0x2d,0,CTRL) && status && !ed.dirty && edit_selected());
    assert(!far_key(0x2f,0,CTRL) && status && !ed.dirty && edit_selected());
    fail_clip=0;key(0x58);type_char('0');key(0x58);type_char('1');
    assert(edit_selected() && edit_first()==4 && edit_last()==12);
    assert(!far_key(0x153,0,SHIFT) && ed.size==7 && ed.point==4 && !edit_selected());
    assert(!far_key(0x152,0,SHIFT) && ed.size==length && client_prefix==prefix);
    gap_at(ed.size);assert(!memcmp(ed.data,src,length));
    assert(!far_key(0x1e,0,CTRL));far_paint();
    memset(clip,'\n',sizeof clip);clip_size=sizeof clip;
    assert(!far_key(0x2f,0,CTRL) && status && edit_selected() && ed.size==length);
    memcpy(clip,"a\nb\rc\r\nd",8);clip_size=8;
    assert(!far_key(0x2f,0,CTRL) && !edit_selected() && ed.size==10);
    assert(!memcmp(ed.data,"a\r\nb\r\nc\r\nd",10));
    assert(!far_key(0x147,0,CTRL|SHIFT) && edit_first()==0 && edit_last()==10);
    key(0x0e);assert(!ed.size && !ed.point);
    key(1);key(0x31);
    assert(dialog==BROWSE && prefix==client_prefix);
}
static void check_actions(void) {
    reload_at(panes,"b.inc",0);
    long before=client_prefix;
    prefs.get=mock_get;prefs.keys=mock_keys;
    key(0x15d);assert(dialog==FILE_ACTIONS && actions->count==2);
    assert(!strcmp(actions->items[1].title,"Second & last"));
    far_paint();key(0x148);assert(actions->at==1);
    key(0x1c);assert(spawned==2 && !actions && client_prefix==before);
    key(0x15d);type_char('F');assert(spawned==1 && !actions);
    key(0x1c);assert(spawned==3);
    key(0x15d);far_click(((dialog_y()+50)<<16)+dialog_x()+20);
    assert(spawned==2 && !actions);
    key(0x15d);++generation;
    assert(far_tick() && !actions && dialog==BROWSE && client_prefix==before);
    prefs.get=0;prefs.keys=0;
}
static void check_screens(void) {
    length=5;memcpy(sample,"alpha",5);
    reload_at(panes,"b.inc",0);
    long prefix=client_prefix;
    key(0x3e);key(0x14d);type_char('!');
    assert(ed.dirty && ed.point==2);
    key(0x58);assert(menu_open);far_paint();key(1);
    assert(!menu_open && dialog==EDIT_FILE);
    key(0x58);type_char('0');assert(dialog==BROWSE && parked_count==1);
    memset(scratch,0xcc,sizeof scratch);
    key(0x3e);type_char('b');
    assert(screen_active()==2 && ed.dirty);
    key(0x58);type_char('1');
    assert(ed.point==2 && ed.size==6 && byte_at(1)=='!' && byte_at(2)=='l');
    assert(!memcmp(ed.snapshot,"alpha",5));
    assert(!far_key(0x0f,0,CTRL) && byte_at(0)=='b' && screen_active()==2);
    assert(!far_key(0x0f,0,CTRL) && dialog==BROWSE && parked_count==2);
    assert(!far_key(0x44,0,0) && ed.mode==EDIT_CONFIRM);
    key(0x31);assert(ed.mode==EDIT_CONFIRM && byte_at(0)=='b' && !parked_count);
    key(1);assert(dialog==EDIT_FILE && !closing_screens);
    key(0x58);type_char('0');assert(dialog==BROWSE && parked_count==1);
    key(0x3d);key(0x3e);assert(view.hex);
    key(0x58);type_char('0');
    assert(parked_count==2 && view.fd<0);
    key(0x58);key(0x14f);key(0x1c);
    assert(dialog==VIEW_FILE && view.hex && view.fd==6);
    key(0x58);type_char('0');
    ++generation;assert(far_tick() && parked_count==1);
    key(0x58);far_click(((dialog_y()+48)<<16)+dialog_x()+60);
    assert(dialog==EDIT_FILE && ed.mismatch && ed.dirty && byte_at(0)=='b');
    key(1);key(0x31);
    assert(dialog==BROWSE && !parked_count && !parked && client_prefix==prefix);
    reload_at(panes,"b.inc",0);
    for (unsigned i=1;i<=12;i++) {
        key(0x3d);view.left=i;
        key(0x58);type_char('0');
    }
    key(0x58);key(0x14f);far_paint();
    assert(menu_top==6 && menu_at==12);
    type_char('A');assert(screen_active()==10 && view.left==10);
    key(0x58);type_char('c');
    for (unsigned i=12;i;i--) {
        assert(screen_active()==i && view.left==i);
        key(1);
    }
    assert(dialog==BROWSE && !parked && client_prefix==prefix);
}
static void check_find_files(void) {
    length=40000;
    memset(sample,'x',length);
    memcpy(sample+32764," Needle!",8);
    assert(!far_key(0x41,0,ALT) && dialog==FIND_FILES);
    far_paint();
    for (const char *s="*.inc";*s;s++) type_char(*s);
    key(0x0f);
    for (const char *s="needle";*s;s++) type_char(*s);
    vf.draft=FIND_FOLD|FIND_WORD;
    key(0x1c);
    assert(scan.running && far_tick() && vf.running);
    assert(!far_tick() && vf.running);
    key(1);assert(!scan.running && scan.dir<0 && view.fd<0 && dialog==FIND_RESULTS);
    key(0x41);key(0x1c);
    for (int n=0;n<20 && scan.running;n++) far_tick();
    assert(!scan.running && !scan.partial && scan.count==2);
    assert(!strcmp(scan_result(1),"0:/folder/deep.inc"));
    key(0x58);type_char('0');assert(dialog==BROWSE);
    memset(scratch,0,sizeof scratch);
    key(0x58);type_char('1');assert(dialog==FIND_RESULTS);
    assert(!strcmp(scan_result(1),"0:/folder/deep.inc"));
    far_paint();key(0x150);key(0x1c);
    assert(dialog==BROWSE && !strcmp(current()->name,"deep.inc"));
    key(0x0e);
    assert(!far_key(0x41,0,ALT));key(0x1c);assert(far_tick() && vf.running);
    ++generation;
    assert(far_tick() && dialog==BROWSE && scan.dir<0 && view.fd<0 && !scan.running);
    assert(!far_key(0x41,0,ALT));key(0x0f);key(0x0e);key(0x1c);
    for (int n=0;n<20 && scan.running;n++) far_tick();
    assert(!vf.running && scan.count==2 && !scan.partial);
    key(0x3d);assert(dialog==VIEW_FILE);key(1);
    assert(dialog==FIND_RESULTS && scan.count==2);
    length=3;sample[0]=0x86;sample[1]=0x85;sample[2]=0x8a;
    key(0x41);key(0x0f);type_char(0x436);type_char(0x435);type_char(0x43a);
    key(0x42);assert(scan.legacy==1);key(0x1c);
    for (int n=0;n<20 && scan.running;n++) far_tick();
    assert(!scan.running && scan.count==2 && !scan.partial);
    key(1);assert(dialog==BROWSE);
}
int main(void) {
    memset(sample,'x',sizeof sample);
    memcpy(sample,"line1\r\nline2\n",13);
    memcpy(sample+200+97,"中文",6);
    sample[4095]='\r';sample[4096]='\n';
    kfar_main("");
    assert(paints==1 && panes[0].count==4 && panes[1].count==4);
    assert(!strcmp(current()->name,"folder"));
    check_quick();
    assert(match_mask("TEST.ASM","*.asm;*.inc|demo*,test[0-9].asm"));
    assert(!match_mask("test3.asm","*.asm;*.inc|demo*,test[0-9].asm"));
    assert(match_mask("测试.txt","??.txt") && match_mask("Ёж","ё?"));
    assert(!match_mask("file","*.*") && match_mask("file","*i**e"));
    assert(!match_mask("abc","[-]") && !match_mask("abc","*[a-"));
    key(0x4e);
    for (const char *s="*.asm,*.inc|x*";*s;s++) assert(!far_key(0x20,*s,0));
    far_paint();key(0x1c);
    assert(marked_count(panes)==1 && panes[0].items[2].marked);
    key(0x3f);assert(dialog==COPY_ITEMS);key(1);
    unsigned marked=panes->selected;
    key(0x150);
    assert(!far_key(0x3f,0,SHIFT) && dialog==COPY_HERE);
    type_char('z');key(0x1c);
    assert(dialog==PROGRESS && copy_here && batch.count==1 && batch.rows[0]==panes->selected);
    assert(!strcmp(batch.target_name,"z"));key(1);
    assert(dialog==BROWSE && marked_count(panes)==1);
    panes->selected=marked;
    key(0x3f);key(0x1c);assert(dialog==PROGRESS && !copy_here);key(1);
    key(0x4a);key(0x1c);assert(!marked_count(panes));
    key(0x37);assert(marked_count(panes)==4);key(0x37);
    key(0x150);key(0x150);
    assert(!strcmp(current()->name,"b.inc"));
    assert(!far_key(0x40,0,CTRL) && panes[0].selected==1);
    assert(!far_key(0x40,0,CTRL) && panes[0].selected==3);
    assert(!far_key(0x3f,0,CTRL) && panes[0].selected==3);
    assert(!far_key(0x3e,0,CTRL) && panes[0].selected==2);
    assert(!far_key(0x42,0,CTRL) && panes[0].selected==2);
    assert(!strcmp(panes[0].items[1].name,"x.asm"));
    assert(!far_key(0x43,0,CTRL) && panes[0].selected==1);
    assert(!far_key(0x43,0,CTRL) && panes[0].selected==3);
    assert(!far_key(0x41,0,CTRL) && panes[0].selected==0);
    assert(!strcmp(current()->name,"b.inc"));
    key(0x3d);assert(dialog==VIEW_FILE && view.fd==6);
    char row[4100];
    assert(text_row(200,row)==297 && strlen(row)==97);
    assert(text_row(297,row)>303 && !strncmp(row,"中文",6));
    far_paint();key(0x150);assert(view.top==7);
    key(0x148);assert(!view.top);
    assert(read_at(4095)==13 && read_at(4096)==10);
    key(0x3e);key(0x151);assert(view.top==view_rows()*16);
    key(0x14f);assert(view.top==length-view_rows()*16);
    key(0x3e);check_view_find();
    far_paint();key(0x44);assert(closed==1 && dialog==BROWSE);
    check_editor();
    check_view_encoding();
    check_archive();
    check_find_files();
    check_edit_block();
    check_screens();
    check_actions();
    key(0x0f);assert(active==1 && current()->directory);
    key(0x41);assert(dialog==NEW_FOLDER);far_paint();key(1);
    assert(!far_click((LIST_TOP<<16)+16) && !active);
    assert(far_key(0x44,0,0));
    puts("PASS: KFar association menu, panel modes, UTF-8 selection, CRLF paste, F12 screens and dirty exit protection, dual panels, incremental and recursive search, CP866, sorting, masks, copy/mkdir dialogs, text/hex viewer and F7 incremental reads, F8 Cyrillic and UTF-16, F4 editor gap and whole-word search, save recovery and ZIP panels");
}
'''

with TemporaryDirectory() as tmp:
    path = Path(tmp)
    (path / 'app.c').write_text(runpy.run_path(str(APP / 'generate.py'))['source']())
    (path / 'check.c').write_text(HOST)
    subprocess.run(['cc', '-O2', '-I'+str(APP), '-I'+str(APP.parent / 'kfm'),
                    'check.c', '-o', 'check'], cwd=path, check=True)
    subprocess.run([path / 'check'], check=True)
