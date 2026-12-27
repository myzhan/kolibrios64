/* XD Pascal LibImg.pas interface. Use the same LP64 layout as KTCC Image. */
static XPType *xp_img_signature(const char *name,XPType *result,const char *args,
                                XPType *image,XPType *options) {
    XPType *fn=xp_type(XT_FUNC,name);
    fn->item=result;
    XPParam **tail=&fn->fields;
    while(*args) {
        XPParam *a=tcc_mallocz(sizeof *a);
        switch(*args++) {
        case 'i': a->type=xp->integer; break;
        case 'p': a->type=xp->pointer; break;
        case 'm': a->type=image; break;
        case 'o': a->type=options; break;
        default: xp_error("invalid image function declaration");
        }
        *tail=a;
        tail=&a->next;
    }
    return fn;
}

static void xp_libimg_symbols(void) {
    static const struct { const char *name; int value; } constants[]={
        {"libimg_format_bmp",1}, {"libimg_format_ico",2}, {"libimg_format_cur",3},
        {"libimg_format_gif",4}, {"libimg_format_png",5}, {"libimg_format_jpeg",6},
        {"libimg_format_tga",7}, {"libimg_format_pcx",8}, {"libimg_format_xcf",9},
        {"libimg_format_tiff",10}, {"libimg_format_pnm",11}, {"libimg_format_wbmp",12},
        {"libimg_format_xbm",13}, {"libimg_format_z80",14}, {"libimg_scale_none",0},
        {"libimg_scale_integer",1}, {"libimg_scale_tile",2}, {"libimg_scale_stretch",3},
        {"libimg_scale_fit_both",3}, {"libimg_scale_fit_min",4}, {"libimg_scale_fit_rect",4},
        {"libimg_scale_fit_width",5}, {"libimg_scale_fit_height",6}, {"libimg_scale_fit_max",7},
        {"libimg_inter_none",0}, {"libimg_inter_bilinear",1}, {"libimg_inter_default",1},
        {"libimg_error_out_of_memory",1}, {"libimg_error_format",2}, {"libimg_error_conditions",3},
        {"libimg_error_bit_depth",4}, {"libimg_error_encoder",5}, {"libimg_error_src_type",6},
        {"libimg_error_scale",7}, {"libimg_error_inter",8}, {"libimg_error_not_inplemented",9},
        {"libimg_error_invalid_input",10}, {"libimg_encode_strict_bit_depth",2}, {"image_bpp8i",1},
        {"image_bpp24",2}, {"image_bpp32",3}, {"image_bpp15",4}, {"image_bpp16",5},
        {"image_bpp1",6}, {"image_bpp8g",7}, {"image_bpp2i",8}, {"image_bpp4i",9},
        {"image_bpp8a",10}, {"image_is_animated",1}, {"flip_vertical",1}, {"flip_horizontal",2},
        {"flip_both",3}, {"rotate_90_cw",1}, {"rotate_180",2}, {"rotate_270_cw",3},
        {"rotate_90_ccw",3}, {"rotate_270_ccw",1},
        {NULL,0}
    };
    for(int i=0;constants[i].name;i++)
        xp_define(constants[i].name,XS_CONST,xp_constant(xp->integer,constants[i].value));
    XPType *img=xp_type(XT_RECORD,"xp_timage");
    XPType *pimg=xp_pointer(img);
    xp_typename("timage",img);
    xp_typename("pimage",pimg);
    static const char *const fields[]={"checksum","width","height","next","previous","imagetype",
                                        "data","palette","extended","flags","delay",NULL};
    static const char *const code[]={"Checksum","Width","Height","Next","Previous","Type",
                                      "Data","Palette","Extended","Flags","Delay"};
    for(int i=0;fields[i];i++) {
        XPType *t=(i==3 || i==4)?pimg:(i>=6 && i<=8)?xp->pointer:xp->integer;
        xp_member(img,fields[i],t);
        img->fields->cname=code[i];
    }
    XPType *options=xp_api_record("timagedecodeoptions","usedsize","backgroundcolor",NULL);
    XPType *popt=xp_pointer(options);
    xp_typename("pimagedecodeoptions",popt);
    XPType *is=xp_img_signature("xp_tformatisfunction",xp->integer,"pi",pimg,popt);
    XPType *decode=xp_img_signature("xp_tformatdecodefunction",pimg,"pio",pimg,popt);
    XPType *encode=xp_img_signature("xp_tformatencodefunction",xp->pointer,"mip",pimg,popt);
    xp_typename("tformatisfunction",is);
    xp_typename("tformatdecodefunction",decode);
    xp_typename("tformatencodefunction",encode);
    XPType *entry=xp_api_record("tformatstableentry","formatid","capabilities",NULL);
    xp_member(entry,"isformat",is);
    xp_member(entry,"decode",decode);
    xp_member(entry,"encode",encode);
    xp_typename("pformatstableentry",xp_pointer(entry));

    XPExpr module=xp_value(xp->pointer,"xp_hlibimg");
    module.writable=1;
    xp_define("hlibimg",XS_VAR,module);
    xp_api("libimg_initialization",xp->nothing,"");
    xp_builtin("img_is_img",is);
    xp_builtin("img_decode",decode);
    xp_builtin("img_encode",encode);
    xp_builtin("img_count",xp_img_signature(NULL,xp->integer,"m",pimg,popt));
    xp_builtin("img_draw",xp_img_signature(NULL,xp->nothing,"miiiiii",pimg,popt));
    xp_builtin("img_create",xp_img_signature(NULL,pimg,"iii",pimg,popt));
    xp_builtin("img_destroy",xp_img_signature(NULL,xp->boolean,"m",pimg,popt));
    xp_builtin("img_to_rgb2",xp_img_signature(NULL,xp->nothing,"mp",pimg,popt));
    xp_builtin("img_convert",xp_img_signature(NULL,pimg,"mmiii",pimg,popt));
    xp_builtin("img_scale",xp_img_signature(NULL,pimg,"miiiimiiii",pimg,popt));
}
