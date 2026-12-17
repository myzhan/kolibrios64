// fNav 0.46, native single-list navigator based on 0CodErr's ABOUT.TXT.
// No code from the 32-bit executable is loaded.
typedef unsigned U;
typedef unsigned long UL;
typedef unsigned char Byte;
extern long native_call(long,long,long,long,long),load_bounded(const char *,void *,long);
extern UL text_key_event(void);
extern U kfm_media(UL *), kfm_modifiers(void);
extern int kfm_scroll(U *);
extern U kfm_side_press(void);
extern long clock_ticks(void), kfm_open(const char *), kfm_mutate(U,const char *,const char *,UL);
#include "../common/resize.h"
#include "../common/file-transfer.h"
#include "../common/file-scroll.h"
#include "../common/dir-names.h"
#define W client_width
#define H client_height
#define SHOW ((H-Y-22)/ROW)
extern const U *nav_icons(void);
extern const Byte *glyphs(void);
extern UL nav_pointer(void);
extern void nav_cursor(int), present(int,int);
#include "../common/file-ops.h"
#define DIR "/KOLIBRIOS/UTILS/FNAV/"
enum { Y=49,ROW=19,CAP=32768,PATH=FT_PATH,HIST=64 };
enum { BROWSE,ADDRESS,POPUP,NEW_FILE,NEW_DIR,RENAME,REMOVE,PASTE_ITEMS,PROGRESS };
enum { ITEM_LIMIT=CAP, PATH_LIMIT=PATH };
enum { OPEN_ITEM,CUT_ITEMS,COPY_ITEMS,PASTE_ACTION,RENAME_ITEM,REMOVE_ITEMS,ADD_FILE,ADD_DIR,REFRESH,ABOUT,MOVE_ITEMS,DELETE_ITEMS };
enum { TYPE,NAME,EXT,SIZE,DATE,ATTR };
typedef struct {
    U attr,modified;
    UL size;
    const char *name;
} Entry;
typedef struct {
    NamePool names;
    Entry item[CAP];
    Byte mark[CAP];
    int count,at,top,anchor,partial;
    char path[PATH];
} List;
typedef struct {
    char path[PATH];
    char selected[sizeof(((Dirent *)0)->name)];
    int at,top;
} Visit;
typedef struct {
    List lists[2];
    Visit visits[HIST];
    char icons[4096],settings[8192];
} Storage;
static long name_table_size(void) {return (sizeof(Storage)+15)&~15L;}
static Storage *nav_store;
static List *nav_list;
static Dirent read_buffer[16];

