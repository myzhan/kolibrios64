// Quark text viewer. Native adaptation of Leency's C-- Quark (GPLv2).
#include "../lib/gui.h"
#include "../lib/keyboard.h"
#include "../lib/gui/menu.h"
#include "../lib/fs.h"
#include "../lib/collection.h"
#include "../lib/obj/box_lib.h"
#include "../lib/obj/iconv.h"
#include "../lib/obj/libini.h"
#include "../lib/clipboard.h"
#include "../lib/obj/proc_lib.h"

char default_dir[]="/sys";
od_filter filter2 = {0, ""};
#include "../lib/patterns/simple_open_dialog.h"

proc_info Form;
scroll_bar scroll = {15,200,398,44,0,2,115,15,0,0xeeeeee,
    0xbbbbbb,0xeeeeee,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1};
int font_size, user_encoding, real_encoding, curcol_scheme;
#include "data.cmm"

#define TOOLBAR_H 38
#define STATUSBAR_H 20
#define SEARCH_H 34
#define FILE_LIMIT 2097152
enum { OPEN=2, FIND, PREV, NEXT, ZOOM_OUT, ZOOM_IN, CHARSET, THEME, REOPEN,
       INFO, COPY, GO, CLOSE_BAR, FOLDER, PATH_COPY, APP_FIRST=30 };
