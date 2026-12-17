// Native dual-pane mode from cmm_apps/eolite/Eolite.c and include/gui.h.
// Original misc/kfm2.c enters this mode by changing the executable's name.
// K64 selects it at build time and shares KFM's volume, transfer and dialog code.
enum { SELECTY=10, DDW=110, DEVH=20, COMMANDS=10, OPTIONS=100, ANCESTORS=101,
       BIG=1, STRIPES=2, BOLD=4, BLUE=0x01699c, ACCENT=0x035f8e, EDGE=0x9d9d9d };
static const char *const labels[]={
    "Info","Rename","HEX View","Edit","Copy","Move","Folder","Delete","File","Settings"
};
static const char *const option_labels[]={
    "Large icons", "Highlight even lines in list", "Bold file names"
};
static unsigned settings,pending,choice;
static unsigned ends[PATH_LIMIT/2+1],parents,first_parent;
static const char config_path[]="/SETTINGS/KFM2.CFG";
extern const unsigned char *kfm2_devices(void);
extern const unsigned *kfm2_icons(void), *kfm2_large_icons(void);

static void apply_settings(unsigned flags) {
    settings=flags;
    large_icons=!!(flags&BIG);
    for (int i=0;i<2;i++) {
        Pane *p=&panes[i];
        unsigned limit=pane_track(p).limit;
        if (p->first>limit) p->first=limit;
        move_selection(p,0);
    }
}
static void load_settings(void) {
    unsigned data[2];
    unsigned valid=load_bounded(config_path,data,sizeof data)==sizeof data &&
                   data[0]==0x324d464b && data[1]<8;
    apply_settings(valid ? data[1] : STRIPES);
}
static void save_settings(void) {
    unsigned data[]={0x324d464b,pending};
    apply_settings(pending);
    if (OS(SYS_MUTATE,0,config_path,data,sizeof data)<0)
        status="Settings applied for this session only.";
    dialog=BROWSE;
}
static int function_x(int id) {
    // Eolite's DrawFuncButtonsInKfm distributes excess width across the strip.
    int sum=0,total=0;
    for (int j=0;j<COMMANDS;j++) {
        int n=0;
        while (labels[j][n]) n++;
        total+=6*n;
        if (j<id) sum+=6*n;
    }
    return sum+id*(WIDTH-total)/COMMANDS;
}
static int field_x(int field) {
    int right=PANE_WIDTH-TRACK;
    return field==0?0:field==1?right-162:field==2?right-118:field==3?right-66:right;
}
static void box_button(int x,int y,int w,int h,int pressed) {
    kfm_box(x,y,w,h,EDGE);
    kfm_box(x+1,y+1,w-2,h-2,pressed ? 0xb5d9ed : 0xf3efe9);
}
static void file_icon2(int x,int y,const Item *it) {
    unsigned index=it->parent?2:it->directory?1:it->icon;
    if (index>=sizeof types/sizeof *types) index=0;
    int side=large_icons?32:18;
    const unsigned *src=large_icons ? kfm2_large_icons()+types[index].big*1024 :
                                      kfm2_icons()+types[index].small*324;
    for (int j=0;j<side;j++)
        for (int i=0;i<side;i++) {
            unsigned c=*src++;
            if (large_icons ? (c>>24)>=128 : (!(c>>24) && c!=0xffffff))
                frame[(y+j)*WIDTH+x+i]=c&0xffffff;
        }
}
static void draw_directory(unsigned which) {
    Pane *p=&panes[which];
    int x=4+which*(WIDTH/2), right=field_x(4);
    char value[32];
    box_button(x,SELECTY-1,DDW,DEVH+2,0);
    kfm_box(x+1,SELECTY,DDW-DEVH,DEVH,PAPER);
    unsigned device=p->volume<PHYSICAL_VOLUMES?4:p->volume<IMAGE_FIRST?5:7;
    bitmap(x+5,SELECTY+2,18,17,kfm2_devices()+device*18*17*3);
    volume_path(value,p->volume);
    small(x+25,SELECTY+6,9,INK,value);
    small(x+DDW-13,SELECTY+6,1,INK,"v");
    box_button(x+DDW+4,SELECTY-1,PANE_WIDTH-DDW-4,DEVH+2,0);
    kfm_box(x+DDW+5,SELECTY,PANE_WIDTH-DDW-DEVH-5,DEVH,which==active?BLUE:PAPER);
    small(x+DDW+9,SELECTY+6,(PANE_WIDTH-DDW-DEVH-12)/6,which==active?PAPER:INK,p->path);
    small(x+PANE_WIDTH-13,SELECTY+6,1,INK,"v");
    for (unsigned j=0;j<4;j++) {
        int f=field_x(j),w=field_x(j+1)-f;
        int selected=(p->sort&3)==j;
        box_button(x+f,34,w,20,selected);
        small(x+f+4,40,4,INK,sorts[j]);
        if (selected) small(x+f+w-10,40,1,INK,(p->sort&4)?"v":"^");
    }
    kfm_box(x,LIST_TOP,right,LIST_HEIGHT,PAPER);
    for (unsigned i=p->first;i<p->count && i<p->first+VISIBLE_ROWS;i++) {
        const Item *it=p->items+i;
        int y=LIST_TOP+(i-p->first)*ROW_HEIGHT, baseline=y+(ROW_HEIGHT-9)/2;
        int selected=i==p->selected;
        unsigned color=selected?(which==active?BLUE:0xe1e9ee):
                       (settings&STRIPES) && (i&1) ? 0xf3f8fc : PAPER;
        unsigned ink=(selected && which==active)?(it->marked?0xffed70:PAPER):it->marked?0xcc2700:INK;
        kfm_box(x,y,right,ROW_HEIGHT,color);
        file_icon2(x+2,y+1,it);
        int left=large_icons?38:24, cells=(field_x(1)-left-2)/6;
        small(x+left,baseline,cells,ink,it->name);
        if (settings&BOLD) small(x+left+1,baseline,cells,ink,it->name);
        if (it->parent) continue;
        const char *ext=extension(it->name);
        small(x+field_x(1)+2,baseline,6,ink,it->directory?"<DIR>":ext==it->name?"":ext);
        if (!it->directory) {
            compact_size(value,it->bytes);
            small(x+field_x(2)+2,baseline,8,ink,value);
        }
        if (it->modified>>16) {
            date_string(value,it->modified);
            small(x+field_x(3)+2,baseline,10,ink,value);
        }
    }
    FileScroll s=pane_track(p);
    kfm_box(x+right,LIST_TOP,TRACK,LIST_HEIGHT,0xf4f4f4);
    kfm_box(x+right+1,LIST_TOP+s.offset,TRACK-2,s.length,s.limit?EDGE:CHROME);
    const char *info=p->failed?"Could not open directory.":p->truncated?"Directory truncated.":
                     which==active ? status : 0;
    if (info) small(x+3,HEIGHT-39,(PANE_WIDTH-8)/6,0xa00000,info);
    else {
        decimal(value,p->count);
        small(x+3,HEIGHT-39,6,INK,value);
        small(x+46,HEIGHT-39,5,INK,"items");
        decimal(value,marked_count(p));
        small(x+94,HEIGHT-39,6,INK,value);
        small(x+138,HEIGHT-39,8,INK,"selected");
    }
}
static void draw_kfm2(void) {
    kfm_box(0,0,WIDTH,HEIGHT,0xddd7cf);
    draw_directory(0);
    draw_directory(1);
    for (int i=0;i<COMMANDS;i++) {
        int x=function_x(i), w=function_x(i+1)-x;
        char number[4];
        decimal(number,i+1);
        box_button(x+1,HEIGHT-19,w-2,17,0);
        small(x+4,HEIGHT-15,2,ACCENT,number);
        small(x+19,HEIGHT-15,(w-21)/6,INK,labels[i]);
    }
}
static void begin_parents(void) {
    Pane *p=panes+active;
    unsigned n=ft_length(p->path,PATH_LIMIT);
    parents=0;
    while (n>p->root_length && parents<sizeof ends/sizeof *ends) {
        while (n>p->root_length && p->path[n-1]!='/') n--;
        if (n>p->root_length) n--;
        ends[parents++]=n;
    }
    if (parents) {
        first_parent=choice=0;
        dialog=ANCESTORS;
    }
}
static int popup_x(void) { return 4+active*(WIDTH/2)+DDW+4; }
static void draw_popup(void) {
    if (dialog==OPTIONS) {
        kfm_box(dialog_x(),dialog_y(),DIALOG_W,DIALOG_H,PANEL);
        dialog_text(16,12,TITLE,"Kolibri File Manager 2.34    Settings");
        for (int i=0;i<3;i++) {
            if (choice==(unsigned)i) kfm_box(dialog_x()+16,dialog_y()+41+i*26,DIALOG_W-32,22,SELECTED);
            dialog_text(22,44+i*26,MARKED,(pending&(1u<<i))?"[x]":"[ ]");
            dialog_text(58,44+i*26,TEXT,option_labels[i]);
        }
        dialog_text(22,139,TITLE,"Space toggles");
        kfm_box(dialog_x()+216,dialog_y()+134,148,26,SELECTED);
        kfm_box(dialog_x()+382,dialog_y()+134,153,26,SELECTED);
        dialog_text(228,139,TEXT,"Save  (Enter)");
        dialog_text(394,139,TEXT,"Cancel  (Esc)");
        return;
    }
    if (dialog==ANCESTORS) {
        static char ancestor[PATH_LIMIT];
        int x=popup_x(),w=PANE_WIDTH-DDW-4;
        for (unsigned i=first_parent;i<parents && i<first_parent+8;i++) {
            int y=31+DEVH*(i-first_parent);
            box_button(x,y,w,DEVH,i==choice);
            copy_text(ancestor,ends[i]+1,panes[active].path);
            small(x+6,y+6,(w-12)/6,INK,ancestor);
        }
        return;
    }
    paint_dialog();
}
static void choose_parent(void) {
    Pane *p=panes+active;
    p->path[ends[choice]]=0;
    dialog=BROWSE;
    load_pane(p);
}
static void spawn_tool(const char *tool,const char *argument) {
    if (OS(SYS_PROCESS,26,tool,argument,0)<0) status="Could not start application.";
}
static int jpeg_selected(void) {
    Item *it=current();
    if (!it || it->parent || it->directory) return 0;
    const char *ext=extension(it->name);
    return !compare_text(ext,"jpg") || !compare_text(ext,"jpeg") || !compare_text(ext,"jpe");
}
static void show_exif(void) {
    if (!jpeg_selected()) return;
    if (!item_path(source_path,panes+active,current())) {status="Path too long."; return;}
    spawn_tool("/PROGRAMS/EXIF.BIN",source_path);
}
// The native chooser takes a leading tilde. Leave plain Enter on the
// configured association, including the stock KIV image viewer.
static void open_with(void) {
    Item *it=current();
    if (!it || it->parent) return;
    if (!item_path(source_path,panes+active,it)) {status="Path too long."; return;}
    if (it->directory) {spawn_tool("/PROGRAMS/KFM2.BIN",source_path);return;}
    unsigned n=ft_length(source_path,PATH_LIMIT);
    if (n>PATH_LIMIT-2) {status="Path too long.";return;}
    for (unsigned i=n+1;i;i--) source_path[i]=source_path[i-1];
    source_path[0]='~';
    spawn_tool("/PROGRAMS/FILES.BIN",source_path);
}
static void selected_path(unsigned fn) {
    Item *it=current();
    if (!it || it->parent || (it->directory && fn!=0)) return;
    if (!item_path(source_path,panes+active,it)) {status="Path too long."; return;}
    if (!fn) status=text_clip_push(source_path,ft_length(source_path,PATH_LIMIT))<0 ?
                    "Cannot copy path." : "Path copied.";
    else spawn_tool(fn==3?"/PROGRAMS/HEED.BIN":"/PROGRAMS/CEDIT.BIN",source_path);
}
// Eolite.c: FnProcess. Keep the native confirmation and media-generation
// checks for cross-pane mutations.
static void function_key(unsigned fn) {
    status=0;
    switch (fn) {
    case 1: show_file_info(); break;
    case 2:
        if (current() && !current()->parent) begin_name(RENAME_ITEM,current()->name);
        break;
    case 3: case 4: selected_path(fn); break;
    case 5: begin_action(COPY_ITEMS); break;
    case 6: begin_action(MOVE_ITEMS); break;
    case 7: begin_action(NEW_FOLDER); break;
    case 8: begin_action(DELETE_ITEMS); break;
    case 9: begin_action(NEW_FILE); break;
    case 10: choice=0; pending=settings; dialog=OPTIONS; break;
    }
}
static void sort_column(Pane *p,unsigned column) {
    sort_pane(p,(p->sort&3)==column ? p->sort^4 : column);
}
static int key_kfm2(unsigned raw,unsigned ch,unsigned mods) {
    if (dialog==OPTIONS || dialog==ANCESTORS) {
        unsigned count=dialog==OPTIONS?3:parents;
        unsigned key=raw&127;
        if (key==1) dialog=BROWSE;
        else if (key==0x48) choice=choice ? choice-1 : count-1;
        else if (key==0x50) choice=(choice+1)%count;
        else if (key==0x39 && dialog==OPTIONS) pending^=1u<<choice;
        else if (key==0x1c) {
            if (dialog==OPTIONS) save_settings();
            else choose_parent();
        }
        if (choice<first_parent) first_parent=choice;
        if (choice>=first_parent+8) first_parent=choice-7;
        return 0;
    }
    if (dialog!=BROWSE) return on_key(raw,ch,mods);
    Pane *p=panes+active;
    if ((mods&SHIFT) && shift_range(p,raw)) return 0;
    if ((mods&SHIFT) && (raw&127)==0x1c) {
        for (unsigned i=0;i<p->count;i++) {
            Item *it=p->items+i;
            if (it->marked && !it->directory &&
                (!item_path(source_path,p,it) || kfm_open(source_path)<0)) {
                status="Could not open selected file.";
                break;
            }
        }
        return 0;
    }
    if (mods&CTRL) {
        if (raw==2 || raw==3) {active=raw-2; choose_disk(active);}
        else if (raw>=4 && raw<=11) {
            unsigned volume=drive_at(raw-2);
            if (volume<VOLUME_LIMIT) set_volume(p,volume);
        } else if ((raw&127)==0x1c) {
            open_with();
        } else if (raw>=0x3b && raw<=0x3e) sort_column(p,raw-0x3b);
        else if (raw==0x19) selected_path(0);
        else if (raw==0x16) mark_items(p,0);
        else if (raw==0x21) spawn_tool("/PROGRAMS/SEARCH.BIN","");
        else if (raw==0x31) spawn_tool("/PROGRAMS/KFM2.BIN",p->path);
        else if (raw==0x1f || raw==0x14) set_wallpaper(raw==0x14);
        else if (raw==0x22) {
            unsigned n=ft_length(p->path,PATH_LIMIT);
            if (n>PATH_LIMIT-6) {status="Path too long."; return 0;}
            for (unsigned i=0;i<n;i++)
                if ((unsigned char)p->path[i]<32 || p->path[i]=='"') {
                    status="Path cannot be passed to the shell.";
                    return 0;
                }
            copy_text(source_path,PATH_LIMIT,"cd \"");
            copy_text(source_path+4,PATH_LIMIT-4,p->path);
            source_path[n+4]='"'; source_path[n+5]=0;
            spawn_tool("/PROGRAMS/TERM.BIN",source_path);
        } else return on_key(raw,ch,mods);
        return 0;
    }
    if ((mods&ALT) && raw==0x17) {show_exif();return 0;}
    if (mods&ALT) return on_key(raw,ch,mods);
    if (raw>=0x3b && raw<=0x44) {function_key(raw-0x3a); return 0;}
    if (raw==0x39) {
        toggle_item(p,p->selected);
        return 0;
    }
    if (ch>=33 && ch<=126 && p->count) {
        for (unsigned n=1;n<=p->count;n++) {
            unsigned row=(p->selected+n)%p->count;
            if (lower((unsigned char)*p->items[row].name)==lower(ch)) {
                move_selection(p,(int)row-(int)p->selected);
                break;
            }
        }
        return 0;
    }
    return on_key(raw,ch,mods);
}
static int click_kfm2(int xy) {
    int x=xy&65535,y=(unsigned)xy>>16;
    if (x>=WIDTH || y>=HEIGHT) return 0;
    if (dialog==OPTIONS) {
        x-=dialog_x(); y-=dialog_y();
        if (x>=16 && x<DIALOG_W-16 && y>=41 && y<119) {
            choice=(y-41)/26;
            pending^=1u<<choice;
        } else if (y>=134 && y<160) {
            if (x>=216 && x<364) save_settings();
            if (x>=382 && x<535) dialog=BROWSE;
        }
        return 0;
    }
    if (dialog==ANCESTORS) {
        int row=y<31?-1:(y-31)/DEVH;
        if (x>=popup_x() && x<popup_x()+PANE_WIDTH-DDW-4 && row>=0 && row<8 &&
            first_parent+row<parents) {
            choice=first_parent+row;
            choose_parent();
        } else dialog=BROWSE;
        return 0;
    }
    if (dialog!=BROWSE || (y>=LIST_TOP && y<LIST_TOP+LIST_HEIGHT)) return on_click(xy);
    last_click=0;
    if (y>=HEIGHT-19 && y<HEIGHT-2) {
        for (int j=0;j<COMMANDS;j++)
            if (x>=function_x(j) && x<function_x(j+1)) {function_key(j+1); break;}
        return 0;
    }
    unsigned which=x>=WIDTH/2;
    int local=x-which*(WIDTH/2)-4;
    if (local<0 || local>=PANE_WIDTH) return 0;
    if (y>=SELECTY-1 && y<=SELECTY+DEVH) {
        active=which;
        if (local<DDW) choose_disk(which);
        else if (local>=DDW+4) begin_parents();
    } else if (y>=34 && y<54) {
        active=which;
        for (unsigned i=0;i<4;i++)
            if (local>=field_x(i) && local<field_x(i+1)) sort_column(panes+active,i);
    }
    return 0;
}
