// System X-Tree File Browser by Pavlushin Evgeni, native port of
// programs/other/outdated/sysxtree/sysxtree.asm and xtreeinf.txt.
#include "common/dirent.h"
#include "common/file-transfer.h"
#include "sortdir/utf8.h"
#include "libs-v2/fs.h"
typedef struct { long status; U64 extra; } Reply;
extern Reply native_call(long,long,long,long,long,long);
#define CALL(n,a,b,c,d,e) native_call(n,a,(long)(b),(long)(c),(long)(d),(long)(e))
#define OS(n,a,b,c,d) CALL(n,a,b,c,d,0).status
enum { WIDTH=640, HEIGHT=460, ROWS=19, CAP=4096, DIR=16, BLUE=0x244f88 };
static char path[CAP], target[CAP], edit[CAP];
static const char *message;
static Dirent *items,**order;
static unsigned total,selected,top,mode,editing,cursor;
extern U64 media_generation(void);
static U64 generation;
static __typeof__(&fs_get_entries_count) count_entries;
static __typeof__(&fs_open) open_path;

static unsigned length(const char *s) {
    unsigned n=0;
    while(s[n]) n++;
    return n;
}
static int join(char *out,const char *base,const char *name) {
    unsigned i=0;
    while(base[i]) {
        if(i>=CAP-1) return 0;
        out[i]=base[i];
        i++;
    }
    if(*name && i && out[i-1]!='/') {
        if(i>=CAP-1) return 0;
        out[i++]='/';
    }
    while(*name) {
        if(i>=CAP-1) return 0;
        out[i++]=*name++;
    }
    out[i]=0;
    return 1;
}
enum { BROWSER, OPEN_FILE, SAVE_FILE, PICK_DIR };
enum { LOCATION=1, FILENAME, CONFIRM };
static unsigned dialog,done;
static U64 writer;
static const char *extensions;
extern int valid_filter(const char *);
extern long send_path(U64,const char *,U64);
static int request(const char *args) {
    if(!args || *args!='@') return 1;
    static const char selectors[]="@pipe:@save:@dirp:";
    for(unsigned i=0;i<3;i++) {
        unsigned j=0;
        while(j<6 && args[j]==selectors[i*6+j]) j++;
        if(j==6) { dialog=i+1; break; }
    }
    if(!dialog) return 0;
    args+=6;
    while(*args>='0' && *args<='9') {
        unsigned digit=*args++-'0';
        if(writer>(__LONG_MAX__-digit)/10) return 0;
        writer=writer*10+digit;
    }
    if(!writer) return 0;
    if(!*args) return 1;
    if(dialog!=OPEN_FILE || *args++!=' ' || valid_filter(args)<0) return 0;
    extensions=args;
    return 1;
}
static unsigned fold(unsigned c) {
    return c>='A' && c<='Z'?c+32:c;
}
static int visible(const Dirent *e) {
    if(e->attr&DIR) return 1;
    if(dialog==PICK_DIR) return 0;
    if(!extensions || !*extensions) return 1;
    SortName suffix=sort_suffix((SortName)e->name);
    const char *p=extensions;
    while(*p) {
        unsigned i=0;
        while(p[i] && p[i]!=',' && fold(p[i])==fold(suffix[i])) i++;
        if(!suffix[i] && (!p[i] || p[i]==',')) return 1;
        while(*p && *p!=',') p++;
        if(*p) p++;
    }
    return 0;
}
static int physical(const char *s) {
    return s[0]>='0' && s[0]<='9' && s[1]==':' && s[2]=='/';
}
// Keep the trailing slash on volume roots, including mounted image partitions.
static unsigned root_length(const char *s) {
    if(physical(s)) return 3;
    if(s[0]=='/' && s[1]=='t' && s[2]=='m' && s[3]=='p' &&
       s[4]>='0' && s[4]<='9' && s[5]=='/') return 6;
    if(s[0]=='/' && s[1]=='v' && s[2]=='d' && s[3]>='0' && s[3]<='7' &&
       s[4]=='/' && s[5]>='1' && s[5]<='4' && s[6]=='/') return 7;
    return 1;
}
static void trim_path(char *s) {
    unsigned n=length(s),root=root_length(s);
    while(n>root && s[n-1]=='/') s[--n]=0;
}

