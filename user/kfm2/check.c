#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include "backend.h"
#include <string.h>

static unsigned icons[75*18*18],big[131*32*32],saved[2];
static unsigned char devices[16*18*17*3],font_data[256*9];
static char tool[96],argument[4096];
static Pane pair[2];
static long tick;
static unsigned probes,scan_closes;
static int streaming;
static unsigned long storage[FT_CAP/8],revision;
static int fail_spawn,fail_push,child_busy,loaded,dark;

long native_call(long n,long a,long b,long c,long d) {
    if (n==SYS_SYSTEM && a==120 && dark) {
        const unsigned theme[10]={[3]=0x243648,[4]=0xffffff,[5]=0x14181c,[9]=0x445566};
        assert(c==sizeof theme);
        memcpy((void *)b,theme,sizeof theme);
        return sizeof theme;
    }
    if (n==SYS_PROCESS && a==26) {
        copy_text(tool,sizeof tool,(char *)b);
        copy_text(argument,sizeof argument,(char *)c);
        return fail_spawn?-1:1;
    }
    if (n==SYS_PROCESS && a==5) return child_busy?-12:0;
    if (n==SYS_MUTATE && a==0) {
        assert(!strcmp((char *)b,config_path) && d==sizeof saved);
        memcpy(saved,(void *)c,d);
        return 0;
    }
    if (n==SYS_OPEN) {
        probes |= a==(long)panes[0].path ? 1 : 2;
        if (streaming && a==(long)panes[1].path) return 7;
        ++loaded;return -3;
    }
    if (n==SYS_SYSTEM && a==105 && streaming) {
        assert(b==7);
        Dirent *e=(Dirent *)c;
        for (int i=0;i<READ_BATCH;i++) {
            *e=(Dirent){.size=streaming};
            snprintf(e->name,sizeof e->name,"file%03d",streaming++);
            e++;
        }
        return sizeof read_buffer;
    }
    if (n==SYS_CLOSE && streaming) {assert(a==7);scan_closes++;}
    return 0;
}
long load_bounded(const char *name,void *dest,long capacity) {
    if (strcmp(name,config_path)) return -3;
    assert(capacity>=sizeof saved);
    memcpy(dest,saved,sizeof saved); return sizeof saved;
}
const unsigned char *kfm2_devices(void){return devices;}
const unsigned *kfm2_icons(void){return icons;}
const unsigned *kfm2_large_icons(void){return big;}
const unsigned char *glyphs(void){return font_data;}
const unsigned char *text_cjk_glyph(unsigned n){return 0;}
const unsigned char *compact_unicode_glyph(unsigned n){return 0;}
long clock_ticks(void){return tick+=100;}
static unsigned launches;
long kfm_open(const char *path){launches++;return 0;}
void kfm_text(int x,int y,unsigned c,const char *s){assert(x>=0 && y>=0 && x<WIDTH && y<HEIGHT);}
long text_clip_push(const char *p,unsigned long n){return n;}
long text_clip_read(void *p,unsigned long n){return -1;}
long kfm_mutate(unsigned a,const char *b,const char *c,unsigned long d){abort();}
long kfm_stream(unsigned a,const void *b,unsigned long c,unsigned long d){abort();}
long kfm_move_stream(const char *a,unsigned long b,long c,unsigned long d){abort();}
long ft_workspace(unsigned n){assert(n==FT_CAP);return (long)storage;}
long ft_push(void *a,unsigned n) {
    assert(a==storage && n==ft_used);
    if (fail_push) return -1;
    ++revision;return 0;
}
long ft_read(void *a,unsigned b,unsigned long *c){return -1;}
unsigned long ft_revision(void){return revision;}
long ft_pop_at(unsigned long n){assert(n==revision);++revision;return 0;}
static int original_tools;
long ft_stat(const char *p,unsigned long *n){
    if (!strcmp(p,"/SYS/SEARCH") || !strcmp(p,"/SYS/FILE MANAGERS/KFM2") ||
        !strcmp(p,"/SYS/FILE MANAGERS/EOLITE"))
        return original_tools?0:-3;
    return -1;
}
long ft_mutate(unsigned a,const char *b,const char *c,unsigned long d){abort();}
unsigned long kfm_key_event(void){return 0;}
unsigned kfm_media(unsigned long *a){*a=0;return 1;}
static unsigned mouse_mods;
unsigned kfm_modifiers(void){return mouse_mods;}
unsigned long nav_pointer(void){return 0;}
int kfm_scroll(unsigned *p){return 0;}
int kfm_hscroll(unsigned *p){return 0;}
void present(int x,int y){}
static void asset(const char *name,void *dst,unsigned bytes) {
    FILE *f=fopen(name,"rb");
    assert(f && fread(dst,1,bytes,f)==bytes && fgetc(f)==EOF);
    fclose(f);
}
static void confirm(unsigned raw) {
    key_kfm2(raw,0,0);assert(dialog!=BROWSE);
    key_kfm2(0x1c,0,0);assert(dialog==BROWSE);
}
static void check_dual_worker(void) {
    active=1;
    strcpy(panes[0].path,"0:/target dir");
    Pane *p=panes+1;
    strcpy(p->path,"1:/origin");
    p->first=0;p->count=3;p->selected=1;
    p->items[1]=(Item){.name="A.txt",.marked=1};
    p->items[2]=(Item){.name="B.txt",.marked=1};
    key_kfm2(0x3f,0,0);key_kfm2(1,0,0);assert(!worker_pid && !revision);
    fail_push=1;confirm(0x3f);assert(status && !worker_pid && !revision);fail_push=0;
    fail_spawn=1;confirm(0x40);assert(status && !worker_pid && marked_count(p)==2);fail_spawn=0;
    assert(revision==2);
    confirm(0x3f);
    assert(worker_pid && transfer->count==2 && transfer->op==FT_COPY);
    assert(!strcmp(transfer->directory,"1:/origin") && !strcmp(argument,"-v0@3 0:/target dir"));
    assert(!strcmp(tool,"/PROGRAMS/EOLITE.BIN"));
    child_busy=1;assert(!check_worker());child_busy=0;
    confirm(0x40);assert(revision==3 && status && marked_count(p)==2);
    worker_pid=0;confirm(0x40);
    assert(transfer->op==FT_MOVE && !marked_count(p) && !strcmp(argument,"-v1@4 0:/target dir"));
    worker_pid=0;confirm(0x3f);
    assert(worker_pid && transfer->count==1 && !strcmp(argument,"-v0@5 0:/target dir"));
    worker_pid=0;
    ft_seen=revision-1;
    launch_worker(PASTE_ITEMS);assert(!worker_pid && status);
    ft_seen=revision;launch_worker(PASTE_ITEMS);
    assert(worker_pid && !strcmp(argument,"-v0@5 1:/origin"));worker_pid=0;
    key_kfm2(0x3f,0,0);assert(dialog==COPY_AS);key_kfm2(1,0,0);
    assert(dialog==BROWSE && !worker_pid && revision==5);
    key_kfm2(0x3f,0,0);begin_edit("../escape",1);key_kfm2(0x1c,0,0);
    assert(dialog==BROWSE && !worker_pid && revision==5);
    key_kfm2(0x3f,0,0);begin_edit("自定义 name.txt",1);key_kfm2(0x1c,0,0);
    assert(dialog==BROWSE && worker_pid && transfer->op==FT_COPY_AS);
    assert(!strcmp(argument,"-v0@6 0:/target dir"));
    assert(!strcmp(ft_entry(transfer->first)->name,"A.txt"));
    assert(!strcmp((char*)transfer+ft_used-sizeof("自定义 name.txt"),"自定义 name.txt"));
    worker_pid=0;
    key_kfm2(0x40,0,0);begin_edit("dest file.txt",1);key_kfm2(0x1c,0,0);
    assert(worker_pid && transfer->op==FT_MOVE_AS && !strcmp(argument,"-v1@7 0:/target dir"));
    worker_pid=0;
    confirm(0x42);assert(worker_pid && transfer->op==FT_DELETE && !strcmp(argument,"-d@8 1:/origin/A.txt"));
    loaded=0;assert(check_worker() && !worker_pid && loaded==2);
}
int main(void) {
    // These wrapper modes delegate before allocating the two-pane canvas.
    cmm_entry("\\s /Work Space");
    assert(!strcmp(tool,"/PROGRAMS/SEARCH.BIN") && !strcmp(argument,"--root /Work Space"));
    original_tools=1;
    cmm_entry("\\s");
    assert(!strcmp(tool,"/SYS/SEARCH") && !strcmp(argument,"/sys"));
    cmm_entry("-v1 0:/Move Here");
    assert(!strcmp(tool,"/SYS/FILE MANAGERS/EOLITE") && !strcmp(argument,"-v1 0:/Move Here"));
    cmm_entry("-d /path/Remove Me");
    assert(!strcmp(tool,"/SYS/FILE MANAGERS/EOLITE") && !strcmp(argument,"-d /path/Remove Me"));
    original_tools=0;
    asset("dev.raw",devices,sizeof devices);
    asset("../../kernel/desktop/assets/classic-menu.bgrx",icons,sizeof icons);
    asset("../../kernel/desktop/assets/classic-font.raw",font_data,sizeof font_data);
    asset("../../kernel/desktop/assets/dock-icons.bgra",big,sizeof big);
    assert(types[icon_id("MOVIE.MP4")].small==11);
    assert(types[icon_id("code.asm")].small==27);
    assert(types[icon_id("archive.ZIP")].small==9);
    assert(!icon_id("unknown"));
    assert(PHYSICAL_VOLUMES==6);
    panes=pair;
    for (int i=0;i<2;i++) {
        Pane *p=panes+i;
        strcpy(p->path,"0:/A/B/C");
        p->volume=i?5:0; p->root_length=3; p->count=33;
        p->items[0]=(Item){.name="..",.directory=1,.parent=1};
        p->items[1]=(Item){.name="Folder",.directory=1};
        for (int j=2;j<33;j++) p->items[j]=(Item){.name="data.txt",.bytes=j,.icon=icon_id("data.txt")};
        p->items[2].name="alpha.txt";
    }
    for (int w=704;w<=801;w+=97) {
        client_width=w; client_height=w==704?320:445;
        frame=calloc(WIDTH*HEIGHT,sizeof *frame);
        assert(frame);
        for (int flags=0;flags<8;flags++) {
            apply_settings(flags);
            draw_kfm2();
            assert(function_x(COMMANDS)==WIDTH);
            for (int j=0;j<COMMANDS;j++) {
                int x=function_x(j)+1;
                const unsigned *row=frame+(HEIGHT-17)*WIDTH+x;
                assert(row[2]==0x6060ff && row[j==9?20:14]==0x00aa00);
            }
            dark=1;
            draw_kfm2();
            assert(frame[(HEIGHT-17)*WIDTH+3]==0x243648);
            dark=0;
        }
        free(frame);
    }
    frame=calloc(WIDTH*HEIGHT,sizeof *frame);
    load_settings(); assert(settings==STRIPES && ROW_HEIGHT==20);
    panes[0].items[1].marked=panes[1].items[1].marked=1;
    context_press(((LIST_TOP+2*ROW_HEIGHT+3)<<16)|(WIDTH/2+12));
    assert(active==1 && panes[1].selected==2 && dialog==FILE_MENU && command_count==9);
    assert(marked_count(panes)==1 && !marked_count(panes+1));
    draw_popup();
    dual_key(0x14f,0,0);assert(command_row==8);
    dual_key(1,0,0);
    dual_key(0x44,0,SHIFT);
    dual_key(0x150,0,0);
    dual_key(0x1c,0,0);
    assert(!strcmp(argument,"~0:/A/B/C/alpha.txt") && dialog==BROWSE);
    assert(!idle_refresh(1) && !idle_refresh(0) && !probes);
    assert(!idle_refresh(0) && probes==3);
    context_press(((LIST_TOP+4)<<16)|10);
    assert(!active && command_count==1 && first_command==PASTE_ROW);
    dual_click(0);
    assert(dialog==BROWSE && !marked_count(panes));
    panes[1].selected=0;
    assert(!idle_refresh(0) && !idle_refresh(0) && probes==3);
    click_kfm2((LIST_TOP<<16)+5);
    assert(dialog==BROWSE && !panes[0].selected);
    click_kfm2(((LIST_TOP+2*ROW_HEIGHT)<<16)+5);
    assert(panes[0].selected==2);
    key_kfm2(0x21,0,CTRL);
    assert(!strcmp(tool,"/PROGRAMS/SEARCH.BIN") && !strcmp(argument,"--root 0:/A/B/C"));
    original_tools=1;
    key_kfm2(0x21,0,CTRL);
    assert(!strcmp(tool,"/SYS/SEARCH") && !strcmp(argument,"0:/A/B/C"));
    key_kfm2(0x31,0,CTRL);
    assert(!strcmp(tool,"/SYS/FILE MANAGERS/KFM2") && !strcmp(argument,"0:/A/B/C"));
    panes[0].selected=1;
    key_kfm2(0x1c,0,CTRL);
    assert(!strcmp(tool,"/SYS/FILE MANAGERS/KFM2") && !strcmp(argument,"0:/A/B/C/Folder"));
    panes[0].selected=2;
    original_tools=0;
    mouse_mods=CTRL;
    click_kfm2(((LIST_TOP+6*ROW_HEIGHT)<<16)+5);
    assert(marked_count(panes)==2 && current()->marked && panes->items[2].marked && !last_click);
    click_kfm2(((LIST_TOP+6*ROW_HEIGHT)<<16)+5);
    assert(marked_count(panes)==1 && !current()->marked && !launches);
    mouse_mods=SHIFT;
    click_kfm2(((LIST_TOP+3*ROW_HEIGHT)<<16)+5+WIDTH/2);
    assert(active==1 && marked_count(panes+1)==2 && !panes[1].items[0].marked);
    assert(panes[1].items[1].marked && panes[1].items[2].marked && !current()->marked);
    key_kfm2(0x1c,0,SHIFT);assert(launches==1);
    key_kfm2(0x147,0,SHIFT);assert(!marked_count(panes+1));
    key_kfm2(0x151,0,SHIFT);assert(marked_count(panes+1)==VISIBLE_ROWS-1);
    key_kfm2(0x149,0,SHIFT);assert(!marked_count(panes+1));
    key_kfm2(0x14f,0,SHIFT);assert(marked_count(panes+1)==31 && !current()->marked);
    key_kfm2(0x147,0,SHIFT);assert(!marked_count(panes+1) && marked_count(panes)==1);
    mouse_mods=0;
    click_kfm2(((LIST_TOP+2*ROW_HEIGHT)<<16)+5);
    assert(!active && panes[0].selected==2);
    key_kfm2(0x16,0,CTRL);
    key_kfm2(0x1c,0,CTRL);
    assert(!strcmp(tool,"/PROGRAMS/FILES.BIN") && !strcmp(argument,"~0:/A/B/C/alpha.txt"));
    current()->name="Photo 2.JpG";
    key_kfm2(0x17,0,ALT);
    assert(!strcmp(tool,"/PROGRAMS/EXIF.BIN") && !strcmp(argument,"0:/A/B/C/Photo 2.JpG"));
    current()->name="alpha.txt";
    key_kfm2(0x22,0,CTRL);
    assert(!strcmp(tool,"/PROGRAMS/TERM.BIN") && !strcmp(argument,"cd \"0:/A/B/C\""));
    key_kfm2(0x3d,0,0);
    assert(!strcmp(tool,"/PROGRAMS/HEED.BIN") && !strcmp(argument,"0:/A/B/C/alpha.txt"));
    click_kfm2(((HEIGHT-10)<<16)+function_x(3)+1);
    assert(!strcmp(tool,"/PROGRAMS/CEDIT.BIN"));
    key_kfm2(0x39,0,0);
    assert(current()->marked && panes[0].selected==2);
    key_kfm2(0x16,0,CTRL); assert(!current()->marked);
    key_kfm2(0x3d,0,CTRL); assert(panes[0].sort==BY_SIZE);
    key_kfm2(0x3d,0,CTRL); assert(panes[0].sort==(BY_SIZE|4));
    assert(panes[0].items[0].parent && panes[0].items[1].directory);
    assert(panes[0].items[2].bytes==32 && !strcmp(current()->name,"alpha.txt"));
    key_kfm2(0x0f,0,0); assert(active==1);
    click_kfm2((SELECTY<<16)+WIDTH/2+DDW+12);
    assert(dialog==ANCESTORS && parents==3 && ends[0]==6 && ends[2]==3);
    draw_popup(); key_kfm2(1,0,0);
    key_kfm2(0x44,0,0); draw_popup(); assert(dialog==OPTIONS);
    key_kfm2(0x39,0,0); key_kfm2(0x1c,0,0);
    assert(dialog==BROWSE && saved[1]==(BIG|STRIPES));
    load_settings(); assert(ROW_HEIGHT==34);
    draw_kfm2();
    volume_mask=63;
    open_initial_directory(&panes[0],"5:/Folder");
    assert(panes[0].volume==5 && panes[0].root_length==3);
    key_kfm2(4,0,CTRL);
    assert(panes[1].volume==2 && !strcmp(panes[1].path,"2:/"));
    check_dual_worker();
    // A long scan shares the UI loop. A key cancels it without losing
    // the active selection or retaining a handle across navigation.
    static char names[160][16];
    Pane *many=panes+1;
    many->failed=0;many->sort=BY_NAME;many->count=160;many->selected=41;
    for (int i=0;i<160;i++) {
        snprintf(names[i],sizeof names[i],"file%03d",i+1);
        many->items[i]=(Item){.name=names[i],.bytes=i+1};
    }
    streaming=1;dialog=BROWSE;worker_pid=0;scroll_pane=-1;
    tick+=150;
    assert(!idle_refresh(0) && idle_pending() && !scan_closes);
    assert(!idle_refresh(1) && !idle_pending() && scan_closes==1 && many->selected==41);
    puts("PASS KFM2 dual-panel selection, background transfers, clipboard revision, custom name and worker errors");
    free(frame);
    return 0;
}
