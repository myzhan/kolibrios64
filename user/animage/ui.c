static const char *const menus[]={"File","Edit","Instruments","Filters"};
static const int menu_x[]={0,38,77,165};
static const char *const file_menu[]={"New","Open","Save","Save as","Exit"};
static const char *const edit_menu[]={"Undo","Redo","Copy","Paste","Cut","Clear screen","Select all","Crop  Ctrl+K"};
static const char *const instruments[]={"Pencil","Brush","Spray","Lastik","Flood fill","Pipetka","Line","Rectangle","Circle","Ellips","Hard contour"};
static const char *const filters[]={"Reflection |","Reflection -"};
static const char *const *const entries[]={file_menu,edit_menu,instruments,filters};
static const int lengths[]={5,8,11,2};
static void box(int x,int y,int w,int h,Pixel color) {
    int right=min(x+w,W),bottom=min(y+h,H);
    for(int j=max(0,y);j<bottom;++j) for(int i=max(0,x);i<right;++i) frame[j*W+i]=color;
}
static void draw_label(int x,int y,const char *s,Pixel color) {
    const Byte *font=glyphs();
    for(;*s && x+5<W;++s,x+=6) for(int j=0;j<9;++j) for(int i=0;i<5;++i)
        if(font[(Byte)*s*9+j]&(1<<i)) frame[(y+j)*W+x+i]=color;
}
static void digits(char *out,unsigned value) {
    int n=0; do { out[n++]='0'+value%10;value/=10; } while(value);
    for(int i=0;i<n/2;++i) { char t=out[i];out[i]=out[n-1-i];out[n-1-i]=t; } out[n]=0;
}
static unsigned parse(const char *s) {
    unsigned v=0;
    while(*s) { if(*s<'0' || *s>'9' || v>MAX_SIDE) return 0; v=v*10+*s++-'0'; }
    return v;
}
static void border(int x,int y,int w,int h,Pixel edge,Pixel fill) {
    box(x,y,w,h,edge); box(x+1,y+1,w-2,h-2,fill);
}
static void pixmap(int x,int y,int w,int h,const Pixel *data) {
    for(int j=0;j<h;++j) memcpy(frame+(y+j)*W+x,data+j*w,w*4);
}
static void limit_pan(void) {
    int z=zooms[zoom_index];
    pan_x=clamp(pan_x,0,max(0,width-(VW+z-1)/z));
    pan_y=clamp(pan_y,0,max(0,height-(VH+z-1)/z));
}
/* Original cursors.inc and panel_engen.inc. Hover coordinates must stay
 * separate from the last stroke endpoint, especially for hard contours. */
enum { CURSOR_LOAD=177, CURSOR_SELECT=178, CURSOR_DELETE=179, CURSOR_MEMORY=1,
       CURSOR_COUNT=7, CURSOR_BYTES=766 };
