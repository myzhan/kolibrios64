// KFar F12. Panels are screen zero. Inactive screens occupy contiguous
// blocks in the same stable heap as the panel names, before the canvas.
// No screen points into another screen's temporary transfer workspace.
typedef struct Screen Screen;
struct Screen {
    NamePool owner;
    Screen *next;
    unsigned kind,side;
    unsigned long generation;
    char path[PATH_LIMIT];
    __typeof__(ed) editor;
    __typeof__(view) viewer;
    __typeof__(scan) results;
    unsigned char data[];
};
static Screen *parked;
static unsigned parked_count,screen_number,menu_open,menu_at,menu_top;
static int screen_file(void) {
    return dialog==VIEW_FILE || dialog==EDIT_FILE || dialog==FIND_RESULTS;
}
static unsigned screen_active(void) {
    return screen_file()?(screen_number?screen_number:parked_count+1):0;
}
static Screen **screen_link(unsigned index) {
    Screen **slot=&parked;
    while (--index) slot=&(*slot)->next;
    return slot;
}
static void *scratch_blocks(unsigned bytes) {
    unsigned blocks=(bytes+NAME_BLOCK-1)/NAME_BLOCK;
    unsigned start=0;
    for (unsigned i=0;i<NAME_BLOCKS;i++) {
        if (i<name_blocks && name_owner[i]) {start=i+1;continue;}
        if (i+1-start<blocks) continue;
        if (i>=name_blocks && !resize_names(i+1)) return 0;
        NamePool *s=(NamePool *)(name_base+start*NAME_BLOCK);
        for (unsigned j=start;j<=i;j++) name_owner[j]=s;
        return s;
    }
    return 0;
}
// text_clip_read converts legacy codepages in two disjoint buffers.
// Keep the gap and original snapshot intact until validation succeeds.
static void editor_paste(void) {
    NamePool *owner=scratch_blocks(sizeof(NamePool)+2*EDIT_CAP);
    if (!owner) {status="Not enough memory to paste.";return;}
    unsigned char *src=(unsigned char *)(owner+1),*out=src+EDIT_CAP;
    long n=text_clip_read(src,EDIT_CAP);
    unsigned used=0;
    if (n<=0 || n>EDIT_CAP) {status="Cannot paste this clipboard item.";goto done;}
    for (long i=0;i<n;i++) {
        unsigned c=src[i];
        if (!c) {status="Cannot paste binary data.";goto done;}
        if (c=='\r' || c=='\n') {
            if (c=='\r' && i+1<n && src[i+1]=='\n') ++i;
            if (used>EDIT_CAP-(ed.eol?1:2)) goto full;
            if (ed.eol!=1) out[used++]='\r';
            if (ed.eol!=2) out[used++]='\n';
        } else {
            if (used==EDIT_CAP) goto full;
            out[used++]=c;
        }
    }
    edit_replace(edit_last(),out,used);
    goto done;
full:
    status="Editor full. Limit is 512 KiB.";
done:
    release_pool(owner);
    trim_names();
}
static int screen_park(unsigned index) {
    int result=dialog==FIND_RESULTS || (dialog==VIEW_FILE && view.from_results);
    unsigned bytes=dialog==EDIT_FILE?ed.size+ed.saved:result?scan.used+4*scan.count:0;
    Screen *s=scratch_blocks(sizeof(Screen)+bytes);
    if (!s) {status="Not enough memory to switch screens.";return 0;}
    s->kind=dialog;
    s->generation=media_generation;
    copy_text(s->path,PATH_LIMIT,source_path);
    if (dialog==EDIT_FILE) {
        gap_at(ed.size);
        s->editor=ed;
        memcpy(s->data,ed.data,ed.size);
        memcpy(s->data+ed.size,ed.snapshot,ed.saved);
    } else if (dialog==VIEW_FILE) {
        s->viewer=view;
        view.fd=-1;
    }
    if (result) {
        s->side=active;
        s->results=scan;
        memcpy(s->data,transfer,scan.used);
        if (scan.count) memcpy(s->data+scan.used,scan_index(scan.count-1),scan.count*4);
    }
    Screen **slot=screen_link(index);
    s->next=*slot;
    *slot=s;
    ++parked_count;
    return 1;
}
static void screen_remove(Screen **slot) {
    Screen *s=*slot;
    *slot=s->next;
    --parked_count;
    release_pool(&s->owner);
}
static void screen_resume(unsigned index) {
    screen_number=index;
    status=0;
    dialog=BROWSE;
    if (!index) return;
    Screen **slot=screen_link(index);
    Screen *s=*slot;
    dialog=s->kind;
    copy_text(source_path,PATH_LIMIT,s->path);
    if (dialog==EDIT_FILE) {
        ed=s->editor;
        memcpy(ed.data,s->data,ed.size);
        memcpy(ed.snapshot,s->data+ed.size,ed.saved);
        if (ed.generation!=media_generation) ed.mismatch=1;
        if (ed.mismatch) status="Media changed. Shift+F2 saves a new file.";
    } else if (dialog==VIEW_FILE) view=s->viewer;
    if (dialog==FIND_RESULTS || (dialog==VIEW_FILE && view.from_results)) {
        active=s->side;
        scan=s->results;
        memcpy(transfer,s->data,scan.used);
        if (scan.count) memcpy(scan_index(scan.count-1),s->data+scan.used,scan.count*4);
    }
    screen_remove(slot);
    trim_names();
}
// Drop readers on a media change, but keep edits even when the original
// volume is gone. The save path also checks the generation in the kernel.
static void screen_media(void) {
    unsigned i=1;
    for (Screen **p=&parked;*p;) {
        Screen *s=*p;
        if (s->kind==EDIT_FILE || s->generation==media_generation) {
            p=&s->next;
            ++i;
            continue;
        }
        if (s->kind==VIEW_FILE) OS(SYS_CLOSE,s->viewer.fd,0,0,0);
        if (screen_number>i) --screen_number;
        screen_remove(p);
    }
    trim_names();
}
static void screen_switch(unsigned index) {
    unsigned old=screen_active();
    menu_open=0;
    if (index==old) return;
    if (dialog==EDIT_FILE && ed.generation!=media_generation && index &&
        (*screen_link(index-(index>old)))->kind!=EDIT_FILE) {
        status="Media changed. Return to panels first.";
        return;
    }
    int refresh=dialog==EDIT_FILE && ed.written;
    if (old && !screen_park(old)) return;
    screen_resume(index);
    last_click=0;
    if (!index && old) {
        if (update_media()) screen_media();
        else if (refresh) {refresh_pane(panes);refresh_pane(panes+1);}
    }
}
static int closing_screens;
static int screen_close_request(void) {
    close_actions();
    menu_open=quick_active=0;
    if (dialog!=EDIT_FILE || !ed.dirty) {
        unsigned index=1;
        Screen *s=parked;
        while (s && (s->kind!=EDIT_FILE || !s->editor.dirty)) {++index;s=s->next;}
        if (!s) return 1;
        // Retire temporary users of the transfer area before restoring a
        // suspended editor. Never overwrite an in-progress copy or ZIP.
        if (dialog==PROGRESS) {close_stream(1);dialog=BROWSE;}
        if (dialog==FILE_INFO) stop_info();
        if (dialog==ZIP_BROWSER) zip_leave();
        if (scan.running) scan_stop();
        if (!screen_file()) dialog=BROWSE;
        if (dialog==VIEW_FILE) view.menu=0;
        if (dialog==EDIT_FILE) ed.mode=EDIT_NORMAL;
        if (screen_active() && index>=screen_active()) ++index;
        screen_switch(index);
        if (dialog!=EDIT_FILE || !ed.dirty) return 0;
    }
    vf.editing=vf.running=0;
    closing_screens=1;
    ed.mode=EDIT_CONFIRM;
    return 0;
}
static unsigned screen_count(void) {return 1+parked_count+(screen_active()!=0);}
static void screen_reveal(void) {
    if (menu_at<menu_top) menu_top=menu_at;
    if (menu_at>=menu_top+7) menu_top=menu_at-6;
}
static int screen_key(unsigned raw,unsigned ch,unsigned mods) {
    if (!menu_open) {
        if (raw!=0x58 && !(raw==0x0f && (mods&CTRL))) return 0;
        if ((dialog!=BROWSE && !screen_file()) || vf.running || vf.editing || scan.running ||
            (dialog==EDIT_FILE && ed.mode!=EDIT_NORMAL) || (dialog==VIEW_FILE && view.menu)) return 0;
        quick_active=0;
        menu_at=screen_active();
        menu_top=0;
        menu_open=1;
        if (raw==0x0f) screen_switch((menu_at+(mods&SHIFT?screen_count()-1:1))%screen_count());
    } else if (raw==1 || raw==0x58) menu_open=0;
    else if (raw==0x1c || raw==0x11c) screen_switch(menu_at);
    else if (raw==0x148) menu_at=menu_at?menu_at-1:screen_count()-1;
    else if (raw==0x150) menu_at=(menu_at+1)%screen_count();
    else if (raw==0x147) menu_at=0;
    else if (raw==0x14f) menu_at=screen_count()-1;
    else if (raw==0x149) menu_at=menu_at>7?menu_at-7:0;
    else if (raw==0x151) menu_at=menu_at+7<screen_count()?menu_at+7:screen_count()-1;
    else {
        ch=lower(ch);
        unsigned index=ch>='0' && ch<='9'?ch-'0':ch>='a' && ch<='z'?ch-'a'+10:~0u;
        if (index<screen_count()) screen_switch(index);
    }
    screen_reveal();
    return 1;
}
static void screen_click(int packed) {
    int x=(packed&65535)-dialog_x(),y=(packed>>16)-dialog_y()-28;
    if (x<12 || x>=DIALOG_W-12 || y<0 || y>=7*18) {menu_open=0;return;}
    unsigned i=menu_top+y/18;
    if (i<screen_count()) screen_switch(i);
}
static void paint_screens(void) {
    char line[4*NAME_CELLS+1];
    kfm_box(dialog_x(),dialog_y(),DIALOG_W,DIALOG_H,PANEL);
    dialog_text(16,6,TITLE,"Screens");
    unsigned current=screen_active();
    for (unsigned i=menu_top;i<screen_count() && i<menu_top+7;i++) {
        int y=28+18*(i-menu_top);
        unsigned ink=i==menu_at?0:TITLE;
        if (i==menu_at) kfm_box(dialog_x()+12,dialog_y()+y,DIALOG_W-24,17,CYAN_BG);
        char key[3]={i<10?'0'+i:i<36?'A'+i-10:' ','.',0};
        dialog_text(16,y,ink,key);
        if (!i) {dialog_text(48,y,ink,"Panels");continue;}
        Screen *s=i==current?0:*screen_link(i-(current && i>current));
        unsigned kind=s?s->kind:dialog;
        const char *name=s?s->path:source_path;
        const char *label="Viewer";
        if (kind==EDIT_FILE) label=(s?s->editor.dirty:ed.dirty)?"Editor *":"Editor";
        if (kind==FIND_RESULTS) {label="Search";name=s?s->results.mask:scan.mask;}
        dialog_text(48,y,ink,label);
        clipped(line,name,52);
        dialog_text(128,y,ink,line);
    }
    dialog_text(16,156,MUTED,"Enter selects. Esc cancels. Ctrl+Tab cycles screens.");
}