static UL media_generation;
static int nav_page,nav_pages,dialog,sorting,nav_reverse,menu_x,menu_y,menu_at;
static char prompt[PATH];
#define NAME_CELLS ((unsigned)(dialog==ADDRESS?(W-130)/6:50))
#include "../common/edit-line.h"
#include "../common/compact-text.h"
static const char *status;
static int last_row;
static long last_click;
static const char *const options[]={"Open","Cut","Copy","Paste","Rename","Delete","New file","New dir","Refresh","About fNav"};
static const int actions=sizeof options/sizeof options[0];
static int clamp(int v,int max) {return v<0 || max<0?0:v>max?max:v;}
static int nav_length(const char *p) {int n=0;while(p[n]) n++;return n;}
static int nav_lower(int ch) {return ch>='A' && ch<='Z'?ch+32:ch;}
static int nav_cmp(const char *a,const char *b) {
    while(*a && nav_lower((Byte)*a)==nav_lower((Byte)*b)) {a++;b++;}
    return nav_lower((Byte)*a)-nav_lower((Byte)*b);
}
static void copy_path(char *dst,const char *s) {
    int n=0;
    while(s[n] && n<PATH-1) {dst[n]=s[n];n++;}
    dst[n]=0;
}
static int nav_join(char *out,const char *base,const char *name) {
    int at=nav_length(base),n=nav_length(name);
    if(!n || !at || at+(base[at-1]!='/')+n>=PATH) return 0;
    copy_path(out,base);
    if(out[at-1]!='/') out[at++]='/';
    copy_path(out+at,name);
    return 1;
}
static const char *extension(const char *s) {
    const char *p="";
    for(;*s;s++) if(*s=='.') p=s+1;
    return p;
}
static int nav_directory(const Entry *e) {return !!(e->attr&16);}
static int nav_before(const Entry *a,const Entry *b) {
    int d=0;
    if(sorting==TYPE) d=nav_directory(b)-nav_directory(a);
    if(sorting==EXT) d=nav_cmp(extension(a->name),extension(b->name));
    if(sorting==SIZE) d=(a->size>b->size)-(a->size<b->size);
    if(sorting==DATE) d=(a->modified>b->modified)-(a->modified<b->modified);
    if(sorting==ATTR) d=(a->attr>b->attr)-(a->attr<b->attr);
    if(!d) d=nav_cmp(a->name,b->name);
    return nav_reverse?d>0:d<0;
}
static void exchange(List *l,int a,int b) {
    Entry t=l->item[a];l->item[a]=l->item[b];l->item[b]=t;
    Byte m=l->mark[a];l->mark[a]=l->mark[b];l->mark[b]=m;
}
static void sift(List *l,int root,int n) {
    while(2*root+1<n) {
        int c=2*root+1;
        if(c+1<n && nav_before(l->item+c,l->item+c+1)) c++;
        if(!nav_before(l->item+root,l->item+c)) break;
        exchange(l,root,c);root=c;
    }
}
static void arrange(List *l) {
    for(int i=l->count/2;i>0;i--) sift(l,i-1,l->count);
    for(int i=l->count-1;i>0;i--) {exchange(l,0,i);sift(l,0,i);}
}
static void reveal(void) {
    nav_list->at=clamp(nav_list->at,nav_list->count-1);
    nav_list->top=clamp(nav_list->top,nav_list->count-SHOW);
    if(nav_list->at<nav_list->top) nav_list->top=nav_list->at;
    if(nav_list->at>=nav_list->top+SHOW) nav_list->top=nav_list->at-SHOW+1;
}
static void choose(int i,int range,int keep) {
    if(!nav_list->count) {nav_list->top=nav_list->at=nav_list->anchor=0;return;}
    nav_list->at=clamp(i,nav_list->count-1);
    if(!range) nav_list->anchor=nav_list->at;
    int a=nav_list->anchor,b=nav_list->at;
    if(!keep) for(int j=0;j<nav_list->count;j++)
        nav_list->mark[j]=(a<=j && j<=b) || (b<=j && j<=a);
    reveal();
}
static int nav_find(const char *name) {
    for(int i=0;i<nav_list->count;i++) if(!nav_cmp(name,nav_list->item[i].name)) return i;
    return -1;
}
static void remember(void) {
    Visit *v=nav_store->visits+nav_page;
    copy_path(v->path,nav_list->path);
    v->at=nav_list->at;v->top=nav_list->top;
    const char *name=nav_list->count?nav_list->item[v->at].name:"";
    int i=0;
    while(name[i]) {v->selected[i]=name[i];i++;}
    v->selected[i]=0;
}
// Only the newly loaded list remains. Its blocks follow the previous
// list's contiguous prefix. Move them down before shrinking the heap.
static void nav_pack_names(List *l) {
    unsigned first=0;
    while(first<name_blocks && !name_owner[first]) ++first;
    if(first && first<name_blocks) {
        long gap=(long)first*NAME_BLOCK;
        long used=l->names.next_name-name_base-gap;
        for(long i=0;i<used;i++) name_base[i]=name_base[i+gap];
        for(int i=0;i<l->count;i++) l->item[i].name-=gap;
        l->names.next_name-=gap;
        for(unsigned i=0;i<name_blocks;i++)
            name_owner[i]=i*NAME_BLOCK<used?&l->names:0;
    }
    trim_names();
}
// Build a complete replacement before discarding the current directory.
static int nav_visit(const char *path,int history) {
    List *l=&nav_store->lists[nav_list==nav_store->lists];
    if(!*path || (path[0]!='/' && !(path[0]>='0' && path[0]<='3' &&
       path[1]==':' && path[2]=='/')) || nav_length(path)>=PATH) {status="Invalid path";return 0;}
    copy_path(l->path,path);
    int n=nav_length(l->path);
    while(n>1 && l->path[n-1]=='/' && l->path[n-2]!=':') l->path[--n]=0;
    long fd=OS(4,l->path,0,0,0);
    if(fd<0) {status="Path not available";return 0;}
    release_pool(&l->names);
    l->count=l->partial=0;
    while(!l->partial) {
        long bytes=OS(13,105,fd,read_buffer,sizeof read_buffer);
        if(bytes<0 || bytes>(long)sizeof read_buffer || bytes%sizeof(Dirent)) {
            OS(6,fd,0,0,0);
            release_pool(&l->names);
            trim_names();
            status="Cannot read directory";
            return 0;
        }
        if(!bytes) break;
        for(unsigned i=0;i<bytes/sizeof(Dirent);i++) {
            if(l->count==CAP) {l->partial=1;break;}
            const char *name=pool_name(&l->names,&read_buffer[i]);
            if(!name) {l->partial=1;break;}
            l->item[l->count]=(Entry){read_buffer[i].attr,read_buffer[i].modified,read_buffer[i].size,name};
            l->mark[l->count++]=0;
        }
    }
    OS(6,fd,0,0,0);
    if(l->partial && !l->count && nav_list) {
        status="Cannot load directory names";
        return 0;
    }
    arrange(l);
    if(nav_list && history) remember();
    if(history>0 && nav_list && nav_cmp(nav_list->path,l->path)) {
        if(nav_page==HIST-1) {
            for(int j=1;j<HIST;j++) nav_store->visits[j-1]=nav_store->visits[j];
        } else nav_page++;
        nav_pages=nav_page+1;
    }
    l->top=l->at=0;
    const char *previous=0;
    if(!history && nav_list && !nav_cmp(nav_list->path,l->path)) {
        l->top=nav_list->top;l->at=nav_list->at;
        if(nav_list->count) previous=nav_list->item[nav_list->at].name;
    }
    List *before=nav_list;
    nav_list=l;
    int row=previous?nav_find(previous):-1;
    if(before) release_pool(&before->names);
    nav_pack_names(l);
    choose(row<0?l->at:row,0,0);
    last_click=0;status=0;
    return 1;
}
static void history_move(int step) {
    int next=nav_page+step;
    if(next<0 || next>=nav_pages) return;
    Visit *v=nav_store->visits+next;
    if(nav_visit(v->path,-1)) {
        nav_page=next;nav_list->top=v->top;
        int row=nav_find(v->selected);
        choose(row<0?v->at:row,0,0);
    }
}
static void parent_dir(void) {
    static char path[PATH];
    copy_path(path,nav_list->path);
    int n=nav_length(path),root=path[0]=='/'?1:3;
    if(n<=root) return;
    while(n>root && path[n-1]!='/') n--;
    const char *leaf=nav_list->path+n;
    path[n>root?n-1:n]=0;
    if(nav_visit(path,1)) choose(nav_find(leaf),0,0);
}
static int is_sep(char c) {return c==' ' || c=='\t' || c==',';}
static int nav_mapping(const char *s,const char *ext,char *out) {
    if(!*ext) return 0;
    while(*s) {
        const char *start=s;
        while(*s && *s!=':' && *s!='\r' && *s!='\n') s++;
        int n=s-start;
        if(*s==':' && (!n || n>=PATH)) {s++;continue;}
        if(*s==':') {
            s++;
            while(*s && *s!='\r' && *s!='\n') {
                if(is_sep(*s)) {s++;continue;}
                const char *word=s;
                while(*s && !is_sep(*s) && *s!='\r' && *s!='\n') s++;
                int j=0;
                while(word+j<s && ext[j] && nav_lower(word[j])==nav_lower(ext[j])) j++;
                if(word+j==s && !ext[j]) {
                    for(j=0;j<n;j++) out[j]=start[j];
                    out[n]=0;return 1;
                }
            }
        }
        while(*s=='\r' || *s=='\n') s++;
    }
    return 0;
}
static void config(char *dst,const char *path,int cap) {
    long n=load_bounded(path,dst,cap-1);
    dst[n<0?0:n]=0;
}
static void configure(void) {
    config(nav_store->icons,DIR "FNAV.EXT",sizeof nav_store->icons);
    config(nav_store->settings,DIR "FNAV.SET",sizeof nav_store->settings);
}
static int type_icon(Entry *e) {
    if(nav_directory(e)) return 0;
    static char value[PATH];
    if(!nav_mapping(nav_store->icons,extension(e->name),value)) return 1;
    int id=0;
    for(int i=0;value[i];i++) {
        if(value[i]<'0' || value[i]>'9' || id>11) return 1;
        id=id*10+value[i]-'0';
    }
    return id<12?id:1;
}
static void open_current(void) {
    if(!nav_list->count) return;
    Entry *e=nav_list->item+nav_list->at;
    static char path[PATH],app[PATH];
    if(!nav_join(path,nav_list->path,e->name)) {status="Path too long";return;}
    if(nav_directory(e)) {nav_visit(path,1);return;}
    if(nav_mapping(nav_store->settings,extension(e->name),app)) {
        static const char *const aliases[][2]={
            {"/sys/tinypad","TINYPAD"},{"/sys/media/kiv","KIV"},{"/sys/network/webview","WEBVIEW"},
            {"/sys/fb2read","FB2READ"},{"/sys/develop/cobj","COBJ"},{"/sys/skincfg","SKINCFG"},
            {"/sys/rtfread","RTFREAD"},{"/sys/develop/cedit","CEDIT"},{"/sys/media/pixie","PIXIE"},
            {"/sys/media/midamp","MIDAMP"},{"/sys/media/listplay","LISTPLAY"},{"/sys/shell","SHELL"},
            {"/sys/3d/view3ds","VIEW3DS"},{"/sys/graph","GRAPH"},{"/sys/unz","UNZ"},
            {"/sys/table","TABLE"},{"/kolibrios/media/fplay","FPLAY"},{"/kolibrios/emul/e80/e80","E80"}
        };
        for(U i=0;i<sizeof aliases/sizeof aliases[0];i++) if(!nav_cmp(app,aliases[i][0])) {
            nav_join(app,"/PROGRAMS",aliases[i][1]);
            copy_path(app+nav_length(app),".BIN");break;
        }
        if(OS(10,26,app,path,0)>=0) return;
    }
    if(kfm_open(path)<0) status="Cannot open file";
}
static int picked(int i,int marks) {
    return nav_list->mark[i] || (i==nav_list->at && !marks);
}
static int marked(void) {
    int n=0;
    for(int i=0;i<nav_list->count;i++) n+=nav_list->mark[i];
    return n;
}
static void nav_refresh(void) {
    configure();
    if(!nav_visit(nav_list->path,0)) status="Refresh failed";
}
static void nav_stage(int move) {
    if(!ft_begin(nav_list->path,move?FT_MOVE:FT_COPY,media_generation)) {
        status="Cannot prepare file list.";return;
    }
    int marks=marked();
    for(int i=0;i<nav_list->count;i++) if(picked(i,marks)) {
        Entry *e=nav_list->item+i;
        status=ft_add(e->name,e->size,e->modified,e->attr);
        if(status) return;
    }
    status=ft_publish();
}
static char source_path[PATH],dest_path[PATH];
#include "../common/file-batch.h"