extern unsigned physical_volumes(unsigned *removable);
static char volumes[52][8],disk_label[385];
static unsigned volume_count,volume_start,current,removable,help;
enum { VISIBLE=5 };
static void discover(void) {
    unsigned disks=physical_volumes(&removable);
    long tmp=OS(13,73,0,0,0),images=OS(13,74,4,0,0);
    volume_count=0;
    for(unsigned i=0;i<10;i++) if(disks&(1u<<i)) {
        char *v=volumes[volume_count++];
        v[0]='0'+i; v[1]=':'; v[2]='/'; v[3]=0;
    }
    for(unsigned i=0;i<10;i++) if(tmp>=0 && (tmp&(1u<<i))) {
        char *v=volumes[volume_count++];
        join(v,"/tmp0/",""); v[4]='0'+i;
    }
    for(unsigned i=0;i<32;i++) if(images>=0 && (images&(1u<<i))) {
        char *v=volumes[volume_count++];
        join(v,"/vd0/1/",""); v[3]='0'+i/4; v[5]='1'+i%4;
    }
    long id=OS(12,0x32504d56,path,0,0);
    current=volume_count;
    for(unsigned i=0;i<volume_count;i++)
        if(id>=0 && id==OS(12,0x32504d56,volumes[i],0,0)) { current=i; break; }
    volume_start=current<volume_count?current/VISIBLE*VISIBLE:0;
    if(OS(13,119,path,disk_label,sizeof disk_label)<=0) disk_label[0]=0;
}
static int before(Dirent *a,Dirent *b) {
    if((a->attr^b->attr)&DIR) return a->attr&DIR;
    return sort_utf8((SortName)a->name,(SortName)b->name,
                     mode==6?a->size:a->modified,mode==6?b->size:b->modified,mode)<0;
}
// Shell sort pointers so long UTF-8 names remain tied to their records.
static void sort(void) {
    Dirent *cursor=total?order[selected]:0;
    for(unsigned gap=total/2;gap;gap/=2)
        for(unsigned i=gap;i<total;i++) {
            Dirent *e=order[i];
            unsigned j=i;
            while(j>=gap && before(e,order[j-gap])) {
                order[j]=order[j-gap];
                j-=gap;
            }
            order[j]=e;
        }
    for(unsigned i=0;i<total;i++) if(order[i]==cursor) selected=i;
}
static int read_folder(const char *next) {
    message="Cannot read directory";
    U64 observed=media_generation();
    long n=count_entries(next);
    if(n<0 || n>(64<<20)/(long)(sizeof(Dirent)+sizeof(Dirent*))) return 0;
    unsigned shown=0;
    Dirent *rows=0;
    Dirent **index=0;
    if(n) {
        long addr=OS(10,48,n*(sizeof(Dirent)+sizeof(Dirent*)),0,0);
        if(addr<=0) { message="Not enough memory"; return 0; }
        rows=(Dirent*)addr;
        index=(Dirent**)(rows+n);
        for(unsigned i=0;i<n;) {
            unsigned batch=n-i>8?8:n-i;
            Reply r=CALL(11,32,next,rows+i,batch,i);
            if(r.status<0 || !r.extra || r.extra>batch) {
                OS(10,49,rows,0,0);
                return 0;
            }
            for(unsigned j=0;j<r.extra;j++,i++) {
                if(!*rows[i].name) alias_name(rows[i].name,rows[i].raw_name);
                if(visible(rows+i)) index[shown++]=rows+i;
            }
        }
    }
    if(observed!=media_generation()) {
        if(rows) OS(10,49,rows,0,0);
        message="Media changed. F12 to refresh.";
        return 0;
    }
    generation=observed;
    if(items) OS(10,49,items,0,0);
    items=rows;
    order=index;
    total=shown;
    selected=top=0;
    join(path,next,"");
    discover();
    sort();
    selected=0;
    message=0;
    return 1;
}
static void box(int x,int y,int w,int h,unsigned color) {
    OS(13,157,(x<<16)|w,(y<<16)|h,color);
}
extern void draw_label(unsigned,unsigned,const char *,unsigned);
static void text(int x,int y,const char *s,unsigned color,unsigned limit) {
    unsigned n=0;
    const char *start=s;
    while(*s && n<limit) {
        if((*s++&192)!=128) n++;
    }
    if(n) draw_label((x<<16)|y,0x30000000U|color,start,n);
}
static void value(int x,int y,U64 v,unsigned ink) {
    char buf[21];
    unsigned i=20;
    buf[i]=0;
    do { buf[--i]='0'+v%10; v/=10; } while(v);
    text(x-8*(20-i),y,buf+i,ink,20);
}
extern const void *xtree_image(unsigned offset);
static void image(unsigned x,unsigned y,unsigned w,unsigned h,unsigned offset) {
    CALL(13,154,xtree_image(offset),(w<<16)|h,(x<<16)|y,24);
}
enum { HD, RAM, FOLDER, DATA, DELETED, MEDIA, TEXT, SOURCE, PROGRAM, CD,
       ICON_SIZE=12*9*3, TOOLS=10*ICON_SIZE, TOOL_SIZE=22*16*3 };
