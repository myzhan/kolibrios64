// editor.inc and viewer.inc share find_in_file_dlg and SearchString.
// Reuse search.inc prefix function for both file sources. Retain only the
// prefix links instead of expanding the 256-byte FSM row for every state.
// Decode UTF-8 on both sides so a folded Cyrillic letter stays one symbol.
enum { FIND_FOLD=1, FIND_WORD=2, FIND_CHUNK=32768 };
static struct {
    char text[PATH_LIMIT];
    unsigned flags,draft,editing,running,count,matched,length,span;
    unsigned pattern[PATH_LIMIT],prefix[PATH_LIMIT];
    // Remember the left boundary without ever seeking back across pages.
    unsigned char boundary[2*PATH_LIMIT];
    unsigned previous_space;
    Offset at;
} vf;
static unsigned find_symbol(const char *p,const char *end) {
    return vf.flags&FIND_FOLD ? scalar(p,end) : raw_scalar(p,end);
}
static unsigned find_advance(unsigned length,unsigned c) {
    while (length && vf.pattern[length]!=c) length=vf.prefix[length-1];
    return length+(vf.pattern[length]==c);
}
static int file_separator(int b) {
    return b<=32 || (b<128 && !(b>='0' && b<='9') &&
        !(lower(b)>='a' && lower(b)<='z') && b!='_');
}
static void start_file_search(void) {
    view.failed=0;
    vf.span=vf.length;
    if (dialog==EDIT_FILE) {
        // The cursor can be on a multibyte glyph or a CRLF pair. Start
        // after that symbol and leave the gap and dirty state untouched.
        ed.selecting=0;
        vf.at=following(ed.point);
        ed.hit_end=0;
    } else {
        vf.at=text_start(view.end?view.hit+unit_size():view.top);
        view.end=0;
        if (view.encoding<UNICODE_16) vf.span=vf.count;
        if (view.encoding==UNICODE_16) {
            vf.span=2*vf.count;
            for (unsigned i=0;i<vf.count;i++) if (vf.pattern[i]>0xffff) vf.span+=2;
        }
    }
    vf.running=1;
    vf.matched=0;
    status="Searching... Esc cancels.";
    vf.previous_space=vf.at<=text_start(0) || file_separator(file_unit(vf.at-unit_size()));
}
// Clipboard text can be malformed. Reject it before replacing a valid
// query because the match start is calculated from the UTF-8 byte count.
static int valid_query(void) {
    for (const unsigned char *p=(const unsigned char *)prompt;*p;) {
        unsigned bytes=view_utf8_size(*p);
        if (!bytes) return 0;
        for (unsigned i=1;i<bytes;i++)
            if (!view_continuation(*p,i,p[i])) return 0;
        p+=bytes;
    }
    return 1;
}
static void compile_query(void) {
    vf.flags=vf.draft;
    vf.length=copy_text(vf.text,sizeof vf.text,prompt);
    vf.count=0;
    for (unsigned i=0;prompt[i];) {
        unsigned next=next_char(i),c=find_symbol(prompt+i,prompt+next);
        unsigned n=vf.count++;
        vf.pattern[n]=c;
        vf.prefix[n]=n?find_advance(vf.prefix[n-1],c):0;
        i=next;
    }
}
static void find_dialog_key(unsigned raw,unsigned ch,unsigned mods) {
    if (raw==1) vf.editing=0;
    else if (raw==0x3c) vf.draft^=FIND_FOLD;
    else if (raw==0x3d) vf.draft^=FIND_WORD;
    else if (raw==0x1c || raw==0x11c) {
        if (!prompt[0]) {edit_error="Enter text to find.";return;}
        if (!valid_query()) {edit_error="Invalid UTF-8 text.";return;}
        compile_query();
        vf.editing=0;
        start_file_search();
    } else if ((mods&CTRL) && name_shortcut(raw)) return;
    else if ((mods&SHIFT) && move_editor(raw,1)) return;
    else edit_name(raw,ch);
}
static void file_search_key(unsigned raw,unsigned ch,unsigned mods) {
    if (vf.editing) {find_dialog_key(raw,ch,mods);return;}
    if (vf.running) {
        if (raw==1) {vf.running=0;status="Search cancelled.";}
        return;
    }
    status=0;
    if (raw==0x41) {
        if ((mods&SHIFT) && vf.count) start_file_search();
        else {
            begin_edit(vf.text,0);
            vf.draft=vf.flags;
            vf.editing=1;
        }
        return;
    }
}
// Both the page cache and the gap buffer are read only while searching.
static int file_search_tick(void) {
    Offset size=dialog==EDIT_FILE?ed.size:view.size;
    Offset stop=vf.at+FIND_CHUNK;
    while (!view.failed && vf.at<size && vf.at<stop) {
        unsigned c,bytes=file_glyph(vf.at,&c);
        if (!bytes || view.failed) break;
        if (vf.flags&FIND_FOLD) c=fold_scalar(c);
        if (vf.flags&FIND_WORD) {
            vf.boundary[vf.at%sizeof vf.boundary]=vf.previous_space;
            vf.previous_space=c!=~0u && file_separator(c);
        }
        vf.at+=bytes;
        vf.matched=find_advance(vf.matched,c);
        if (vf.matched!=vf.count) continue;
        vf.matched=vf.prefix[vf.count-1];
        // Matching uses Unicode scalars, highlighting uses source bytes.
        Offset start=vf.at-vf.span;
        if (vf.flags&FIND_WORD) {
            if (!vf.boundary[start%sizeof vf.boundary]) continue;
            if (!file_separator(file_unit(vf.at))) continue;
            if (view.failed) break;
        }
        if (dialog==EDIT_FILE) {
            ed.point=start;
            ed.hit_end=vf.at;
            ed.goal=~0u;
        } else {
            view.hit=view.top=start;
            view.end=vf.at;
            view.left=0;
        }
        vf.running=0;
        status=0;
        return 1;
    }
    if (vf.at<size && !view.failed) return 0;
    vf.running=0;
    if (!view.failed) status="Text not found.";
    return 1;
}
static void paint_file_find(void) {
    char line[4*NAME_CELLS+1];
    kfm_box(dialog_x(),dialog_y(),DIALOG_W,DIALOG_H,PANEL);
    dialog_text(16,18,TITLE,"Find text");
    paint_far_field(line);
    dialog_text(16,80,TEXT,(vf.draft&FIND_FOLD)?"F2 [ ] Case sensitive":"F2 [x] Case sensitive");
    dialog_text(16,104,TEXT,(vf.draft&FIND_WORD)?"F3 [x] Whole words":"F3 [ ] Whole words");
    dialog_text(16,142,MUTED,edit_error?edit_error:"Enter searches. Esc cancels.");
}
