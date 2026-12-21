enum { OPT_Y=32, OPT_H=22, OPT_SAVE=236, OPT_COUNT=9 };
static const char *const options[]={"Large icons","Highlight even lines","Bold file names",
    "Show device class","Font size","Line height","Default path","Use current directory","Edit file associations"};
static int options_top(void) {return (HEIGHT-274)/2;}
static void change_option(int delta) {
    if (choice<4) pending^=1u<<choice;
    if (choice==4 && new_font+delta>=9 && new_font+delta<=22) new_font+=delta;
    if (choice==5 && new_height+delta>=18 && new_height+delta<=64) new_height+=delta;
    if (choice==0 || choice==4) {
        unsigned min=(pending&BIG)?35:21;
        new_height=new_font+4>min?new_font+4:min;
    }
    if (choice==7) begin_edit(panes->path,0);
    if (choice==8) {
        unsigned long info[8];
        const char *path="/SYS/SETTINGS/ASSOC.INI";
        if (ft_stat(path,info)==-3) path="/SETTINGS/ASSOC.INI";
        spawn_tool("/PROGRAMS/CEDIT.BIN",path);
    }
}
static void save_options(void) {
    if (compare_text(default_path,prompt) && stat_path(prompt)!=1) {
        edit_error="Choose an existing folder.";
        choice=6;
        return;
    }
    copy_text(default_path,PATH_LIMIT,prompt);
    font_size=new_font;
    line_height=new_height;
    apply_settings(pending);
    status=persist(1)?0:"Settings applied for this session only.";
    dialog=BROWSE;
}
static void option_key(unsigned raw,unsigned ch,unsigned mods) {
    unsigned key=raw&127;
    if (key==1) dialog=BROWSE;
    else if (key==0x1c) save_options();
    else if (key==0x48 || (key==15 && (mods&SHIFT))) choice=(choice+OPT_COUNT-1)%OPT_COUNT;
    else if (key==0x50 || key==15) choice=(choice+1)%OPT_COUNT;
    else if (choice==6) {
        if ((mods&CTRL) && name_shortcut(raw)) return;
        if ((mods&SHIFT) && move_editor(raw,1)) return;
        edit_name(raw,ch);
    } else if (key==0x39 || key==0x4b || key==0x4d) change_option(key==0x4b?-1:1);
}
static void option_click(int x,int y) {
    x-=dialog_x();y-=options_top();
    if (x<16 || x>=DIALOG_W-16) return;
    if (y>=OPT_Y && y<OPT_Y+OPT_H*OPT_COUNT) {
        choice=(y-OPT_Y)/OPT_H;
        if (choice==6) place_caret(x>20?(x-20)/8:0);
        else change_option(x<430?-1:1);
    } else if (y>=OPT_SAVE && y<OPT_SAVE+26) {
        if (x>=382) dialog=BROWSE;
        else if (x>=216) save_options();
    }
}
static void draw_options(void) {
    int x=dialog_x(),top=options_top();
    kfm_box(x,top,DIALOG_W,274,PANEL);
    kfm_text(x+16,top+8,TITLE,"Eolite   Settings");
    for (int i=0;i<OPT_COUNT;i++) {
        int y=top+OPT_Y+i*OPT_H;
        if (choice==(unsigned)i) kfm_box(x+16,y,DIALOG_W-32,21,SELECTED);
        if (i==6) {
            char line[NAME_CELLS*4+1];
            unsigned col=caret_column(),left,width=selection_columns(&left);
            kfm_box(x+16,y,508,21,BACK);
            if (choice==6 && width) kfm_box(x+20+8*left,y,8*width,21,SELECTED);
            clipped(line,prompt+view_start,NAME_CELLS);
            kfm_text(x+20,y+3,TEXT,line);
            if (choice==6 && !width) kfm_box(x+20+8*col,y+3,1,16,TITLE);
        } else {
            kfm_text(x+22,y+3,TEXT,options[i]);
            if (i<4) kfm_text(x+420,y+3,MARKED,pending&(1u<<i)?"[x]":"[ ]");
            else if (i<6) {
                char num[12];
                ft_number(num,i==4?new_font:new_height);
                kfm_text(x+390,y+3,MARKED,"<       >");
                kfm_text(x+420,y+3,TITLE,num);
            }
        }
    }
    kfm_box(x+216,top+OPT_SAVE,148,26,SELECTED);
    kfm_box(x+382,top+OPT_SAVE,146,26,SELECTED);
    kfm_text(x+228,top+OPT_SAVE+5,TEXT,"Save  (Enter)");
    kfm_text(x+394,top+OPT_SAVE+5,TEXT,"Cancel  (Esc)");
    small(x+16,top+OPT_SAVE+8,32,MUTED,edit_error?edit_error:choice==6?"Default path":"Space / Left / Right");
}
