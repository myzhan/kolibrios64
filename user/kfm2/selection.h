// Eolite.c EventChooseFile and EventChooseFilesRange, shared by single
// and dual panels. A range toggles the lower endpoint through the item
// before the upper endpoint, so retracing a Shift movement undoes it.
static void toggle_item(Pane *p,unsigned row) {
    if (row<p->count && !p->items[row].parent) p->items[row].marked^=1;
}
static void toggle_range(Pane *p,unsigned first,unsigned end) {
    if (first>end) {unsigned swap=first;first=end;end=swap;}
    for (;first<end && first<p->count;first++) toggle_item(p,first);
}
static int select_click(Pane *p,unsigned row,unsigned mods) {
    unsigned before=p->selected;
    if (mods&SHIFT) toggle_range(p,before,row);
    else if (mods&CTRL) {
        if (row!=before && !marked_count(p)) toggle_item(p,before);
        toggle_item(p,row);
    } else return 0;
    p->selected=row;
    last_click=0;
    status=0;
    return 1;
}
static int shift_range(Pane *p,unsigned raw) {
    unsigned before=p->selected;
    int dy;
    switch (raw&127) {
        case 0x47: dy=-ITEM_LIMIT;break;
        case 0x4f: dy=ITEM_LIMIT;break;
        case 0x48: dy=-1;break;
        case 0x50: dy=1;break;
        case 0x49: dy=-VISIBLE_ROWS;break;
        case 0x51: dy=VISIBLE_ROWS;break;
        default: return 0;
    }
    move_selection(p,dy);
    toggle_range(p,before,p->selected);
    last_click=0;
    status=0;
    return 1;
}
