static void xp_dialog_method(XPType *t,const char *name,const char *symbol,const char *args) {
    XPType *fn=xp_api_type(NULL,xp->nothing,args);
    XPSym *s=xp_define(xp_method_key(t,name),XS_CONST,xp_value(fn,symbol));
    s->receiver=t;
    s->method=name;
}
static void xp_dialog_symbols(int color) {
    XPType *t=xp_api_record(color?"tcolordialog":"topendialog","mode","status",NULL);
    xp_typename(color?"pcolordialog":"popendialog",xp_pointer(t));
    XPType *word=xp_find("word")->expr.type,*small=xp_find("smallint")->expr.type;
    xp_member(t,"xsize",word);
    xp_member(t,"ysize",word);
    xp_member(t,"xstart",small);
    xp_member(t,"ystart",small);
    xp_member(t,"drawwindow",xp_api_type("xp_redraw",xp->nothing,""));
    xp_dialog_method(t,"init",color?"xp_color_init":"xp_open_init","");
    xp_dialog_method(t,"start",color?"xp_color_start":"xp_open_start","");
    static const char *const names[]={
        "odm_open","odm_save","odm_dir","ods_cancel","ods_ok","ods_alter",
        "cdm_palette_tone","cdct_rgb","cds_cancel","cds_ok","cds_alter"
    };
    for(int i=color?6:0;i<(color?11:6);i++)
        xp_define(names[i],XS_CONST,xp_constant(xp->integer,i<6?i%3:i<8?0:i-8));
    xp_api(color?"colordlg_initialization":"opendlg_initialization",xp->nothing,"");
    if(color) {
        xp_member(t,"colortype",xp->integer);
        xp_member(t,"color",xp->integer);
    } else {
        xp_member(t,"dirdefaultpath",xp->pchar);
        xp_member(t,"opendirpath",xp->pchar);
        xp_member(t,"openfilepath",xp->pchar);
        xp_member(t,"filenamearea",xp->pchar);
        xp_dialog_method(t,"setfilter","xp_open_setfilter","c");
    }
}
