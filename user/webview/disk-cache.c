// WebView cache.h: [css] and [img] store path=url. The filename holds
// expiry (boot ticks), exact length and a collision suffix. Never pass a
// path read from the index to a system call without checking its grammar.
typedef unsigned long Tick;
typedef unsigned char byte;
#define DIR "/tmp0/1/Cache"
#define DB DIR "/_list_db.ini"
#define PREFIX DIR "/wv_"
#define PATH_LEN (sizeof(PREFIX)-1+16+8+4+4)
#define INDEX_LIMIT (128*1024)
#define MAX_ROWS 256
#define MAX_BYTES (8*1024*1024)
enum { GET, DROP, PUT, CLEAR, SWEEP, SHEET=4 };
enum { REPLACE=0, MKDIR=1, REMOVE=2, CREATE=5 };

typedef struct {
    Tick start, deadline;
    unsigned key, kind;
} DiskRequest;
typedef struct {
    Tick deadline;
    unsigned size, kind, length;
    char path[PATH_LEN+1];
    const char *url;
    int removed;
} Row;
typedef struct {
    char input[INDEX_LIMIT], output[INDEX_LIMIT];
    Row rows[MAX_ROWS+1];
    unsigned count;
} Index;

extern long wvd_lock(unsigned bytes);
extern void wvd_unlock(Index *index);
extern long wvd_list(const char *path,void *dest,unsigned first,unsigned count);
extern long wvd_read(const char *path,void *dest,unsigned limit);
extern long wvd_change(unsigned operation,const char *path,const void *data,unsigned size);

static int same(const char *p,const char *q,unsigned n) {
    for (unsigned i=0;i<n;i++) if (p[i]!=q[i]) return 0;
    return 1;
}
static char *append(char *p,const char *s,unsigned n) {
    while (n--) *p++=*s++;
    return p;
}
static char *hex(char *p,Tick value,unsigned digits) {
    for (unsigned i=digits;i;i--) {
        unsigned n=value&15;
        p[i-1]=n<10?'0'+n:'a'+n-10;
        value>>=4;
    }
    return p+digits;
}
static void filename(Row *r,unsigned id) {
    char *p=append(r->path,PREFIX,sizeof(PREFIX)-1);
    p=hex(p,r->deadline,16);
    p=hex(p,r->size,8);
    p=hex(p,id,4);
    append(p,".bin",5);
}
static int valid_url(const char *url,unsigned n) {
    if (n<8 || n>4095) return 0;
    for (unsigned i=0;i<n;i++)
        if ((byte)url[i]<32 || url[i]=='#') return 0;
    return 1;
}
static int parse(Index *index,unsigned len) {
    unsigned kind=0;
    const char *end=index->input+len;
    for (const char *p=index->input;p<end;) {
        const char *line=p;
        while (p<end && *p!='\n') ++p;
        if (p==end) return 0;
        unsigned n=p++-line;
        if (n==5 && same(line,"[css]",5) && !kind) { kind=SHEET; continue; }
        if (n==5 && same(line,"[img]",5) && kind==SHEET) { kind=1; continue; }
        if (!kind || index->count>=MAX_ROWS || n<=PATH_LEN+1 ||
            line[PATH_LEN]!='=' || !same(line,PREFIX,sizeof(PREFIX)-1)) return 0;
        Row *r=&index->rows[index->count++];
        Tick v=0;
        const char *digits=line+sizeof(PREFIX)-1;
        for (unsigned j=0;j<28;j++) {
            unsigned c=digits[j];
            if (c>='0' && c<='9') c-='0';
            else if (c>='a' && c<='f') c=c-'a'+10;
            else return 0;
            v=(v<<4)|c;
            if (j==15) { r->deadline=v; v=0; }
            if (j==23) { r->size=v; v=0; }
        }
        if (!r->size || r->size>(kind==SHEET?1048576:262144)) return 0;
        filename(r,v);
        if (!same(r->path,line,PATH_LEN)) return 0;
        r->kind=kind;
        r->length=n-PATH_LEN-1;
        r->url=line+PATH_LEN+1;
        if (!valid_url(r->url,r->length)) return 0;
        r->removed=0;
    }
    return kind==1;
}

static int publish(Index *index) {
    char *p=index->output;
    for (unsigned pass=0;pass<2;pass++) {
        p=append(p,pass?"[img]\n":"[css]\n",6);
        for (unsigned i=0;i<index->count;i++) {
            Row *r=&index->rows[i];
            if (r->removed || r->kind!=(pass?1:SHEET)) continue;
            p=append(p,r->path,PATH_LEN);
            *p++='=';
            p=append(p,r->url,r->length);
            *p++='\n';
        }
    }
    if (wvd_change(REPLACE,DB,index->output,p-index->output)) return 0;
    // Readers always see a complete index before old files disappear.
    for (unsigned i=0;i<index->count;i++)
        if (index->rows[i].removed && index->rows[i].path[0]) wvd_change(REMOVE,index->rows[i].path,0,0);
    return 1;
}

