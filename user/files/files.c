// OpenDialog menu and whole-directory ordering for the native Files front end.
#include "../sortdir/utf8.h"
typedef unsigned char Byte;
SortCompare od_compare;
typedef struct {
    unsigned attr,pad;
    unsigned long size;
    Byte alias[12];
    unsigned modified;
    Byte name[984];
    unsigned created;
    unsigned short accessed;
    Byte fraction,reserved;
} Entry;
_Static_assert(sizeof(Entry)==1024,"UTF8_DIRENT_LONG_SIZE");
extern long od_read(int,Entry *,unsigned);
extern long od_heap(unsigned);
extern void draw_text(int,int,unsigned,const char *);
unsigned od_menu,od_order,od_show_all;
static unsigned cursor,items,folders_only;
static char volumes[74][10];

// Preserve the native record including the original name and its time
// fields. Sorting an index also keeps marks bound to the right file.
static unsigned reverse_order;
static unsigned long sort_key(const Entry *e) {
    if(od_order==3) return e->modified;
    if(od_order==4) return e->size;
    if(od_order==5) return e->created;
    if(od_order==6) return e->accessed;
    return 0;
}
static int before(const Entry *a,const Entry *b) {
    if((a->attr^b->attr)&16) return a->attr&16;
    unsigned mode=od_order*2-(od_order<=4?2:0)+reverse_order;
    SortCompare compare=od_compare?od_compare:sort_utf8;
    return compare(a->name,b->name,sort_key(a),sort_key(b),mode)<=0;
}
static void alias_name(Entry *e) {
    Byte *p=e->name;
    for(unsigned i=0;i<11;i++) {
        if(e->alias[i]==' ') continue;
        if(i==8) *p++='.';
        *p++=e->alias[i];
    }
    *p=0;
}

// Merge indices, keeping full UTF-8 records stationary. The ordinary, unsorted
// browser still streams one page at a time without allocating a process heap.
enum { MAX_ROWS=(64u<<20)/(sizeof(Entry)+2*sizeof(unsigned)), PATH_BYTES=4096 };
static Entry *snapshot;
static unsigned *positions,*spare_rows,total;
unsigned od_marked;
Byte od_marks[MAX_ROWS];
extern long od_open_dir(const char *);
extern void od_close_dir(int);
extern long od_stat(const char *,unsigned long *);

static int read_catalog(int fd,Entry *out) {
    unsigned n=0,cap=0;
    Entry *rows=0;
    const unsigned max=MAX_ROWS;
    for(;;) {
        if(n==cap) {
            if(cap==max) {
                long extra=od_read(fd,out,1);
                if(!extra) break;
                return -1;
            }
            cap=cap?cap*2:64;
            if(cap>max) cap=max;
            long base=od_heap(cap*(sizeof(Entry)+2*sizeof(unsigned)));
            if(base<0) return -1;
            rows=(Entry *)base;
        }
        unsigned batch=cap-n<32?cap-n:32;
        long bytes=od_read(fd,rows+n,batch);
        if(bytes<0) return -1;
        if(!bytes) break;
        n+=bytes/sizeof(Entry);
    }
    unsigned *order=(unsigned *)(rows+n),*temp=order+n;
    for(unsigned i=0;i<n;i++) {
        if(!rows[i].name[0]) alias_name(rows+i);
        order[i]=i;
    }
    for(unsigned width=1;od_order && width<n;width*=2) {
        for(unsigned lo=0;lo<n;lo+=2*width) {
            unsigned left=lo,right=lo+width,hi=lo+2*width;
            if(hi>n) hi=n;
            for(unsigned j=lo;j<hi;j++) {
                if(right>=hi || (left<lo+width && before(rows+order[left],rows+order[right])))
                    temp[j]=order[left++];
                else temp[j]=order[right++];
            }
        }
        unsigned *t=temp;temp=order;order=t;
    }
    snapshot=rows;positions=order;spare_rows=temp;total=n;
    return 0;
}
static Entry *item(unsigned i) {return snapshot+positions[i];}

