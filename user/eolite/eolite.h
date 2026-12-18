// Eolite by Leency, Veliant, Punk_Joker, PavelYakov & KolibriOS Team
// 2008-2026. GNU GPL. Toolbar, waves and device actions from eolite/imgs.
// Single-panel mode from Eolite 5.34 (Eolite.c, include/gui.h,
// include/left_panel.h and include/menu.h). The volume, list and transfer
// services are shared with the native dual-panel KFM2 entry.
#include "palettes.h"
enum { SIDEBAR=192, DEVICE_Y=76, DEVICE_H=18, SB_X=17, SB_W=160,
       ADDRESS=110, BURGER, FILE_MENU, ABOUT, HISTORY=48, MENU_W=196 };
extern const unsigned char *eolite_assets(void);
static const int toolbar_x[]={9,46,85,134,167,203};
static const unsigned actions[]={9,7,10};
static const char *const action_names[]={"New file","New folder","Settings"};
static const char *const action_keys[]={"F9","F7","F10"};
static const char *const burger[]={"New window       Ctrl+N","Open console here Ctrl+G",
    "Search           Ctrl+F","Settings            F10","About"};
static const char *const files[]={"Open              Enter","Open with...   Ctrl+Ent",
    "Copy path        Ctrl+P","Copy             Ctrl+C","Cut              Ctrl+X",
    "Paste            Ctrl+V","Rename               F2","Delete              Del","Properties           F1",
    "EXIF metadata     Alt+I"};
enum { EXIF_ROW=sizeof files/sizeof *files-1 };
static unsigned menu_row,menu_rows;
static int menu_left,menu_top,paste_only;
static char devices_path[VOLUME_LIMIT+2][24];
static unsigned device_count,device_first;
static int device_rows,actions_y;
typedef struct {
    char path[PATH_LIMIT],name[sizeof(((Dirent*)0)->name)];
    unsigned index;
} Visit;
static Visit visits[HISTORY];
static unsigned slot,visit_count,visit_base;
static unsigned long history_generation;