// Enumerate backwards so deleting an unindexed file cannot skip the
// next entry. The exclusive lock covers writers in every WebView process.
static void sweep(Index *index) {
    long end=wvd_list(DIR,0,0,0);
    while (end>0) {
        unsigned count=end>128?128:end;
        end-=count;
        long got=wvd_list(DIR,index->output,end,count);
        if (got!=count) return;
        while (count) {
            const char *record=index->output+1024*--count;
            const char *name=record+32;
            if ((record[0]&16) || !same(name,"wv_",3) || !same(name+31,".bin",5)) continue;
            unsigned j=3;
            for (;j<31;j++)
                if (!(name[j]>='0' && name[j]<='9') && !(name[j]>='a' && name[j]<='f')) break;
            if (j!=31) continue;
            char path[PATH_LEN+1];
            append(append(path,DIR "/",sizeof(DIR)),name,36);
            unsigned i=0;
            while (i<index->count && !same(path,index->rows[i].path,PATH_LEN)) ++i;
            if (i==index->count) wvd_change(REMOVE,path,0,0);
        }
    }
}

static unsigned transaction(Index *index,unsigned op,const DiskRequest *req,
                            const char *url,byte *body,unsigned size) {
    index->count=0;
    long n=wvd_read(DB,index->input,INDEX_LIMIT);
    if (n==-3 && (op==SWEEP || op==CLEAR)) {
        sweep(index);
        return 0;
    }
    if (n==-3 && op==PUT) {
        wvd_change(MKDIR,"/tmp0/1",0,0);
        wvd_change(MKDIR,DIR,0,0);
    } else if (n<0 || n>INDEX_LIMIT || !parse(index,n)) return 0;
    if (op==SWEEP || op==CLEAR) sweep(index);
    if (op==SWEEP) return 0;
    unsigned bytes=0,lines=12,count=0,dirty=0;
    for (unsigned i=0;i<index->count;i++) {
        Row *r=&index->rows[i];
        if (op==CLEAR || r->deadline<=req->start) {
            dirty=r->removed=1;
            continue;
        }
        if (r->kind==req->kind && r->length==req->key && same(r->url,url,r->length)) {
            if (op==GET && wvd_read(r->path,body,r->size)==r->size) return r->size;
            dirty=r->removed=1;
            continue;
        }
        bytes+=r->size;
        lines+=PATH_LEN+2+r->length;
        count++;
    }
    if (op!=PUT) {
        if (dirty) publish(index);
        return 0;
    }
    // Preserve FIFO order within each section, evicting images first.
    bytes+=size;
    lines+=PATH_LEN+2+req->key;
    for (unsigned pass=0;pass<2;pass++) {
        if (pass && req->kind!=SHEET) break;
        for (unsigned i=0;i<index->count;i++) {
            if (bytes<=MAX_BYTES && lines<=INDEX_LIMIT && count<MAX_ROWS) break;
            Row *r=&index->rows[i];
            if (r->removed || (!pass && r->kind==SHEET)) continue;
            bytes-=r->size;
            lines-=PATH_LEN+2+r->length;
            count--;
            r->removed=1;
        }
    }
    if (bytes>MAX_BYTES || lines>INDEX_LIMIT || count>=MAX_ROWS) return 0;
    Row *r=&index->rows[index->count++];
    r->size=size;
    r->deadline=req->deadline;
    r->length=req->key;
    r->url=url;
    r->kind=req->kind;
    r->removed=0;
    // Write a fresh file, never overwrite a live record on a failed commit.
    for (unsigned id=0;id<=MAX_ROWS;id++) {
        filename(r,id);
        long status=wvd_change(CREATE,r->path,body,size);
        if (status==-4) continue;
        if (status) return 0;
        // The old index might refer to a missing file just recreated.
        for (unsigned i=0;i+1<index->count;i++)
            if (same(index->rows[i].path,r->path,PATH_LEN)) index->rows[i].path[0]=0;
        if (publish(index)) return 1;
        wvd_change(REMOVE,r->path,0,0);
        return 0;
    }
    return 0;
}

unsigned disk_cache(unsigned op,const DiskRequest *req,const char *url,byte *body,unsigned size) {
    if (op!=CLEAR && op!=SWEEP) {
        if ((req->kind!=1 && req->kind!=SHEET) || !valid_url(url,req->key)) return 0;
        if (op==PUT && (!size || size>(req->kind==SHEET?1048576:262144) ||
                        req->deadline<=req->start)) return 0;
    }
    long block=wvd_lock(sizeof(Index));
    if (block<=0) return 0;
    unsigned result=transaction((Index *)block,op,req,url,body,size);
    wvd_unlock((Index *)block);
    return result;
}