static int copy_page(Entry *out,unsigned *page) {
    unsigned n=total;
    unsigned last=n?(n-1)/11:0;
    if(*page>last) *page=last;
    unsigned start=*page*11,count=n-start;
    if(count>12) count=12;
    for(unsigned i=0;i<count;i++) {
        const Byte *p=(const Byte*)item(start+i);
        Byte *q=(Byte*)&out[i];
        for(unsigned j=0;j<sizeof(Entry);j++) q[j]=p[j];
    }
    return count;
}

// On Backspace find the directory we just left in the current view.
// A saved row number can point at another entry after a sort or a rename.
Byte od_focus[PATH_BYTES];
unsigned od_focus_row;
static int matches_directory(Entry *e) {
    if(!(e->attr&16)) return 0;
    if(!e->name[0]) alias_name(e);
    for(unsigned i=0;i<sizeof e->name;i++) {
        if(e->name[i]!=od_focus[i]) return 0;
        if(!od_focus[i]) return 1;
    }
    return 0;
}

int od_sorted(int fd,Entry *out,unsigned *page) {
    if(od_marked) return copy_page(out,page);
    int result=read_catalog(fd,out);
    if(!result && od_focus[0]) {
        for(unsigned i=0;i<total;i++) if(matches_directory(item(i))) {
            *page=i/11;
            od_focus_row=i%11;
            break;
        }
    }
    if(!result) result=copy_page(out,page);
    od_heap(0);
    return result;
}

static void choose_menu(unsigned which) {
    od_menu=which;
    if(which==1) {
        items=0;
        while(items<74 && volumes[items][0]) items++;
        cursor=0;
    } else if(which==2) {
        items=8;cursor=od_order>4?od_order:od_order?od_order-1:0;
    } else {
        items=folders_only?1:2;cursor=folders_only?0:!od_show_all;
    }
}
void od_open(unsigned which,unsigned physical,unsigned temporary,unsigned images,unsigned folders) {
    folders_only=folders;
    unsigned n=0;
    for(unsigned i=0;i<32;i++) if(physical&(1u<<i)) {
        char *p=volumes[n++];
        p[0]='0'+i;p[1]=':';p[2]='/';p[3]=0;
    }
    for(unsigned i=0;i<10;i++) if(temporary&(1u<<i)) {
        char *p=volumes[n++];
        p[0]='/';p[1]='t';p[2]='m';p[3]='p';p[4]='0'+i;p[5]='/';p[6]=0;
    }
    for(unsigned i=0;i<32;i++) if(images&(1u<<i)) {
        char *p=volumes[n++];
        p[0]='/';p[1]='v';p[2]='d';p[3]='0'+i/4;p[4]='/';
        p[5]='1'+i%4;p[6]='/';p[7]=0;
    }
    if(n<74) volumes[n][0]=0;
    choose_menu(which);
}

