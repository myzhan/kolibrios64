// KFar 0.65 from programs/fs/kfar/kfar.asm. Console palette, panel
// attributes, sort modes, selection masks and function bar follow KFar.
enum { BLUE_BG=0x000080, CYAN_BG=0x008080, CYAN=0x00ffff, YELLOW=0xffff00,
       SELECT_MASK=PROGRESS+1, UNSELECT_MASK, VIEW_FILE, EDIT_FILE, ZIP_BROWSER, FIND_FILES, FIND_RESULTS, FILE_ACTIONS };
#include "mask.h"
static void paint_field_at(char *line,int y) {
    unsigned c=caret_column(),left,selection=selection_columns(&left);
    kfm_box(dialog_x()+16,dialog_y()+y-2,540,20,BACK);
    if (selection) kfm_box(dialog_x()+20+8*left,dialog_y()+y-2,selection*8,20,SELECTED);
    clipped(line,prompt+view_start,NAME_CELLS);
    dialog_text(20,y,TEXT,line);
    if (!selection) kfm_box(dialog_x()+20+8*c,dialog_y()+y,1,16,TITLE);
}
static void paint_far_field(char *line) {paint_field_at(line,48);}
#include "viewer.h"
#include "settings.h"
#include "editor.h"
#include "file-search.h"

static const char *const keybar[4][10]={
    {"Help","","View","Edit","Copy","Move","MkDir","Del","New","Quit"},
    {"","","","","Copy as","Rename","","","",""},
    {"","","Name","Ext","Time","Size","Disk","Birth","Access",""},
    {"Left","Right","","","","","Find","","",""}
};
static const char *const far_help[]={
    "Alt+letter finds by prefix. Ctrl+Enter next, add Shift for previous.",
    "Alt+F1/F2 volume   Alt+F7 find   Alt+F9 maximize   Ctrl+R refresh",
    "Ctrl+F3..F7 sorts by name, extension, time, size or disk order.",
    "LCtrl+1..4 layout   RCtrl+0..9 folders   Ctrl+F8/F9 dates",
    "Insert marks one item. F2 saves in editor. Shift+F10 saves and exits.",
    "Keypad + or - selects by mask, * inverts. Try *.asm,*.inc|a*",
    "F3 view   F4 edit   Shift+F5 copy here   Shift+F6 rename",
    "F7 mkdir   F8 delete   F9 new file   F10 quit   F12 screens"
};

