// Keep the native module open for the lifetime of the C-- process. Resolve
// against the actual K64 ABI declarations, never an array of 32-bit slots.
template<class F> static bool cmm_import(long h,const char *name,F &target) {
    long value=cmm_call(10,29,h,(addr)name,0);
    if (value<=0) return false;
    target=(F)value;
    return true;
}
struct CmmIniLibrary {
    long handle;
    bool initialized;
#define INI_EXPORT(fn) decltype(&NativeIni::fn) fn
    INI_EXPORT(lib_init);
    INI_EXPORT(ini_get_int);
    INI_EXPORT(ini_get_str);
    INI_EXPORT(ini_set_int);
    INI_EXPORT(ini_set_str);
    INI_EXPORT(ini_enum_keys);
    INI_EXPORT(ini_enum_sections);
    INI_EXPORT(ini_get_color);
#undef INI_EXPORT
};
static CmmIniLibrary cmm_ini;
static void cmm_load_ini(bool init) {
    if (!cmm_ini.handle) {
        long h=cmm_call(10,23,(addr)"/LIB/LIBINI.K64",0,0);
        if (h<0) ExitProcess();
#define IMPORT(fn) cmm_import(h,#fn,cmm_ini.fn)
        if (!IMPORT(lib_init) || !IMPORT(ini_get_str) || !IMPORT(ini_get_int) ||
            !IMPORT(ini_set_str) || !IMPORT(ini_set_int) || !IMPORT(ini_get_color) ||
            !IMPORT(ini_enum_keys) || !IMPORT(ini_enum_sections)) {
            cmm_call(10,25,h,0,0);
            ExitProcess();
        }
#undef IMPORT
        cmm_ini.handle=h;
    }
    if (init && !cmm_ini.initialized) {
        if (cmm_ini.lib_init()!=0) ExitProcess();
        cmm_ini.initialized=true;
    }
}
#ifndef NULL
#define NULL 0
#endif
struct _ini {
    const char *path,*section;
    int GetInt(const char *key,int fallback) const {
        cmm_load_ini(true);
        return cmm_ini.ini_get_int(path,section,key,fallback);
    }
    void SetInt(const char *key,int value) const {
        cmm_load_ini(true);
        cmm_ini.ini_set_int(path,section,key,value);
    }
    void GetString(const char *key,addr dst,dword n,const char *fallback) const {
        cmm_load_ini(true);
        cmm_ini.ini_get_str(path,section,key,(char *)dst,n,fallback);
    }
    template<class P> void SetString(const char *key,P value,dword n) const {
        cmm_load_ini(true);
        cmm_ini.ini_set_str(path,section,key,(const char *)value,n);
    }
};
// Original stdcall callbacks see value/key/section/file, in reverse order
// from the native ABI. A compile-time adapter also allows nested enumeration.
template<auto callback> static int cmm_keys(const char *path,const char *section,
                                           const char *key,const char *value) {
    return callback((char *)value,(char *)key,(char *)section,(char *)path);
}
template<auto callback> static int cmm_sections(const char *path,const char *section) {
    return callback((char *)section,(char *)path);
}
template<auto callback> static int cmm_enum_keys(const char *path,const char *section) {
    cmm_load_ini(true);
    return cmm_ini.ini_enum_keys(path,section,cmm_keys<callback>);
}
template<auto callback> static int cmm_enum_sections(const char *path) {
    cmm_load_ini(true);
    return cmm_ini.ini_enum_sections(path,cmm_sections<callback>);
}