extern __attribute__((visibility("hidden"))) const Byte cursor_files[CURSOR_COUNT][CURSOR_BYTES];
static long cursors[CURSOR_COUNT],current_cursor;
static int hover_x,hover_y;
static void load_cursors(void) {
    for(int i=0;i<CURSOR_COUNT;++i) {
        long handle=OS(13,CURSOR_LOAD,cursor_files[i],CURSOR_MEMORY,CURSOR_BYTES);
        if(handle>0) cursors[i]=handle;
    }
}
static int hover(int x,int y) {
    int inside=!menu && !modal && x>=VX && x<VX+VW && y>=VY && y<VY+VH;
    long handle=inside?cursors[min(tool,CURSOR_COUNT-1)]:0;
    if(handle!=current_cursor && OS(13,CURSOR_SELECT,handle,0,0)>=0) current_cursor=handle;
    if(!inside) return 0;
    int z=zooms[zoom_index],sx=pan_x+(x-VX)/z,sy=pan_y+(y-VY)/z;
    if(hover_x==sx && hover_y==sy) return 0;
    hover_x=sx; hover_y=sy;
    return 1;
}
static void draw(void) {
    int z=zooms[zoom_index]; limit_pan();
    box(0,0,W,H,0xd5cdcb); box(0,0,W,20,0xe6e6e6);
    for(int i=0;i<4;++i) draw_label(menu_x[i]+5,5,menus[i],0);
    pixmap(2,23,417,46,&tools_atlas[0][0]);
    pixmap(177+19*zoom_index,48,18,21,&zoom_atlas[zoom_index][0][0]);
    box(130,48,21,21,ink);
    char number[12];
    border(W-75,26,53,18,0x888888,0xffffff); border(W-75,48,53,18,0x888888,0xffffff);
    draw_label(W-70,31,"X=",0); digits(number,hover_x); draw_label(W-56,31,number,0);
    draw_label(W-70,53,"Y=",0); digits(number,hover_y); draw_label(W-56,53,number,0);
    for(int y=0;y<VH;++y) {
        int sy=pan_y+y/z; if(sy>=height) break;
        for(int x=0;x<VW;++x) {
            int sx=pan_x+x/z; if(sx>=width) break;
            Pixel c=canvas[sy*width+sx];
            if(sel && sx>=x1 && sx<=x2 && sy>=y1 && sy<=y2 &&
               (sx==x1 || sx==x2 || sy==y1 || sy==y2) && ((x+y)&3)<2) c^=0xffffff;
            frame[(VY+y)*W+VX+x]=c;
        }
    }
    border(VX,VY+VH+2,VW,15,0x888888,0xcccccc);
    border(VX+VW+2,VY,15,VH,0x888888,0xcccccc);
    int hw=clamp(VW*VW/(width*z),12,VW-4),vh=clamp(VH*VH/(height*z),12,VH-4);
    box(VX+2+pan_x*z*(VW-4)/(width*z),VY+VH+4,hw,11,0xaaaaaa);
    box(VX+VW+4,VY+2+pan_y*z*(VH-4)/(height*z),11,vh,0xaaaaaa);
    if(status) draw_label(253,5,status,0x882200);
    if(menu) {
        int m=menu-1;
        border(menu_x[m],18,104,18*lengths[m]+2,0x888888,0xf0f0f0);
        for(int i=0;i<lengths[m];++i) draw_label(menu_x[m]+6,23+18*i,entries[m][i],0);
    }
    if(modal==1 || modal==2) {
        border(96,83,365,108,0x777777,0xe8e6e4);
        if(modal==1) {
            draw_label(110,93,"Save as",0); border(109,111,338,20,0x777777,0xffffff);
            unsigned n=count(edit); draw_label(113,117,edit+(n>53?n-53:0),0);
        } else {
            draw_label(110,101,"PICTURE SIZE X",0); draw_label(110,126,"PICTURE SIZE Y",0);
            border(219,95,102,20,dimension_field==0?0x2277aa:0x888888,0xffffff);
            border(219,120,102,20,dimension_field==1?0x2277aa:0x888888,0xffffff);
            draw_label(225,101,width_text,0);draw_label(225,126,height_text,0);
        }
        border(218,154,60,23,0x777777,0xcccccc); draw_label(241,161,"OK",0);
        if(status) draw_label(109,179,status,0x882200);
    }
    present(W,H);
}
static void accept(void) {
    if(modal==1) { if(save_file(edit)) modal=0; }
    else if(modal==2) {
        if(blank(parse(width_text),parse(height_text))) modal=0;
        else status="Invalid picture size";
    }
}
static void action(int m,int item) {
    menu=0; status=0; poly=0;
    if(m==0) {
        if(item==0) { modal=2; dimension_field=0; digits(width_text,width); digits(height_text,height); }
        if(item==1) open_file_dialog();
        if(item==2 && (suffix(filename,".bmp") || suffix(filename,".png"))) save_file(filename);
        else if(item==2 || item==3) {
            /* Original Save As suggests PNG, including for import-only types. */
            modal=1;
            unsigned n=count(filename),end=n;
            while(end && filename[end-1]!='/' && filename[end-1]!='.') --end;
            if(end && filename[end-1]=='.') n=end-1;
            if(!n || n+5>PATH_BYTES) copy_name(edit,"/UNTITLED.PNG");
            else { memcpy(edit,filename,n); copy_name(edit+n,".png"); }
        }
        if(item==4) quit=1;
    } else if(m==1) {
        if(item<=1) history(item);
        if(item==2 || item==4) {
            if(!copy_selection()) { status="Select an area to copy"; return; }
        }
        if(item==3) paste();
        if(item==4) {
            snapshot();
            for(int y=y1;y<=y2;++y) for(int x=x1;x<=x2;++x) dot(x,y,0xffffff);
        }
        if(item==5) { snapshot(); for(unsigned i=0;i<area;++i) canvas[i]=0xffffff; sel=0; }
        if(item==6) selection(0,0,width-1,height-1);
        if(item==7) crop_selection();
    } else if(m==2) tool=item;
    else reflect(item);
}
static int zoom_key(int ch) {
    static const char keys[]="123480";
    for(int i=0;i<6;++i) if(keys[i]==ch) return i;
    return -1;
}
static void keyboard(unsigned event) {
    int scan=(event>>8)&65535,ch=event&255;
    if(scan&128) return;
    if(scan==1) { if(modal || menu || sel || poly) { modal=menu=sel=poly=dragging=0; } else quit=1; return; }
    if(modal) {
        if(scan==28) { accept(); return; }
        if(scan==15 && modal==2) { dimension_field^=1; return; }
        char *s=modal==1?edit:(dimension_field?height_text:width_text);
        unsigned n=count(s);
        if(scan==14 && n) {
            do { --n; } while(n && ((Byte)s[n]&0xc0)==0x80);
            s[n]=0;
        }
        else if(scan==0x153) s[0]=0;
        else if(ch>=32 && ch<127 && n<(modal==1?PATH_BYTES-1:5) && (modal==1 || (ch>='0' && ch<='9'))) {
            s[n]=ch; s[n+1]=0;
        }
        return;
    }
    if(dragging) return;
    if(event&(4u<<24)) {
        switch(scan) {
        case 0x1e: action(1,6); break;   /* Ctrl+A */
        case 0x2e: action(1,2); break;   /* Ctrl+C */
        case 0x2d: action(1,4); break;   /* Ctrl+X */
        case 0x2f: action(1,3); break;   /* Ctrl+V */
        case 0x25: action(1,7); break;   /* Ctrl+K */
        case 0x2c: action(1,0); break;   /* Ctrl+Z */
        case 0x15: action(1,1); break;   /* Ctrl+Y */
        case 0x1f: action(0,event&(3u<<24)?3:2); break;
        case 0x18: action(0,1); break;   /* Ctrl+O */
        case 0x31: action(0,0); break;   /* Ctrl+N */
        }
        return;
    }
    int zi=zoom_key(ch);
    if(zi>=0) { zoom_index=zi; pan_x=pan_y=0; }
    if(scan==0x14b) pan_x-=20;
    if(scan==0x14d) pan_x+=20;
    if(scan==0x148) pan_y-=20;
    if(scan==0x150) pan_y+=20;
    if(scan==0x3c) action(0,2);
    if(ch==26) action(1,0);
    if(ch==25) action(1,1);
}
static void pick_color(void) {
    static const char digits[]="0123456789ABCDEF";
    unsigned long key=COLOR_DIALOG_KEY ^ (unsigned long)OS(10,1,0,0,0);
    long page=OS(10,14,key,1,0);         /* One history page per editor process. */
    if(page<=0) { status="Cannot open ColorDialog"; return; }
    ((struct ColorDialogState *)page)->initial_rgb=ink;
    char argument[18];
    argument[0]='@';
    for(int i=0;i<16;++i) argument[i+1]=digits[(key>>(60-4*i))&15];
    argument[17]=0;
    long pid=OS(10,26,COLOR_DIALOG_EXEC,argument,0);
    if(pid<0) { status="Cannot open ColorDialog"; return; }
    long result=color_dialog_wait(pid);
    if(result>=COLOR_DIALOG_ACCEPTED && result<2L*COLOR_DIALOG_ACCEPTED)
        ink=(unsigned)result & 0xffffff;
}
static void click(int x,int y) {
    if(modal) {
        if(x>=218 && x<278 && y>=154 && y<177) accept();
        else if(modal==2 && x>=219 && x<=321 && y>=95 && y<140) dimension_field=y>=120;
        return;
    }
    if(y<18) {
        for(int i=3;i>=0;--i) if(x>=menu_x[i] && x<menu_x[i]+(i==2?84:49)) {
            menu=menu==i+1?0:i+1; return;
        }
    }
    if(menu) {
        int m=menu-1; menu=0;
        if(x>=menu_x[m] && x<menu_x[m]+104 && y>=19 && y<19+18*lengths[m]) action(m,(y-19)/18);
        return;
    }
    status=0;
    if(y>=24 && y<44 && x>=3 && x<419) {
        int t=(x-3)/22;
        if((x-3)%22>18) return;
        if(t<=11) { tool=t; poly=0; }
        if(t==13 || t==14) reflect(t==14);
        return;
    }
    if(y>=48 && y<70) {
        if(x>=3 && x<98) brush=1+(x-3)/19;
        else if(x>=107 && x<152) pick_color();
        else if(x>=177 && x<291) { zoom_index=(x-177)/19; pan_x=pan_y=0; }
        return;
    }
    if(x>=VX && x<VX+VW && y>=VY+VH && y<H) { dragging=2; return; }
    if(y>=VY && y<VY+VH && x>=VX+VW && x<W) { dragging=3; return; }
    if(x>=VX && x<VX+VW && y>=VY && y<VY+VH) {
        int sx=pan_x+(x-VX)/zooms[zoom_index],sy=pan_y+(y-VY)/zooms[zoom_index];
        if(sx<width && sy<height) { dragging=1;stroke(sx,sy,1); }
    }
}
void editor_main(const char *arg) {
    if(!blank(640,400)) return;
    load_cursors();
    brush=1;
    if(*arg=='"') {
        unsigned n=count(arg);
        if(n>2 && n<=PATH_BYTES+1 && arg[n-1]=='"') {
            memcpy(edit,arg+1,n-2); edit[n-2]=0;
            arg=edit;
        }
    }
    if(*arg && (count(arg)>=PATH_BYTES || !load_file(arg))) status="Cannot open image";
    draw();
    while(!quit) {
        if(pick_pending()) {
            const char *path=pick_result();
            if(path) { if(!load_file(path)) status="Cannot open image"; draw(); }
        }
        /* EVENT_POINTER wakes for clicks. Sample motion on timeout too. */
        long ev=OS(15,7,(dragging || pick_pending())?2:5,0,0);
        if(ev&1) { keyboard(editor_key()); draw(); }
        if(!ev || (ev&6) || dragging) {
            unsigned long state=pointer_state();
            int xy=(int)state,buttons=state>>32,x=xy&65535,y=(unsigned)xy>>16;
            if(xy<0) { dragging=0; hover(-1,-1); continue; }
            int moved=hover(x,y);
            if((buttons&512) && !menu && !modal && tool==11 &&
               x>=VX && x<VX+VW && y>=VY && y<VY+VH) {
                sel=dragging=0;
                draw();
            } else if(buttons&256) { click(x,y); draw(); }
            else if(dragging==1) {
                int z=zooms[zoom_index],sx=clamp(pan_x+(x-VX)/z,0,width-1),sy=clamp(pan_y+(y-VY)/z,0,height-1);
                if(sx!=last_x || sy!=last_y || (tool==2 && (buttons&1))) { stroke(sx,sy,0); draw(); }
            }
            if(dragging==2) { pan_x=(x-VX)*width/VW-VW/(2*zooms[zoom_index]); draw(); }
            if(dragging==3) { pan_y=(y-VY)*height/VH-VH/(2*zooms[zoom_index]); draw(); }
            if(!dragging && moved && !(buttons&256)) draw();
            if(!(buttons&1)) dragging=0;
        }
    }
    for(int i=0;i<CURSOR_COUNT;++i) if(cursors[i]) OS(13,CURSOR_DELETE,cursors[i],0,0);
}
