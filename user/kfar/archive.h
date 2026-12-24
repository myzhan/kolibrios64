// KFar_Arc ZIP view. Rows group central directory members by their next
// path component, including folders without an explicit directory record.
enum { ZIP_MAX=2048 };
typedef struct {
    unsigned offset,packed,size,crc;
    unsigned short flags,method,length,path_length,mode;
    unsigned char directory,selected,wide,dos[4];
    char name[PATH_LIMIT],path[PATH_LIMIT];
} __attribute__((aligned(8))) ZipMember;
_Static_assert(sizeof(ZipMember)==8232 && __builtin_offsetof(ZipMember,path)==4129,"Unz member layout");
extern int far_zip_open(const char *,const char *,unsigned long,ZipMember **);
extern int far_zip_check(unsigned,const char *);
extern void far_zip_forget(void);
extern int far_zip_extract(unsigned);
extern void far_zip_close(void);
typedef struct { unsigned member,len,dir,mark; } ZipRow;
static struct {
    ZipMember *table;
    ZipRow rows[ZIP_MAX];
    unsigned count,used,at,top,prefix,confirm,pending,index,done,changed;
    unsigned locked,checking,retry,entered,chars,mask_mode;
    char secret[PATH_LIMIT];
    long bytes;
    char path[PATH_LIMIT];
} arc;

