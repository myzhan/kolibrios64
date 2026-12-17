// KFar editor.inc: F2, insert/replace, search, exit confirmation. The
// native app keeps a gap at the last edit and a snapshot for save checks.
enum { EDIT_CAP=FT_CAP/2, EDIT_NORMAL=0, EDIT_CONFIRM, EDIT_SAVE_AS };
extern long kfar_save(unsigned,const char *,const void *,unsigned long,unsigned long);
static struct {
    unsigned char *data,*snapshot;
    unsigned size,gap,saved,point,top,left,goal;
    unsigned mode,replace,dirty,written,eol,mismatch;
    unsigned long generation,save_generation;
    unsigned hit_end,selecting,mark;
} ed;
static unsigned byte_at(unsigned i) {
    if (i>=ed.size) return 0;
    return ed.data[i<ed.gap?i:i+EDIT_CAP-ed.size];
}
static void gap_at(unsigned at) {
    unsigned room=EDIT_CAP-ed.size;
    while (ed.gap>at) {
        --ed.gap;
        ed.data[ed.gap+room]=ed.data[ed.gap];
    }
    while (ed.gap<at) {
        ed.data[ed.gap]=ed.data[ed.gap+room];
        ++ed.gap;
    }
}
static int newline_at(unsigned at) {
    unsigned c=byte_at(at);
    return c=='\r' || c=='\n';
}
static unsigned following(unsigned at) {
    if (at>=ed.size) return ed.size;
    unsigned b=byte_at(at);
    if (b=='\r' && byte_at(at+1)=='\n') return at+2;
    unsigned n=b<194?1:b<224?2:b<240?3:b<=244?4:1;
    for (unsigned i=1;i<n;i++) if ((byte_at(at+i)&192)!=128) return at+1;
    return at+n;
}
static unsigned preceding(unsigned at) {
    if (!at) return 0;
    if (at>=2 && byte_at(at-2)=='\r' && byte_at(at-1)=='\n') return at-2;
    unsigned i=at-1;
    while (i && at-i<4 && (byte_at(i)&192)==128) --i;
    return following(i)==at?i:at-1;
}
static unsigned line_begin(unsigned at) {
    while (at && !newline_at(at-1)) --at;
    return at;
}
static unsigned line_end(unsigned at) {
    while (at<ed.size && !newline_at(at)) ++at;
    return at;
}
static unsigned next_line(unsigned at) {return following(line_end(at));}
static unsigned prev_line(unsigned at) {return line_begin(preceding(at));}
static unsigned cells_at(unsigned at,unsigned col) {
    unsigned c=byte_at(at);
    if (c=='\t') return 4-(col&3);
    return c>=0xe3 && c<=0xe9 && following(at)-at==3?2:1;
}
static unsigned edit_column(void) {
    unsigned col=0;
    for (unsigned i=line_begin(ed.point);i<ed.point;i=following(i)) col+=cells_at(i,col);
    return col;
}
static void set_column(unsigned start,unsigned goal) {
    unsigned col=0;
    ed.point=start;
    while (ed.point<ed.size && !newline_at(ed.point)) {
        col+=cells_at(ed.point,col);
        if (col>goal) break;
        ed.point=following(ed.point);
    }
    ed.goal=goal;
}
static void edit_move(int dy) {
    unsigned start=line_begin(ed.point);
    if (ed.goal==~0u) ed.goal=edit_column();
    while (dy>0 && line_end(start)<ed.size) {start=next_line(start);--dy;}
    while (dy<0 && start) {start=prev_line(start);++dy;}
    set_column(start,ed.goal);
}
static int edit_selected(void) {return ed.selecting && ed.point!=ed.mark;}
static unsigned edit_first(void) {return edit_selected() && ed.mark<ed.point?ed.mark:ed.point;}
static unsigned edit_last(void) {return edit_selected() && ed.mark>ed.point?ed.mark:ed.point;}
static void editor_paste(void);
static int edit_separator(unsigned at) {
    unsigned b=byte_at(at);
    return b<128 && !(b>='0' && b<='9') && !(lower(b)>='a' && lower(b)<='z') && b!='_';
}
static unsigned edit_word(int direction) {
    unsigned i=ed.point;
    if (direction<0) {
        while (i && edit_separator(preceding(i))) i=preceding(i);
        while (i && !edit_separator(preceding(i))) i=preceding(i);
    } else {
        while (i<ed.size && !edit_separator(i)) i=following(i);
        while (i<ed.size && edit_separator(i)) i=following(i);
    }
    return i;
}
static void edit_replace(unsigned end,const unsigned char *bytes,unsigned n) {
    unsigned start=edit_first();
    if (edit_selected()) end=edit_last();
    if (n>EDIT_CAP-ed.size+end-start) {status="Editor full. Limit is 512 KiB.";return;}
    ed.point=start;
    ed.selecting=ed.hit_end=0;
    ed.goal=~0u;
    gap_at(ed.point);
    ed.size-=end-ed.point;
    for (unsigned i=0;i<n;i++) ed.data[ed.gap++]=bytes[i];
    ed.point=ed.gap;
    ed.size+=n;
    ed.dirty=1;
}
static unsigned encode_scalar(unsigned char *bytes,unsigned ch) {
    unsigned n=ch<128?1:ch<2048?2:ch<65536?3:4;
    for (unsigned i=n;i>1;--i) {bytes[i-1]=128|(ch&63);ch>>=6;}
    bytes[0]=ch|(n==1?0:n==2?192:n==3?224:240);
    return n;
}
static void edit_put(unsigned ch) {
    unsigned char bytes[4];
    unsigned n=0,end=ed.point;
    if (ch=='\n') {
        if (ed.eol!=1) bytes[n++]='\r';
        if (ed.eol!=2) bytes[n++]='\n';
    } else {
        if (ed.replace && !newline_at(end)) end=following(end);
        n=encode_scalar(bytes,ch);
    }
    edit_replace(end,bytes,n);
}
static void open_editor(void) {
    Item *item=current();
    if (!item || item->directory) return;
    if (!item_path(source_path,panes+active,item)) {status="Path too long.";return;}
    // File jobs and the modal editor are mutually exclusive. Reuse the
    // private workspace, outside the movable panel canvas and glyph cache.
    if (!ft_allocate()) {status="Cannot allocate editor buffer.";return;}
    ed.data=(unsigned char *)transfer;
    ed.snapshot=ed.data+EDIT_CAP;
    long n=item->bytes>EDIT_CAP?-10:load_bounded(source_path,ed.data,EDIT_CAP);
    if (n<0) {status=n==-10?"Editor limit 512 KiB. Use F3 to view.":"Cannot read file.";return;}
    ed.eol=0; // default CRLF, otherwise preserve the first local convention
    int first=1;
    for (long i=0;i<n;++i) {
        if (!ed.data[i]) {status="Binary file. Use F3 to view.";return;}
        if (first && (ed.data[i]=='\n' || ed.data[i]=='\r')) {
            ed.eol=ed.data[i]=='\n'?1:i+1<n && ed.data[i+1]=='\n'?0:2;
            first=0;
        }
    }
    if (prefs.eol<=2) ed.eol=prefs.eol;
    memcpy(ed.snapshot,ed.data,n);
    ed.generation=media_generation;
    ed.saved=ed.gap=ed.size=n;
    ed.point=ed.top=ed.left=ed.mode=ed.replace=0;
    ed.selecting=ed.dirty=ed.written=ed.mismatch=0;
    ed.goal=~0u;
    ed.hit_end=0;
    status=0;
    dialog=EDIT_FILE;
}
// A hotplug must not reset the dialog and drop the user's buffer. Refresh
// both file panels when the editor returns control to them.
static int far_media(void) {
    if (dialog!=EDIT_FILE) return update_media();
    unsigned long generation;
    kfm_media(&generation);
    if (generation==ed.generation || ed.mismatch) return 0;
    ed.mismatch=1;
    status="Media changed. Shift+F2 saves a new file.";
    return 1;
}
static int original_matches(void) {
    unsigned char part[4096];
    long fd=OS(SYS_OPEN,source_path,0,0,0);
    if (fd<0) return 0;
    unsigned pos=0;
    int same=0;
    for (;;) {
        long n=OS(SYS_READ,fd,part,sizeof part,0);
        if (n<=0) {same=n==0 && pos==ed.saved;break;}
        if ((unsigned long)n>ed.saved-pos) break;
        for (long i=0;i<n;i++) if (part[i]!=ed.snapshot[pos++]) goto done;
    }
done:
    OS(SYS_CLOSE,fd,0,0,0);
    return same;
}
static int editor_save(int create) {
    if (!create && !ed.dirty) return 1;
    if (!create && (ed.mismatch || !original_matches())) {
        status="File or media changed. Shift+F2 saves a new file.";
        return 0;
    }
    gap_at(ed.size);
    unsigned long generation=create?ed.save_generation:ed.generation;
    long r=kfar_save(create?CREATE_FILE:0,create?prompt:source_path,ed.data,ed.size,generation);
    if (r) {
        status=r==FILE_EXISTS?"File already exists. Choose a new path.":"Save failed. Changes kept. F2 retries.";
        return 0;
    }
    if (create) {
        copy_text(source_path,PATH_LIMIT,prompt);
        ed.generation=generation;
        ed.mismatch=0;
    }
    memcpy(ed.snapshot,ed.data,ed.size);
    ed.saved=ed.size;
    ed.written=1;
    ed.dirty=0;
    status="Saved.";
    return 1;
}
static void leave_editor(void) {
    dialog=BROWSE;
    status=0;
    if (!update_media() && ed.written) {
        refresh_pane(panes);
        refresh_pane(panes+1);
    }
}
static void editor_key(unsigned raw,unsigned ch,unsigned mods) {
    status=0;
    if (raw==0x11c) raw=0x1c;
    if (ed.mode==EDIT_CONFIRM) {
        if (raw==1) ed.mode=EDIT_NORMAL;
        else if (raw==0x31) leave_editor(); // N
        else if (raw==0x15 || raw==0x1c || raw==0x3c) {
            ed.mode=EDIT_NORMAL;
            if (editor_save(0)) leave_editor();
        }
        return;
    }
    if (ed.mode!=EDIT_NORMAL) {
        if (raw==1) ed.mode=EDIT_NORMAL;
        else if (raw==0x1c && prompt[0]) {
            if (editor_save(1)) ed.mode=EDIT_NORMAL;
        } else if ((mods&CTRL) && name_shortcut(raw)) return;
        else if ((mods&SHIFT) && move_editor(raw,1)) return;
        else edit_name(raw,ch);
        return;
    }
    if (raw==1 || raw==0x44) {
        if (!ed.dirty) leave_editor();
        else if (raw==0x44 && (mods&SHIFT)) {
            if (editor_save(0)) leave_editor();
        } else ed.mode=EDIT_CONFIRM;
        return;
    }
    if (raw==0x3c) {
        if (mods&SHIFT) {
            begin_edit(source_path,0);
            kfm_media(&ed.save_generation);
            ed.mode=EDIT_SAVE_AS;
        } else editor_save(0);
        return;
    }
    if (raw==0x2a || raw==0x36 || (raw&127)==0x1d || (raw&127)==0x38) return;
    ed.hit_end=0;
    int insert=raw==0x152 || raw==0x52;
    if ((mods&CTRL) && raw==0x1e) {
        ed.mark=0;ed.point=ed.size;ed.selecting=1;ed.goal=~0u;
        return;
    }
    int cut=((mods&CTRL) && raw==0x2d) || ((mods&SHIFT) && raw==0x153);
    if (cut || ((mods&CTRL) && (raw==0x2e || insert))) {
        if (!edit_selected()) {status="Select text first.";return;}
        unsigned start=edit_first(),end=edit_last();
        gap_at(end);
        if (text_clip_push((const char *)ed.data+start,end-start)<0) {
            status="Cannot copy the selection.";return;
        }
        if (cut) edit_replace(end,0,0);
        return;
    }
    if (((mods&CTRL) && raw==0x2f) || ((mods&SHIFT) && insert)) {editor_paste();return;}
    if (raw==0x148 || raw==0x150 || raw==0x149 || raw==0x151 ||
        raw==0x14b || raw==0x14d || raw==0x147 || raw==0x14f) {
        if (!ed.selecting) ed.mark=ed.point;
        ed.selecting=(mods&SHIFT)!=0;
        if (raw==0x148 || raw==0x150 || raw==0x149 || raw==0x151) {
            int dy=(raw==0x149 || raw==0x151)?(int)view_rows():1;
            edit_move(raw==0x148 || raw==0x149 ? -dy:dy);
        } else {
            ed.goal=~0u;
            if (raw==0x14b) ed.point=(mods&CTRL)?edit_word(-1):preceding(ed.point);
            else if (raw==0x14d) ed.point=(mods&CTRL)?edit_word(1):following(ed.point);
            else if (raw==0x147) ed.point=(mods&CTRL)?0:line_begin(ed.point);
            else ed.point=(mods&CTRL)?ed.size:line_end(ed.point);
        }
        return;
    }
    if (insert) ed.replace^=1;
    else if ((raw==0x153 || raw==0x0e) && edit_selected()) edit_replace(edit_last(),0,0);
    else if (raw==0x153 && ed.point<ed.size) edit_replace(following(ed.point),0,0);
    else if (raw==0x0e && ed.point) {
        unsigned end=ed.point;
        ed.point=preceding(ed.point);
        edit_replace(end,0,0);
    } else if (raw==0x1c) edit_put('\n');
    else if (raw==0x0f) edit_put('\t');
    else if (!(mods&(CTRL|ALT)) && ch>=32 && ch<=0x10ffff &&
             (ch<0xd800 || ch>0xdfff)) edit_put(ch);
}

