// Shared native clipboard wire format. Paths and names are NUL-terminated
// UTF-8. Size fields include padding up to the next 8-byte record boundary.
enum { FT_CAP = 1024*1024, FT_PATH = 4096, FT_MOVE = 3, FT_COPY = 4 };
typedef struct {
    unsigned magic, op;
    unsigned long generation;
    unsigned count, first;
    char directory[];
} TransferHeader;
typedef struct {
    unsigned long size;
    unsigned modified, attr;
    char name[];
} TransferItem;
_Static_assert(sizeof(TransferHeader)==24 && sizeof(TransferItem)==16, "file list ABI");

extern long ft_workspace(unsigned),ft_push(void *,unsigned),ft_read(void *,unsigned,unsigned long *);
extern unsigned long ft_revision(void);
extern long ft_pop_at(unsigned long);
extern long ft_stat(const char *,unsigned long *),ft_mutate(unsigned,const char *,const char *,unsigned long);
static TransferHeader *transfer;
static unsigned ft_used,ft_done;
static unsigned long ft_seen;
static char ft_source[FT_PATH],ft_target[FT_PATH],ft_message[96];

static unsigned ft_length(const char *s,unsigned limit) {
    unsigned n=0;
    while(n<limit && s[n]) n++;
    return n;
}
static unsigned ft_span(unsigned n) { return (n+8)&~7u; }
static int ft_allocate(void) {
    if(!transfer) {
        long p=ft_workspace(FT_CAP);
        if(p<=0) return 0;
        transfer=(TransferHeader *)p;
    }
    return 1;
}
static unsigned ft_name(const char *name,unsigned limit) {
    unsigned n=ft_length(name,limit);
    if(!n || n==limit || (name[0]=='.' && (n==1 || (n==2 && name[1]=='.')))) return 0;
    for(unsigned i=0;i<n;i++)
        if(name[i]=='/' || name[i]=='\\' || name[i]==':' || (unsigned char)name[i]<32) return 0;
    return n;
}
static int ft_directory(const char *s,unsigned len) {
    unsigned start=0;
    if(len>=3 && s[0]>='0' && s[0]<='9' && s[1]==':') start=2;
    if(start>=len || s[start]!='/') return 0;
    while(++start<len) {
        unsigned end=start;
        while(end<len && s[end]!='/') {
            if(s[end]==':' || s[end]=='\\' || (unsigned char)s[end]<32) return 0;
            end++;
        }
        unsigned n=end-start;
        if(!n || (s[start]=='.' && (n==1 || (n==2 && s[start+1]=='.')))) return 0;
        start=end;
    }
    return 1;
}
static int ft_join(char *out,const char *parent,const char *name,unsigned len) {
    unsigned n=ft_length(parent,FT_PATH);
    if(!n || n>=FT_PATH) return 0;
    for(unsigned i=0;i<n;i++) out[i]=parent[i];
    if(out[n-1]!='/') out[n++]='/';
    if(n+len>=FT_PATH) return 0;
    for(unsigned i=0;i<=len;i++) out[n+i]=name[i];
    return 1;
}
static int ft_begin(const char *dir,unsigned op,unsigned long generation) {
    unsigned n=ft_length(dir,FT_PATH);
    if(!n || n>=FT_PATH || !ft_directory(dir,n) || !ft_allocate()) return 0;
    transfer->magic=0x31464c4b; // KLF1
    transfer->generation=generation;
    transfer->op=op;
    transfer->count=0;
    transfer->first=ft_used=sizeof(*transfer)+ft_span(n);
    for(unsigned i=0;i<ft_span(n);i++) transfer->directory[i]=i<n?dir[i]:0;
    return 1;
}
static const char *ft_add(const char *name,unsigned long size,unsigned modified,unsigned attr) {
    unsigned len=ft_name(name,FT_PATH);
    if(!len || !ft_join(ft_source,transfer->directory,name,len)) return "Invalid source path.";
    unsigned span=sizeof(TransferItem)+ft_span(len);
    if(span>FT_CAP-ft_used) return "File list too large. Select fewer entries.";
    TransferItem *e=(TransferItem *)((char *)transfer+ft_used);
    e->size=size;e->modified=modified;e->attr=attr;
    for(unsigned i=0;i<ft_span(len);i++) e->name[i]=i<len?name[i]:0;
    ft_used+=span;
    transfer->count++;
    return 0;
}
static const char *ft_publish(void) {
    if(!transfer->count) return "Select files or folders first.";
    if(ft_push(transfer,ft_used)) return "Cannot put file list on clipboard.";
    return transfer->op==FT_MOVE?"Cut selected items. Ctrl+V to move.":"Copied file list. Ctrl+V to paste.";
}
static char *ft_append(char *p,const char *s) {
    while(*s) *p++=*s++;
    *p=0;
    return p;
}
static char *ft_number(char *p,unsigned n) {
    if(n>=10) p=ft_number(p,n/10);
    *p++='0'+n%10;*p=0;
    return p;
}
static TransferItem *ft_entry(unsigned offset) {
    return (TransferItem *)((char *)transfer+offset);
}
// Check the entire list before showing the prompt and again on confirmation.
// Recheck each item just before mutation. Creation is exclusive in the kernel.
// Advance one record only after its complete path and metadata are valid.
// The caller can yield between records without retaining a pointer into a pane.
static const char *ft_next(const char *dest,unsigned *offset) {
    unsigned at=*offset;
    if(at>ft_used || ft_used-at<=sizeof(TransferItem)) return "Invalid clipboard file list.";
    TransferItem *e=ft_entry(at);
    unsigned len=ft_name(e->name,ft_used-at-sizeof(*e));
    if(!len || len>=FT_PATH) return "Invalid clipboard file name.";
    at+=sizeof(*e)+ft_span(len);
    if(at>ft_used || !ft_join(ft_source,transfer->directory,e->name,len) ||
       !ft_join(ft_target,dest,e->name,len)) return "Invalid file path.";
    unsigned long info[8];
    if(ft_stat(ft_source,info) || info[0]!=e->size || info[1]!=e->attr ||
       (unsigned)info[2]!=e->modified) return "Source changed. Copy the selection again.";
    if(transfer->op==FT_MOVE && (info[1]&1)) return "Cannot move a read-only item.";
    long exists=ft_stat(ft_target,info);
    if(!exists) return "Destination already exists. No files overwritten.";
    if(exists!=-3) return "Cannot check destination.";
    *offset=at;
    return 0;
}
static const char *ft_walk(const char *dest,int apply) {
    unsigned at=transfer->first;
    for(unsigned i=0;i<transfer->count;i++) {
        const char *error=ft_next(dest,&at);
        if(error) return error;
        if(apply) {
            if(ft_mutate(transfer->op,ft_source,ft_target,transfer->generation))
                return "Paste failed. Check destination and media.";
            ft_done++;
        }
    }
    return at==ft_used?0:"Invalid clipboard file list.";
}
static const char *ft_snapshot(unsigned long generation) {
    if(!ft_allocate()) return "Not enough memory for clipboard.";
    long n=ft_read(transfer,FT_CAP,&ft_seen);
    if(n<=(long)sizeof(*transfer) || n>FT_CAP || transfer->magic!=0x31464c4b ||
       (transfer->op!=FT_MOVE && transfer->op!=FT_COPY) || !transfer->count)
        return "No usable file list on clipboard.";
    if(transfer->generation!=generation) return "Media changed. Copy the selection again.";
    ft_used=(unsigned)n;
    unsigned available=ft_used-sizeof(*transfer);
    unsigned len=ft_length(transfer->directory,available);
    if(!len || len==available || len>=FT_PATH || !ft_directory(transfer->directory,len) ||
       sizeof(*transfer)+ft_span(len)!=transfer->first)
        return "Invalid clipboard folder.";
    if(transfer->first>ft_used || transfer->count>(ft_used-transfer->first)/(sizeof(TransferItem)+8))
        return "Invalid clipboard file list.";
    char *p=ft_append(ft_message,transfer->op==FT_MOVE?"Move ":"Copy ");
    p=ft_number(p,transfer->count);
    ft_append(p,transfer->count==1?" clipboard item here?":" clipboard items here?");
    return 0;
}
static inline const char *ft_prepare(const char *dest,unsigned long generation) {
    const char *error=ft_snapshot(generation);
    return error?error:ft_walk(dest,0);
}
static inline const char *ft_execute(const char *dest,unsigned long generation) {
    ft_done=0;
    if(ft_revision()!=ft_seen) return "Clipboard changed. Paste again.";
    if(generation!=transfer->generation) return "Media changed. Copy the selection again.";
    const char *error=ft_walk(dest,0);
    if(!error && ft_revision()!=ft_seen) return "Clipboard changed. Paste again.";
    if(!error) error=ft_walk(dest,1);
    if(!error && transfer->op==FT_MOVE) ft_pop_at(ft_seen);
    if(error && !ft_done) return error;
    char *p=ft_append(ft_message,error?"Stopped after ":transfer->op==FT_MOVE?"Moved ":"Copied ");
    p=ft_number(p,ft_done);
    if(error) p=ft_number(ft_append(p," of "),transfer->count);
    ft_append(p,ft_done==1 && !error?" item.":" items.");
    return ft_message;
}