// Called by the assembly directory reader only while opening the archive.
// Moving the canvas is safe here because opening and closing repaint it.
long far_zip_space(unsigned bytes) {
    if (arc.bytes || bytes>ZIP_MAX*sizeof(ZipMember)) return -1;
    long base=native_call(SYS_SYSTEM,57,client_prefix+bytes+4L*WIDTH*HEIGHT,0,0);
    if (base<=0) return -1;
    arc.bytes=bytes;
    client_prefix+=bytes;
    frame=(unsigned *)(base+client_prefix);
    return (long)frame-bytes;
}
static void zip_forget(void) {
    far_zip_forget();
    volatile char *p=arc.secret;
    while (arc.entered) p[--arc.entered]=0;
    arc.chars=arc.checking=arc.pending=0;
}
static void zip_release(void) {
    zip_forget();
    far_zip_close();
    arc.table=0;
    if (arc.bytes) {
        client_prefix-=arc.bytes;
        frame=(unsigned *)((char*)frame-arc.bytes);
        arc.bytes=0;
        native_call(SYS_SYSTEM,57,client_prefix+4L*WIDTH*HEIGHT,0,0);
    }
    dialog=BROWSE;
}
static void zip_leave(void) {
    zip_release();
    if (!update_media() && arc.changed) {
        refresh_pane(panes+(active^1));
        if (!compare_text(panes[0].path,panes[1].path)) refresh_pane(panes+active);
    }
    status=0;
}
static int zip_prefix(const char *a,const char *b,unsigned n) {
    for (unsigned i=0;i<n;i++) if (a[i]!=b[i]) return 0;
    return 1;
}
static const char *zip_leaf(ZipRow r) {return arc.table[r.member].path+arc.prefix;}
static int zip_before(ZipRow a,ZipRow b) {
    if (a.dir!=b.dir) return a.dir>b.dir;
    const char *p=zip_leaf(a),*q=zip_leaf(b);
    for (unsigned i=0;i<a.len && i<b.len;i++) {
        int diff=(int)lower((unsigned char)p[i])-(int)lower((unsigned char)q[i]);
        if (diff) return diff<0;
    }
    return a.len<b.len;
}
static void zip_list(void) {
    arc.at=arc.top=arc.used=0;
    for (unsigned i=0;i<arc.count;i++) {
        const ZipMember *m=arc.table+i;
        if (m->path_length<=arc.prefix || !zip_prefix(m->path,arc.path,arc.prefix)) continue;
        const char *leaf=m->path+arc.prefix;
        unsigned n=0;
        while (leaf[n] && leaf[n]!='/') ++n;
        if (!n) continue;
        ZipRow row={i,n,leaf[n]=='/' || m->directory,0};
        if (row.dir) {
            unsigned j=0;
            for (;j<arc.used && arc.rows[j].dir;j++)
                if (arc.rows[j].len==n && zip_prefix(zip_leaf(arc.rows[j]),leaf,n)) break;
            if (j<arc.used && arc.rows[j].dir) continue;
        }
        unsigned at=arc.used++;
        while (at && zip_before(row,arc.rows[at-1])) {
            arc.rows[at]=arc.rows[at-1];--at;
        }
        arc.rows[at]=row;
    }
}
static void zip_open_selected(void) {
    if (!item_path(source_path,panes+active,current())) {status="Path too long.";return;}
    int count=far_zip_open(source_path,panes[active^1].path,media_generation,&arc.table);
    if (count<0 || count>ZIP_MAX) {zip_release();status="Cannot open this ZIP archive.";return;}
    dialog=ZIP_BROWSER;
    arc.count=count;
    arc.path[0]=0;
    arc.prefix=arc.pending=arc.mask_mode=arc.confirm=arc.changed=arc.done=0;
    zip_list();
    status=0;
}
static void zip_move(int step) {
    int at=(int)arc.at+step;
    arc.at=!arc.used || at<0?0:(unsigned)at>=arc.used?arc.used-1:(unsigned)at;
    if (arc.at<arc.top) arc.top=arc.at;
    if (arc.at>=arc.top+VISIBLE_ROWS) arc.top=arc.at-VISIBLE_ROWS+1;
}
static void zip_select(void) {
    unsigned marked=0;
    for (unsigned i=0;i<arc.used;i++) marked+=arc.rows[i].mark;
    for (unsigned i=0;i<arc.count;i++) arc.table[i].selected=0;
    for (unsigned i=0;i<arc.used;i++) {
        ZipRow r=arc.rows[i];
        if (!(marked?r.mark:i==arc.at)) continue;
        ZipMember *m=arc.table+r.member;
        if (!r.dir) {m->selected=1;continue;}
        unsigned len=arc.prefix+r.len;
        for (unsigned j=0;j<arc.count;j++) {
            ZipMember *child=arc.table+j;
            if (child->path_length>=len && zip_prefix(child->path,m->path,len) &&
                (child->path[len]=='/' || (child->path_length==len && child->directory)))
                child->selected=1;
        }
    }
    arc.locked=arc.retry=0;
    for (unsigned i=0;i<arc.count;i++)
        if (arc.table[i].selected && (arc.table[i].flags&1)) arc.locked=1;
    arc.confirm=1;
}
static int zip_tick(void) {
    unsigned long generation;
    unsigned long mask=read_volumes(&generation);
    if (generation!=media_generation || mask!=volume_mask) {
        zip_leave();
        status="Media changed. ZIP closed.";
        return 1;
    }
    if (!arc.pending) return 0;
    // Check one encrypted header per tick before publishing any member.
    if (arc.checking) {
        while (arc.index<arc.count) {
            unsigned i=arc.index++;
            if (!arc.table[i].selected || !(arc.table[i].flags&1)) continue;
            if (far_zip_check(i,arc.secret)) {
                zip_forget();
                arc.confirm=arc.retry=1;
            }
            return 1;
        }
        arc.index=arc.checking=0;
    }
    while (arc.index<arc.count && !arc.table[arc.index].selected) ++arc.index;
    if (arc.index==arc.count) {
        zip_forget();
        status="Extracted to other panel.";
        for (unsigned i=0;i<arc.used;i++) arc.rows[i].mark=0;
    } else {
        arc.changed=1;
        if (far_zip_extract(arc.index++)) {
            zip_forget();
            status="Stopped. Check path, compression, CRC or existing file.";
        } else ++arc.done;
    }
    return 1;
}
static void zip_key(unsigned raw,unsigned mods,unsigned ch) {
    if (arc.pending) {
        if (raw==1) {zip_forget();status="Extraction stopped. Completed files were kept.";}
        return;
    }
    status=0;
    if (arc.mask_mode) {
        if (raw==1) arc.mask_mode=0;
        else if (raw==0x1c || raw==0x11c) {
            for (unsigned i=0;i<arc.used;i++) {
                ZipRow *row=arc.rows+i;
                if (match_mask_range(zip_leaf(*row),row->len,prompt))
                    row->mark=arc.mask_mode==SELECT_MASK;
            }
            arc.mask_mode=0;
        } else edit_mask(raw,ch,mods);
        return;
    }
    if (arc.confirm) {
        if (raw==1) {zip_forget();arc.confirm=0;return;}
        if (raw==0x1c || raw==0x11c) {
            arc.confirm=0;arc.done=arc.index=0;arc.pending=1;
            arc.checking=arc.locked;
        } else if (arc.locked && raw==0x0e && arc.entered) {
            unsigned n=previous(arc.secret,arc.secret+arc.entered)-arc.secret;
            while (arc.entered>n) arc.secret[--arc.entered]=0;
            --arc.chars;
        } else if (arc.locked && !(mods&(CTRL|ALT)) && ch>=32 && ch!=127 &&
                   ch<=0x10ffff && (ch<0xd800 || ch>0xdfff)) {
            unsigned char bytes[4];
            unsigned n=encode_scalar(bytes,ch);
            if (arc.entered+n<sizeof arc.secret) {
                memcpy(arc.secret+arc.entered,bytes,n);
                arc.entered+=n;
                arc.secret[arc.entered]=0;
                ++arc.chars;
            }
        }
        return;
    }
    if (raw==1 || raw==0x44) {zip_leave();return;}
    if (raw==0x0e) {
        if (!arc.prefix) {zip_leave();return;}
        unsigned end=--arc.prefix;
        while (arc.prefix && arc.path[arc.prefix-1]!='/') --arc.prefix;
        zip_list();
        // Match the directory just left before truncating its path.
        for (unsigned i=0;i<arc.used;i++) {
            ZipRow row=arc.rows[i];
            if (row.dir && row.len==end-arc.prefix &&
                zip_prefix(zip_leaf(row),arc.path+arc.prefix,row.len)) {
                zip_move(i);
                break;
            }
        }
        arc.path[arc.prefix]=0;
        return;
    }
    if (!arc.used) return;
    ZipRow *r=arc.rows+arc.at;
    if (raw==0x148 || raw==0x150) zip_move(raw==0x148?-1:1);
    else if (raw==0x149 || raw==0x151) zip_move(raw==0x149?-VISIBLE_ROWS:VISIBLE_ROWS);
    else if (raw==0x147 || raw==0x14f) zip_move(raw==0x147?-ZIP_MAX:ZIP_MAX);
    else if ((raw==0x1c || raw==0x11c) && r->dir) {
        if (arc.prefix+r->len+1>=PATH_LIMIT) {status="Path too long.";return;}
        memcpy(arc.path+arc.prefix,zip_leaf(*r),r->len);
        arc.prefix+=r->len;
        arc.path[arc.prefix++]='/';arc.path[arc.prefix]=0;
        zip_list();
    } else if (raw==0x152 || raw==0x52) {r->mark^=1;zip_move(1);}
    else if (raw==0x4e || raw==0x4a) {
        begin_edit("*",0);
        arc.mask_mode=raw==0x4e?SELECT_MASK:UNSELECT_MASK;
    } else if (raw==0x37 || raw==0x137 || ((mods&CTRL) && raw==0x1e)) {
        for (unsigned i=0;i<arc.used;i++) arc.rows[i].mark=(raw&255)==0x37?!arc.rows[i].mark:1;
    } else if (raw==0x3f || raw==0x1c || raw==0x11c) zip_select();
}
static void zip_click(int packed) {
    if (packed<0 || arc.mask_mode || arc.confirm || arc.pending) return;
    unsigned x=packed&65535,y=(unsigned)packed>>16;
    if (y>=FOOTER_Y) {zip_key(x<WIDTH/2?0x3f:1,0,0);return;}
    if ((x>=WIDTH/2)!=active) return;
    if (y<LIST_TOP) {zip_key(0x0e,0,0);return;}
    unsigned row=arc.top+(y-LIST_TOP)/ROW_HEIGHT;
    if (row>=arc.used || y>=LIST_TOP+LIST_HEIGHT) return;
    long tick=clock_ticks();
    if (arc.at==row && last_click && tick-last_click<=35) {last_click=0;zip_key(0x1c,0,0);}
    else {arc.at=row;last_click=tick;}
}
static void paint_archive(void) {
    static char label[PATH_LIMIT+1],leaf[PATH_LIMIT+1];
    zip_move(0);
    kfm_box(0,0,WIDTH,HEIGHT,BLUE_BG);
    panel(active^1);
    int x=4+active*(WIDTH/2),w=PANE_WIDTH,cells=(w-16)/8;
    kfm_box(x,1,w,17,CYAN_BG);
    clipped(label,arc.prefix?arc.path:source_path,cells-5);
    kfm_text(x+4,2,0,"ZIP");
    kfm_text(x+36,2,0,label);
    kfm_text(x+8,19,YELLOW,"Name");
    kfm_text(x+w-84,19,YELLOW,"Size");
    if (!arc.used) kfm_text(x+8,LIST_TOP,CYAN,"Empty directory");
    for (unsigned i=arc.top;i<arc.used && i<arc.top+VISIBLE_ROWS;i++) {
        ZipRow r=arc.rows[i];
        int y=LIST_TOP+(i-arc.top)*ROW_HEIGHT;
        unsigned ink=r.mark?YELLOW:i==arc.at?0:r.dir?PAPER:CYAN;
        if (i==arc.at) kfm_box(x,y,w,16,CYAN_BG);
        memcpy(leaf,zip_leaf(r),r.len);leaf[r.len]=0;
        clipped(label,leaf,cells-11);
        kfm_text(x+8,y,ink,label);
        compact_size(label,arc.table[r.member].size);
        kfm_text(x+w-84,y,ink,r.dir?"<DIR>":label);
    }
    kfm_box(0,HEIGHT-35,WIDTH,35,0);
    if (arc.pending) {
        ft_append(ft_number(label,arc.done)," extracted. Esc stops after the current member.");
        kfm_text(8,HEIGHT-35,YELLOW,arc.checking?"Checking encrypted entries. Esc cancels.":label);
    } else kfm_text(8,HEIGHT-35,YELLOW,status?status:"Enter Open  Backspace Parent  Ins Mark  +/- Mask  Ctrl+A All");
    kfm_text(8,FOOTER_Y,CYAN,"F5 Extract to other panel");
    kfm_text(WIDTH/2,FOOTER_Y,CYAN,"Esc Close ZIP");
    if (arc.mask_mode) paint_mask(label,arc.mask_mode);
    if (arc.confirm) {
        kfm_box(dialog_x(),dialog_y(),DIALOG_W,DIALOG_H,PANEL);
        dialog_text(16,20,TITLE,"Extract selected paths, keeping ZIP subdirectories?");
        clipped(label,panes[active^1].path,NAME_CELLS);
        dialog_text(16,arc.locked?40:60,TEXT,label);
        if (arc.locked) {
            dialog_text(16,60,TITLE,"Password");
            unsigned n=arc.chars<32?arc.chars:32;
            for (unsigned i=0;i<n;i++) label[i]='*';
            label[n]=0;
            dialog_text(96,60,TITLE,label);
            if (arc.retry) dialog_text(16,80,TITLE,"Wrong password or unsupported ZIP entry.");
        }
        dialog_text(16,108,MUTED,"Existing files are kept. Enter extracts. Esc cancels.");
    }
}