static int panel_name_cols(const Pane *p) {
    int cells=(PANE_WIDTH-TRACK-16)/8;
    if (panel_columns(p)>1) return cells/panel_columns(p);
    return cells-(p->layout==4?7:p->layout==3?22:20);
}
static void panel(unsigned side) {
    Pane *p=panes+side;
    int x=4+side*(WIDTH/2),w=PANE_WIDTH,right=x+w-TRACK;
    int cells=(w-TRACK-16)/8, name_cols=panel_name_cols(p);
    int columns=panel_columns(p),stride=(w-TRACK-4)/columns;
    int date_x=x+8+8*(name_cols+(p->layout==3?7:9));
    static char line[PATH_LIMIT+1],num[32];
    kfm_box(x,8,w,1,CYAN); kfm_box(x,8,1,HEIGHT-52,CYAN);
    kfm_box(x+w-1,8,1,HEIGHT-52,CYAN); kfm_box(x,HEIGHT-44,w,1,CYAN);
    char mode[]="n";
    mode[0]="nNxXmMsSuUcCaA"[p->sort];
    kfm_text(x+8,18,YELLOW,mode);
    kfm_text(x+32,18,YELLOW,"Name");
    unsigned order=p->sort&~1u;
    for (int c=1;c<columns;c++) {
        kfm_box(x+3+c*stride,18,1,LIST_HEIGHT+18,CYAN);
        kfm_text(x+8+c*stride,18,YELLOW,"Name");
    }
    if (columns==1) kfm_text(x+8+8*name_cols,18,YELLOW,"Size");
    if (p->layout==3) kfm_text(date_x+72,18,YELLOW,"Time");
    if (p->layout==0 || p->layout==3)
        kfm_text(date_x,18,YELLOW,order==CREATED_ORDER?"Created":order==ACCESS_ORDER?"Accessed":"Modified");
    clipped(line,p->path,cells-3);
    kfm_box(x+22,1,w-44,16,side==active?CYAN_BG:BLUE_BG);
    kfm_text(x+26,1,side==active?0:CYAN,line);
    for (unsigned row=0;row<panel_capacity(p) && row+p->first<p->count;row++) {
        unsigned i=p->first+row;
        const Item *item=&p->items[i];
        int left=x+stride*(row/VISIBLE_ROWS);
        int y=LIST_TOP+(row%VISIBLE_ROWS)*ROW_HEIGHT,focus=side==active && p->selected==i;
        unsigned ink=item->marked ? YELLOW : focus ? 0 : item->directory ? PAPER : CYAN;
        if (focus) kfm_box(left+4,y,stride-1,16,CYAN_BG);
        clipped(line,item->name,name_cols-1);
        kfm_text(left+8,y,ink,line);
        if (item->parent || columns>1) continue;
        if (!item->directory) compact_size(num,item->bytes);
        kfm_text(x+8+8*name_cols,y,ink,item->directory?"<DIR>":num);
        if (p->layout==4) continue;
        unsigned stamp=order==CREATED_ORDER?item->created:
            order==ACCESS_ORDER?(unsigned)item->accessed<<16:item->modified;
        if (stamp>>16) {
            date_string(num,stamp);
            if (p->layout==3) {num[6]=num[8];num[7]=num[9];num[8]=0;}
            kfm_text(date_x,y,ink,num);
            if (p->layout==3 && order!=ACCESS_ORDER) {
                unsigned h=(stamp>>11)&31,m=(stamp>>5)&63;
                char time[6]={'0'+h/10,'0'+h%10,':','0'+m/10,'0'+m%10,0};
                kfm_text(date_x+72,y,ink,time);
            }
        }
    }
    FileScroll track=pane_track(p);
    if (track.limit) {
        kfm_box(right,LIST_TOP,TRACK-2,LIST_HEIGHT,CYAN_BG);
        kfm_box(right,LIST_TOP+track.offset,TRACK-2,track.length,CYAN);
    }
    unsigned marked=marked_count(p);
    char *at=ft_number(line,marked);
    at=ft_number(ft_append(at," selected / "),p->count);
    ft_append(at,p->truncated?" (partial)":p->failed?" (read failed)":" items");
    kfm_box(x+18,HEIGHT-52,w-36,16,BLUE_BG);
    kfm_text(x+22,HEIGHT-52,marked?YELLOW:CYAN,line);
}

static void paint_mask(char *line,unsigned mode) {
    kfm_box(dialog_x(),dialog_y(),DIALOG_W,DIALOG_H,PANEL);
    dialog_text(16,16,TITLE,mode==SELECT_MASK?"Select by mask":"Deselect by mask");
    paint_far_field(line);
    dialog_text(16,90,MUTED,"Example: *.asm,*.inc|template.asm;test[0-9].inc");
    dialog_text(16,130,MUTED,edit_error?edit_error:"Enter confirms. Esc cancels.");
}
static void edit_mask(unsigned raw,unsigned ch,unsigned mods) {
    if ((mods&CTRL) && name_shortcut(raw)) return;
    if ((mods&SHIFT) && move_editor(raw,1)) return;
    edit_name(raw,ch);
}
#include "archive.h"
#include "quick-find.h"
#include "find-files.h"
static void close_actions(void);
#include "screens.h"
#include "actions.h"

