// KFar filetool.inc FileSearch_QueryTemplate and FileSearch_SearchTemplate.
// Breadth-first walk with a single directory handle. Paths grow upward
// in the private transfer workspace, result offsets downward.
static struct {
    char mask[PATH_LIMIT],query[PATH_LIMIT],path[PATH_LIMIT];
    unsigned volume,root,legacy,field,running,partial,used,head,tail,count,at,top,next,entries;
    long dir;
} scan;

typedef struct {unsigned next;char path[];} ScanNode;
static ScanNode *scan_node(unsigned off) {return (ScanNode *)((char *)transfer+off);}
static unsigned *scan_index(unsigned i) {return (unsigned *)((char *)transfer+FT_CAP-4*(i+1));}
static char *scan_result(unsigned i) {return scan_node(*scan_index(i))->path;}
static void scan_add(const char *path,int folder,int match) {
    unsigned n=(ft_length(path,PATH_LIMIT)+sizeof(ScanNode)+4)&~3u;
    if (scan.used+n>FT_CAP-4*(scan.count+match)) {scan.partial=1;return;}
    unsigned off=scan.used;
    ScanNode *node=scan_node(off);
    scan.used+=n;
    node->next=0;
    copy_text(node->path,PATH_LIMIT,path);
    if (folder) {
        if (scan.tail) scan_node(scan.tail)->next=off;
        else scan.head=off;
        scan.tail=off;
    }
    if (match) *scan_index(scan.count++)=off;
}
static void scan_stop(void) {
    if (scan.dir>=0) OS(SYS_CLOSE,scan.dir,0,0,0);
    if (view.fd>=0) OS(SYS_CLOSE,view.fd,0,0,0);
    scan.dir=view.fd=-1;
    scan.running=vf.running=0;
}
static int scan_tick(void) {
    if (vf.running) {
        if (!file_search_tick()) return 0;
        if (view.failed) scan.partial=1;
        else if (view.end) scan_add(scan.path,0,1);
        OS(SYS_CLOSE,view.fd,0,0,0);
        view.fd=-1;
        status=0;
        return 1;
    }
    if (!scan.head) {scan_stop();return 1;}
    ScanNode *node=scan_node(scan.head);
    if (scan.dir<0) {
        scan.dir=OS(SYS_OPEN,node->path,0,0,0);
        scan.next=scan.entries=0;
    }
    if (scan.next==scan.entries) {
        long bytes=scan.dir<0?-1:OS(SYS_SYSTEM,105,scan.dir,read_buffer,sizeof read_buffer);
        if (bytes<=0 || bytes>sizeof read_buffer || bytes%sizeof(Dirent)) {
            if (bytes) scan.partial=1;
            if (scan.dir>=0) OS(SYS_CLOSE,scan.dir,0,0,0);
            scan.dir=-1;
            scan.head=node->next;
            return 1;
        }
        scan.next=0;
        scan.entries=bytes/sizeof(Dirent);
    }
    while (scan.next<scan.entries) {
        Dirent *e=read_buffer+scan.next++;
        char alias[13];
        const char *name=e->name;
        if (!*name) {alias_name(alias,e->raw_name);name=alias;}
        if (ft_length(name,sizeof e->name)==sizeof e->name || !ft_name(name,sizeof e->name) ||
            !child_path(scan.path,node->path,name)) {scan.partial=1;continue;}
        int folder=(e->attr&DIRECTORY)!=0;
        int match=match_mask(name,scan.mask);
        if (folder) scan_add(scan.path,1,match && !scan.query[0]);
        else if (match && !scan.query[0]) scan_add(scan.path,0,1);
        else if (match && e->size) {
            view.fd=OS(SYS_OPEN,scan.path,0,0,0);
            if (view.fd<0) {scan.partial=1;continue;}
            view.size=e->size;
            view.start=view.used=view.failed=view.top=view.hex=0;
            detect_charset();
            if (scan.legacy) select_charset(scan.legacy-1);
            if (view.failed) {
                OS(SYS_CLOSE,view.fd,0,0,0);
                view.fd=-1;scan.partial=1;
                continue;
            }
            start_file_search();
            return 1;
        }
    }
    return 1;
}
static void scan_query(void) {
    dialog=FIND_FILES;
    scan.field=0;
    if (!scan.mask[0]) copy_text(scan.mask,PATH_LIMIT,"*");
    begin_edit(scan.mask,0);
    vf.draft=vf.flags;
    status=0;
}
static void scan_field(unsigned field) {
    copy_text(scan.field?scan.query:scan.mask,PATH_LIMIT,prompt);
    scan.field=field;
    begin_edit(field?scan.query:scan.mask,0);
}
static void scan_start(void) {
    scan_field(1);
    if (!scan.mask[0]) {scan_field(0);edit_error="Enter a file mask.";return;}
    if (!valid_query()) {edit_error="Invalid UTF-8 text.";return;}
    if (!ft_allocate()) {edit_error="Cannot allocate search workspace.";return;}
    if (prompt[0]) compile_query();
    scan.volume=panes[active].volume;
    scan.root=panes[active].root_length;
    scan.used=4;
    scan.head=scan.tail=scan.count=scan.at=scan.top=scan.partial=0;
    scan.dir=-1;
    scan_add(panes[active].path,1,0);
    scan.running=1;
    dialog=FIND_RESULTS;
}
static void scan_goto(int preview) {
    if (!scan.count) return;
    scan_stop();
    Pane *p=panes+active;
    char *path=scan_result(scan.at);
    if (preview) {
        unsigned long info[8];
        if (ft_stat(path,info) || (info[1]&DIRECTORY)) {status="Cannot preview this result.";return;}
        copy_text(source_path,PATH_LIMIT,path);
        status=0;
        view_path(info[0]);
        if (dialog==VIEW_FILE && scan.legacy) select_charset(scan.legacy-1);
        return;
    }
    unsigned n=ft_length(path,PATH_LIMIT);
    while (n && path[n-1]!='/') --n;
    if (n<scan.root) return;
    p->volume=scan.volume;
    p->root_length=scan.root;
    unsigned end=n>p->root_length?n-1:n;
    memcpy(p->path,path,end);
    p->path[end]=0;
    reload_at(p,path+n,0);
    dialog=BROWSE;
    status=0;
    if (!current() || compare_text(current()->name,path+n)) status="Result no longer available.";
}
static unsigned scan_rows(void) {return (HEIGHT-80)/16;}
static void scan_move(int step) {
    int at=(int)scan.at+step;
    scan.at=!scan.count || at<0?0:(unsigned)at>=scan.count?scan.count-1:(unsigned)at;
    if (scan.top>scan.at) scan.top=scan.at;
    if (scan.at>=scan.top+scan_rows()) scan.top=scan.at-scan_rows()+1;
}
static void scan_key(unsigned raw,unsigned ch,unsigned mods) {
    if (dialog==FIND_FILES) {
        if (raw==1) dialog=BROWSE;
        else if (raw==0x0f || raw==0x148 || raw==0x150) scan_field(scan.field^1);
        else if (raw==0x3c) vf.draft^=FIND_FOLD;
        else if (raw==0x3d) vf.draft^=FIND_WORD;
        else if (raw==0x42) scan.legacy=(scan.legacy+1)%4;
        else if (raw==0x1c || raw==0x11c) scan_start();
        else if ((mods&CTRL) && name_shortcut(raw)) return;
        else if ((mods&SHIFT) && move_editor(raw,1)) return;
        else edit_name(raw,ch);
        return;
    }
    if (raw==1) {
        if (scan.running) {scan_stop();status="Stopped";}
        else {dialog=BROWSE;status=0;}
    } else if (raw==0x41) {scan_stop();scan_query();}
    else if (raw==0x1c || raw==0x11c || raw==0x3d) scan_goto(raw==0x3d);
    else if (raw==0x148 || raw==0x150) scan_move(raw==0x148?-1:1);
    else if (raw==0x149 || raw==0x151) scan_move(raw==0x149?-(int)scan_rows():(int)scan_rows());
    else if (raw==0x147 || raw==0x14f) scan_move(raw==0x147?-(int)scan.count:(int)scan.count);
}
static void paint_query(void) {
    char line[4*NAME_CELLS+1];
    kfm_box(dialog_x(),dialog_y(),DIALOG_W,DIALOG_H,PANEL);
    dialog_text(16,6,TITLE,"File masks");
    dialog_text(16,50,TITLE,"Containing text (optional)");
    for (unsigned i=0;i<2;i++) {
        int y=26+i*44;
        if (i==scan.field) paint_field_at(line,y);
        else {
            clipped(line,i?scan.query:scan.mask,NAME_CELLS);
            kfm_box(dialog_x()+16,dialog_y()+y-2,540,20,BACK);
            dialog_text(20,y,TEXT,line);
        }
    }
    dialog_text(16,96,TITLE,vf.draft&FIND_FOLD?"F2 [ ] Case sensitive":"F2 [x] Case sensitive");
    dialog_text(214,96,TITLE,vf.draft&FIND_WORD?"F3 [x] Whole words":"F3 [ ] Whole words");
    dialog_text(402,96,TITLE,"F8");
    dialog_text(434,96,TITLE,scan.legacy?charset_names[scan.legacy-1]:"Auto");
    dialog_text(16,118,MUTED,edit_error?edit_error:"Tab switches fields. Separate masks with commas.");
    dialog_text(16,146,TITLE,"[ Enter Search ]     [ Esc Cancel ]");
}
static void paint_results(void) {
    static char line[PATH_LIMIT+1];
    scan_move(0);
    kfm_box(0,0,WIDTH,HEIGHT,BLUE_BG);
    char *p=ft_number(ft_append(line,"Found "),scan.count);
    ft_append(p,scan.partial?" (partial)":"");
    kfm_text(12,4,YELLOW,line);
    for (unsigned i=scan.top;i<scan.count && i<scan.top+scan_rows();i++) {
        int y=26+(i-scan.top)*16;
        if (i==scan.at) kfm_box(8,y,WIDTH-16,16,CYAN_BG);
        clipped(line,scan_result(i),(WIDTH-32)/8);
        kfm_text(12,y,i==scan.at?0:CYAN,line);
    }
    const char *where=scan.running && scan.head?scan_node(scan.head)->path:
        scan.count?scan_result(scan.at):"";
    if (!scan.running && status) where=status;
    clipped(line,where,(WIDTH-32)/8);
    kfm_text(12,HEIGHT-46,PAPER,line);
    kfm_box(0,FOOTER_Y,WIDTH,20,0);
    kfm_text(12,FOOTER_Y,YELLOW,scan.running?"F7 New       Enter Go to       F3 View       Esc Stop":
        "F7 New       Enter Go to       F3 View       Esc Close");
}
static void scan_click(int packed) {
    if (packed<0) return;
    int x=packed&65535,y=(unsigned)packed>>16;
    if (dialog==FIND_FILES) {
        x-=dialog_x();y-=dialog_y();
        if (x<16 || x>=DIALOG_W-16) return;
        if (y>=24 && y<46) scan_field(0);
        if (y>=68 && y<90) scan_field(1);
        if (y>=96 && y<112) scan_key(x<214?0x3c:x<402?0x3d:0x42,0,0);
        if (y>=146 && y<162 && x<300) scan_key(x<160?0x1c:1,0,0);
    } else if (y>=FOOTER_Y) {
        int col=(x-12)/8;
        scan_key(col<13?0x41:col<31?0x1c:col<45?0x3d:1,0,0);
    } else if (y>=26 && (unsigned)(y-26)/16<scan_rows()) {
        unsigned i=scan.top+(y-26)/16;
        if (i>=scan.count) return;
        long now=clock_ticks();
        if (scan.at==i && last_click && now-last_click<=35) {last_click=0;scan_goto(0);}
        else {last_click=now;scan.at=i;}
    }
}