static unsigned file_type(const Dirent *e) {
    if(e->attr&DIR) return FOLDER;
    SortName ext=sort_suffix((SortName)e->name);
#define IS(s) (!sort_text(ext,(SortName)s))
    if(!*ext || IS("bin") || IS("exe")) return PROGRAM;
    if(IS("asm") || IS("inc") || IS("ini") || IS("conf")) return SOURCE;
    if(IS("txt") || IS("log") || IS("rtf")) return TEXT;
    if(IS("bmp") || IS("jpg") || IS("jpeg") || IS("gif") || IS("png") ||
       IS("ico") || IS("wav") || IS("mid") || IS("mp3") || IS("xm")) return MEDIA;
    return DATA;
#undef IS
}
static void toolbar(void) {
    for(unsigned i=0;i<9;i++) image(8+i*22,400,22,16,TOOLS+i*TOOL_SIZE);
    for(unsigned i=0;i<VISIBLE && volume_start+i<volume_count;i++) {
        unsigned k=volume_start+i,x=215+78*i;
        const char *v=volumes[k];
        unsigned type=physical(v)?((removable&(1u<<(v[0]-'0')))?CD:HD):v[1]=='t'?RAM:HD;
        box(x,398,76,21,k==current?BLUE:0xf1f1f1);
        image(x+3,404,12,9,type*ICON_SIZE);
        text(x+17,401,v,k==current?0xffffff:0,7);
    }
    if(volume_count>VISIBLE) text(613,401,">",0,1);
    if(*disk_label) text(200,32,disk_label,0x446666,22);
}
// Original scrolltest and Draw Scroll Box, adapted to 18-pixel rows.
enum { BAR_X=625, BAR_Y=52, BAR_W=8, BAR_H=ROWS*18, ARROW=9, TRACK=BAR_H-2*ARROW };
static int dragging,grab;
static unsigned thumb_height(void) {
    unsigned h=TRACK*ROWS/total;
    return h<5?5:h;
}
static unsigned thumb_y(void) {
    return BAR_Y+ARROW+top*(TRACK-thumb_height())/(total-ROWS);
}
static void draw_scrollbar(void) {
    box(BAR_X,BAR_Y,BAR_W,BAR_H,0x778877);
    box(BAR_X,BAR_Y,BAR_W,ARROW,0x224422);
    box(BAR_X,BAR_Y+BAR_H-ARROW,BAR_W,ARROW,0x224422);
    for(int i=0;i<4;i++) {
        box(BAR_X+3-i,BAR_Y+2+i,1+i*2,1,0xffffff);
        box(BAR_X+3-i,BAR_Y+BAR_H-3-i,1+i*2,1,0xffffff);
    }
    box(BAR_X,thumb_y(),BAR_W,thumb_height(),0x335533);
}
static void scroll_to(long first) {
    if(total<=ROWS) return;
    if(first<0) first=0;
    if(first>total-ROWS) first=total-ROWS;
    selected=first+(selected-top);
    top=first;
}
static void drag_scroll(int y) {
    int travel=TRACK-thumb_height();
    int pos=y-BAR_Y-ARROW-grab;
    scroll_to(((long)pos*(total-ROWS)+travel/2)/travel);
}
static void press_scroll(int y) {
    if(y<BAR_Y+ARROW) scroll_to((long)top-1);
    else if(y>=BAR_Y+BAR_H-ARROW) scroll_to(top+1);
    else {
        int h=thumb_height();
        grab=y-(int)thumb_y();
        if(grab<0 || grab>=h) {
            grab=h/2;
            drag_scroll(y);
        }
        dragging=1;
    }
}

