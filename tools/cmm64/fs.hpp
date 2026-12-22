// lib/fs.h uses the process working directory. Keep the original argument
// order while accepting both #array byte addresses and string literals.
extern "C" long cmm_call_at(long,long,long,long,long,qword);
static int cmm_file_op(long op,addr path,addr data=0,dword size=0,qword offset=0) {
    return (int)cmm_call_at(11,op,path,data,size,offset);
}
#define CreateDir(path) cmm_file_op(1,(addr)(path))
#define DeleteFile(path) cmm_file_op(2,(addr)(path))
#define CreateFile(n,p,path) cmm_file_op(36,(addr)(path),(addr)(p),(n))
#define WriteFile(off,n,p,path) cmm_file_op(18,(addr)(path),(addr)(p),(n),(off))
#define ReadFile(off,n,p,path) cmm_file_op(31,(addr)(path),(addr)(p),(n),(off))
#define ReadDir(n,p,path) cmm_file_op(41,(addr)(path),(addr)(p),(n))
#define GetFileInfo(path,p) cmm_file_op(34,(addr)(path),(addr)(p),40)
// Wait for the specific child, even if another copy of the program runs.
extern "C" long WaitProcess(long pid);
#define RunProgram(path,args) ((int)cmm_call(10,26,(addr)(path),(addr)(args),0))
// Command syntax from lib/fs.h. Use a structured notice for text that
// includes file names or other data that must never become command flags.
#define notify(args) RunProgram("/SYS/@NOTIFY",(args))
static long cmm_notice(unsigned icon,const char *title,const char *body) {
    struct { dword length,icon,flags,current,maximum; char text[256]; } request;
    unsigned first=cmm_length(title),second=cmm_length(body);
    if (!first || first>120 || !second || second>120) return -1;
    request.length=first+1+second;
    request.icon=icon;
    request.flags=4;
    request.current=0;
    request.maximum=100;
    for (unsigned i=0;i<first;i++) request.text[i]=title[i];
    request.text[first]=10;
    for (unsigned i=0;i<second;i++) request.text[first+1+i]=(byte)body[i]<32 ? ' ' : body[i];
    return cmm_call(13,76,(addr)&request,0,0);
}
struct CmmFileInfo {
    dword attributes,encoding;
    qword created,accessed,modified,size;
};
static_assert(sizeof(CmmFileInfo)==40);
template<class P> static bool file_exists(P path) {
    CmmFileInfo info;
    return GetFileInfo(path,&info)==0;
}
template<class P> static bool real_dir_exists(P path) {
    CmmFileInfo info;
    return GetFileInfo(path,&info)==0 && (info.attributes&16);
}
template<class P> static bool dir_exists(P path) {
    dword header[8];
    return ReadDir(0,header,path)==0;
}
template<class P> static dword get_file_size(P path) {
    CmmFileInfo info;
    return GetFileInfo(path,&info)==0 ? (dword)info.size : 0;
}
template<class P> static void cmm_read_file(P path,addr &out,dword &size) {
    CmmFileInfo info;
    out=0;
    size=0;
    if (GetFileInfo(path,&info) || (info.attributes&0x18) || info.size>=0xffffffffUL) return;
    byte *p=(byte *)cmm_try_allocate(info.size+1);
    if (!p) return;
    if (info.size && ReadFile(0,(dword)info.size,p,path)) {
        cmm_release(p);
        return;
    }
    p[info.size]=0;
    out=(addr)p;
    size=(dword)info.size;
}

// Original search order, followed by K64's native SETTINGS mount. Preserve
// the actual array extent instead of trusting a cast of #settings_file.
template<qword N> static char *cmm_get_ini(char (&dst)[N],const char *name) {
    const char *dirs[]={"/kolibrios/settings/","/sys/SETTINGS/","/SETTINGS/"};
    for (unsigned i=0;i<3;i++) {
        const char *p=dirs[i];
        if ((qword)cmm_length(p)+cmm_length(name)>=N) continue;
        char *out=dst;
        while (*p) *out++=*p++;
        p=name;
        while ((*out++=*p++)) {}
        if (i==2 || file_exists(dst)) return dst;
    }
    dst[0]=0;
    return dst;
}
