// Freestanding C++ bindings for C-- objects. No standard library or RTTI.
// The kernel keeps the heap base stable as it grows. Recycle power-of-two
// blocks so repeated collection growth and drop do not exhaust the heap.
static void *cmm_bins[23];
static void *cmm_try_allocate(qword bytes) {
    static qword used, mapped;
    static byte *base;
    unsigned bin=0;
    qword size=16;
    while (size<bytes) {
        if (bin==22) return nullptr;
        ++bin;
        size*=2;
    }
    if (void *p=cmm_bins[bin]) {
        cmm_bins[bin]=*(void **)p;
        return p;
    }
    qword next=used+16+size;
    if (next>mapped) {
        mapped=(next+65535)&~65535UL;
        long p=cmm_call(13,57,(long)mapped,0,0);
        if (p<0) { mapped=used; return nullptr; }
        base=(byte *)p;
    }
    byte *block=base+used;
    *(unsigned *)block=bin;
    used=next;
    return block+16;
}
static void *cmm_allocate(qword bytes) {
    void *p=cmm_try_allocate(bytes);
    if (!p) ExitProcess();
    return p;
}
static void cmm_release(void *p) {
    if (!p) return;
    unsigned bin=*(unsigned *)((byte *)p-16);
#ifdef CMM_IPC
    // Free-list blocks stay mapped. Detach a queue before reusing the block.
    if (cmm_ipc_area && cmm_ipc_area>=(addr)p &&
        cmm_ipc_area-(addr)p<(16UL<<bin) && IpcSetArea(0,0))
        ExitProcess();
#endif
    *(void **)p=cmm_bins[bin];
    cmm_bins[bin]=p;
}
static char *cmm_copy(const char *s) {
    qword n=0;
    while (s[n]) ++n;
    char *p=(char *)cmm_allocate(n+1);
    for (qword i=0;i<=n;i++) p[i]=s[i];
    return p;
}
static int cmm_compare(const char *a,const char *b) {
    if (!a || !b) return (a!=nullptr)-(b!=nullptr);
    while (*a && *a==*b) ++a,++b;
    return (byte)*a-(byte)*b;
}
static bool cmm_equal(const char *a,const char *b) {
    return !cmm_compare(a,b);
}

template<class T> struct CmmVector {
    T *items;
    dword count, capacity;
    void add(T v) {
        if (count==capacity) {
            capacity=capacity ? capacity*2 : 16;
            T *p=(T *)cmm_allocate(sizeof(T)*capacity);
            for (unsigned i=0;i<count;i++) p[i]=items[i];
            cmm_release(items);
            items=p;
        }
        items[count++]=v;
    }
    T get(dword pos) const { return pos<count ? items[pos] : T(); }
    T get_last() const { return get(count-1); }
    void swap(dword a,dword b) {
        if (a<count && b<count) {
            T v=items[a]; items[a]=items[b]; items[b]=v;
        }
    }
    void drop() {
        cmm_release(items);
        items=nullptr;
        count=capacity=0;
    }
};
struct collection_int : CmmVector<dword> {
    dword set(dword pos,dword value) {
        while (count<=pos) add(0);
        return items[pos]=value;
    }
    dword len(dword pos) const { return pos<count && pos+1<count ? get(pos+1)-get(pos) : 0; }
    void pop() { if (count) --count; }
    void swap(dword a,dword b) {
        while (count<=a || count<=b) add(0);
        CmmVector::swap(a,b);
    }
};
struct collection : CmmVector<char *> {
    char *add(addr s) { return add((const char *)s); }
    char *add(const char *s) {
        char *copy=cmm_copy(s);
        CmmVector::add(copy);
        return copy;
    }
    int get_pos_by_name(const char *s) const {
        for (dword i=0;i<count;i++) if (cmm_equal(items[i],s)) return (int)i;
        return -1;
    }
    bool pop() {
        if (!count) return false;
        cmm_release(items[--count]);
        return true;
    }
    void truncate(dword n) {
        while (count>n) pop();
    }
    void drop() {
        truncate(0);
        CmmVector::drop();
    }
};

// Native keys are compared after hashing. Keep an owned copy, including
// when the caller passes itoa's temporary buffer. Values may be addresses.
static dword cmm_hash(dword n) { return n*2654435761u; }
static dword cmm_hash(const char *s) {
    dword h=2166136261u;
    while (*s) h=(h^(byte)*s++)*16777619u;
    return h;
}
static bool cmm_equal(dword a,dword b) { return a==b; }
static dword cmm_copy(dword n) { return n; }
static void cmm_dispose(dword) {}
static void cmm_dispose(const char *p) { cmm_release((void *)p); }
template<class K,class V> struct CmmMap {
    struct Entry { K key; V value; bool used; };
    Entry *entries;
    dword count,capacity;
    Entry *find(K key) const {
        dword i=cmm_hash(key)&(capacity-1);
        while (entries[i].used && !cmm_equal(entries[i].key,key)) i=(i+1)&(capacity-1);
        return entries+i;
    }
    void grow() {
        Entry *old=entries;
        dword n=capacity;
        capacity=n ? n*2 : 256;
        entries=(Entry *)cmm_allocate(sizeof(Entry)*capacity);
        for (dword i=0;i<capacity;i++) entries[i].used=false;
        for (dword i=0;i<n;i++) if (old[i].used) *find(old[i].key)=old[i];
        cmm_release(old);
    }
    byte init(dword size) {
        if (capacity && size<=capacity) return 0;
        do { grow(); } while (capacity<size);
        return 255;
    }
    byte set(K key,V value) {
        if (count*2>=capacity) grow();
        Entry *p=find(key);
        if (!p->used) {
            p->key=cmm_copy(key);
            p->used=true;
            ++count;
        }
        p->value=value;
        return 255;
    }
    V get(K key) const {
        if (!capacity) return 0;
        Entry *p=find(key);
        return p->used ? p->value : 0;
    }
    void drop() {
        for (dword i=0;i<capacity;i++) if (entries[i].used) cmm_dispose(entries[i].key);
        cmm_release(entries);
        entries=nullptr;
        count=capacity=0;
    }
};
using Array=CmmMap<dword,dword>;
struct Dictionary : CmmMap<const char *,addr> {
    using CmmMap::set;
    byte set(const char *key,const char *s) { return CmmMap::set(key,(addr)s); }
};
static void WriteText(int x,int y,int style,dword ink,addr text) {
    if (text) WriteText(x,y,style,ink,(const char *)text);
}