static unsigned previous_char(unsigned pos) {
    if(pos) do { pos--; } while(pos && (edit[pos]&192)==128);
    return pos;
}
static unsigned next_char(unsigned pos) {
    if(edit[pos]) do { pos++; } while((edit[pos]&192)==128);
    return pos;
}
static void edit_key(unsigned scan,unsigned key) {
    unsigned n=length(edit);
    if(scan==0x14b) cursor=previous_char(cursor);
    else if(scan==0x14d) cursor=next_char(cursor);
    else if(scan==0x147) cursor=0;
    else if(scan==0x14f) cursor=n;
    else if(scan==14 || scan==0x153) {
        unsigned end=scan==14?cursor:next_char(cursor);
        if(scan==14) cursor=previous_char(cursor);
        for(unsigned i=cursor;end<=n;i++,end++) edit[i]=edit[end];
    } else if(key>=32 && key<127 && n<CAP-1) {
        for(unsigned i=n+1;i>cursor;i--) edit[i]=edit[i-1];
        edit[cursor++]=key;
    }
}
// sysxtree.asm browser menus. The original dialogs omit the menu bar.
enum { FILE_MENU=1, VIEW_MENU, INFO_MENU, MENU_X=6, MENU_W=56, POP_W=120,
       POP_Y=27, ITEM_H=20, PATH_X=MENU_X+3*MENU_W };
