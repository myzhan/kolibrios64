// lib/gui/menu.h and menu/menu.c. Own a copy of the text because callers
// can rebuild it while a popup is visible. Separators have no result ID.
#ifndef NULL
#define NULL 0
#endif
enum { MENU_TOP_LEFT, MENU_TOP_RIGHT, MENU_BOT_LEFT, MENU_BOT_RIGHT };
enum { CMM_ITEM_H=24, CMM_SEP_H=4, CMM_MARGIN=13 };
typedef struct { char *name,*key; int top; } CmmMenuItem;
static struct {
    char text[4096];
    CmmMenuItem items[128];
    int x,y,w,h,count,current,scroll,result;
} cmm_popup;

static void cmm_menu_select(int index) {
    cmm_popup.current=index;
    int y=cmm_popup.items[index].top;
    if (y<cmm_popup.scroll) cmm_popup.scroll=y;
    if (y+CMM_ITEM_H>cmm_popup.scroll+cmm_popup.h-4)
        cmm_popup.scroll=y+CMM_ITEM_H+4-cmm_popup.h;
    cmm_dirty=1;
}
static int cmm_menu_anchor(int point,int size,int limit,int reverse) {
    if (point<=0) return 0;
    if (reverse) point-=size;
    if (point<0) return 0;
    return point>limit-size ? limit-size : point;
}
static void cmm_open_lmenu(int x,int y,int position,int selected,const char *text) {
    cmm_popup.count=cmm_popup.scroll=cmm_popup.result=0;
    if (!text || frame_w<32 || frame_h<CMM_ITEM_H+4) return;
    unsigned n=0;
    while (text[n]) {
        if (n>=sizeof(cmm_popup.text)-1) return;
        cmm_popup.text[n]=text[n];
        ++n;
    }
    cmm_popup.text[n]=0;
    int rows=0,height=0,names=0,keys=0;
    char *p=cmm_popup.text;
    while (*p) {
        char *name=p,*key=0;
        while (*p && *p!='\r' && *p!='\n') {
            if (*p=='|' && !key) { *p=0; key=p+1; }
            ++p;
        }
        while (*p=='\r' || *p=='\n') *p++=0;
        if (!*name) continue;
        if (name[0]=='-' && !name[1]) { height+=CMM_SEP_H; continue; }
        if (rows==(int)(sizeof(cmm_popup.items)/sizeof(cmm_popup.items[0]))) return;
        cmm_popup.items[rows++]=(CmmMenuItem){name,key,height};
        height+=CMM_ITEM_H;
        int a=(int)cmm_length(name),b=(int)cmm_length(key);
        if (a>names) names=a;
        if (b>keys) keys=b;
    }
    if (!rows) return;
    int width=2*CMM_MARGIN+4+8*(names+(keys?keys+2:0));
    cmm_popup.w=width>(int)frame_w ? (int)frame_w : width;
    cmm_popup.h=height+4>frame_h ? frame_h : height+4;
    cmm_popup.x=cmm_menu_anchor(x,cmm_popup.w,(int)frame_w,position&1);
    cmm_popup.y=cmm_menu_anchor(y,cmm_popup.h,frame_h,position&2);
    // Ignore motion before opening, so a stationary pointer cannot
    // override a keyboard selection. This never drains a press.
    cmm_call(15,CMM_POINTER_MOVE,0,0,0);
    cmm_popup.count=rows;
    cmm_menu_select(selected>0 && selected<=rows ? selected-1 : 0);
}
#ifdef CMM_MENU
extern qword cmm_menu_geometry(void);
extern int cmm_menu_result(long pid);
static long menu_process_id;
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
#else
#define cmm_launch_lmenu cmm_open_lmenu
#endif
#define open_lmenu(x,y,pos,sel,text) cmm_launch_lmenu((x),(y),(pos),(int)(addr)(sel),(const char *)(text))
static int get_menu_click(void) {
    int result=cmm_popup.result;
    cmm_popup.result=0;
    return result;
}
static void cmm_menu_draw(void) {
    int x=cmm_popup.x,y=cmm_popup.y,w=cmm_popup.w,h=cmm_popup.h;
    DrawBar(x,y,w,h,sc.work);
    DrawRectangle3D(x,y,w-1,h-1,sc.work_light,sc.work_dark);
    int end=0;
    for (int i=0;i<cmm_popup.count;++i) {
        CmmMenuItem item=cmm_popup.items[i];
        int top=y+2+item.top-cmm_popup.scroll;
        if (item.top>end && top>=y+6 && top<y+h-2)
            DrawBar(x+4,top-2,w-8,1,sc.work_dark);
        end=item.top+CMM_ITEM_H;
        if (top<y+2 || top+CMM_ITEM_H>y+h-2) continue;
        int active=i==cmm_popup.current;
        if (active) DrawBar(x+2,top,w-4,CMM_ITEM_H,sc.work_button);
        WriteText(x+CMM_MARGIN,top+4,0x90,active?sc.work_button_text:sc.work_text,item.name);
        if (item.key) WriteText(x+w-CMM_MARGIN-8*(int)cmm_length(item.key),top+4,
                                0x90,active?sc.work_button_text:sc.work_graph,item.key);
    }
}
// Consume menu input before the underlying buttons. Redraw gives the
// caller a chance to take the one-based result, including on cancellation.
static void cmm_menu_event(long events) {
    int index=cmm_popup.current,count=cmm_popup.count;
    if (events&CMM_FOCUS_LOST) {
        cmm_popup.count=cmm_popup.result=0;
        return;
    }
    if (events&(6|CMM_POINTER_MOVE)) {
        cmm_mouse_get();
        int press=mouse.buttons&0x700;
        if (!press && !(events&CMM_POINTER_MOVE)) return;
        int x=mouse.x-cmm_popup.x,y=mouse.y-cmm_popup.y-2;
        if ((!press || (press&0x100)) && x>=2 && x<cmm_popup.w-2 && y>=0 && y<cmm_popup.h-4) {
            for (int i=0;i<count;++i) {
                int top=cmm_popup.items[i].top-cmm_popup.scroll;
                if (top>=0 && top+CMM_ITEM_H<=cmm_popup.h-4 && y>=top && y<top+CMM_ITEM_H) {
                    if (!press) { cmm_menu_select(i); return; }
                    cmm_popup.result=i+1;
                    break;
                }
            }
            if (!cmm_popup.result) return;
        }
        if (!press) return;
    } else if (events&8) {
        int delta=(int)cmm_call(13,50,0,0,0);
        cmm_menu_select((index+count+delta%count)%count);
        return;
    } else {
        switch (GetKeyScancode()) {
            case 1: break;
            case 28: cmm_popup.result=index+1; break;
            case 71: cmm_menu_select(0); return;
            case 79: cmm_menu_select(count-1); return;
            case 72: cmm_menu_select((index+count-1)%count); return;
            case 80: cmm_menu_select((index+1)%count); return;
            default: return;
        }
    }
    cmm_popup.count=0;
}
