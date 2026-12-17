// kfar.asm colmodes. The name-only layouts fill down before going right.
static int panel_columns(const Pane *p) {
    return p->layout==1?3:p->layout==2?2:1;
}
static int panel_capacity(const Pane *p) {return VISIBLE_ROWS*panel_columns(p);}
// KFar 0.65 compare_fns and .ctrl_f3_9. The low bit reverses the
// selected comparison. The parent stays first even in reverse order.
enum { NAME_ORDER, EXT_ORDER=2, TIME_ORDER=4, SIZE_ORDER=6, DISK_ORDER=8, CREATED_ORDER=10, ACCESS_ORDER=12 };
static void read_times(Item *item,const Dirent *entry) {
    // SYSTEM_READDIR_UTF8_LONG: zero timestamps on volumes without them.
    item->created=entry->created;
    item->accessed=entry->accessed;
    item->fraction=entry->create_fraction;
}
static unsigned next_order(unsigned old, unsigned key) {
    unsigned order=(key-0x3d)*2;
    return (old&~1u)==order ? old^1 : order;
}
static int precedes(const Item *a, const Item *b, unsigned mode) {
    if (a->parent!=b->parent) return a->parent;
    unsigned order=mode&~1u;
    if (order!=DISK_ORDER && a->directory!=b->directory) return a->directory;
    if (mode&1) {const Item *t=a; a=b; b=t;}
    if (order==DISK_ORDER) return a->ordinal<b->ordinal;
    if (order==TIME_ORDER && a->modified!=b->modified) return a->modified>b->modified;
    if (order==CREATED_ORDER) {
        if (a->created!=b->created) return a->created>b->created;
        if (a->fraction!=b->fraction) return a->fraction>b->fraction;
    }
    if (order==ACCESS_ORDER && a->accessed!=b->accessed) return a->accessed>b->accessed;
    if (order==SIZE_ORDER && a->bytes!=b->bytes) return a->bytes>b->bytes;
    if (order==EXT_ORDER && !a->directory) {
        int cmp=compare_text(extension(a->name),extension(b->name));
        if (cmp) return cmp<0;
    }
    return compare_text(a->name,b->name)<0;
}
