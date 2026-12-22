enum { DIR_ALL, DIR_NOROOT, DIR_ONLYREAL };
enum { DIR_CP866=1, DIR_UTF8=3 };
extern "C" long cmm_call_at(long,long,long,long,long,qword);
// PROCESS_LOAD_FILE returns the native allocation and byte length in RAX:RDX.
struct CmmLoadedFile { long base; qword size; };
extern "C" CmmLoadedFile cmm_load_file(const char *);
struct CmmPath {
    // C-- passes literal 0 for the application directory and #array as
    // an address. Widen the zero sentinel without accepting dword pointers.
    static const char *input(const char *p) { return p; }
    static const char *input(addr p) { return (const char *)p; }
    static const char *input(int n) { return n ? "" : nullptr; }
    static const char *input(dword) = delete;
    template<class P> const char *path(P name) {
        static char storage[4096];
        return resolve(CmmPath::input(name),storage);
    }
    template<class P> const char *file(P name) const {
        const char *p=CmmPath::input(name),*leaf=p;
        if (p) while (*p) if (*p++=='/') leaf=p;
        return leaf;
    }
    static const char *resolve(const char *name,char *path) {
        if (name && !*name) return nullptr;
        if (name && (*name=='/' || (name[0]=='.' && name[1]=='/'))) return name;
        long n=cmm_call(10,31,(addr)path,4096,0);
        if (n<0 || n>=4096) return nullptr;
        while (n && path[n-1]!='/') --n;
        if (!n) return nullptr;
        if (name) {
            while (*name && n<4095) path[n++]=*name++;
            if (*name) return nullptr;
        } else if (n>1) --n;
        path[n]=0;
        return path;
    }
};
struct CmmDir {
    addr buffer;
    int count;
    unsigned stride;
    const char *position(unsigned i) const {
        if (!buffer || count<0 || i>=(unsigned)count) return nullptr;
        return (const char *)(buffer+72+i*stride);
    }
    template<class P> int make(P name) {
        if (!(addr)name) return -1;
        char path[4096];
        const char *p=CmmPath::resolve(CmmPath::input(name),path);
        return p ? (int)cmm_call(11,1,(addr)p,0,0) : -1;
    }
    void drop() {
        cmm_release((void *)buffer);
        buffer=0;
        count=0;
    }
    template<class P> addr load(P name,int options=DIR_ALL,unsigned encoding=DIR_CP866) {
        char path[4096];
        dword header[8];
        const char *p=CmmPath::resolve(CmmPath::input(name),path);
        if (!p || (encoding!=DIR_CP866 && encoding!=DIR_UTF8)) return 0;
        unsigned width=encoding==DIR_UTF8 ? 560 : 304;
        qword format=(qword)encoding<<32;
        if (cmm_call(11,41,(addr)p,(addr)header,format)<0) return 0;
        unsigned total=header[2];
        if (total>(32u*1024*1024-32)/width) return 0;
        byte *data=(byte *)cmm_try_allocate(32+width*total);
        if (!data) return 0;
        long status=cmm_call(11,41,(addr)p,(addr)data,format|total);
        dword *info=(dword *)data;
        if (status<0 || info[1]>total || info[1]!=info[2]) {
            cmm_release(data);
            return 0;
        }
        unsigned out=0;
        for (unsigned i=0;i<info[1];i++) {
            byte *record=data+32+i*width;
            const char *entry=(const char *)(record+40);
            if (options!=DIR_ALL && cmm_equal(entry,".")) continue;
            if (options==DIR_ONLYREAL && cmm_equal(entry,"..")) continue;
            if (out!=i) for (unsigned j=0;j<width;j++) data[32+out*width+j]=record[j];
            ++out;
        }
        info[1]=info[2]=out;
        cmm_release((void *)buffer);
        buffer=(addr)data;
        count=(int)out;
        stride=width;
        return buffer;
    }
};
struct CmmFile {
    template<class P,class B> int read(qword offset,dword length,B data,P name) {
        if (!(addr)name) return -1;
        char tmp[4096];
        const char *p=CmmPath::resolve(CmmPath::input(name),tmp);
        return p ? (int)cmm_call_at(11,31,(addr)p,(addr)data,length,offset) : -1;
    }
    template<class P,class B> int write(qword offset,dword length,B data,P name) {
        if (!(addr)name) return -1;
        char tmp[4096];
        const char *p=CmmPath::resolve(CmmPath::input(name),tmp);
        return p ? (int)cmm_call_at(11,offset ? 18 : 36,(addr)p,(addr)data,length,offset) : -1;
    }
    template<class P> int del(P name) {
        if (!(addr)name) return -1;
        char tmp[4096];
        const char *p=CmmPath::resolve(CmmPath::input(name),tmp);
        return p ? (int)cmm_call(11,2,(addr)p,0,0) : -1;
    }
};
struct CmmIO {
    CmmDir dir;
    CmmPath path;
    CmmFile file;
    addr buffer_data;
    dword FILES_SIZE;
    template<class P> int count(P name) {
        char tmp[4096];
        dword header[8];
        const char *p=CmmPath::resolve(CmmPath::input(name),tmp);
        if (!p || cmm_call(11,41,(addr)p,(addr)header,0)<0) return -1;
        // A count query must not invalidate an existing directory snapshot.
        if (!dir.buffer) dir.count=(int)header[2];
        return (int)header[2];
    }
    template<class P,class B> int write(P name,B data) {
        return file.write(0,cmm_length((const char *)data),data,name);
    }
    // Keep the original calling convention: the caller owns every returned
    // buffer. Copy to the C-- allocator so free() works even on empty files.
    addr read_path(const char *p,dword limit=0xffffffffu) {
        buffer_data=0;
        FILES_SIZE=0;
        if (!p || !*p) return 0;
        CmmLoadedFile block=cmm_load_file(p);
        if (block.base<0) return 0;
        if (block.size<=limit) {
            byte *dst=(byte *)cmm_try_allocate(block.size+1);
            if (dst) {
                const byte *src=(const byte *)block.base;
                for (qword i=0;i<block.size;i++) dst[i]=src[i];
                dst[block.size]=0;
                FILES_SIZE=(dword)block.size;
                buffer_data=(addr)dst;
            }
        }
        cmm_call(10,49,block.base,0,0);
        return buffer_data;
    }
    template<class P> addr read(P name) {
        if (!(addr)name) return read_path(nullptr);
        char tmp[4096];
        return read_path(CmmPath::resolve(CmmPath::input(name),tmp));
    }
    template<class P> addr readKPACK(P name) { return read(name); }
    // io.copy and io.move take a destination directory, not a new leaf.
    // Native tree jobs return after each chunk and return 0 only on commit.
    static long tree(int op,const char *src,const char *dst) {
        long r=cmm_call(11,op,(addr)src,(addr)dst,0);
        while (r>0) r=cmm_call(11,27,0,0,0);
        return r;
    }
    static int attributes(const char *p) {
        qword info[5];
        if (!p || cmm_call(11,34,(addr)p,(addr)info,40)) return -1;
        return (byte)info[0];
    }
    static bool valid_leaf(const char *s) {
        return s && *s && !cmm_equal(s,".") && !cmm_equal(s,"..");
    }
    long transfer(const char *name,const char *folder,bool moving) {
        if (!name || !*name || !folder || !*folder) return -1;
        char source[4096],target[4096];
        const char *src=CmmPath::resolve(name,source);
        const char *dirpath=CmmPath::resolve(folder,target);
        const char *leaf=path.file(src);
        if (!valid_leaf(leaf) || !dirpath) return -1;
        unsigned n=cmm_length(dirpath),m=cmm_length(leaf);
        if (!n || n>=sizeof(target)) return -1;
        bool slash=dirpath[n-1]!='/';
        if (m>=sizeof(target)-n-slash) return -1;
        if (dirpath!=target) for (unsigned i=0;i<n;i++) target[i]=dirpath[i];
        if (slash) target[n++]='/';
        for (unsigned i=0;i<=m;i++) target[n+i]=leaf[i];
        int attr=attributes(src);
        if (attr<0 || (attr&8)) return -1;
        if (!(attr&16)) return cmm_call(11,moving ? 23 : 22,(addr)src,(addr)target,0);
        if (!moving) return tree(26,src,target);
        // Rename on the same partition. TREE_MOVE only accepts distinct volumes.
        if (!cmm_call(11,3,(addr)src,(addr)target,0)) return 0;
        return tree(29,src,target);
    }
    template<class P,class D> bool copy(P name,D folder) {
        return transfer(CmmPath::input(name),CmmPath::input(folder),false)==0;
    }
    template<class P,class D> bool move(P name,D folder) {
        return transfer(CmmPath::input(name),CmmPath::input(folder),true)==0;
    }
    template<class P> bool del(P name) {
        if (!(addr)name || !*CmmPath::input(name)) return false;
        char tmp[4096];
        const char *p=CmmPath::resolve(CmmPath::input(name),tmp);
        if (!valid_leaf(path.file(p))) return false;
        int attr=attributes(p);
        if (attr<0 || (attr&8)) return false;
        return (attr&16) ? tree(30,p,nullptr)==0 : file.del(p)==0;
    }
    template<class P,class A> long run(P name,A args) {
        if (!(addr)name) return -1;
        char tmp[4096];
        const char *p=CmmPath::resolve(CmmPath::input(name),tmp);
        return p ? cmm_call(10,26,(addr)p,(addr)args,0) : -1;
    }
};
static CmmIO io;