static unsigned first_visible(void) {return cursor>9?cursor-9:0;}
int od_input(unsigned key,unsigned click,char *dir) {
    if(click) {
        unsigned x=click&65535,y=click>>16;
        if(x<188 || x>=452 || y<40 || y>=68+20*items || y>=268) key=1;
        else if(y<68) {choose_menu(1+(x-188)/88);return 0;}
        else {
            unsigned at=first_visible()+(y-68)/20;
            if(at>=items) return 0;
            cursor=at;key=28;
        }
    }
    switch(key) {
    case 1: od_menu=0;break;
    case 0x4b: case 0x14b: choose_menu(od_menu==1?3:od_menu-1);break;
    case 0x4d: case 0x14d: choose_menu(od_menu==3?1:od_menu+1);break;
    case 0x48: case 0x148: if(cursor) cursor--;break;
    case 0x50: case 0x150: if(cursor+1<items) cursor++;break;
    case 0x1c: case 0x11c:
        if(!items) break;
        if(od_menu==1) {
            const char *p=volumes[cursor];
            while((*dir++=*p++)) {}
        } else if(od_menu==2) {
            if(cursor==7) {
                if(!od_order) od_order=1;
                reverse_order^=1;
            } else {
                od_order=cursor==4?0:cursor>4?cursor:cursor+1;
                reverse_order=0;
            }
        }
        else if(!folders_only) od_show_all=!cursor;
        od_menu=0;
        return 1;
    }
    return 0;
}
static void fill_box(unsigned *frame,int x,int y,int w,int h,unsigned rgb) {
    for(int j=0;j<h;j++) for(int i=0;i<w;i++) frame[(y+j)*640+x+i]=rgb;
}
void od_paint(unsigned *frame) {
    static const char *const tabs[]={"Disks","Sort","Filter"};
    static const char *const sort_items[]={"Name","Type","Date","Size","Original order",
        "Created","Accessed","Reverse order"};
    unsigned start=first_visible(),shown=items-start;
    if(shown>10) shown=10;
    fill_box(frame,186,38,268,32+shown*20,0xade8f4);
    fill_box(frame,188,40,264,28+shown*20,0x263b4c);
    fill_box(frame,188+(od_menu-1)*88,40,88,26,0x365672);
    for(unsigned i=0;i<3;i++) draw_text(200+88*i,45,0xade8f4,tabs[i]);
    for(unsigned i=0;i<shown;i++) {
        unsigned idx=start+i,y=68+20*i;
        if(idx==cursor) fill_box(frame,188,y,264,20,0x304b65);
        const char *s=od_menu==1?volumes[idx]:od_menu==2?sort_items[idx]:
                      folders_only?"Folders only":idx?"Only supported":"*.* - show all";
        draw_text(200,y+2,0xe9edf2,s);
        if(od_menu==2 && idx==7 && reverse_order) draw_text(412,y+2,0xade8f4,"[x]");
    }
}

// Bind marks to the displayed names before another process can reorder them.
// Paging uses this catalog until refresh, a directory change or the last unmark.
void od_reset(void) {
    if(!od_marked) return;
    od_marked=0;
    od_heap(0);
}
static int same_entry(const Entry *a,const Entry *b) {
    if(a->attr!=b->attr || a->size!=b->size || a->modified!=b->modified) return 0;
    if(!b->name[0]) {
        for(unsigned i=0;i<11;i++) if(a->alias[i]!=b->alias[i]) return 0;
        return 1;
    }
    for(unsigned i=0;i<sizeof(a->name);i++) {
        if(a->name[i]!=b->name[i]) return 0;
        if(!a->name[i]) return 1;
    }
    return 0;
}
const char *od_mark(unsigned mode,const char *dir,Entry *page,unsigned number,
                    unsigned count,unsigned selected) {
    if(!count || selected>=count) return "No entries to mark.";
    unsigned first=number*11;
    if(!od_marked) {
        long fd=od_open_dir(dir);
        if(fd<0) return "Cannot read folder. Refresh with Ctrl+R.";
        Entry extra;
        int failed=read_catalog(fd,&extra);
        od_close_dir(fd);
        if(failed) {
            od_heap(0);
            return "Cannot load selection. Check folder size and available memory.";
        }
        int match=first+count<=total;
        for(unsigned i=0;match && i<count;i++) match=same_entry(item(first+i),page+i);
        if(!match) {
            od_heap(0);
            return "Folder changed. Refresh with Ctrl+R.";
        }
        for(unsigned i=0;i<total;i++) od_marks[i]=0;
    }
    if(mode==0) {
        unsigned i=first+selected;
        od_marks[i]^=1;
        if(od_marks[i]) od_marked++; else od_marked--;
    } else {
        od_marked=0;
        for(unsigned i=0;i<total;i++) {
            od_marks[i]=mode==1?1:!od_marks[i];
            od_marked+=od_marks[i];
        }
    }
    if(!od_marked) od_heap(0);
    return 0;
}

