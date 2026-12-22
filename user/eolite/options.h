enum { OPT_Y=32, OPT_H=22, OPT_SAVE=236, OPT_COUNT=9 };
static const char *const options[]={"Large icons","Highlight even lines","Bold file names",
    "Show device class","Font size","Line height","Default path","Use current directory","Edit file associations"};
static int options_top(void) {return (HEIGHT-274)/2;}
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
