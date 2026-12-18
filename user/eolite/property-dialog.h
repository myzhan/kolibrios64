static void finish_properties(const char *notice) {
    stop_info();
    dialog=BROWSE;
    if (attrs.applying) refresh_pane(panes);
    attrs.applying=0;
    last_click=0;
    status=notice;
}
static int properties_step(void) {
    int dirty=advance_info();
    if (attrs.applying && !info.running)
        finish_properties(totals.partial?"Some attributes could not be changed.":"Attributes updated.");
    return dirty;
}
static void property_key(unsigned raw) {
    if (raw==1) {
        finish_properties(attrs.applying?"Stopped. Completed changes kept.":0);
        return;
    }
    if (attrs.applying) return;
    if (raw==0x13) attributes_toggle(ATTR_READ);
    if (raw==0x23) attributes_toggle(ATTR_HIDDEN);
    if (raw==0x1f) attributes_toggle(ATTR_SYSTEM);
    if (raw==0x17) attributes_toggle(ATTR_CHILDREN);
    if ((raw&127)!=0x1c) return;
    stop_info();
    if (!attrs.mask) { finish_properties(0); return; }
    attrs.applying=1;
    info.next=info.marked?0:panes->selected;
    info.running=1;
    totals=(FileTotals){0};
}
static void property_click(int x,int y) {
    x-=dialog_x(); y-=dialog_y();
    if (x>=320 && x<528 && y>=60 && y<132 && !attrs.applying)
        attributes_toggle(1u<<((y-60)/18));
    if (y>=136 && y<160) {
        if (x>=308 && x<420) property_key(0x1c);
        if (x>=426 && x<532) property_key(1);
    }
}
static void paint_properties(void) {
    static const char *const labels[]={"Read only  (R)","Hidden     (H)","System     (S)","Include contents (I)"};
    for (unsigned i=0;i<3+attrs.folders;i++) {
        unsigned bit=1u<<i;
        int y=61+i*18;
        const char *box=(attrs.mixed&~attrs.mask&bit)?"[-]":
            (i==3?attrs.recursive:attrs.value&bit)?"[x]":"[ ]";
        dialog_text(320,y,(attrs.mask&bit)?MARKED:TITLE,box);
        dialog_text(352,y,TEXT,labels[i]);
    }
    if (attrs.applying) dialog_text(16,140,MUTED,"Applying attributes...");
    else {
        if (info.running) dialog_text(16,140,MUTED,"Counting...");
        else if (totals.partial) dialog_text(16,140,MARKED,"Incomplete count.");
        kfm_box(dialog_x()+308,dialog_y()+136,112,24,SELECTED);
        dialog_text(312,140,TEXT,attrs.mask?"Apply (Enter)":"OK (Enter)");
    }
    kfm_box(dialog_x()+426,dialog_y()+136,106,24,SELECTED);
    dialog_text(430,140,TEXT,attrs.applying?"Stop (Esc)":"Cancel (Esc)");
}