#include "../common/file-ops.h"
#include "../common/file-transfer.h"
enum { DELETE=5, COPY_ITEMS=COPY, MOVE_ITEMS=MOVE, DELETE_ITEMS=DELETE,
       BROWSE=0, PROGRESS, PASTE_ITEMS, PATH_LIMIT=PATH_BYTES };
extern long native_call(long,long,long,long,long), clock_ticks(void);
extern long kfm_mutate(unsigned,const char *,const char *,unsigned long);
unsigned long media_generation;
static char source_path[PATH_BYTES],dest_path[PATH_BYTES];
static Byte read_buffer[16384];
static const char *status;
static unsigned dialog;
#include "../common/file-batch.h"

static char batch_text[160],batch_title[96];
static char *append_words(char *p,const char *s) {
    while(*s) *p++=*s++;
    *p=0;
    return p;
}
static char *append_count(char *p,unsigned value) {
    if(value>=10) p=append_count(p,value/10);
    *p++='0'+value%10; *p=0;
    return p;
}
const char *od_prompt(unsigned action) {
    char *p=append_words(batch_title,action==MOVE?"Move ":action==COPY?"Copy ":"Delete ");
    p=append_count(p,od_marked);
    append_words(p,action==DELETE?" marked items including folder contents?":" marked items to an existing folder");
    return batch_title;
}
void od_preview(void) {
    unsigned shown=0;
    for(unsigned i=0;i<total && shown<9;i++) if(od_marks[i]) {
        draw_text(12,96+20*shown,0xe9edf2,(const char*)item(i)->name);
        shown++;
    }
    if(shown<od_marked) draw_text(12,276,0xacbccd,"...");
}
static int join_path(char *out,const char *parent,const Byte *name) {
    unsigned n=0;
    while(parent[n]) {out[n]=parent[n];n++;}
    if(!n || n>=PATH_BYTES-1 || !*name) return 0;
    if(out[n-1]!='/') out[n++]='/';
    if(name[0]=='.' && (!name[1] || (name[1]=='.' && !name[2]))) return 0;
    while(*name) {
        if(*name=='/' || *name=='\\' || *name==':' || n>=PATH_BYTES-1) return 0;
        out[n++]=*name++;
    }
    out[n]=0;
    return 1;
}
static const char *validate(const Entry *e,unsigned action,const char *dir,const char *dest) {
    unsigned long info[8];
    if(!join_path(source_path,dir,e->name)) return "Invalid source path.";
    if(od_stat(source_path,info) || info[1]!=e->attr || info[0]!=e->size ||
       (unsigned)info[2]!=e->modified) return "Source changed. Refresh with Ctrl+R.";
    if(action!=COPY && (info[1]&1)) return "Selection includes a read-only entry.";
    if(action!=DELETE) {
        if(!join_path(dest_path,dest,e->name)) return "Invalid destination path.";
        long result=od_stat(dest_path,info);
        if(!result) return "Destination already exists. No files overwritten.";
        if(result!=-3) return "Cannot check destination.";
    }
    return 0;
}
unsigned od_completed,od_running;
static const char *job_dir,*job_dest;
static Entry *single_entry;
static unsigned single_row;