static unsigned menu,highlight;
static const unsigned menu_count[]={0,6,4,2};
static const char menu_names[][5]={"","File","View","Info"};
static const char menu_items[][6][12]={
    {""},
    {"Open","Copy","Paste","Delete","Tinypad","Exit"},
    {"Name sort","Ext. sort","Size sort","Date sort"},
    {"Help","About"}
};
static const unsigned sort_modes[]={0,2,6,4};
static int disabled(unsigned m,unsigned row) {
    // Original delete_file is a stub. Never dispatch it as a file operation.
    return m==FILE_MENU && (row==3 || (!total && (row==0 || row==1 || row==4)));
}
static unsigned menu_x(unsigned m) {
    return MENU_X+(m-1)*MENU_W;
}
static void draw_menus(void) {
    for(unsigned i=FILE_MENU;i<=INFO_MENU;i++) {
        unsigned x=menu_x(i);
        box(x,5,MENU_W-2,22,menu==i?BLUE:0xf1f1f1);
        text(x+11,8,menu_names[i],menu==i?0xffffff:0,4);
    }
    if(!menu) return;
    unsigned x=menu_x(menu);
    box(x,POP_Y,POP_W,2+ITEM_H*menu_count[menu],0x224422);
    for(unsigned i=0;i<menu_count[menu];i++) {
        unsigned y=POP_Y+1+i*ITEM_H;
        int active=highlight==i;
        unsigned ink=disabled(menu,i)?0x888888:active?0xffffff:0;
        box(x+1,y,POP_W-2,ITEM_H,active?BLUE:0xffffff);
        if(menu==VIEW_MENU && mode==sort_modes[i]) text(x+5,y+2,"*",ink,1);
        text(x+18,y+2,menu_items[menu][i],ink,11);
    }
}
static void draw(void) {
    if(selected<top) top=selected;
    if(selected>=top+ROWS) top=selected-ROWS+1;
    box(0,0,WIDTH,HEIGHT,0xd4d0c8);
    unsigned left=dialog || editing?6:PATH_X;
    unsigned cells=(634-left-8)/8;
    box(left,5,634-left,22,0xffffff);
    const char *url=editing?edit:path;
    unsigned off=editing?cursor:length(url);
    off=off>=cells?off-cells+1:0;
    while((url[off]&192)==128) off++;
    text(left+4,8,url+off,editing?0x990000:0,cells);
    if(editing && editing!=CONFIRM) {
        unsigned col=0;
        for(unsigned i=off;i<cursor;i++) if((edit[i]&192)!=128) col++;
        box(left+3+8*col,7,1,17,0x990000);
    }
    text(10,32,mode==0?"[Name]":"Name",0,8);
    text(100,32,mode==2?"[Extension]":"Extension",0,11);
    text(404,32,mode==6?"[Size]":"Size",0,10);
    text(535,32,mode==4?"[Date]":"Date",0,10);
    box(6,52,628,ROWS*18,0xffffff);
    for(unsigned i=top;i<total && i<top+ROWS;i++) {
        int y=52+(i-top)*18;
        unsigned ink=i==selected?0xffffff:0;
        Dirent *e=order[i];
        unsigned type=file_type(e);
        if(i==selected) box(6,y,628,18,BLUE);
        else ink=type==FOLDER?0x006666:type==PROGRAM?0x008866:type==MEDIA?0x226688:
                 type==TEXT || type==SOURCE?0x446666:0x888888;
        image(10,y+4,12,9,type*ICON_SIZE);
        if(e->attr&DIR) {
            text(443,y+1,"<DIR>",ink,5);
        } else value(483,y+1,e->size,ink);
        text(30,y+1,e->name,ink,36);
        if(e->modified>>16) {
            unsigned d=e->modified>>16;
            value(553,y+1,1980+(d>>9),ink);
            text(554,y+1,"/  /",ink,4);
            value(578,y+1,(d>>5)&15,ink);
            value(602,y+1,d&31,ink);
        }
    }
    if(total>ROWS) draw_scrollbar();
    toolbar();
    text(8,431,editing==CONFIRM?"Existing file. Enter to confirm replacement, Esc to cancel":
         editing==FILENAME?(message?message:"Enter filename above, then Enter to select or Esc to cancel"):
         editing?"Enter open    Esc cancel":message?message:
         dialog==SAVE_FILE?"F4 New name   Enter Select   Esc Cancel":
         dialog==OPEN_FILE?"Enter Open   Esc Cancel":
         dialog==PICK_DIR?"Enter Browse   F4 Choose current folder   Esc Cancel":
         "F1 Help  F2 Sort  F3 View  F5 Copy  F6 Paste  F7 Disk  F12 Refresh  Tab Path",0,78);
    if(!dialog && !editing) draw_menus();
    if(help) {
        box(90,130,460,148,BLUE);
        box(92,132,456,144,0xffffff);
        image(108,148,51,51,TOOLS+9*TOOL_SIZE);
        text(178,148,"SYSTEM X-TREE   Pavlushin Evgeni",BLUE,42);
        if(help==2) {
            text(178,173,"System X-Tree 84 for KolibriOS",0,44);
            text(178,194,"Original browser by Pavlushin Evgeni",0,44);
            text(178,215,"Native x86-64 port",0,44);
        } else {
            text(178,173,"Enter open    Backspace parent    Tab path",0,44);
            text(178,194,"F2 sort   F3 view   F5 copy   F6 paste",0,44);
            text(178,215,"F7 next volume  F11 edit path  F12 refresh",0,44);
        }
        text(178,245,"Press any key or click to return",BLUE,44);
    }
}
static void up(void) {
    join(target,path,"");
    unsigned i=length(target),root=root_length(target);
    while(i>root && target[i-1]!='/') i--;
    if(i>root) i--;
    target[i]=0;
    read_folder(target);
}
static void select_volume(unsigned i) {
    if(i>=volume_count) return;
    if(!read_folder(volumes[i])) discover();
}
// The chooser only returns a path. The caller owns any subsequent write.
static void choose(const char *s) {
    if(generation!=media_generation()) { message="Media changed. F12 to refresh."; editing=0; return; }
    unsigned bytes=length(s)+1;
    if(send_path(writer,s,bytes)==bytes) done=1;
    else { message="Cannot return path to caller"; editing=0; }
}
static void save_selection(int confirm) {
    unsigned n=ft_name(edit,CAP);
    if(!n || edit[0]==' ' || edit[n-1]==' ' || edit[n-1]=='.' || !join(target,path,edit)) {
        message="Invalid filename"; editing=FILENAME; return;
    }
    for(unsigned i=0;i<n;i++) if(edit[i]=='*' || edit[i]=='?' || edit[i]=='<' ||
        edit[i]=='>' || edit[i]=='|' || edit[i]=='"') {
        message="Invalid filename"; editing=FILENAME; return;
    }
    U64 info[8];
    long rc=ft_stat(target,info);
    if(rc==-3) choose(target);
    else if(rc || (info[1]&(DIR|1))) { editing=FILENAME; message="Cannot replace target"; }
    else if(confirm) choose(target);
    else editing=CONFIRM;
}
static void action(unsigned scan) {
    if(dialog && (scan==0x3f || scan==0x40)) return;
    if(scan==0x3e && dialog==SAVE_FILE) {
        editing=FILENAME; cursor=0; edit[0]=0; message=0; return;
    }
    if(scan==0x3e && dialog==PICK_DIR) { choose(path); return; }
    if(scan==0x3b) help=1;
    else if(scan==0x41) {
        discover();
        if(volume_count) select_volume(current+1<volume_count?current+1:0);
    } else if(scan==0x3c) {
        mode=mode==0?2:mode==2?6:mode==6?4:0;
        sort();
    } else if(scan==0x58) { if(!read_folder(path)) discover(); }
    else if(scan==14) up();
    else if(scan==15 || scan==0x57) { join(edit,path,""); cursor=length(edit); editing=LOCATION; }
    else if(scan==0x40) {
        const char *result=ft_snapshot(media_generation());
        if(!result && transfer->op!=FT_COPY) result="F6 accepts copied files only";
        if(!result && generation!=media_generation()) result="Media changed. F12 to refresh.";
        if(!result) {
            result=ft_execute(path,generation);
            if(!read_folder(path)) return;
        }
        message=result;
    } else if(total) {
        if(scan==0x148 || scan==0x149) {
            unsigned step=scan==0x148?1:ROWS;
            selected=selected>step?selected-step:0;
        } else if(scan==0x150 || scan==0x151) {
            selected+=scan==0x150?1:ROWS;
            if(selected>=total) selected=total-1;
        } else if(scan==0x147) selected=0;
        else if(scan==0x14f) selected=total-1;
        else if(scan==28 || scan==0x3d || scan==0x3f) {
            Dirent *e=order[selected];
            if(!join(target,path,e->name)) { message="Path too long"; return; }
            if(generation!=media_generation()) { message="Media changed. F12 to refresh."; return; }
            if(scan==0x3f) {
                if(!ft_begin(path,FT_COPY,generation)) { message="Cannot start file list"; return; }
                message=ft_add(e->name,e->size,e->modified,e->attr);
                if(!message) message=ft_push(transfer,ft_used)?"Clipboard full":"F6 to paste in destination directory";
            }
            else if(e->attr&DIR) read_folder(target);
            else if(scan==28 && dialog==OPEN_FILE) choose(target);
            else if(scan==28 && dialog==SAVE_FILE) {
                join(edit,e->name,""); cursor=length(edit); save_selection(0);
            }
            else if((scan==0x3d?OS(10,26,"/PROGRAMS/TINYPAD.BIN",target,0):open_path(target))<0)
                message="Cannot open file";
        }
    }
}
static void show_menu(unsigned m) {
    menu=m;
    highlight=0;
    while(menu && disabled(menu,highlight)) highlight++;
}
static void choose_item(unsigned row) {
    unsigned m=menu;
    if(row>=menu_count[m] || disabled(m,row)) return;
    menu=0;
    if(m==FILE_MENU) {
        static const unsigned scans[]={28,0x3f,0x40,0,0x3d};
        if(row==5) done=1;
        else action(scans[row]);
    } else if(m==VIEW_MENU) {
        mode=sort_modes[row];
        sort();
    } else help=row+1;
}
static int menu_click(unsigned x,unsigned y) {
    if(dialog || editing) return 0;
    if(y>=5 && y<POP_Y && x>=MENU_X && x<PATH_X) {
        unsigned m=1+(x-MENU_X)/MENU_W;
        show_menu(menu==m?0:m);
        return 1;
    }
    if(!menu) return 0;
    if(x-menu_x(menu)<POP_W && y>POP_Y && y<=POP_Y+ITEM_H*menu_count[menu])
        choose_item((y-POP_Y-1)/ITEM_H);
    else menu=0; // Consume outside clicks so no file opens under the popup.
    return 1;
}
static void menu_key(unsigned scan) {
    if(scan==1 || scan==0x44) menu=0;
    else if(scan==28) choose_item(highlight);
    else if(scan==0x14b) show_menu(menu==FILE_MENU?INFO_MENU:menu-1);
    else if(scan==0x14d) show_menu(menu==INFO_MENU?FILE_MENU:menu+1);
    else if(scan==0x148 || scan==0x150) {
        unsigned count=menu_count[menu];
        do {
            highlight=(highlight+(scan==0x148?count-1:1))%count;
        } while(disabled(menu,highlight));
    }
}
int xtree_main(const char *args) {
    long h=OS(10,23,"/LIB/FS.K64",0,0);
    if(h<=0) return 1;
#define LINK(fn,name) fn=(void*)OS(10,29,h,"fs." name,0); if((long)fn<=0) return 1
    LINK(open_path,"open");
    LINK(count_entries,"get_entries_count");
    if(!request(args)) return 1;
    if(!join(edit,args && (*args=='/' || physical(args))?args:"/","")) return 1;
    trim_path(edit);
    if(!read_folder(edit) && !read_folder("/")) return 1;
    OS(13,72,1,0,0);
    if(OS(13,31,WIDTH|(HEIGHT<<16),160|(116<<16),0)<0) return 1;
    const char *title=dialog==OPEN_FILE?"SYSTEM X-TREE - Open":dialog==SAVE_FILE?
                      "SYSTEM X-TREE - Save as":dialog==PICK_DIR?"SYSTEM X-TREE - Folder":
                      "SYSTEM X-TREE FILE BROWSER";
    OS(13,35,title,length(title),0);
    int dirty=1;
    while(!done) {
        if(dirty) draw();
        long events=OS(15,1|2|8|16|2048|(1<<25),dragging?1:-1,0,0);
        if(events<0 || events&16) break;
        dirty=events!=0;
        if(events&(1<<25)) { dragging=0; menu=0; }
        if(events&8) {
            Reply wheel=CALL(13,50,0,0,0,0);
            unsigned x=wheel.extra&65535,y=(wheel.extra>>16)&65535;
            if(!editing && !help && !menu && x>=6 && x<634 && y>=BAR_Y && y<BAR_Y+BAR_H)
                scroll_to((long)top+3L*(int)wheel.status);
        }
        if((events&2) || dragging) {
            Reply p=CALL(3,0x434c4e54,0,0,0,0);
            unsigned x=p.status&65535,y=(p.status>>16)&65535;
            if(dragging) {
                if((p.extra&257)==1) {
                    unsigned before=top;
                    drag_scroll((short)y);
                    if(top!=before) dirty=1;
                } else dragging=0;
            }
            if(p.extra&256) {
                if(help) help=0;
                else if(menu_click(x,y)) continue;
                else if(!editing && y>=425 && dialog) action(dialog==OPEN_FILE?28:0x3e);
                else if(!editing && y>=398 && y<419) {
                    if(x>=8 && x<206) {
                        static const unsigned char scans[]={0x58,0x3d,0x3c,14,0x48,0x50,0x3f,0x40,0x3b};
                        unsigned code=scans[(x-8)/22];
                        action(code==0x48 || code==0x50?code+256:code);
                    } else if(x>=215 && x<605) select_volume(volume_start+(x-215)/78);
                    else if(x>=605 && volume_count>VISIBLE)
                        volume_start=volume_start+VISIBLE<volume_count?volume_start+VISIBLE:0;
                } else if(!editing && y<28) action(15);
                else if(!editing && y<52) {
                    if(x<195 || x>=385) {
                        mode=x<95?0:x<195?2:x<505?6:4;
                        sort();
                    }
                } else if(!editing && total>ROWS && x>=BAR_X && x<BAR_X+BAR_W && y<BAR_Y+BAR_H)
                    press_scroll(y);
                else if(!editing && y<394) {
                    unsigned row=top+(y-52)/18;
                    if(row<total) {
                        if(row==selected) action(28);
                        else selected=row;
                    }
                }
            }
        }
        if(events&1) {
            Reply k=CALL(2,0,0,0,0,0);
            unsigned scan=k.extra,key=k.status&255;
            if(scan&128) continue;
            dragging=0;
            if(help) help=0;
            else if(menu) menu_key(scan);
            else if(!dialog && !editing && scan==0x44) show_menu(FILE_MENU);
            else if(editing) {
                if(scan==1) { editing=0; message=0; }
                else if(scan==28 && editing!=LOCATION) save_selection(editing==CONFIRM);
                else if(editing==CONFIRM) continue;
                else if(scan==28) {
                    trim_path(edit); cursor=length(edit);
                    if((*edit=='/' || physical(edit)) && read_folder(edit)) editing=0;
                } else edit_key(scan,key);
            } else if(scan==1) break;
            else action(scan);
        }
    }
    return 0;
}
