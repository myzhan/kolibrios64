/* System bindings included into the upstream single translation unit. */
extern long load_bounded(const char *path,void *buffer,size_t max);
static void path_arg(TP,char *path) {
    tp_obj s=TP_STR();
    if (s.string.len<=0 || s.string.len>=4096)
        tp_raise(,tp_string("IOError: invalid path"));
    memcpy(path,s.string.val,s.string.len);
    path[s.string.len]=0;
    if (strlen(path)!=(size_t)s.string.len)
        tp_raise(,tp_string("IOError: path contains NUL"));
}
tp_obj tp_load(TP) {
    char path[4096];
    struct stat info;
    path_arg(tp,path);
    if (stat(path,&info)<0 || S_ISDIR(info.st_mode))
        tp_raise(tp_None,tp_printf(tp,"IOError: cannot open %s",path));
    if (info.st_size<0 || info.st_size>(1<<20))
        tp_raise(tp_None,tp_string("IOError: file too large"));
    tp_obj r=tp_string_t(tp,info.st_size);
    if (load_bounded(path,r.string.info->s,info.st_size)!=info.st_size) {
        tp_free(tp,r.string.info);
        tp_raise(tp_None,tp_printf(tp,"IOError: cannot read %s",path));
    }
    return tp_track(tp,r);
}
tp_obj tp_save(TP) {
    char path[4096];
    path_arg(tp,path);
    tp_obj text=TP_STR();
    const char *p=text.string.val;
    int left=text.string.len;
    if (call(11,6,path,0,0)!=0)
        tp_raise(tp_None,tp_printf(tp,"IOError: cannot create %s",path));
    while (left) {
        int piece=left>16384 ? 16384 : left;
        if (call(11,7,p,piece,0)) break;
        left-=piece;
        p+=piece;
    }
    if (!left && !call(11,8,0,0,0)) return tp_None;
    call(11,9,0,0,0);
    tp_raise(tp_None,tp_printf(tp,"IOError: cannot write %s",path));
}
tp_obj tp_exists(TP) {
    char path[4096];
    struct stat info;
    path_arg(tp,path);
    return tp_number(stat(path,&info)==0);
}
tp_obj tp_mtime(TP) {
    char path[4096];
    unsigned long info[8];
    path_arg(tp,path);
    if (call(11,38,path,info,0)<0)
        tp_raise(tp_None,tp_printf(tp,"IOError: cannot stat %s",path));
    return tp_number((unsigned)info[2]);
}
static tp_obj read_line(TP) {
    char buf[2048];
    int n=0;
    if (tp->params.list.val->len) {
        tp_obj prompt=TP_OBJ();
        tp_echo(tp,prompt);
    }
    while (n<(int)sizeof buf) {
        char c;
        if (call(14,0,&c,1,0)!=1 || c=='\n' || c=='\r') break;
        buf[n++]=c;
    }
    return tp_string_copy(tp,buf,n);
}
static tp_obj format_number(TP,double x) {
    if (__builtin_isnan(x)) return tp_string("nan");
    if (__builtin_isinf(x)) return tp_string(x<0 ? "-inf" : "inf");
    int negative=x<0;
    double v=fabs(x);
    int exponent=0;
    if (v>=0x1p63) while (v>=10) {v/=10;exponent++;}
    long value=(long)v;
    long frac=(long)((v-value)*1000000+0.5);
    if (frac==1000000) {value++;frac=0;}
    if (exponent) return tp_printf(tp,"%s%ld.%06lde+%d",negative?"-":"",value,frac,exponent);
    if (!frac) return tp_printf(tp,"%s%ld",negative && value ? "-" : "",value);
    return tp_printf(tp,"%s%ld.%06ld",negative?"-":"",value,frac);
}
static double divide(TP,double a,double b) {
    if (!b) tp_raise(0,tp_string("ZeroDivisionError"));
    return a/b;
}
static double modulo(TP,double a,double b) {
    if (!(long)b) tp_raise(0,tp_string("ZeroDivisionError"));
    if ((long)b==-1) return 0;
    return (long)a%(long)b;
}
