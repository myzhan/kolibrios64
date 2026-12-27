/* SPDX-License-Identifier: BSD-2-Clause
 * XD Pascal LibINI unit backed by the native LibINI library. */
#ifndef XDPK_LIBINI_H
#define XDPK_LIBINI_H

typedef void (*xp_tinisectioncallback)(char *,char *);
typedef void (*xp_tinikeycallback)(char *,char *,char *,char *);

static void *xp_ini_symbol(const char *name) {
    static long module=-1;
    return xp_export(&module,"/LIB/LIBINI.K64",name);
}
static void xp_libini_initialization(void) {
    int (*init)(void)=xp_ini_symbol("lib_init");
    if(init) init();
}

/* The system volume stores settings at its root. Respect an explicitly
 * installed /SYS/SETTINGS file, falling back to the native location. */
static char *xp_ini_path(char *name) {
    const char *prefix="/SYS/SETTINGS/";
    if(!name) return 0;
    for(int i=0;prefix[i];i++) if(xp_upcase(name[i])!=prefix[i]) return name;
    unsigned long info[8];
    return k64_call(11,38,(long)name,(long)info,0)==-3 ? name+4 : name;
}

/* Pascal callbacks are procedures. LibINI callbacks must return nonzero
 * to continue. Stack each context so a callback can enumerate again. */
typedef struct {
    char *file;
    xp_tinisectioncallback section;
    xp_tinikeycallback key;
} xp_ini_context;
static xp_ini_context *xp_ini_current;
static int xp_ini_section(char *file,char *section) {
    xp_ini_current->section(xp_ini_current->file,section);
    return 1;
}
static int xp_ini_key(char *file,char *section,char *key,char *value) {
    xp_ini_current->key(xp_ini_current->file,section,key,value);
    return 1;
}
static int xp_ini_enum_sections(char *file,xp_tinisectioncallback callback) {
    int (*fn)(char *,int (*)(char *,char *))=xp_ini_symbol("ini_enum_sections");
    if(!fn || !callback) return -1;
    xp_ini_context *prev=xp_ini_current,ctx={file,callback,0};
    xp_ini_current=&ctx;
    int result=fn(xp_ini_path(file),xp_ini_section);
    xp_ini_current=prev;
    return result;
}
static int xp_ini_enum_keys(char *file,char *section,xp_tinikeycallback callback) {
    int (*fn)(char *,char *,int (*)(char *,char *,char *,char *))=xp_ini_symbol("ini_enum_keys");
    if(!fn || !callback) return -1;
    xp_ini_context *prev=xp_ini_current,ctx={file,0,callback};
    xp_ini_current=&ctx;
    int result=fn(xp_ini_path(file),section,xp_ini_key);
    xp_ini_current=prev;
    return result;
}
static int xp_ini_get_str(char *file,char *sec,char *key,void *buf,int n,char *def) {
    if(!buf || n<=0) return -1;
    int (*fn)(char *,char *,char *,void *,unsigned,char *)=xp_ini_symbol("ini_get_str");
    if(fn) return fn(xp_ini_path(file),sec,key,buf,n,def);
    char *out=buf;
    int i=0;
    if(def) while(i+1<n && def[i]) { out[i]=def[i]; i++; }
    out[i]=0;
    return -1;
}
static int xp_ini_set_str(char *file,char *sec,char *key,void *buf,int n) {
    int (*fn)(char *,char *,char *,void *,unsigned)=xp_ini_symbol("ini_set_str");
    return fn && n>=0 ? fn(xp_ini_path(file),sec,key,buf,n) : -1;
}
static int xp_ini_get_int(char *file,char *sec,char *key,int def) {
    int (*fn)(char *,char *,char *,int)=xp_ini_symbol("ini_get_int");
    return fn ? fn(xp_ini_path(file),sec,key,def) : def;
}
static int xp_ini_set_int(char *file,char *sec,char *key,int value) {
    int (*fn)(char *,char *,char *,int)=xp_ini_symbol("ini_set_int");
    return fn ? fn(xp_ini_path(file),sec,key,value) : -1;
}
static int xp_ini_get_color(char *file,char *sec,char *key,int def) {
    int (*fn)(char *,char *,char *,int)=xp_ini_symbol("ini_get_color");
    return fn ? fn(xp_ini_path(file),sec,key,def) : def;
}
static int xp_ini_set_color(char *file,char *sec,char *key,int value) {
    int (*fn)(char *,char *,char *,int)=xp_ini_symbol("ini_set_color");
    return fn ? fn(xp_ini_path(file),sec,key,value) : -1;
}
static int xp_ini_get_shortcut(char *file,char *sec,char *key,int def,int *modifiers) {
    int (*fn)(char *,char *,char *,int,int *)=xp_ini_symbol("ini_get_shortcut");
    return fn ? fn(xp_ini_path(file),sec,key,def,modifiers) : def;
}
static int xp_ini_del_section(char *file,char *sec) {
    int (*fn)(char *,char *)=xp_ini_symbol("ini_del_section");
    return fn ? fn(xp_ini_path(file),sec) : -1;
}

#endif
