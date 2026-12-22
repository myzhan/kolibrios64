enum { ATTR_READ=1, ATTR_HIDDEN=2, ATTR_SYSTEM=4, ATTR_CHILDREN=8,
       ATTR_EDITABLE=ATTR_READ|ATTR_HIDDEN|ATTR_SYSTEM, ATTR_SYMLINK=0x40 };
static struct {
    unsigned value,initial,mixed,mask,recursive,folders,applying;
} attrs;

// Called by the shared KFM directory walk before the C-- definitions.
static void attributes_begin(Pane *p,unsigned marked);
static int attributes_write(const char *path,unsigned expected);
static int attributes_child(Dirent *entry);