static const char *batch_directory(void) {return job_dir;}
static Entry *local_entry(unsigned row) {
    return single_entry?single_entry:item(row);
}
static BatchEntry batch_entry(unsigned row) {
    Entry *e=local_entry(row);
    return (BatchEntry){e->size,e->modified,e->attr,(const char *)e->name};
}
static const char *batch_validate(unsigned row) {
    Entry *e=local_entry(row);
    if(!single_entry) return validate(e,batch.op,job_dir,job_dest);
    // The single-item dialog has an explicit destination, including renames.
    // Same-volume moves leave case-only rename handling to the filesystem.
    unsigned long info[8];
    if(od_stat(source_path,info) || info[1]!=e->attr || info[0]!=e->size ||
       (unsigned)info[2]!=e->modified) return "Source changed. Refresh with Ctrl+R.";
    if(batch.op!=COPY && (e->attr&1)) return "Read-only item.";
    if(batch.op==DELETE || (batch.op==MOVE && !cross_volume())) return 0;
    long rc=od_stat(dest_path,info);
    if(!rc) return "Destination already exists. No files overwritten.";
    return rc==-3?0:"Cannot check destination.";
}
static void batch_refresh(void) {
    // The assembly loop owns the page and catalog. Defer reload until it
    // has copied the failed row's name out of the snapshot.
    od_completed=batch.cursor+!!batch.partial_change;
}
static void start_local(unsigned action) {
    batch.op=action;
    batch.paste=batch.preview=batch.waiting=batch.partial_change=0;
    batch.cursor=batch.applying=0;
    batch.generation=media_generation;
    batch.painted=clock_ticks();
    dialog=PROGRESS;
    od_completed=0;
    od_running=1;
}
const char *od_batch(unsigned action,const char *dir,const char *dest) {
    unsigned long info[8];
    if(action!=DELETE && (od_stat(dest,info) || !(info[1]&DIRECTORY)))
        return "Choose an existing destination folder.";
    job_dir=dir;
    job_dest=dest;
    single_entry=0;
    // Merge sort no longer needs the other index array. It remains valid
    // while the marked catalog is pinned for the duration of this operation.
    batch.rows=spare_rows;
    batch.count=0;
    for(unsigned i=0;i<total;i++) if(od_marks[i]) batch.rows[batch.count++]=i;
    if(!batch.count) return "No entries to process.";
    start_local(action);
    return 0;
}
void od_single(unsigned action,Entry *e,const char *src,const char *dest) {
    single_entry=e;
    if(!e->name[0]) alias_name(e);
    ft_append(source_path,src);
    if(action!=DELETE) ft_append(dest_path,dest);
    batch.rows=&single_row;
    batch.count=1;
    start_local(action);
}

const char *od_publish_files(unsigned op,const char *dir,Entry *page,unsigned count,
                             unsigned selected,unsigned long generation) {
    if(!ft_begin(dir,op,generation)) return "Cannot allocate clipboard list.";
    unsigned rows=od_marked?total:count;
    for(unsigned i=0;i<rows;i++) {
        if(od_marked?!od_marks[i]:i!=selected) continue;
        Entry *e=od_marked?item(i):page+i;
        if(!e->name[0]) alias_name(e);
        const char *err=ft_add((const char *)e->name,e->size,e->modified,e->attr);
        if(err) return err;
    }
    return ft_publish();
}

const char *od_prepare_paste(const char *dest) {
    job_dir=dest;
    single_entry=0;
    od_completed=0;
    begin_paste();
    od_running=dialog==PROGRESS;
    return status;
}
void od_execute_paste(void) {
    od_running=1;
    paste_pass(0);
}
void od_abort_job(void) {
    if(od_running) close_stream(1);
    od_running=0;
    dialog=BROWSE;
}
// Return 0 to keep polling, 1 to repaint, 2 to confirm, 3 for the result.
unsigned od_step(unsigned cancel) {
    if(cancel) end_batch("Cancelled.");
    else {
        if(batch.waiting) OS(SYS_WAIT,3,5,0,0);
        if(!advance_batch()) return 0;
    }
    if(dialog==PROGRESS) return 1;
    od_running=0;
    return dialog==PASTE_ITEMS?2:3;
}
const char *od_result(void) {
    if(batch.paste) return status;
    if(batch.reason) {
        if(!batch.applying || single_entry || batch.partial_change) return batch.reason;
        char *p=append_words(batch_text,"Stopped after ");
        p=append_count(p,batch.cursor);
        p=append_count(append_words(p," of "),batch.count);
        p=append_words(p," at ");
        const char *name=progress_name();
        unsigned len=ft_length(name,42);
        while(len && ((Byte)name[len]&192)==128) len--;
        for(unsigned i=0;i<len;i++) *p++=name[i];
        *p=0;
        return batch_text;
    }
    if(single_entry) return 0;
    char *p=append_words(batch_text,batch.op==MOVE?"Moved ":batch.op==COPY?"Copied ":"Deleted ");
    append_words(append_count(p,batch.cursor)," marked items.");
    return batch_text;
}
void od_paint_job(void) {
    const char *label=batch.waiting?"Waiting for disk":!batch.applying?"Checking":
                      batch.op==COPY?"Copying":batch.op==MOVE?"Moving":"Deleting";
    char line[96];
    char *p=append_count(append_words(line,"Completed "),batch.applying?batch.cursor:0);
    append_count(append_words(p," of "),batch.count);
    draw_text(12,44,0xade8f4,label);
    draw_text(12,74,0xe9edf2,progress_name());
    draw_text(12,110,0xacbccd,line);
    if(!batch.applying) {
        append_count(append_words(line,"Checked "),batch.cursor);
        draw_text(12,134,0xacbccd,line);
    } else if(batch.tree || batch.handle) {
        append_words(append_count(line,(unsigned)(batch.copied>>10))," KiB processed");
        draw_text(12,134,0xacbccd,line);
    }
    draw_text(12,276,0xffd68c,"Esc  Cancel");
}

