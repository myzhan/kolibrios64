// KFar 0.65 loads LibINI at runtime. The file managers remain usable
// without the optional library, including on stripped recovery disks.
#include "../libini/libini.h"
enum { RIGHT_CTRL=256 };
static const char settings_path[]="/SETTINGS/KFAR.INI";
static const char *const panel_keys[]={
    "LeftViewMode","RightViewMode","LeftSortMode","RightSortMode"
};
static struct {
    long handle;
    unsigned long generation;
    __typeof__(&ini_get_str) get;
    __typeof__(&ini_enum_keys) keys;
    __typeof__(&ini_set_int) set;
    unsigned original[4],eol;
} prefs;
static void settings_load(void) {
    panes[0].layout=panes[1].layout=2;
    prefs.eol=~0u;
    prefs.handle=OS(SYS_PROCESS,23,"/LIB/LIBINI.K64",0,0);
    if (prefs.handle<0) return;
    long get=OS(SYS_PROCESS,29,prefs.handle,"ini_get_str",0);
    long number=OS(SYS_PROCESS,29,prefs.handle,"ini_get_int",0);
    long set=OS(SYS_PROCESS,29,prefs.handle,"ini_set_int",0);
    if (get<=0 || number<=0) return;
    prefs.get=(__typeof__(prefs.get))get;
    long keys=OS(SYS_PROCESS,29,prefs.handle,"ini_enum_keys",0);
    if (keys>0) prefs.keys=(__typeof__(prefs.keys))keys;
    __typeof__(&ini_get_int) read_number=(__typeof__(&ini_get_int))number;
    for (unsigned i=0;i<4;i++) {
        unsigned v=read_number(settings_path,"Panels",panel_keys[i],i<2?2:0);
        if (i<2) panes[i].layout=prefs.original[i]=v>=1 && v<=4?v:2;
        else panes[i-2].sort=prefs.original[i]=v<14?v:0;
    }
    char style[16];
    if (!prefs.get(settings_path,"Editor","EOLStyle",style,sizeof style,0)) {
        if (!compare_text(style,"DOS")) prefs.eol=0;
        if (!compare_text(style,"Unix")) prefs.eol=1;
        if (!compare_text(style,"Mac")) prefs.eol=2;
    }
    prefs.generation=media_generation;
    if (set>0) prefs.set=(__typeof__(prefs.set))set;
}
static void settings_close(void) {
    if (prefs.handle<0) return;
    // Write only changes made by this instance. LibINI preserves comments,
    // unrecognized sections and the newline convention of the INI file.
    if (prefs.set) for (unsigned i=0;i<4;i++) {
        unsigned value=i<2?panes[i].layout:panes[i-2].sort;
        if (value==prefs.original[i]) continue;
        unsigned long generation;
        kfm_media(&generation);
        if (generation!=prefs.generation) break;
        if (prefs.set(settings_path,"Panels",panel_keys[i],value)) break;
    }
    OS(SYS_PROCESS,25,prefs.handle,0,0);
    prefs.handle=-1;
    prefs.get=0;
    prefs.keys=0;
    prefs.set=0;
}
static void folder_shortcut(unsigned digit) {
    char key[]="Shortcut0";
    key[8]+=(char)digit;
    if (!prefs.get || prefs.get(settings_path,"FolderShortcuts",key,dest_path,PATH_LIMIT,0) ||
        !dest_path[0]) {status="Folder shortcut is not configured.";return;}
    // The original Shortcut0=/rd/1 denotes the boot volume.
    const char *path=dest_path;
    if (path[0]=='/' && lower(path[1])=='r' && lower(path[2])=='d' &&
        path[3]=='/' && path[4]=='1' && (!path[5] || path[5]=='/'))
        path=path[5]?path+5:"/";
    if (path[0]!='/' && !(path[0]>='0' && path[0]<'0'+PHYSICAL_VOLUMES &&
        path[1]==':' && path[2]=='/')) {status="Shortcut needs an absolute path.";return;}
    unsigned long info[8];
    if (ft_stat(path,info) || !(info[1]&DIRECTORY)) {
        status="Shortcut folder is unavailable.";return;
    }
    long volume=OS(SYS_VOLUMES,VOLUMES_PATH,path,0,0);
    if (volume<0 || volume>=VOLUME_LIMIT) {status="Shortcut volume is unavailable.";return;}
    panes[active].volume=(unsigned)volume;
    open_initial_directory(panes+active,path);
    if (panes[active].failed) status="Cannot read shortcut folder.";
}