static int far_tick(void) {
    int dirty=dialog==ZIP_BROWSER?zip_tick():far_media();
    if (dirty) {
        if (scan.running) scan_stop();
        close_actions();
        menu_open=0;
        if (dialog==BROWSE) {screen_number=0;screen_media();}
        quick_active=0;
        vf.running=0;
        if (dialog!=EDIT_FILE) vf.editing=0;
    }
    if (dialog==FIND_RESULTS && scan.running) return scan_tick();
    if (vf.running) return file_search_tick();
    return dirty;
}
static void far_paint(void) {
    if (dialog==ZIP_BROWSER) {paint_archive();quick_paint();draw_grip();present(WIDTH,HEIGHT);return;}
    if (dialog==FIND_RESULTS) paint_results();
    else if (dialog==EDIT_FILE) paint_editor();
    else if (dialog==VIEW_FILE) paint_view();
    else {
        if (view.fd>=0) { // media changed while the viewer was active
            OS(SYS_CLOSE,view.fd,0,0,0);
            view.fd=-1;
        }
        kfm_box(0,0,WIDTH,HEIGHT,BLUE_BG);
        panel(0);panel(1);
        kfm_box(0,HEIGHT-35,WIDTH,35,0);
        static char line[PATH_LIMIT+1];
        const Item *item=current();
        clipped(line,status?status:item?item->name:panes[active].path,(WIDTH-16)/8);
        kfm_text(8,HEIGHT-35,status?YELLOW:CYAN,line);
        for (int i=0;i<10;i++) {
            int x=i*WIDTH/10;
            decimal(line,i+1);
            small(x+2,FOOTER_Y+6,2,PAPER,line);
            kfm_box(x+16,FOOTER_Y+2,(i+1)*WIDTH/10-x-17,17,CYAN_BG);
            small(x+20,FOOTER_Y+6,7,0,keybar[modifier_row][i]);
        }
        if (dialog==HELP) {
            kfm_box(dialog_x(),dialog_y(),DIALOG_W,DIALOG_H,PANEL);
            for (unsigned i=0;i<sizeof far_help/sizeof *far_help;i++)
                dialog_text(14,16+i*21,TEXT,far_help[i]);
        } else if (dialog==SELECT_MASK || dialog==UNSELECT_MASK) {
            paint_mask(line,dialog);
        } else if (dialog==FILE_ACTIONS) paint_actions();
        else if (dialog==FIND_FILES) paint_query();
        else paint_dialog();
        quick_paint();
    }
    if (vf.editing) paint_file_find();
    if (menu_open) paint_screens();
    draw_grip();
    present(WIDTH,HEIGHT);
}
static void apply_mask(Pane *p,const char *mask,int mark) {
    for (unsigned i=0;i<p->count;i++) {
        Item *item=p->items+i;
        if (!item->parent && match_mask(item->name,mask)) item->marked=mark;
    }
}
static int panel_key(unsigned raw,unsigned ch,unsigned mods) {
    if (dialog==FILE_ACTIONS) {action_key(raw,ch);return 0;}
    if (quick_key(raw,ch,mods)) return 0;
    Pane *p=panes+active;
    if (dialog==FIND_FILES || dialog==FIND_RESULTS) {scan_key(raw,ch,mods);return 0;}
    if (dialog==ZIP_BROWSER) {zip_key(raw,mods,ch);return 0;}
    if (dialog==VIEW_FILE && view.menu) {charset_key(raw);return 0;}
    if ((dialog==VIEW_FILE || (dialog==EDIT_FILE && ed.mode==EDIT_NORMAL)) &&
        (vf.editing || vf.running || raw==0x41)) {
        file_search_key(raw,ch,mods);
        return 0;
    }
    if (dialog==EDIT_FILE) {editor_key(raw,ch,mods);return 0;}
    if (dialog==VIEW_FILE) {view_key(raw,mods);return 0;}
    if (dialog==SELECT_MASK || dialog==UNSELECT_MASK) {
        if (raw==1) dialog=BROWSE;
        else if (raw==0x1c || raw==0x11c) {
            apply_mask(p,prompt,dialog==SELECT_MASK);
            dialog=BROWSE;
        } else edit_mask(raw,ch,mods);
        return 0;
    }
    if (dialog!=BROWSE) return on_key(raw,ch,mods);
    status=0;
    if ((raw==0x1c || raw==0x11c) && !(mods&(ALT|CTRL|SHIFT)) && current() &&
        !current()->directory && !compare_text(extension(current()->name),"zip")) zip_open_selected();
    else if (raw==0x15d || ((mods&SHIFT) && raw==0x44)) {
        if (!associated_action(1)) status="No menu for this file.";
    }
    else if ((raw==0x1c || raw==0x11c) && !(mods&(ALT|CTRL|SHIFT)) && associated_action(0)) return 0;
    else if ((mods&ALT) && raw==0x41) scan_query();
    else if ((mods&RIGHT_CTRL) && raw>=2 && raw<=11) folder_shortcut(raw==11?0:raw-1);
    else if ((mods&CTRL) && raw>=2 && raw<=5) {
        p->layout=raw-1;
        unsigned limit=pane_track(p).limit;
        if (p->first>limit) p->first=limit;
        move_selection(p,0);
    }
    else if ((mods&CTRL) && raw>=0x3d && raw<=0x43) sort_pane(p,next_order(p->sort,raw));
    else if (!(mods&(CTRL|SHIFT|ALT)) && raw==0x44) return 1;
    else if (!(mods&(CTRL|SHIFT|ALT)) && raw==0x3d) open_view();
    else if (!(mods&(CTRL|SHIFT|ALT)) && raw==0x3e) open_editor();
    else if (raw==0x4e || raw==0x4a) {
        begin_edit("*",0);
        dialog=raw==0x4e?SELECT_MASK:UNSELECT_MASK;
    } else if (raw==0x37 || raw==0x137) mark_items(p,2);
    else if (raw==0x14b || raw==0x14d) move_selection(p,raw==0x14b?-VISIBLE_ROWS:VISIBLE_ROWS);
    else if (raw!=0x58) return on_key(raw,ch,mods);
    return 0;
}
static int far_key(unsigned raw,unsigned ch,unsigned mods) {
    if (screen_key(raw,ch,mods)) return 0;
    if (raw==0x43 && (mods&ALT)) {
        if (OS(SYS_SYSTEM,99,17,0,0)<0) status="Cannot change window size.";
        return 0;
    }
    unsigned old=screen_active(),origin=dialog;
    unsigned long generation=media_generation;
    int quit=panel_key(raw,ch,mods);
    if (closing_screens && dialog==EDIT_FILE && ed.mode!=EDIT_CONFIRM) closing_screens=0;
    if (generation!=media_generation && !arc.bytes) screen_media();
    if (old && !screen_file()) {
        screen_number=0;
        if (closing_screens) {closing_screens=0;return screen_close_request();}
        if (dialog==BROWSE && origin!=FIND_RESULTS && old>1 && old-1<=parked_count && generation==media_generation)
            screen_resume(old-1);
    }
    return quit && screen_close_request();
}
static int far_click(int packed) {
    if (menu_open) {screen_click(packed);return 0;}
    if (dialog==FILE_ACTIONS) {action_click(packed);return 0;}
    quick_active=0;
    if (dialog==FIND_FILES || dialog==FIND_RESULTS) {
        scan_click(packed);
        if (!screen_file()) screen_number=0;
        return 0;
    }
    if (dialog==ZIP_BROWSER) {zip_click(packed);return 0;}
    if (vf.editing || vf.running) return 0;
    if (dialog==VIEW_FILE && view.menu) {charset_click(packed);return 0;}
    if (dialog==EDIT_FILE) {editor_click(packed);return 0;}
    if (dialog==VIEW_FILE || dialog==SELECT_MASK || dialog==UNSELECT_MASK) return 0;
    if (dialog!=BROWSE) return on_click(packed);
    int x=packed&65535,y=(unsigned)packed>>16;
    if (x>=WIDTH || y>=HEIGHT) return 0;
    if (y>=FOOTER_Y) {
        unsigned i=((x+1)*10-1)/WIDTH;
        return *keybar[modifier_row][i]?far_key(0x3b+i,0,kfm_modifiers()):0;
    }
    unsigned side=x>=WIDTH/2;
    if (y<18) {choose_disk(side);return 0;}
    if (y<LIST_TOP) {
        active=side;
        int col=(x-side*(WIDTH/2)-12)/8;
        Pane *p=panes+side;
        int name_cols=panel_name_cols(p);
        return far_key(panel_columns(p)>1 || col<name_cols?0x3d:
                       p->layout==4 || col<name_cols+(p->layout==3?7:9)?0x40:0x3f,0,CTRL);
    }
    if (y>=LIST_TOP+LIST_HEIGHT) return 0;
    active=side;
    Pane *p=panes+side;
    if (x-side*(WIDTH/2)>=4+PANE_WIDTH-TRACK) {
        FileScroll track=pane_track(p);
        if (!track.limit) return 0;
        int offset=y-LIST_TOP-track.offset;
        if (offset<0 || offset>=track.length)
            scroll_to(p,(int)p->first+(offset<0?-panel_capacity(p):panel_capacity(p)));
        else {scroll_pane=side;scroll_grab=offset;}
        last_click=0;
        return 0;
    }
    int offset=x-side*(WIDTH/2)-4;
    if (offset<0) return 0;
    unsigned column=offset/((PANE_WIDTH-TRACK-4)/panel_columns(p));
    if (column>=panel_columns(p)) return 0;
    unsigned row=p->first+column*VISIBLE_ROWS+(y-LIST_TOP)/ROW_HEIGHT;
    if (row>=p->count) return 0;
    p->selected=row;
    long tick=clock_ticks();
    if (last_click && tick-last_click<=35 && clicked_pane==active && clicked_row==row) {
        last_click=0;
        return far_key(0x1c,0,0);
    } else {clicked_pane=side;clicked_row=row;last_click=tick;}
    return 0;
}
