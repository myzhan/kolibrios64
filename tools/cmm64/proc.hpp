// Source ABI of lib/obj/proc_lib.h. NativeProc uses inline output arrays,
// while C-- hands ownership of the three buffers to the application.
#ifndef NULL
#define NULL 0
#endif
struct od_filter { dword size; char ext[90]; };
struct CmmDialogBuffer { addr p, capacity; };
template<class T,qword N> constexpr qword cmm_dialog_capacity(T (&)[N]) {
    static_assert(sizeof(T)==1, "dialog output requires a byte array");
    return N;
}
struct opendialog {
    dword type;
    addr procinfo,com_area_name,com_area;
    CmmDialogBuffer opendir_path;
    addr dir_default_path,start_path,draw_window;
    dword status;
    CmmDialogBuffer openfile_path,filename_area;
    addr filter_area;
    word w,x,h,y;
};
static char communication_area_name[]="FFFFFFFF_open_dialog";
static char open_dialog_path[]="/sys/File Managers/OPENDIAL";
static struct {
    long handle;
    decltype(&NativeProc::OpenDialog_init) init;
    decltype(&NativeProc::OpenDialog_start) start;
    Callback redraw;
    NativeProc::open_dialog state;
    od_filter filter;
    bool active;
} cmm_proc;
static bool cmm_load_proc(int) {
    if (cmm_proc.handle) return true;
    long h=cmm_call(10,23,(addr)"/LIB/PROC_LIB.K64",0,0);
    if (h<0) return false;
    if (!cmm_import(h,"OpenDialog_init",cmm_proc.init) ||
        !cmm_import(h,"OpenDialog_start",cmm_proc.start)) {
        cmm_call(10,25,h,0,0);
        return false;
    }
    cmm_proc.handle=h;
    return true;
}
static void cmm_dialog_redraw() {
    cmm_proc.redraw();
    if (cmm_dirty) { cmm_present(); cmm_dirty=0; }
}
template<qword N> static bool cmm_dialog_input(char (&dst)[N],CmmDialogBuffer src) {
    dst[0]=0;
    if (!src.p) return true;
    for (qword i=0;i<src.capacity && i<N;i++) {
        dst[i]=((char *)src.p)[i];
        if (!dst[i]) return true;
    }
    return false;
}
static bool cmm_dialog_fits(CmmDialogBuffer dst,const char *src) {
    return !dst.p || cmm_length(src)<dst.capacity;
}
static void cmm_dialog_copy(CmmDialogBuffer dst,const char *src) {
    if (dst.p) memmov(dst.p,(addr)src,cmm_length(src)+1);
}
static int cmm_dialog(opendialog *d,bool start) {
    using namespace NativeProc;
    d->status=0;
    if (!d->openfile_path.p || d->type>SELECT || cmm_proc.active || !cmm_load_proc(0))
        return UNAVAILABLE;
    auto &native=cmm_proc.state;
    native.mode=d->type;
    native.dir_default_path=(const char *)d->dir_default_path;
    native.filter_area=nullptr;
    if (!cmm_dialog_input(native.openfile_path,d->openfile_path)) return UNAVAILABLE;
    cmm_proc.init(&native);
    if (native.status==UNAVAILABLE) return UNAVAILABLE;
    if (start) {
        if (d->opendir_path.p && !cmm_dialog_input(native.opendir_path,d->opendir_path))
            return UNAVAILABLE;
        if (d->filename_area.p && !cmm_dialog_input(native.filename_area,d->filename_area))
            return UNAVAILABLE;
        const auto *filter=(const ::od_filter *)d->filter_area;
        if (native.mode==OPEN && filter && filter->size) {
            // Original size includes the leading dword. Native size only
            // counts the NUL-terminated extensions, without a second NUL.
            unsigned n=filter->size-4;
            if (!n || n>sizeof(filter->ext) || filter->ext[n-1]) return UNAVAILABLE;
            while (n>1 && !filter->ext[n-2]) n--;
            cmm_proc.filter.size=n;
            memmov((addr)cmm_proc.filter.ext,(addr)filter->ext,n);
            native.filter_area=(const NativeProc::od_filter *)&cmm_proc.filter;
        }
        cmm_proc.redraw=(Callback)d->draw_window;
        native.draw_window=d->draw_window ? cmm_dialog_redraw : nullptr;
        cmm_proc.active=true;
        int result=cmm_proc.start(&native);
        cmm_proc.active=false;
        if (result!=SUCCESS) return result;
    }
    // Publish all three outputs together, including the remembered directory.
    if (!cmm_dialog_fits(d->openfile_path,native.openfile_path) ||
        !cmm_dialog_fits(d->opendir_path,native.opendir_path) ||
        !cmm_dialog_fits(d->filename_area,native.filename_area)) return UNAVAILABLE;
    cmm_dialog_copy(d->opendir_path,native.opendir_path);
    cmm_dialog_copy(d->filename_area,native.filename_area);
    cmm_dialog_copy(d->openfile_path,native.openfile_path);
    if (start) d->status=SUCCESS;
    return d->status;
}
static int OpenDialog_init(addr d) { return cmm_dialog((opendialog *)d,false); }
static int OpenDialog_start(addr d) { return cmm_dialog((opendialog *)d,true); }

// ColorDialog keeps its ten recent colors in the caller's record. Resolve
// these exports lazily so file-only callers work with older PROC_LIB builds.
using color_dialog=NativeProc::color_dialog;
static int ColorDialog_init(addr p) {
    static decltype(&NativeProc::ColorDialog_init) init;
    auto *d=(color_dialog *)p;
    if (!d || cmm_proc.active) return NativeProc::UNAVAILABLE;
    if (!cmm_load_proc(0) || (!init && !cmm_import(cmm_proc.handle,"ColorDialog_init",init)))
        return d->status=NativeProc::UNAVAILABLE;
    init(d);
    return d->status;
}
static int ColorDialog_start(addr p) {
    static decltype(&NativeProc::ColorDialog_start) start;
    auto *d=(color_dialog *)p;
    if (!d || cmm_proc.active) return NativeProc::UNAVAILABLE;
    if (!cmm_load_proc(0) || (!start && !cmm_import(cmm_proc.handle,"ColorDialog_start",start)))
        return d->status=NativeProc::UNAVAILABLE;
    Callback redraw=d->draw_window;
    cmm_proc.redraw=redraw;
    if (redraw) d->draw_window=cmm_dialog_redraw;
    cmm_proc.active=true;
    int result=start(d);
    cmm_proc.active=false;
    d->draw_window=redraw;
    return result;
}