static int stat_path(const char *path) {
    unsigned long info[8];
    if (ft_stat(path,info)) return -1;
    return (info[1]&DIRECTORY)!=0;
}
#include "options.h"
#include "worker.h"
static void build_devices(void) {
    unsigned n=0;
    if (stat_path("/sys")==1) copy_text(devices_path[n++],24,"/sys");
    if (stat_path("/kolibrios")==1) copy_text(devices_path[n++],24,"/kolibrios");
    for (unsigned i=0;i<IMAGE_FIRST+32;i++)
        if (volume_mask & (1ul<<i)) volume_path(devices_path[n++],i);
    device_count=n;
    device_first=0;
}
static void eolite_open(const char *path) {
    open_initial_directory(panes,path);
    // Plain paths and aliases such as /sys may be on a different volume
    // from the last drive button. Keep KFM's mapping for /tmpN and /vdN.
    if (panes->root_length==1) {
        long vol=OS(SYS_VOLUMES,VOLUMES_PATH,panes->path,0,0);
        if (vol>=0 && vol<PHYSICAL_VOLUMES) panes->volume=(unsigned)vol;
    }
}
static void open_argument(const char *arg) {
    build_devices();
    int properties=arg[0]=='-' && arg[1]=='p' && arg[2]==' ';
    if (properties) arg+=3;
    if (!*arg) {
        if (stat_path(default_path)==1) eolite_open(default_path);
        else if (device_count) eolite_open(devices_path[0]);
        return;
    }
    unsigned n=ft_length(arg,PATH_LIMIT);
    if (n==PATH_LIMIT || !(*arg=='/' || (n>=3 && arg[1]==':' && arg[2]=='/'))) {
        status="Enter an absolute file or folder path.";
        return;
    }
    int dir=stat_path(arg);
    if (dir<0) {status="Path not found.";return;}
    if (dir && !properties) eolite_open(arg);
    else {
        // Eolite accepts a filename as an argument and highlights it.
        static char path[PATH_LIMIT];
        copy_text(path,sizeof path,arg);
        while (n>1 && path[n-1]=='/') path[--n]=0;
        unsigned at=n;
        while (at && path[at-1]!='/') --at;
        if (!at || at==n) {status="Choose a file or folder.";return;}
        copy_text(dest_path,sizeof dest_path,path+at);
        path[at]=0;
        eolite_open(path);
        for (unsigned i=0;i<panes->count;i++) if (!compare_text(panes->items[i].name,dest_path)) {
            move_selection(panes,i);
            if (properties) show_file_info();
            return;
        }
        status="Item not found.";
    }
}
static Visit *visit(unsigned i) {return visits+(visit_base+i)%HISTORY;}
static void remember(void) {
    if (history_generation!=media_generation) {
        if (visit_count) build_devices();
        history_generation=media_generation;
        visit_base=visit_count=slot=0;
    }
    if (panes->failed || !panes->path[0]) return;
    if (!visit_count || compare_text(panes->path,visit(slot)->path)) {
        if (visit_count && slot+1==HISTORY) visit_base=(visit_base+1)%HISTORY;
        else if (visit_count) slot++;
        visit_count=slot+1;
        copy_text(visit(slot)->path,PATH_LIMIT,panes->path);
    }
    Visit *v=visit(slot);
    v->index=panes->selected;
    copy_text(v->name,sizeof v->name,current()?current()->name:"");
}
static void history_go(int forward) {
    if (!visit_count || (forward ? slot+1>=visit_count : !slot)) return;
    unsigned to=forward?slot+1:slot-1;
    Visit *v=visit(to);
    if (stat_path(v->path)!=1) {status="Folder no longer available.";return;}
    slot=to;
    eolite_open(v->path);
    unsigned index=v->index;
    for (unsigned i=0;i<panes->count;i++)
        if (!compare_text(v->name,panes->items[i].name)) {index=i;break;}
    move_selection(panes,index);
}
#include "navigation.h"
static void open_device(unsigned i) {
    if (i>=device_count) return;
    status=0;
    eolite_open(devices_path[i]);
    if (i<device_first) device_first=i;
    if (device_rows && i>=device_first+device_rows) device_first=i-device_rows+1;
}
static void begin_path(void) {
    begin_edit(panes->path,0);
    dialog=ADDRESS;
}
static void begin_menu(int type,int x,int y,int blank) {
    // menu.h EventShowListMenu: no file commands for an empty list.
    paste_only=type==FILE_MENU && (blank || !current() || current()->parent);
    menu_rows=type==BURGER?sizeof burger/sizeof *burger:paste_only?1:EXIF_ROW+jpeg_selected();
    menu_row=0;
    menu_left=x+MENU_W>WIDTH?WIDTH-MENU_W:x;
    menu_top=y+20*(int)menu_rows>HEIGHT?HEIGHT-20*(int)menu_rows:y;
    dialog=type;
}
static void menu_command(void) {
    unsigned mode=dialog;
    dialog=BROWSE;
    if (mode==BURGER) {
        static const unsigned keys[]={0x31,0x22,0x21};
        if (menu_row<3) key_kfm2(keys[menu_row],0,CTRL);
        else if (menu_row==3) function_key(10);
        else dialog=ABOUT;
    } else if (paste_only) begin_paste();
    else if (menu_row==EXIF_ROW) {
        show_exif();
    } else {
        static const unsigned keys[]={0x1c,0x1c,0x19,0x2e,0x2d,0x2f,0x3c,0x153,0x3b};
        key_kfm2(keys[menu_row],0,menu_row>=1 && menu_row<=5?CTRL:0);
    }
}
static int eolite_key(unsigned raw,unsigned ch,unsigned mods) {
    if (dialog==FILE_INFO) {property_key(raw);return 0;}
    if (dialog==OPTIONS) {option_key(raw,ch,mods);return 0;}
    if (dialog==ABOUT) {dialog=BROWSE;return 0;}
    if (dialog==ADDRESS) {
        if (raw==1) dialog=BROWSE;
        else if ((raw&127)==0x1c) {
            dialog=BROWSE;status=0;
            if (prompt[0]) open_argument(prompt);
        } else if ((mods&CTRL) && name_shortcut(raw)) return 0;
        else if ((mods&SHIFT) && move_editor(raw,1)) return 0;
        else edit_name(raw,ch);
        return 0;
    }
    if (dialog==BURGER || dialog==FILE_MENU) {
        if (raw==1) dialog=BROWSE;
        else if ((raw&127)==0x1c) menu_command();
        else if ((raw&127)==0x48) menu_row=(menu_row+menu_rows-1)%menu_rows;
        else if ((raw&127)==0x50) menu_row=(menu_row+1)%menu_rows;
        return 0;
    }
    if (dialog!=BROWSE) return key_kfm2(raw,ch,mods);
    status=0;
    if (raw==0x0f) return 0; // Tab toggles panels only in KFM2.
    if ((mods&CTRL) && raw>=2 && raw<=11) open_device(raw-2);
    else if ((mods&CTRL) && raw==0x26) begin_path();
    else if ((mods&ALT) && (raw==0x14b || raw==0x14d)) history_go(raw==0x14d);
    else if ((mods&ALT) && (raw==0x3b || raw==0x3c)) choose_disk(0);
    else if (raw==0x15d) begin_menu(FILE_MENU,SIDEBAR+14,LIST_TOP+(panes->selected-panes->first)*ROW_HEIGHT,0);
    else return key_kfm2(raw,ch,mods);
    return 0;
}
static int field_edge(int i) {
    int right=WIDTH-2-TRACK;
    return i==0?SIDEBAR:i==1?right-141:i==2?right-68:right;
}
static void eolite_context(int xy) {
    int x=xy&65535,y=(unsigned)xy>>16;
    last_click=0;
    if (x<SIDEBAR || x>=field_edge(3) || y<LIST_TOP || y>=LIST_TOP+LIST_HEIGHT) return;
    unsigned row=panes->first+(y-LIST_TOP)/ROW_HEIGHT;
    if (row<panes->count) {
        panes->selected=row;
        // A menu on a selected item operates on the selection. A menu on
        // another item must never delete or move the old selection.
        if (!current()->marked) mark_items(panes,0);
    }
    begin_menu(FILE_MENU,x,y,row>=panes->count);
}
static int eolite_click(int xy) {
    int x=xy&65535,y=(unsigned)xy>>16;
    if (x>=WIDTH || y>=HEIGHT) return 0;
    if (dialog==FILE_INFO) {property_click(x,y);return 0;}
    if (dialog==OPTIONS) {option_click(x,y);return 0;}
    if (dialog==ABOUT) {dialog=BROWSE;return 0;}
    if (dialog==ADDRESS) {
        if (x>=dialog_x()+16 && x<dialog_x()+526 && y>=dialog_y()+44 && y<dialog_y()+66)
            place_caret((x-dialog_x()-20>0?x-dialog_x()-20:0)/8);
        else dialog=BROWSE;
        return 0;
    }
    if (dialog==BURGER || dialog==FILE_MENU) {
        if (x>=menu_left && x<menu_left+MENU_W && y>=menu_top && y<menu_top+20*(int)menu_rows) {
            menu_row=(y-menu_top)/20;
            menu_command();
        } else dialog=BROWSE;
        return 0;
    }
    if (dialog!=BROWSE) return click_kfm2(xy);
    if (x>=SIDEBAR && y>=LIST_TOP && y<LIST_TOP+LIST_HEIGHT) return on_click(xy);
    last_click=0;
    status=0;
    if (y>=5 && y<34) {
        for (int i=0;i<6;i++) if (x>=toolbar_x[i] && x<toolbar_x[i]+31) {
            if (i<2) history_go(i);
            else if (i==2) go_parent(panes);
            else if (i==3 || i==4) status=copy_file_list(panes,i==3?FT_MOVE:FT_COPY);
            else begin_paste();
            return 0;
        }
        if (x>=WIDTH-26) begin_menu(BURGER,WIDTH-MENU_W,34,0);
        else if (x>=WIDTH-50 && x<WIDTH-32) begin_parents();
        else if (x>=246 && x<WIDTH-50) begin_path();
    } else if (x>=SIDEBAR && y>=40 && y<LIST_TOP) {
        for (unsigned i=0;i<3;i++) if (x>=field_edge(i) && x<field_edge(i+1)) sort_column(panes,i);
    } else if (x>=SB_X && x<SB_X+SB_W) {
        if (y>=DEVICE_Y && y<DEVICE_Y+device_rows*DEVICE_H) open_device(device_first+(y-DEVICE_Y)/DEVICE_H);
        else if (y>=actions_y && y<actions_y+DEVICE_H*3) function_key(actions[(y-actions_y)/DEVICE_H]);
        else if (y>=56 && y<74) {
            if (device_count>(unsigned)device_rows) {
                device_first+=device_rows;
                if (device_first>=device_count) device_first=0;
            } else choose_disk(0);
        }
    }
    return 0;
}