char path[4096], input[4096], query[64];
edit_box field = {390,75,43,0xffffff,0x94aece,0xffffff,0x777777,0,4095,#input};
addr source;
dword source_size;
struct TEXTBUF { addr p; dword len; } textbuf;
collection_int lines, found;
int first, visible, cols, cw, ch, style, bar, match_index, dragging;
dword caret, anchor;
const char *status;
bool details;
int menu_id;
enum { RMB_MENU=20 };
int clamp(int n,int low,int high) { return n<low ? low : n>high ? high : n; }
byte fold(byte c) {
    if (c>='A' && c<='Z') return c+32;
    if (c>=128 && c<144) return c+32;
    if (c>=144 && c<160) return c+80;
    if (c==240) return 241;
    return c;
}
void find_all() {
    found.count=0;
    match_index=-1;
    dword n=strlen(query);
    if (!n) return;
    for (dword i=0;i+n<=textbuf.len;) {
        dword j=0;
        while (j<n && fold(DSBYTE[textbuf.p+i+j])==fold(query[j])) j++;
        if (j==n) { found.add(i); i+=n; }
        else i++;
    }
}
int row_at(dword pos) {
    int lo=0, hi=(int)lines.count;
    while (lo+1<hi) {
        int mid=(lo+hi)/2;
        if (lines.get(mid)<=pos) lo=mid;
        else hi=mid;
    }
    return lo;
}
dword row_end(int row) {
    dword e=row+1<(int)lines.count ? lines.get(row+1) : textbuf.len;
    if (e>lines.get(row) && DSBYTE[textbuf.p+e-1]==10) e--;
    return e;
}
void reveal() {
    int y=row_at(caret);
    if (first>y) first=y;
    if (first+visible<=y) first=y-visible+1;
}
void Parse() {
    style=font_size%2 ? 0x90+font_size/2 : 0x80+font_size/2;
    cw=(font_size%2 ? 8 : 6)*(1+font_size/2);
    ch=(font_size%2 ? 16 : 9)*(1+font_size/2)+2;
    visible=(Form.height-TOOLBAR_H-STATUSBAR_H-(bar ? SEARCH_H : 0))/ch;
    cols=(Form.width-24)/cw;
    lines.count=0;
    lines.add(0);
    dword space=0;
    for (dword i=0;i<textbuf.len;i++) {
        byte c=DSBYTE[textbuf.p+i];
        if (c==10) { lines.add(i+1); space=0; continue; }
        if (i-lines.get_last()>=(dword)cols) {
            lines.add(space ? space : i);
            space=0;
        }
        if (c==' ') space=i+1;
    }
    reveal();
}
void EncodeToDos() {
    memmov(textbuf.p,source,source_size);
    DSBYTE[textbuf.p+source_size]=0;
    real_encoding=user_encoding;
    if (real_encoding==CH_AUTO) real_encoding=cmm_detect_charset((byte *)source,source_size);
    ChangeCharset(real_encoding,CH_CP866,textbuf.p);
    dword n=0;
    for (dword i=0;DSBYTE[textbuf.p+i];i++) {
        byte c=DSBYTE[textbuf.p+i];
        if (c==13) {
            if (DSBYTE[textbuf.p+i+1]==10) continue;
            c=10;
        }
        DSBYTE[textbuf.p+n++]=c==9 ? ' ' : c;
    }
    DSBYTE[textbuf.p+n]=0;
    textbuf.len=n;
    first=caret=anchor=0;
    Parse();
    find_all();
}
extern "C" long docpack_receive(const char *,addr,qword);
bool from_docpack;
bool LoadFile(char *name) {
    addr data=#intro;
    dword size=sizeof(intro)-1;
    bool snapshot=*name=='*';
    if (snapshot) {
        data=(addr)cmm_try_allocate(524288);
        if (!data) { status="Out of memory"; return false; }
        long n=docpack_receive(name,data,524288);
        if (n<=0) { free(data); status="IPC failed"; return false; }
        size=(dword)n;
    } else if (*name) {
        CmmFileInfo info;
        if (strlen(name)>=sizeof(path) || GetFileInfo(name,#info) || (info.attributes&0x18)) {
            status="Cannot open file"; return false;
        }
        if (info.size>FILE_LIMIT) { status="File exceeds 2 MiB"; return false; }
        size=(dword)info.size;
        data=(addr)cmm_try_allocate(size+1);
        if (!data || (size && ReadFile(0,size,data,name))) {
            free(data); status="Read failed"; return false;
        }
    }
    if (*name) {
        for (dword i=0;i<size;i++) if (!DSBYTE[data+i]) {
            free(data); status="Not a text file"; return false;
        }
    }
    addr p=(addr)cmm_try_allocate(size+1);
    if (!p) { if (*name) free(data); status="Out of memory"; return false; }
    if (source && source!=#intro) free(source);
    free(textbuf.p);
    textbuf.p=p;
    source=data;
    source_size=size;
    from_docpack=snapshot;
    if (snapshot) path[0]=0;
    else strcpy(#path,name);
    bar=0;
    query[0]=0;
    EncodeToDos();
    return true;
}
void prompt(int mode) {
    bar=mode;
    field.max=mode==OPEN ? 4095 : 63;
    field.flags=ed_focus+ed_always_focus+(mode==OPEN ? ed_utf8 : 0);
    edit_box_set_text stdcall (#field, mode==OPEN ? path : query);
    field.flags|=ed_select;
    field.pos=field.size;
    field.shift=0;
    Parse();
}
void search_step(int delta) {
    if (bar==FIND && !streq(input,query)) { if (strcpy(#query,#input)) find_all(); }
    if (!query[0]) { prompt(FIND); return; }
    if (!found.count) { status="No matches"; return; }
    if (match_index<0) match_index=delta>0 ? 0 : (int)found.count-1;
    else match_index=(match_index+delta+(int)found.count)%(int)found.count;
    caret=anchor=found.get(match_index);
    reveal();
}
void EventCopy() {
    if (anchor==caret) { status="No selection"; return; }
    dword a=anchor, b=caret;
    if (a>b) a >< b;
    status=cmm_call(13,131,textbuf.p+a,b-a,1) ? "Copy failed" : "Copied";
}
void EventShowFileInfo() {
    if (!path[0]) { details=!details; return; }
    char ss_param[4096];
    strcpy(#ss_param, "-p ");
    if (!strcpy(#ss_param+3, #path)) { status="Path too long"; return; }
    if (RunProgram("/PROGRAMS/EOLITE.BIN", #ss_param)<0) {
        details=!details;
        status="Cannot open properties";
    }
}
void EventOpenDialog() {
    int result=OpenDialog_start stdcall (#o_dialog);
    if (o_dialog.status) LoadFile(openfile_path);
    else if (result==NativeProc::UNAVAILABLE) {
        prompt(OPEN);
        status="Enter path manually";
    }
}
void action(int id) {
    status="";
    if (id==1) {
        GetProcessInfo(#Form,SelfInfo);
        SaveIniSettings();
        ExitProcess();
    }
    if (id==OPEN) EventOpenDialog();
    if (id==FIND) prompt(FIND);
    if (id==CLOSE_BAR) { bar=0; Parse(); }
    if (id==GO) {
        if (bar==OPEN) LoadFile(input);
        else search_step(1);
    }
    if (id==NEXT || id==PREV) search_step(id==NEXT ? 1 : -1);
    if (id==THEME) {
        menu_id=THEME;
        open_lmenu(258,30,MENU_TOP_LEFT,curcol_scheme+1,#color_scheme_names);
    }
    if (id==CHARSET) {
        menu_id=CHARSET;
        open_lmenu(Form.width-4,Form.height-6,MENU_BOT_RIGHT,user_encoding+1,
                   "UTF-8\nKOI8-RU\nCP1251\nCP1252\nISO8859-5\nCP866\nAUTO");
    }
    if (id==INFO) EventShowFileInfo();
    if (id==COPY) EventCopy();
    if (id==ZOOM_IN || id==ZOOM_OUT) {
        font_size=clamp(font_size+(id==ZOOM_IN ? 1 : -1),0,5);
        Parse();
    }
    if (id==REOPEN || id==PATH_COPY || id==FOLDER || id>=APP_FIRST) {
        if (!path[0]) { status="Open a file first"; return; }
        if (id==REOPEN) {
            menu_id=REOPEN;
            open_lmenu(426,30,MENU_TOP_LEFT,NULL,
                       "Tinypad\nCodeEdit\nWebView\nFB2Read\nHexView\nOther\nT_Edit");
        }
        if (id==PATH_COPY) { status=cmm_call(13,131,#path,strlen(path),0) ? "Copy failed" : "Path copied"; }
        if (id==FOLDER) RunProgram("/PROGRAMS/EOLITE.BIN",#path);
        if (id>=APP_FIRST) {
            if (id==APP_FIRST+5) {
                char open_param[4096];
                open_param[0]='~';
                if (!strcpy(#open_param+1,#path)) { status="Path too long"; return; }
                if (RunProgram("/SYS/@OPEN",#open_param)<0) status="Cannot launch";
                return;
            }
            const char *app="/PROGRAMS/TINYPAD.BIN";
            if (id==APP_FIRST+6) app="/PROGRAMS/T_EDIT.BIN";
            if (id==APP_FIRST+1) app="/PROGRAMS/CEDIT.BIN";
            if (id==APP_FIRST+2) app="/PROGRAMS/WEBVIEW.BIN";
            if (id==APP_FIRST+3) app="/PROGRAMS/FB2READ.BIN";
            if (id==APP_FIRST+4) app="/PROGRAMS/HEED.BIN";
            if (RunProgram(app,#path)<0) status="Cannot launch";
        }
    }
}
void EventMenuClick() {
    int choice=get_menu_click();
    if (!choice) return;
    int id=menu_id;
    menu_id=0;
    if (id==CHARSET) { user_encoding=choice-1; EncodeToDos(); }
    if (id==THEME) curcol_scheme=choice-1;
    if (id==REOPEN) action(APP_FIRST+choice-1);
    if (id==RMB_MENU) {
        if (choice==1) action(COPY);
        if (choice==2) action(FOLDER);
        if (choice==3) action(PATH_COPY);
    }
}
void button(int x,int y,int w,int id,const char *label) {
    DrawCaptButton(x,y,w,24,id,sc.work_button,sc.work_button_text,label);
}
int page_top() { return TOOLBAR_H+(bar ? SEARCH_H : 0); }
void draw_window() {
    dword *theme=color_schemes+curcol_scheme*6;
    DefineAndDrawWindow(Form.left,Form.top,Form.width,Form.height,0x34,theme[0],path[0]?path:from_docpack?"#DOCPACK - Quark":"Quark",0);
    int width=Form.width,height=Form.height;
    GetProcessInfo(#Form,SelfInfo);
    if (Form.width!=width || Form.height!=height) {
        // Preserve the first visible byte, including when the user scrolled
        // away from the caret. Selection and search offsets are byte based.
        dword top=lines.get(first);
        Parse();
        first=row_at(top);
        dragging=0;
    }
    DrawBar(0,0,Form.width,page_top(),sc.work);
    button(6,6,54,OPEN,"Open");
    button(64,6,54,INFO,"Info");
    button(122,6,32,ZOOM_OUT,"-");
    button(158,6,32,ZOOM_IN,"+");
    button(194,6,60,FIND,"Find");
    button(258,6,78,THEME,curcol_scheme?"Cosmos":"Dairy");
    button(340,6,82,CHARSET,charsets+10*user_encoding);
    button(426,6,78,REOPEN,"Reopen");
    button(508,6,54,COPY,"Copy");
    button(566,6,64,FOLDER,"Folder");
    if (bar) {
        WriteText(9,46,0x90,sc.work_text,bar==OPEN?"Path":"Find");
        edit_box_draw stdcall (#field);
        button(474,42,60,GO,bar==OPEN?"Open":"Next");
        if (bar==FIND) button(539,42,54,PREV,"Prev");
        button(598,42,32,CLOSE_BAR,"X");
    }
    int limit=(int)lines.count-visible;
    first=clamp(first,0,limit>0 ? limit : 0);
    dword lo=anchor, hi=caret;
    if (lo>hi) lo >< hi;
    dword m=0,end=found.count;
    while (m<end) {
        dword mid=(m+end)/2;
        if (found.get(mid)+strlen(query)<=lines.get(first)) m=mid+1;
        else end=mid;
    }
    char glyph[2];
    glyph[1]=0;
    for (int row=first;row<first+visible && row<(int)lines.count;row++) {
        int y=page_top()+(row-first)*ch;
        dword a=lines.get(row), b=row_end(row);
        for (dword i=a;i<b;i++) {
            int x=5+(int)(i-a)*cw;
            while (m<found.count && found.get(m)+strlen(query)<=i) m++;
            if (i>=lo && i<hi) DrawBar(x,y,cw,ch,theme[3]);
            else if (m<found.count && found.get(m)<=i)
                DrawBar(x,y,cw,ch,m==(dword)match_index ? theme[5] : theme[3]);
            glyph[0]=DSBYTE[textbuf.p+i];
            WriteText(x,y+1,style,theme[1],glyph);
        }
        if (caret>=a && caret<=b && row_at(caret)==row)
            DrawBar(3+(int)(caret-a)*cw,y,2,ch,theme[4]);
    }
    int bottom=Form.height-STATUSBAR_H;
    scroll.max_area=lines.count;
    scroll.cur_area=visible;
    scroll.position=first;
    scroll.start_x=Form.width-scroll.size_x;
    scroll.start_y=page_top();
    scroll.size_y=bottom-page_top();
    scroll.bckg_col=theme[0];
    scroll.frnt_col=scroll.line_col=theme[2];
    if (limit>0) scrollbar_v_draw(#scroll);
    else scroll.delta2=0;
    DrawBar(0,bottom,Form.width,STATUSBAR_H,sc.work);
    bottom+=2;
    WriteText(6,bottom,0x90,sc.work_text,details ? "Bytes" : "Line");
    WriteText(58,bottom,0x90,sc.work_text,itoa(details ? (int)source_size : row_at(caret)+1));
    WriteText(130,bottom,0x90,sc.work_text,charsets+10*real_encoding);
    WriteText(218,bottom,0x90,sc.work_text,"Matches");
    WriteText(286,bottom,0x90,sc.work_text,itoa((int)found.count));
    WriteText(356,bottom,0x90,sc.work_text,status);
}
void HandleKeyEvent() {
    @GetKeys();
    int k=key_scancode;
    bool ctrl=key_modifier&(KEY_LCTRL|KEY_RCTRL);
    bool shift=key_modifier&(KEY_LSHIFT|KEY_RSHIFT);
    if (k>=128 || !k) return;
    if (k==1) { action(bar ? CLOSE_BAR : 1); return; }
    if (k==61 && bar!=OPEN) { action(shift ? PREV : NEXT); return; }
    if (bar && k==28) { action(shift && bar==FIND ? PREV : GO); return; }
    if (ctrl) {
        if (k==38) { prompt(OPEN); return; }
        if (k==24) { action(OPEN); return; }
        if (k==33) { action(FIND); return; }
        if (k==23) { action(INFO); return; }
        if (k==18) { action(REOPEN); return; }
        if (k==15) { action(CHARSET); return; }
        if (k==72 || k==13) { action(ZOOM_IN); return; }
        if (k==80 || k==12) { action(ZOOM_OUT); return; }
    }
    if (bar && (field.flags&ed_focus)) { edit_box_key_c stdcall (#field,key_editbox); return; }
    if (ctrl && k==30) { anchor=0; caret=textbuf.len; reveal(); return; }
    if (ctrl && k==46) { action(COPY); return; }
    int row=row_at(caret);
    int col=(int)(caret-lines.get(row));
    if (k==75 && caret) caret--;
    else if (k==77 && caret<textbuf.len) caret++;
    else if (k==71) caret=ctrl ? 0 : lines.get(row);
    else if (k==79) caret=ctrl ? textbuf.len : row_end(row);
    else if (k==72 || k==80 || k==73 || k==81) {
        row=clamp(row+(k==72 ? -1 : k==80 ? 1 : k==73 ? -visible : visible),0,(int)lines.count-1);
        caret=lines.get(row)+col;
        if (caret>row_end(row)) caret=row_end(row);
    } else return;
    if (!shift) anchor=caret;
    reveal();
}
void HandleMouseEvent() {
    mouse.get();
    if ((mouse.key&MOUSE_RIGHT) && mouse.up && mouse.y>=page_top() && mouse.y<Form.height-STATUSBAR_H) {
        dragging=0;
        menu_id=RMB_MENU;
        open_lmenu(mouse.x,mouse.y,MENU_TOP_LEFT,NULL,#rmb_menu);
        return;
    }
    if (mouse.vert) { first+=mouse.vert*7; return; }
    if (bar && (field.flags&ed_mouse_on)) { edit_box_mouse stdcall (#field); return; }
    if (mouse.down) {
        dragging=0;
        if (mouse.y<page_top()) {
            if (bar) edit_box_mouse stdcall (#field);
            return;
        }
        if (mouse.y>=Form.height-STATUSBAR_H) return;
        field.flags&=ed_utf8;
        if (mouse.lkm && mouse.x<scroll.start_x) dragging=1;
    }
    if (!dragging && scroll.max_area>scroll.cur_area) {
        scrollbar_v_mouse(#scroll);
        first=scroll.position;
        return;
    }
    if (!mouse.lkm || mouse.up) { dragging=0; return; }
    if (!dragging) return;
    int row=clamp(first+(mouse.y-page_top())/ch,0,(int)lines.count-1);
    caret=lines.get(row)+clamp((mouse.x-5+cw/2)/cw,0,cols);
    if (caret>row_end(row)) caret=row_end(row);
    if (mouse.down) anchor=caret;
    reveal();
}
void main(char *param) {
    sc.get();
    LoadIniSettings();
    load_dll(Proc_lib, #OpenDialog_init,0);
    OpenDialog_init stdcall (#o_dialog);
    font_size=clamp(font_size,0,5);
    user_encoding=clamp(user_encoding,0,CH_AUTO);
    curcol_scheme=clamp(curcol_scheme,0,1);
    // Work-area coordinates have inclusive endpoints. A saved window
    // from a larger desktop may no longer fit at its old position.
    int top=GetClientTop(),bottom=GetClientHeight()+1;
    int width=screen.w,height=bottom-top-skin_h;
    if (width<640) width=640;
    if (height<250) height=250;
    Form.width=clamp(Form.width,640,width);
    Form.height=clamp(Form.height,250,height);
    Form.left=clamp(Form.left,0,width-Form.width);
    Form.top=clamp(Form.top,top,top+height-Form.height);
    status="";
    if (!LoadFile(param) && !LoadFile((char *)"")) ExitProcess();
    EnableWindowResize(640,250);
    SetEventMask(EVM_REDRAW+EVM_KEY+EVM_BUTTON+EVM_MOUSE);
    loop() {
        switch (WaitEvent()) {
            case evKey: HandleKeyEvent(); break;
            case evButton: action(GetButtonID()); break;
            case evMouse: HandleMouseEvent(); break;
            case evReDraw: sc.get(); EventMenuClick(); break;
            default: continue;
        }
        draw_window();
    }
}