struct window {
    int left,top,width,height;
    const char *caption;
    int type;
    dword background;
    void (*onbutton)(word);
    void (*onkey)(byte);
    void (*ondraw)();
    proc_info Form;
    void create() {
        if (!caption) caption="Window";
        if (!width) width=350;
        if (!height) height=300;
        if (!type) type=WINDOW_NORMAL;
        if (!background) background=0xDED7CE;
        for (;;) switch (WaitEvent()) {
            case evButton: {
                word id=(word)GetButtonID();
                if (onbutton) onbutton(id);
                if (id==1) ExitProcess();
                break;
            }
            case evKey:
                GetKeys();
                if (onkey) onkey(key_scancode);
                break;
            case evReDraw:
                DefineAndDrawWindow(left,top,width,height,type,background,caption,0);
                GetProcessInfo((addr)&Form,SelfInfo);
                if (ondraw) ondraw();
                break;
        }
    }
};

static void debugln(const char *s) {
    if (!s) s="0";
    while (*s) {
        unsigned n=0;
        while (n<1024 && s[n]) ++n;
        cmm_call(13,39,(addr)s,n,0);
        s+=n;
    }
    cmm_call(13,39,(addr)"\n",1,0);
}
// C-- io.dir uses the original 32-byte header and 304-byte CP866 records.
// Resolve relative names against the executable directory, as __PATH::path does.
enum { DIR_ALL, DIR_NOROOT, DIR_ONLYREAL };
struct CmmDir {
    addr buffer;
    int count;
    const char *resolve(const char *name,char *path) {
        if (name && (*name=='/' || (name[0]=='.' && name[1]=='/'))) return name;
        long n=cmm_call(10,31,(addr)path,4096,0);
        if (n<0 || n>=4096) return nullptr;
        while (n && path[n-1]!='/') --n;
        if (!n) return nullptr;
        if (name && name[0]) {
            while (*name && n<4095) path[n++]=*name++;
            if (*name) return nullptr;
        } else if (n>1) --n;
        path[n]=0;
        return path;
    }
    const char *position(unsigned i) const {
        if (!buffer || count<0 || i>=(unsigned)count) return nullptr;
        return (const char *)(buffer+72+i*304);
    }
    int make(const char *name) {
        char path[4096];
        const char *p=resolve(name,path);
        return p ? (int)cmm_call(11,1,(addr)p,0,0) : -1;
    }
    void drop() {
        cmm_release((void *)buffer);
        buffer=0;
        count=0;
    }
    addr load(const char *name,int options=DIR_ALL) {
        char path[4096];
        dword header[8];
        const char *p=resolve(name,path);
        count=-1;
        if (!p || cmm_call(11,41,(addr)p,(addr)header,0)<0) return 0;
        unsigned total=header[2];
        if (total>(32u*1024*1024-32)/304) return 0;
        byte *data=(byte *)cmm_allocate(32+304*total);
        long status=cmm_call(11,41,(addr)p,(addr)data,total);
        dword *info=(dword *)data;
        if (status<0 || info[1]>total || info[1]!=info[2]) {
            cmm_release(data);
            return 0;
        }
        unsigned out=0;
        for (unsigned i=0;i<info[1];i++) {
            byte *record=data+32+i*304;
            const char *entry=(const char *)(record+40);
            if (options!=DIR_ALL && cmm_equal(entry,".")) continue;
            if (options==DIR_ONLYREAL && cmm_equal(entry,"..")) continue;
            if (out!=i) for (unsigned j=0;j<304;j++) data[32+out*304+j]=record[j];
            ++out;
        }
        info[1]=info[2]=out;
        cmm_release((void *)buffer);
        buffer=(addr)data;
        count=(int)out;
        return buffer;
    }
};
struct CmmIO {
    CmmDir dir;
    long run(const char *path,const char *args) {
        return cmm_call(10,26,(addr)path,(addr)args,0);
    }
};
static CmmIO io;

// Keep the native module open for the lifetime of the C-- process. Resolve
// against the actual K64 ABI declarations, never an array of 32-bit slots.
template<class F> static bool cmm_import(long h,const char *name,F &target) {
    long value=cmm_call(10,29,h,(addr)name,0);
    if (value<=0) return false;
    target=(F)value;
    return true;
}

static addr cmm_free(addr p) { cmm_release((void *)p); return 0; }
#define malloc(size) ((addr)cmm_try_allocate(size))
#define free(p) cmm_free((addr)(p))
#define streq(a,b) cmm_equal((const char *)(a),(const char *)(b))
static addr memmov(addr dst,addr src,dword n) {
    byte *out=(byte *)dst;
    const byte *in=(const byte *)src;
    if (dst>src) {
        while (n) { --n; out[n]=in[n]; }
    } else {
        for (dword i=0;i<n;i++) out[i]=in[i];
    }
    return dst;
}
static dword strlen(addr p) { return cmm_length((const char *)p); }
static dword strlen(const char *p) { return cmm_length(p); }
