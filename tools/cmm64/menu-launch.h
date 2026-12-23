// Shared by the hosted and guest C-- runtimes.
static int cmm_anchor_pixel(int point,int size,int displayed,int origin) {
    if (point<0) point=0;
    if (point>size) point=size;
    return origin+(int)((long)point*displayed/size);
}
static void cmm_launch_lmenu(int x,int y,int pos,int selected,const char *text) {
    static char args[4096];
    if (menu_process_id || !text || !*text || !frame_w || !frame_h) return;
    cmm_popup.result=0;
    unsigned n=0;
    while (n<sizeof(args)-12 && text[n]) { args[12+n]=text[n]; ++n; }
    qword geom=cmm_menu_geometry();
    if (geom && n<sizeof(args)-12) {
        int px=cmm_anchor_pixel(x,(int)frame_w,(word)(geom>>32),(word)geom);
        int py=cmm_anchor_pixel(y,frame_h,(word)(geom>>48),(word)(geom>>16));
        qword options=((qword)px<<28)|((qword)py<<12)|((pos&3)<<8)|(selected&255);
        args[0]='@';
        for (int i=11;i>0;--i) {
            args[i]="0123456789abcdef"[options&15];
            options>>=4;
        }
        args[12+n]=0;
        long pid=cmm_call(10,26,(addr)"/SYS/DEVELOP/MENU",(addr)args,0);
        if (pid>0) { menu_process_id=pid; return; }
    }
    // A minimal boot disk can omit the helper. Keep the in-client path
    // for that case and for text which cannot fit the argument header.
    cmm_open_lmenu(x,y,pos,selected,text);
}