static void editor_click(int packed) {
    if (ed.mode!=EDIT_NORMAL || packed<0) return;
    unsigned x=packed&65535,y=(unsigned)packed>>16;
    if (y<22 || y>=22+view_rows()*16 || x<8 || x>=(unsigned)WIDTH-8) return;
    unsigned at=ed.top;
    for (unsigned r=(y-22)/16;r && at<ed.size;r--) at=next_line(at);
    ed.hit_end=0;
    if (!ed.selecting) ed.mark=ed.point;
    ed.selecting=(kfm_modifiers()&SHIFT)!=0;
    set_column(at,ed.left+(x-8)/8);
}

static void paint_editor(void) {
    static char line[4100];
    unsigned width=view_cols(),rows=view_rows(),col=edit_column();
    unsigned cursor_line=line_begin(ed.point);
    if (ed.top>cursor_line) ed.top=cursor_line;
    unsigned at=cursor_line;
    for (unsigned row=1;row<rows && at>ed.top;row++) at=prev_line(at);
    if (at>ed.top) ed.top=at;
    if (ed.left>col) ed.left=col;
    else if (col-ed.left>=width) ed.left=col-width+1;
    kfm_box(0,0,WIDTH,HEIGHT,0);
    kfm_box(0,0,WIDTH,19,CYAN_BG);
    clipped(line,source_path,width-16);
    kfm_text(8,1,0,ed.dirty?"*":" ");
    kfm_text(24,1,0,line);
    kfm_text(WIDTH-96,1,0,ed.replace?"Overwrite":"Insert");
    at=ed.top;
    for (unsigned row=0;row<rows;row++) {
        int y=22+row*16;
        unsigned n=0,cell=0;
        for (unsigned i=at;i<ed.size && !newline_at(i) && cell<ed.left+width;) {
            unsigned cells=cells_at(i,cell),end=following(i);
            if (cell+cells>ed.left && cell+cells<=ed.left+width) {
                if ((i>=ed.point && i<ed.hit_end) || (i>=edit_first() && i<edit_last()))
                    kfm_box(8+(cell-ed.left)*8,y,cells*8,16,BLUE_BG);
                if (byte_at(i)<32 || cell<ed.left) {
                    for (unsigned j=0;j<cells;j++) if (cell+j>=ed.left) line[n++]=' ';
                } else for (unsigned j=i;j<end;j++) line[n++]=byte_at(j);
            }
            i=end;
            cell+=cells;
        }
        line[n]=0;
        kfm_text(8,y,CYAN,line);
        if (cursor_line==at)
            kfm_box(8+(col-ed.left)*8,y+(ed.replace?14:0),ed.replace?8:2,ed.replace?2:16,YELLOW);
        if (line_end(at)>=ed.size) break;
        at=next_line(at);
    }
    kfm_text(8,FOOTER_Y,YELLOW,status?status:
        "F2 Save   Shift+F2 Save as   F7 Find   Shift+F7 Next   Shift+F10 Save and exit   Esc Exit");
    if (ed.mode==EDIT_NORMAL) return;
    kfm_box(dialog_x(),dialog_y(),DIALOG_W,DIALOG_H,PANEL);
    if (ed.mode==EDIT_CONFIRM) {
        dialog_text(16,30,TITLE,"File modified. Save before closing?");
        dialog_text(16,88,TEXT,"Y Save and close     N Discard     Esc Continue editing");
        return;
    }
    dialog_text(16,18,TITLE,"Save as a new file");
    paint_far_field(line);
    dialog_text(16,115,MUTED,status?status:edit_error?edit_error:"Enter confirms. Esc cancels.");
}
