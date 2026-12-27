/* SPDX-License-Identifier: BSD-2-Clause
 * Keep the live PROC_LIB buffers and color history with each dialog. */
#ifndef XDPK_DIALOG_H
#define XDPK_DIALOG_H
/* XDPK_PROC_LIB */
typedef void (*xp_redraw)(void);
typedef struct {
    unsigned mode,status;
    unsigned short xsize,ysize;
    short xstart,ystart;
    xp_redraw drawwindow;
    char *dirdefaultpath,*openfilepath,*opendirpath,*filenamearea;
    struct { unsigned size; char data[256]; } filter;
    open_dialog native;
} xp_topendialog;
typedef struct {
    unsigned mode,status;
    unsigned short xsize,ysize;
    short xstart,ystart;
    xp_redraw drawwindow;
    unsigned colortype,color;
    color_dialog native;
} xp_tcolordialog;

static long xp_dialog_handle=-1;
static void *xp_dialog_symbol(const char *name) {
    return xp_export(&xp_dialog_handle,"/LIB/PROC_LIB.K64",name);
}
static void xp_opendlg_initialization(void) {
    int (*fn)(void)=xp_dialog_symbol("lib_init");
    if(fn) fn();
}
static void xp_colordlg_initialization(void) { xp_opendlg_initialization(); }
static void xp_open_init(void *record) {
    xp_topendialog *d=record;
    open_dialog *n=&d->native;
    memset(n,0,sizeof *n);
    d->openfilepath=n->openfile_path;
    d->opendirpath=n->opendir_path;
    d->filenamearea=n->filename_area;
    d->filter.size=0;
    n->mode=d->mode;
    void (*init)(open_dialog *)=xp_dialog_symbol("OpenDialog_init");
    if(init) init(n);
    d->status=init?n->status:UNAVAILABLE;
}
static void xp_open_setfilter(void *record,const char *text) {
    xp_topendialog *d=record;
    d->filter.size=0;
    if(!text || !*text) return;
    for(unsigned i=0;i<sizeof d->filter.data;i++) {
        char c=text[i];
        d->filter.data[i]=c==','?0:c;
        if(!c) { d->filter.size=i+1; return; }
    }
    /* An incomplete extension is invalid. PROC_LIB rejects oversized lists. */
    d->filter.size=sizeof d->filter.data+1;
}
static void xp_open_start(void *record) {
    xp_topendialog *d=record;
    open_dialog *n=&d->native;
    n->mode=d->mode;
    n->dir_default_path=d->dirdefaultpath;
    n->filter_area=(od_filter *)&d->filter;
    n->draw_window=d->drawwindow;
    int (*start)(open_dialog *)=xp_dialog_symbol("OpenDialog_start");
    d->status=start?start(n):UNAVAILABLE;
}
static void xp_color_init(void *record) {
    xp_tcolordialog *d=record;
    color_dialog *n=&d->native;
    memset(n,0,sizeof *n);
    void (*init)(color_dialog *)=xp_dialog_symbol("ColorDialog_init");
    if(init) init(n);
    d->status=init?n->status:UNAVAILABLE;
}
static void xp_color_start(void *record) {
    xp_tcolordialog *d=record;
    color_dialog *n=&d->native;
    n->type=d->mode;
    n->color_type=d->colortype;
    n->color=d->color;
    n->draw_window=d->drawwindow;
    int (*start)(color_dialog *)=xp_dialog_symbol("ColorDialog_start");
    d->status=start?start(n):UNAVAILABLE;
    if(d->status==SUCCESS) d->color=n->color;
}
#endif