static const char *batch_directory(void) {return nav_list->path;}
static BatchEntry batch_entry(unsigned row) {
    Entry *e=nav_list->item+row;
    return (BatchEntry){e->size,e->modified,e->attr,e->name};
}
static const char *batch_validate(unsigned row) {
    Entry *e=nav_list->item+row;
    UL info[8];
    if(!nav_join(source_path,nav_list->path,e->name)) return "Source path too long.";
    if(ft_stat(source_path,info) || info[0]!=e->size || info[1]!=e->attr || (U)info[2]!=e->modified)
        return "Source changed. Refresh the directory.";
    return e->attr&1?"Read-only item.":0;
}
static void batch_refresh(void) {
    const char *result=status;
    if(nav_visit(nav_list->path,0)) status=result;
}
static void erase_marked(void) {
    static unsigned selected_rows[CAP];
    batch.rows = selected_rows;
    int marks=marked();
    batch.count=batch.cursor=batch.applying=0;
    batch.preview=batch.paste=batch.partial_change=batch.waiting=0;
    batch.op=DELETE_ITEMS;
    batch.generation=media_generation;
    for(int i=0;i<nav_list->count;i++)
        if(picked(i,marks)) batch.rows[batch.count++]=i;
    if(batch.count) {
        batch.painted=clock_ticks();
        dialog=PROGRESS;
    }
}
static void nav_start_edit(int id) {
    if((id==RENAME || id==REMOVE) && !nav_list->count) return;
    dialog=id;
    const char *value=id==ADDRESS?nav_list->path:id==RENAME?nav_list->item[nav_list->at].name:"";
    begin_edit(value,id!=ADDRESS);
}
static void nav_confirm(void) {
    int action=dialog;
    dialog=BROWSE;
    if(action==ADDRESS) {nav_visit(prompt,1);return;}
    if(action==PASTE_ITEMS) {
        paste_pass(0);
        return;
    }
    if(action==REMOVE) {erase_marked();return;}
    static char path[PATH],old[PATH];
    if(!ft_name(prompt,sizeof prompt) || !nav_join(path,nav_list->path,prompt)) {
        status="Invalid name";return;
    }
    long result;
    if(action==RENAME) {
        if(!nav_join(old,nav_list->path,nav_list->item[nav_list->at].name)) {status="Path too long";return;}
        result=kfm_mutate(3,old,path,media_generation);
    } else result=kfm_mutate(action==NEW_DIR?1:5,path,0,media_generation);
    if(result) {status=result==-4?"Name already exists":"Operation failed";return;}
    nav_refresh();
    choose(nav_find(prompt),0,0);status="Done";
}
static void nav_invoke(int action) {
    dialog=BROWSE;
    switch(action) {
        case OPEN_ITEM:open_current();break;
        case CUT_ITEMS:nav_stage(1);break;
        case COPY_ITEMS:nav_stage(0);break;
        case PASTE_ACTION:begin_paste();break;
        case RENAME_ITEM:nav_start_edit(RENAME);break;
        case REMOVE_ITEMS:nav_start_edit(REMOVE);break;
        case ADD_FILE:nav_start_edit(NEW_FILE);break;
        case ADD_DIR:nav_start_edit(NEW_DIR);break;
        case REFRESH:nav_refresh();break;
        case ABOUT:if(OS(10,26,"/PROGRAMS/TINYPAD.BIN",DIR "ABOUT.TXT",0)<0)
            status="Cannot open help";
    }
}
static void nav_popup(int x,int y) {
    menu_x=clamp(x,W-136);menu_y=clamp(y,H-20*actions-4);menu_at=0;dialog=POPUP;
}
static void nav_order(int id) {
    const char *name=nav_list->count?nav_list->item[nav_list->at].name:"";
    nav_reverse=sorting==id?!nav_reverse:0;
    sorting=id;
    arrange(nav_list);
    for(int i=0;i<nav_list->count;i++) if(nav_list->item[i].name==name) {
        nav_list->anchor=nav_list->at=i;
        reveal();
        break;
    }
}
// fNav cycles by the first typed character, not by its first UTF-8 byte.
static U nav_initial(const char *s) {
    const Byte *p=(const Byte *)s;
    U c=*p++;
    if(c<128) return c;
    if(c<0xc2 || c>0xf4) return 0;
    unsigned n=c<0xe0?1:c<0xf0?2:3;
    c&=63>>n;
    while(n--) {
        if((*p&192)!=128) return 0;
        c=(c<<6)|(*p++&63);
    }
    return c;
}
static U nav_fold(U c) {
    if((c>='A' && c<='Z') || (c>=0xc0 && c<=0xde && c!=0xd7) ||
       (c>=0x410 && c<=0x42f)) return c+32;
    if(c>=0x400 && c<=0x40f) return c+80;
    if(c==0x490) return 0x491;
    return c;
}
static void nav_cycle(U character,int backward) {
    U match=nav_fold(character);
    int i=nav_list->at;
    for(int n=0;n<nav_list->count;n++) {
        i=(i+(backward?nav_list->count-1:1))%nav_list->count;
        if(nav_fold(nav_initial(nav_list->item[i].name))==match) {
            choose(i,0,0);
            break;
        }
    }
}
static int nav_key(void) {
    UL key=text_key_event();
    U scan=key>>32,raw=scan&255,character=(U)key,mods=kfm_modifiers();
    if(!raw || raw&128) return 0;
    int shift=mods&3,ctrl=mods&4;
    last_click=0;status=0;
    if(dialog==PROGRESS) {
        if(raw==1) end_batch("Cancelled.");
        return 0;
    }
    if(raw==1) {if(dialog==BROWSE) return 1;dialog=BROWSE;return 0;}
    if(dialog==PASTE_ITEMS) {
        if(raw==28) nav_confirm();
        return 0;
    }
    if(dialog==POPUP) {
        if(raw==72 || raw==80) menu_at=(menu_at+(raw==72?actions-1:1))%actions;
        if(raw==28) nav_invoke(menu_at);
        return 0;
    }
    if(dialog!=BROWSE) {
        if(raw==28) nav_confirm();
        else if(dialog!=REMOVE) {
            if(ctrl && name_shortcut(scan)) return 0;
            if(shift && move_editor(scan,1)) return 0;
            edit_name(scan,character);
        }
        return 0;
    }
    if(raw==71 || raw==79 || raw==73 || raw==81 || raw==72 || raw==80) {
        int dest=raw==71?0:raw==79?nav_list->count-1:nav_list->at+
                 (raw==73?-SHOW:raw==81?SHOW:raw==72?-1:1);
        choose(dest,shift,ctrl);
    } else if(raw==75 || raw==77 || scan==0x16a || scan==0x169)
        history_move(raw==75 || scan==0x16a?-1:1);
    else if(raw==14) parent_dir();
    else if(raw==28) open_current();
    else if(raw==82) nav_start_edit(shift?NEW_DIR:NEW_FILE);
    else if(raw==83) nav_start_edit(REMOVE);
    else if(raw==93 || (shift && raw==68)) nav_popup(30,Y+ROW*(nav_list->at-nav_list->top));
    else if(ctrl && raw>=60 && raw<=65) nav_order(raw-60);
    else if(raw==63) nav_refresh();
    else if(raw==59) nav_invoke(ABOUT);
    else if(ctrl || (character && character<27)) {
        if(raw==38) nav_start_edit(ADDRESS);
        if(raw==30) for(int j=0;j<nav_list->count;j++) nav_list->mark[j]=1;
        if(raw==19) nav_start_edit(RENAME);
        if(raw==45 || raw==46) nav_stage(raw==45);
        if(raw==47) begin_paste();
    } else if(character>=32 && character!=127) nav_cycle(character,shift);
    return 0;
}
enum { GESTURE=1, SCROLL_DRAG=2 };
static int dragging,start_x,start_y,nav_direction;
static FileScroll nav_track(void) {
    return file_scroll(SHOW*ROW,SHOW,nav_list->count,nav_list->top);
}
static void cancel_drag(void) {
    if(dragging==GESTURE) nav_cursor(-1);
    dragging=0;
}
static int nav_column(int x) {
    return x<24?TYPE:x<W-331?NAME:x<W-270?EXT:x<W-184?SIZE:x<W-67?DATE:ATTR;
}
static int handle_pointer(void) {
    UL v=nav_pointer();
    int x=v&65535,y=(v>>16)&65535;
    U flags=v>>32;
    if((U)v==~0u) {
        cancel_drag();
        return 0;
    }
    if(dragging==SCROLL_DRAG) {
        if(!(flags&1)) {cancel_drag();return 0;}
        int top=file_scroll_drag(nav_track(),y-Y-start_y);
        if(top==nav_list->top) return 0;
        nav_list->top=top;
        return 1;
    }
    if(dragging) {
        int dx=x-start_x,dy=y-start_y;
        int next=dy<-18 && -dy>dx && -dy>-dx?1:dx>18?2:dx<-18?3:0;
        if(next!=nav_direction) {nav_direction=next;nav_cursor(nav_direction);}
        if(flags&4) return 0;
        dragging=0;nav_cursor(-1);
        if(dialog!=BROWSE) return 1;
        if(nav_direction==1) parent_dir();
        if(nav_direction>=2) history_move(nav_direction==2?1:-1);
        return 1;
    }
    if(!(flags&0x700)) return 0;
    status=0;
    if(dialog==POPUP) {
        dialog=BROWSE;
        int row=y-menu_y-2;
        if(x>=menu_x && x<menu_x+134 && row>=0 && row<20*actions) nav_invoke(row/20);
        return 1;
    }
    if(dialog==ADDRESS && y>=4 && y<25 && x>=86 && x<W-33) {
        place_caret(clamp((x-90+3)/6,NAME_CELLS));
        return 1;
    }
    if(dialog==PROGRESS) {
        x-=(W-688)/2;y-=(H-432)/2;
        if((flags&0x100) && x>=411 && x<492 && y>=232 && y<255) end_batch("Cancelled.");
        return 1;
    }
    if(dialog>=NEW_FILE) {
        x-=(W-688)/2;y-=(H-432)/2;
        if(dialog<=RENAME && x>=190 && x<498 && y>=199 && y<220)
            place_caret(clamp((x-194+3)/6,NAME_CELLS));
        if(y>=232 && y<255) {
            if(x>=323 && x<400) nav_confirm();
            else if(x>=411 && x<492) dialog=BROWSE;
        }
        return 1;
    }
    dialog=BROWSE;
    if(flags&1024) {dragging=GESTURE;nav_direction=0;start_x=x;start_y=y;nav_cursor(0);return 1;}
    if(y<29) {
        if(x<28) history_move(-1);
        else if(x<55) history_move(1);
        else if(x<82) parent_dir();
        else if(x<W-33) nav_start_edit(ADDRESS);
        else nav_refresh();
    } else if(y<Y) nav_order(nav_column(x));
    else if(x>=W-16 && y<Y+SHOW*ROW) {
        FileScroll t=nav_track();
        int off=y-Y-t.offset;
        if(t.limit && (flags&256)) {
            if(off<0 || off>=t.length) nav_list->top=clamp(nav_list->top+(off<0?-SHOW:SHOW),t.limit);
            else {dragging=SCROLL_DRAG;start_y=off;}
        }
        last_click=0;
    } else {
        int row=nav_list->top+(y-Y)/ROW;
        if(row<nav_list->count && y<Y+SHOW*ROW) {
            int mods=kfm_modifiers();
            if(flags&512 && nav_list->mark[row]) nav_list->at=row;
            else if(mods&4) {nav_list->mark[row]^=1;nav_list->at=nav_list->anchor=row;}
            else choose(row,mods&3,0);
            long now=clock_ticks();
            if((flags&256) && last_click && last_row==row && now-last_click<45) {
                last_click=0;open_current();
            } else {last_click=now;last_row=row;}
        }
        if(flags&512) {last_click=0;nav_popup(x,y);}
    }
    return 1;
}
static void rect(int x,int y,int w,int h,U color) {
    for(int j=y;j<y+h;j++) for(int i=x;i<x+w;i++) frame[j*W+i]=color;
}
static void nav_text(int x,int y,int count,const char *s,U ink) {
    compact_text(x,y,count,ink,s,6);
}
static void nav_number(int x,int y,UL v,int min,U ink) {
    char buf[24];
    int i=23;
    buf[i]=0;
    do {buf[--i]='0'+v%10;v/=10;min--;} while(v || min>0);
    nav_text(x,y,20,buf+i,ink);
}
static void nav_icon(int x,int y,int id) {
    const U *src=nav_icons()+id*289;
    for(int j=0;j<17;j++) for(int i=0;i<17;i++) {
        U c=src[j*17+i]&0xffffff;
        if(c!=0xffffff) frame[(y+j)*W+x+i]=c;
    }
}
static void nav_button(int x,int y,int w,const char *s) {
    rect(x,y,w,21,0x9099a0);rect(x+1,y+1,w-2,19,0xfafafa);nav_text(x+6,y+6,w/6-2,s,0);
}
static void nav_entry_box(int x,int y,int cells,const char *s,int focused) {
    rect(x,y,cells*6+8,21,focused?0x205d9b:0x9a9a9a);
    rect(x+1,y+1,cells*6+6,19,0xffffff);
    if(!focused) {
        // Show the end of a long address without splitting a wide glyph.
        const char *end=s;
        unsigned n=0;
        while(*end) {
            n+=name_cells(end);
            do ++end; while(((Byte)*end&192)==128);
            while(n>(unsigned)cells) {
                n-=name_cells(s);
                do ++s; while(((Byte)*s&192)==128);
            }
        }
        nav_text(x+4,y+6,cells,s,0);
        return;
    }
    static char visible[PATH];
    unsigned column=caret_column(),left,width=selection_columns(&left);
    clipped(visible,prompt+view_start,cells);
    nav_text(x+4,y+6,cells,visible,0);
    if(width) {
        for(int j=y+3;j<y+18;j++) for(unsigned i=left*6;i<(left+width)*6;i++) {
            U *pixel=frame+j*W+x+4+i;
            *pixel=*pixel?0x285d88:0xffffff;
        }
    } else rect(x+4+column*6,y+4,1,13,0x204080);
}
static void nav_draw(void) {
    const int col[]={3,25,W-330,W-269,W-183,W-66};
    static const char *const labels[]={"T","Name","Ext","Size","Modified","Attr"};
    rect(0,0,W,H,0xececec);
    for(int i=0;i<3;i++) {nav_button(3+27*i,4,25,"");nav_icon(7+27*i,6,i+2);}
    nav_entry_box(86,4,(W-130)/6,dialog==ADDRESS?prompt:nav_list->path,dialog==ADDRESS);
    nav_button(W-33,4,30,"F5");
    rect(0,29,W,20,0xd9e5ef);
    for(int i=0;i<6;i++) {
        int x=col[i],width=(i==5?W-16:col[i+1])-x;
        rect(x+width-2,29,1,20,0xb0b8bf);
        nav_text(x,35,10,labels[i],0x202830);
        if(i==sorting) nav_text(x+width-10,35,1,nav_reverse?"v":"^",0x003980);
    }
    rect(0,Y,W-16,SHOW*ROW,0xffffff);
    int dirs=0;
    for(int i=0;i<nav_list->count;i++) dirs+=nav_directory(nav_list->item+i);
    for(int j=0;j<SHOW && nav_list->top+j<nav_list->count;j++) {
        int i=nav_list->top+j,y=Y+j*ROW;
        Entry *e=nav_list->item+i;
        U ink=nav_list->mark[i]?0xffffff:0x15191e;
        if(nav_list->mark[i]) rect(0,y,W-16,ROW,0x3269a1);
        if(i==nav_list->at) {rect(0,y,W-16,1,0x183757);rect(0,y+ROW-1,W-16,1,0x183757);}
        nav_icon(3,y+1,type_icon(e));
        nav_text(25,y+5,(W-364)/6,e->name,ink);
        if(!nav_directory(e)) nav_text(W-330,y+5,9,extension(e->name),ink);
        if(nav_directory(e)) nav_text(W-269,y+5,12,"<DIR>",ink);
        else nav_number(W-269,y+5,e->size,1,ink);
        U d=e->modified;
        if(d) {
            nav_number(W-183,y+5,1980+(d>>25),4,ink);
            nav_text(W-159,y+5,12,"-  -     :",ink);
            nav_number(W-153,y+5,d>>21&15,2,ink);nav_number(W-135,y+5,d>>16&31,2,ink);
            nav_number(W-117,y+5,d>>11&31,2,ink);nav_number(W-99,y+5,d>>5&63,2,ink);
        }
        for(int k=0;k<6;k++) if(e->attr&(1u<<k)) nav_text(W-66+6*k,y+5,1,&"RHSVDA"[k],ink);
    }
    FileScroll track=nav_track();
    rect(W-14,Y+track.offset,12,track.length,0x9badbf);
    nav_text(7,H-14,8,"Files:",0);nav_number(50,H-14,nav_list->count-dirs,1,0);
    nav_text(93,H-14,8,"Dirs:",0);nav_number(131,H-14,dirs,1,0);
    nav_text(169,H-14,10,"Selected:",0);nav_number(230,H-14,marked(),1,0);
    if(edit_error && (dialog==ADDRESS || (dialog>=NEW_FILE && dialog<=RENAME)))
        nav_text(277,H-14,(W-290)/6,edit_error,0x992020);
    else nav_text(277,H-14,(W-290)/6,status?status:nav_list->partial?(nav_list->count==CAP?"Showing the first 32768 entries":"Not enough memory for the full list"):"F1 Help    Ctrl+L Address    Insert New    F5 Refresh",0x183757);
    if(dialog==POPUP) {
        rect(menu_x,menu_y,136,20*actions+4,0x455c6a);
        for(int i=0;i<actions;i++) {
            int y=menu_y+2+i*20;
            rect(menu_x+2,y,132,20,i==menu_at?0x3269a1:0xffffff);
            nav_text(menu_x+10,y+5,18,options[i],i==menu_at?0xffffff:0);
        }
    } else if(dialog==PROGRESS) {
        int x=(W-336)/2,y=(H-432)/2+166;
        rect(x,y,336,103,0x52677e);rect(x+1,y+1,334,101,0xececec);
        const char *action=batch.waiting?"Waiting for disk":!batch.applying?"Checking":
            batch.op==DELETE_ITEMS?"Deleting":batch.op==MOVE_ITEMS?"Moving":"Copying";
        nav_text(x+14,y+12,28,action,0);
        nav_number(x+205,y+12,batch.cursor,1,0);
        nav_text(x+247,y+12,1,"/",0);
        nav_number(x+259,y+12,batch.count,1,0);
        nav_text(x+14,y+31,50,progress_name(),0x183757);
        rect(x+14,y+50,308,7,0xcdd3da);
        rect(x+14,y+50,308*batch.cursor/batch.count,7,0x3269a1);
        if(batch.handle || batch.tree) {
            nav_number(x+14,y+74,batch.copied,1,0);
            nav_text(x+150,y+74,10,"bytes",0);
        } else nav_text(x+14,y+74,32,"Esc to cancel",0);
        nav_button(x+235,y+66,81,"Cancel");
    } else if(dialog>=NEW_FILE) {
        int dx=(W-688)/2,dy=(H-432)/2;
        rect(dx+176,dy+166,336,103,0x52677e);rect(dx+177,dy+167,334,101,0xececec);
        nav_text(dx+190,dy+178,50,dialog==PASTE_ITEMS?ft_message:dialog==NEW_FILE?"New file":dialog==NEW_DIR?"New dir":dialog==RENAME?"Rename":"Delete selected items?",0);
        if(dialog==PASTE_ITEMS) {
            nav_text(dx+190,dy+195,50,transfer->directory,0x183757);
            nav_text(dx+190,dy+210,50,ft_entry(transfer->first)->name,0);
        } else if(dialog==REMOVE) {
            int n=marked();
            if(n>1) {nav_text(dx+190,dy+206,40,"Items to delete (including subfolders):",0);nav_number(dx+440,dy+206,n,1,0);}
            else for(int i=0;i<nav_list->count;i++) if(nav_list->mark[i] || (!n && i==nav_list->at))
                nav_text(dx+190,dy+206,50,nav_list->item[i].name,0);
        } else nav_entry_box(dx+190,dy+199,50,prompt,1);
        nav_button(dx+323,dy+232,77,dialog==REMOVE?"Delete":"OK");nav_button(dx+411,dy+232,81,"Cancel");
    }
    draw_grip();
    present(W,H);
}
void nav_main(const char *arg) {
    long base=create_canvas(sizeof(Storage),688,432,520,256);
    if(base<0) return;
    nav_store=(Storage *)base;nav_pages=1;
    kfm_media(&media_generation);
    configure();
    if(!*arg || !nav_visit(arg,0)) {
        if(!nav_visit("/",0)) return;
        if(*arg) status="Path not available";
    }
    nav_draw();
    for(;;) {
        int running=dialog==PROGRESS;
        int delay=running?(batch.waiting?5:0):dragging?1:25;
        long events=OS(15,15|0x8000|(retry_resize?0:RESIZE_EVENT),delay,0,0);
        if(events<0) {close_stream(1);return;}
        int dirty=0;
        if(((events&RESIZE_EVENT) || retry_resize) && resize_canvas()) {
            cancel_drag();
            nav_list->top=clamp(nav_list->top,nav_list->count-SHOW);
            menu_x=clamp(menu_x,W-136);
            menu_y=clamp(menu_y,H-20*actions-4);
            dirty=1;
        }
        UL gen;
        kfm_media(&gen);
        if(gen!=media_generation) {
            if(running) close_stream(1);
            cancel_drag();
            media_generation=gen;dialog=BROWSE;nav_page=0;nav_pages=1;
            if(!nav_visit(nav_list->path,0) && !nav_visit("/",0)) return;
            status="Media changed";dirty=1;
        }
        if(events&0x8000) {
            U press=kfm_side_press()&24;
            if(dialog==BROWSE && !dragging && (press==8 || press==16)) {
                last_click=0;
                history_move(press==8?-1:1);
                dirty=1;
            }
        }
        if(events&1) {cancel_drag();if(nav_key()) return;dirty=1;}
        if((events&6) || dragging) dirty|=handle_pointer();
        if(events&8) {
            U xy;
            int delta=kfm_scroll(&xy);
            if(dialog==BROWSE) nav_list->top=clamp(nav_list->top+3*delta,nav_list->count-SHOW);
            dirty=1;
        }
        if(running && dialog==PROGRESS) dirty|=advance_batch();
        if(dirty) nav_draw();
    }
}
