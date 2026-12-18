// Adapted from Eolite include/properties.h (SetPropertiesFile/SetPropertiesDir).
// The count and apply passes share KFM's bounded, resumable directory walk.
// An untouched flag is preserved individually even when a selection is mixed.
enum { ATTR_READ=1, ATTR_HIDDEN=2, ATTR_SYSTEM=4, ATTR_CHILDREN=8 };
static struct {
    unsigned value,initial,mixed,mask,recursive,folders,applying;
} attrs;

static void attributes_begin(Pane *p,unsigned marked) {
    unsigned common=7,any=0;
    for (unsigned i=0;i<p->count;i++) {
        Item *entry=p->items+i;
        if (entry->parent || (marked?!entry->marked:i!=p->selected)) continue;
        common&=entry->attributes;
        any|=entry->attributes;
    }
    attrs.value=attrs.initial=common;
    attrs.mixed=(any^common)&7;
    attrs.folders=(any&DIRECTORY)!=0;
    attrs.mask=attrs.recursive=attrs.applying=0;
}

static void attributes_toggle(unsigned bit) {
    if (bit==ATTR_CHILDREN) {
        if (attrs.folders) attrs.recursive^=1;
        return;
    }
    // A mixed box cycles through set, clear and leave unchanged.
    if ((attrs.mixed&bit) && (attrs.mask&bit) && !(attrs.value&bit)) {
        attrs.mask&=~bit;
        return;
    }
    attrs.value^=bit;
    attrs.mask=(attrs.mask|bit)&(attrs.mixed|(attrs.value^attrs.initial));
}

static int attributes_write(const char *path,unsigned expected) {
    // Do not modify the target of a symbolic link or follow it recursively.
    char link[2];
    if (OS(SYS_MUTATE,19,path,link,sizeof(link))>=0) return 0;
    unsigned record[4];
    if (OS(SYS_MUTATE,13,path,record,0)<0 || ((record[0]^expected)&DIRECTORY)) return 0;
    unsigned bits=(record[0]&~attrs.mask)|(attrs.value&attrs.mask);
    if (bits==record[0]) return 1;
    record[0]=bits;
    return OS(SYS_MUTATE,12,path,record,1)==0;
}

static int attributes_child(Dirent *entry) {
    // Some FAT directory records carry only the 11-byte alias. Match
    // scan_info_entry's fallback if the UTF-8 child path cannot be formed.
    if (!child_path(dest_path,source_path,entry->name)) {
        char alias[13];
        alias_name(alias,entry->raw_name);
        if (!child_path(dest_path,source_path,alias)) return 0;
    }
    return attributes_write(dest_path,entry->attr);
}
