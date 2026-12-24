// KFar panels_OnKey, quick_find, quick_find_next, quick_find_prev and
// QuickSearchDlg. Keep the original 64-character limit, counting UTF-8
// characters instead of bytes. ZIP panel rows are non-terminated slices.
enum { QUICK_LIMIT=64, QUICK_CELLS=18 };
static unsigned quick_active,quick_chars;
static const char *quick_next(const char *s,const char *end) {
    const char *next=s+1;
    while (next<end && next-s<4 && (*next&192)==128) ++next;
    return next;
}
static int quick_match(unsigned i) {
    int zip=dialog==ZIP_BROWSER;
    const char *p=zip?zip_leaf(arc.rows[i]):panes[active].items[i].name;
    const char *end=p+(zip?arc.rows[i].len:ft_length(p,QUICK_LIMIT*4));
    for (const char *q=prompt;*q;) {
        if (p==end) return 0;
        const char *a=quick_next(p,end),*b=quick_next(q,prompt+caret);
        if (scalar(p,a)!=scalar(q,b)) return 0;
        p=a;q=b;
    }
    return 1;
}
static int quick_find(int step) {
    Pane *pane=panes+active;
    int zip=dialog==ZIP_BROWSER;
    unsigned count=zip?arc.used:pane->count,start=zip?arc.at:pane->selected;
    // Extending a prefix tests the cursor first. Ctrl+Enter and its
    // reverse start one row away and stop at the original cursor.
    unsigned i=start;
    for (unsigned tried=0;tried<count;tried++) {
        if (tried || step) {
            if (step<0) i=i?i-1:count-1;
            else i=i+1==count?0:i+1;
            if (i==start) break;
        }
        if (!quick_match(i)) continue;
        if (i!=start) {
            unsigned rows=zip?VISIBLE_ROWS:panel_capacity(pane),limit=count>rows?count-rows:0;
            unsigned top=i>rows/2?i-rows/2:0;
            if (top>limit) top=limit;
            if (zip) {arc.at=i;arc.top=top;}
            else {pane->selected=i;pane->first=top;}
        }
        return 1;
    }
    return 0;
}
static int quick_key(unsigned raw,unsigned ch,unsigned mods) {
    if (dialog!=BROWSE && (dialog!=ZIP_BROWSER || arc.mask_mode || arc.confirm || arc.pending)) return 0;
    if (quick_active) {
        unsigned code=raw&127;
        if (code==0x1d || code==0x38 || code==0x2a || code==0x36) return 1;
        if ((mods&CTRL) && code==0x1c) {quick_find(mods&SHIFT?-1:1);return 1;}
        if (raw==0x0e) {
            if (quick_chars) {edit_name(raw,0);--quick_chars;}
            return 1;
        }
        if (raw==1) {quick_active=0;return 1;}
    }
    if (raw>=0x40 || ch<32 || ch==127 || ch>0x10ffff || (ch>=0xd800 && ch<=0xdfff) || (mods&CTRL)) {
        quick_active=0;
        return 0; // Normal panel keys still act on the match.
    }
    if (!quick_active) {
        if (!(mods&ALT)) return 0;
        begin_edit("",0);
        quick_chars=0;quick_active=1;
        status=0;
    }
    if (quick_chars<QUICK_LIMIT) {
        unsigned saved=caret;
        edit_name(raw,ch);
        if (caret!=saved && quick_find(0)) ++quick_chars;
        else {caret=anchor=saved;prompt[saved]=0;}
    }
    return 1;
}
static void quick_paint(void) {
    if (!quick_active) return;
    int x=4+active*(WIDTH/2)+10*8,y=HEIGHT-68;
    kfm_box(x,y,20*8,48,CYAN_BG);
    kfm_text(x+7*8,y,YELLOW,"Search");
    kfm_box(x+8,y+16,QUICK_CELLS*8,16,0);
    const char *start=prompt+caret;
    unsigned cells=0;
    while (start>prompt) {
        const char *q=previous(prompt,start);
        unsigned n=name_cells(q);
        if (cells+n>=QUICK_CELLS) break;
        cells+=n;
        start=q;
    }
    kfm_text(x+8,y+16,CYAN,start);
    kfm_box(x+8+8*cells,y+30,8,2,PAPER);
}