static void side_heading(int y,const char *name) {
    box_button(SB_X,y,SB_W,18,0);
    small(SB_X+8,y+5,20,colors.ink,name);
}
static void sidebar(void) {
    const unsigned char *action=eolite_assets()+246*34;
    const unsigned char *wave=action+14*13*3*3;
    kfm_box(2,41,190,HEIGHT-59,colors.wave);
    int rows=(HEIGHT-188)/DEVICE_H;
    if (device_first>=device_count) device_first=0;
    if (device_first+rows>device_count) rows=device_count-device_first;
    device_rows=rows;
    side_heading(56,"Devices");
    small(161,61,2,colors.ink,device_count>(unsigned)rows?">":"v");
    kfm_box(SB_X,74,SB_W,rows*DEVICE_H+4,colors.paper);
    for (int j=0;j<rows;j++) {
        int y=DEVICE_Y+j*DEVICE_H;
        const char *name=devices_path[device_first+j];
        unsigned n=ft_length(name,24);
        int match=1;
        for (unsigned i=0;i<n;i++) if (lower((unsigned char)panes->path[i])!=lower((unsigned char)name[i])) {
            match=0;break;
        }
        if (match && name[n-1]!='/' && panes->path[n] && panes->path[n]!='/') match=0;
        int icon=name[0]!='/'?4:name[1]=='t'?5:name[1]=='v'?7:name[1]=='k'?1:0;
        bitmap(23,y,18,17,kfm2_devices()+(icon+8*match)*18*17*3);
        char display[48];
        if (settings&DEVICE_NAMES) {
            const char *kind=icon==4?"Disk ":icon==5?"RAM disk ":icon==7?"Image ":icon==1?"Boot ":"System ";
            ft_append(ft_append(display,kind),name);
            name=display;
        }
        small(46,y+5,21,colors.ink,name);
        if (match) small(47,y+5,21,colors.ink,name);
    }
    actions_y=DEVICE_Y+rows*DEVICE_H+37;
    side_heading(actions_y-18,"Actions");
    for (int j=0;j<3;j++) {
        int y=actions_y+DEVICE_H*j;
        kfm_box(SB_X,y,SB_W,DEVICE_H,colors.paper);
        bitmap(23,y+2,14,13,action+j*14*13*3);
        small(45,y+5,16,colors.ink,action_names[j]);
        small(151,y+5,3,0x999999,action_keys[j]);
    }
    int from=actions_y+54, height=HEIGHT-18-from;
    if (height>268) {from+=height-268;height=268;}
    unsigned palette[sizeof blue_hl_pal/sizeof *blue_hl_pal];
    for (unsigned i=0;i<sizeof palette/sizeof *palette;i++)
        palette[i]=colors.dark?mix(colors.wave,blue_hl_pal[i],180):blue_hl_pal[i];
    for (int y=0;y<height;y++) for (int x=0;x<190;x++)
        frame[(from+y)*WIDTH+x+2]=palette[wave[y*190+x]];
}
static void toolbar(void) {
    const unsigned char *pixels=eolite_assets();
    for (int j=0;j<34;j++) for (int i=0;i<246;i++) {
        unsigned c=*pixels++;
        frame[j*WIDTH+i]=c==0?colors.work:c==1?colors.shadow:toolbar_pal[c];
    }
    kfm_box(127,8,1,25,colors.edge);
    kfm_box(246,10,WIDTH-296,21,colors.edge);
    kfm_box(247,11,WIDTH-298,19,colors.odd);
    const char *path=panes->path;
    unsigned cells=(WIDTH-306)/6,n=ft_length(path,PATH_LIMIT);
    if (n>cells) {
        path+=n-cells+3;
        while (((unsigned char)*path&192)==128) path++;
        small(250,16,3,colors.ink,"...");
        small(268,16,cells-3,colors.ink,path);
    } else small(250,16,cells,colors.ink,path);
    box_button(WIDTH-50,10,18,21,0);
    small(WIDTH-44,16,1,colors.ink,"v");
    for (int j=0;j<3;j++) kfm_box(WIDTH-17,12+6*j,3,3,colors.dark?colors.ink:0x54504b);
}
static void draw_eolite(void) {
    set_colors();
    remember();
    kfm_box(0,0,WIDTH,HEIGHT,colors.work);
    toolbar();
    kfm_box(1,40,WIDTH-3,HEIGHT-57,colors.edge);
    sidebar();
    int right=field_edge(3);
    for (unsigned j=0;j<3;j++) {
        int x=field_edge(j),w=field_edge(j+1)-x;
        int sorted=(panes->sort&3)==j;
        box_button(x,40,w,17,sorted);
        small(x+w/2-12,44,4,colors.ink,sorts[j]);
        if (sorted) small(x+w-12,44,1,colors.ink,(panes->sort&4)?"v":"^");
    }
    kfm_box(SIDEBAR,LIST_TOP,PANE_WIDTH,HEIGHT-18-LIST_TOP,colors.paper);
    for (unsigned i=panes->first;i<panes->count && i<panes->first+VISIBLE_ROWS;i++) {
        const Item *it=panes->items+i;
        int y=LIST_TOP+(i-panes->first)*ROW_HEIGHT,baseline=y+(ROW_HEIGHT-9)/2;
        unsigned bg=i==panes->selected?colors.focus:((i&1) && (settings&STRIPES))?colors.odd:colors.paper;
        unsigned ink=it->marked?(colors.dark?0xff9090:0xb00000):(it->attributes&2) && !it->parent?0xa6a6b7:i==panes->selected?colors.selected:colors.ink;
        kfm_box(SIDEBAR,y,right-SIDEBAR,ROW_HEIGHT,bg);
        file_icon2(SIDEBAR+2,y+(ROW_HEIGHT-(large_icons?32:18))/2,it);
        int left=SIDEBAR+(large_icons?38:24);
        file_name(left,y,field_edge(1)-2,ink,bg,it->name);
        if (it->parent) continue;
        const char *ext=extension(it->name);
        small(field_edge(1)+4,baseline,10,ink,it->directory?"<DIR>":ext==it->name?"":ext);
        if (!it->directory) {
            char value[24];
            compact_size(value,it->bytes);
            small(field_edge(2)+4,baseline,10,ink,value);
        }
    }
    for (int i=1;i<3;i++) kfm_box(field_edge(i),LIST_TOP,1,LIST_HEIGHT,colors.line);
    FileScroll s=pane_track(panes);
    kfm_box(right,LIST_TOP,TRACK,LIST_HEIGHT,colors.slider);
    kfm_box(right+1,LIST_TOP+s.offset,TRACK-2,s.length,s.limit?colors.edge:CHROME);
    const char *error=panes->failed?"Could not open directory.":panes->truncated?"Directory truncated.":status;
    if (error) small(6,HEIGHT-13,(WIDTH-12)/6,0x9b0000,error);
    else {
        char line[80];
        unsigned dirs=0,nfiles=0;
        for (unsigned i=0;i<panes->count;i++) {
            if (!panes->items[i].directory) ++nfiles;
            else if (!panes->items[i].parent) ++dirs;
        }
        char *p=ft_number(line,dirs);
        p=ft_number(ft_append(p," folders, "),nfiles);
        ft_append(p," files");
        small(6,HEIGHT-13,45,colors.ink,line);
        unsigned marks=marked_count(panes);
        if (marks) {
            ft_append(ft_number(line,marks)," selected");
            small(WIDTH-104,HEIGHT-13,16,colors.ink,line);
        }
    }
}
static void draw_eolite_dialog(void) {
    if (dialog==OPTIONS) {draw_options();return;}
    if (dialog==BURGER || dialog==FILE_MENU) {
        const char *const *labels=dialog==BURGER?burger:paste_only?files+5:files;
        for (unsigned i=0;i<menu_rows;i++) {
            int y=menu_top+20*i;
            kfm_box(menu_left,y,MENU_W,20,menu_row==i?BLUE:colors.paper);
            small(menu_left+8,y+5,29,menu_row==i?colors.paper:colors.ink,labels[i]);
        }
    } else if (dialog==ADDRESS || dialog==ABOUT) {
        kfm_box(dialog_x(),dialog_y(),DIALOG_W,DIALOG_H,PANEL);
        if (dialog==ABOUT) {
            dialog_text(18,30,TITLE,"Eolite File Manager 5.34");
            dialog_text(18,64,TEXT,"KolibriOS64    Single panel");
            dialog_text(18,110,MUTED,"Press a key to close.");
            return;
        }
        char line[NAME_CELLS*4+1];
        unsigned col=caret_column(),left,width=selection_columns(&left);
        dialog_text(16,16,TITLE,"Open path");
        kfm_box(dialog_x()+16,dialog_y()+44,508,22,BACK);
        if (width) kfm_box(dialog_x()+20+8*left,dialog_y()+44,8*width,22,SELECTED);
        clipped(line,prompt+view_start,NAME_CELLS);
        dialog_text(20,47,TEXT,line);
        if (!width) kfm_box(dialog_x()+20+8*col,dialog_y()+47,1,16,TITLE);
        dialog_text(16,100,MUTED,edit_error?edit_error:"Enter opens a folder or selects a file. Esc cancels.");
    } else draw_popup();
}