void od_paint_paste(void) {
    draw_text(12,44,0xade8f4,ft_message);
    draw_text(12,68,0xacbccd,transfer->directory);
    unsigned at=transfer->first;
    for(unsigned i=0;i<transfer->count && i<9;i++) {
        TransferItem *e=ft_entry(at);
        draw_text(12,96+i*20,0xe9edf2,e->name);
        at+=sizeof(*e)+ft_span(ft_length(e->name,FT_PATH));
    }
    if(transfer->count>9) draw_text(12,276,0xacbccd,"...");
    draw_text(12,298,0xacbccd,"Enter confirms. Esc cancels.");
}

// The assembly submit handlers use this same NUL-terminated path and byte count.
char prompt[PATH_BYTES];
enum { NAME_CELLS = 76 };
#include "../common/edit-line.h"

unsigned od_edit_begin(const char *source, unsigned component) {
    const char *value = "";
    if (source) {
        value = source;
        for (const char *p = source; *p; ++p)
            if (*p == '/') value = p + 1;
    }
    begin_edit(value, component != 0);
    return caret;
}

unsigned od_edit_key(unsigned raw, unsigned character, unsigned modifiers) {
    if (!(modifiers & 1 && name_shortcut(raw)) && !(modifiers & 2 && move_editor(raw,1)))
        edit_name(raw, character);
    return ft_length(prompt, sizeof prompt);
}

void od_edit_click(unsigned packed) {
    unsigned x = packed & 65535, y = packed >> 16;
    if (x >= 12 && x < 628 && y >= 66 && y < 86)
        place_caret((x - 12 + 4) / 8);
}

void od_paint_edit(unsigned *pixels, unsigned readonly) {
    char visible[4 * NAME_CELLS + 1];
    if (readonly) {
        caret = ft_length(prompt, sizeof prompt);
        view_start = 0;
        anchor = caret;
        edit_error = 0;
    }
    unsigned column = caret_column();
    clipped(visible, prompt + view_start, NAME_CELLS);
    unsigned left, width = selection_columns(&left);
    if (width) fill_box(pixels,12+8*left,66,8*width,20,0x304b65);
    draw_text(12,68,0xe9edf2,visible);
    if (!readonly) {
        if (caret == anchor) fill_box(pixels,12+8*column,68,1,16,0xade8f4);
        draw_text(12,298,edit_error ? 0xffd68c : 0xacbccd, edit_error ? edit_error :
                  "ENTER Confirm   ESC Cancel   Ctrl+A All   Ctrl+C Copy   Ctrl+X Cut   Ctrl+V");
    } else {
        draw_text(12,298,0xacbccd,"ENTER Confirm   ESC Cancel");
    }
}

int od_find_page(Entry *rows,unsigned count) {
    for(unsigned i=0;i<count;i++) if(matches_directory(rows+i)) {
        od_focus_row=i;
        return 1;
    }
    return 0;
}
