/* The stock English FASM form fronts the fork's native fasmg engine.
 * The source, result and directory are distinct editable values. */
typedef unsigned char Byte;
extern long native_call(long,long,long,long,long);
extern long compile_source(const char *,const char *,unsigned long,const char *,const void *);
extern const char *engine_version(void),*log_text(void),*pick_result(void),*predefinition_rules(void);
extern void open_file_dialog(void),present(int,int);
extern unsigned long field_key(void),field_pointer(void);
extern long text_clip_read(void *,unsigned long),text_clip_push(const char *,unsigned long);
extern long picker_pid(void);
extern const Byte *glyphs(void);
extern void *memcpy(void *,const void *,unsigned long);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
enum { PATH=4096,W=450,H=326 };
static unsigned *const frame=(unsigned *)0x100600000UL;
static char fields[3][PATH],source[PATH],output[PATH],debug_path[PATH],summary[96];
static int editing,scroll,ran,emit_symbols;
static long child;
/* gen-fasm.py compiles this file alone in a temporary directory. Keep the
 * edit-box portion of the native ABI in sync with ../boxlib/box.h. */
typedef struct {
    void (*fill)(int,int,int,int,unsigned);
    void (*glyph)(int,int,int,unsigned,const char *);
} BoxCanvas;
typedef struct {
    unsigned width,left,top,bg_color,selec_color,focus_border_color,border_color,text_color,max;
    unsigned long text,mouse_variable;
    unsigned flags,size,pos,offset;
    unsigned short cl_curs_x,cl_curs_y,shift,shift_old;
    unsigned height,char_width;
} edit_box;
enum { ed_focus=2,ed_select=4,ed_insert=128,ed_mouse_on=256,ed_utf8=65536 };
extern void edit_box_draw(edit_box *,const BoxCanvas *);
extern void edit_box_key(edit_box *,const BoxCanvas *,unsigned,unsigned,unsigned);
extern void edit_box_mouse(edit_box *,const BoxCanvas *,int,int,unsigned);
extern int edit_box_replace(edit_box *,const BoxCanvas *,const char *,unsigned);
static edit_box edits[3];
static unsigned length(const char *s) { unsigned n=0;while(s[n]) ++n;return n; }
static void copy(char *out,const char *s,unsigned cap) {
    unsigned n=length(s); if(n>=cap)n=cap-1;
    memcpy(out,s,n);out[n]=0;
}
static void status(const char *s) { copy(summary,s,sizeof(summary)); }
static int path_fields(const char *s) {
    const char *base=s; for(const char *p=s;*p;++p) if(*p=='/') base=p+1;
    if(!*base || base-s>=PATH || length(base)>=PATH) {
        status("Source path does not fit the input fields");
        return 0;
    }
    if(base>s) {
        unsigned n=base-s;
        memcpy(fields[2],s,n); fields[2][n]=0;
    }
    copy(fields[0],base,PATH);copy(fields[1],base,PATH);
    unsigned dot=length(fields[1]);
    while(dot && fields[1][dot-1]!='.') --dot;
    if(dot && dot+3<PATH) copy(fields[1]+dot,"BIN",PATH-dot);
    else if(length(base)+4<PATH) copy(fields[1]+length(base),".BIN",PATH-length(base));
    else fields[1][0]=0;
    return 1;
}
static int absolute(const char *s) {
    return s[0]=='/' || (s[0]>='0' && s[0]<='9' && s[1]==':' && s[2]=='/');
}
static int join(char *out,const char *name) {
    if(!*name) return 0;
    unsigned n=0;
    if(!absolute(name)) {
        if(!absolute(fields[2])) return 0;
        copy(out,fields[2],PATH);n=length(out);
        if(out[n-1]!='/')out[n++]='/';
    }
    if(n+length(name)>=PATH) return 0;
    copy(out+n,name,PATH-n);return 1;
}
static void box(int x,int y,int w,int h,unsigned c) {
    for(int j=0;j<h;++j) for(int i=0;i<w;++i) frame[(y+j)*W+x+i]=c;
}
static void text(int x,int y,const char *s,unsigned n,unsigned c) {
    const Byte *font=glyphs();
    while(n-- && *s && x+5<W) {
        const Byte *glyph=font+(Byte)*s++*9;
        for(int j=0;j<9;++j) for(int i=0;i<6;++i)
            if(glyph[j]&(1<<i)) frame[(y+j)*W+x+i]=c;
        x+=6;
    }
}
/* BoxLib hands us one UTF-8 character. Only convert for the 6x9 font,
 * preserving the original path even for characters missing from CP866. */
static void field_glyph(int x,int y,int mode,unsigned ink,const char *s) {
    (void)mode;
    if((Byte)*s<128) { text(x,y,s,1,ink);return; }
    extern const unsigned short clip_cp866_map[128];
    unsigned code=(Byte)*s;
    code&=code<224?31:code<240?15:7;
    while(*++s) code=(code<<6)|(*s&63);
    char ch='?';
    for(int i=0;i<128;++i)
        if(clip_cp866_map[i]==code) { ch=i+128;break; }
    text(x,y,&ch,1,ink);
}
static const BoxCanvas canvas={box,field_glyph};
static void reset_edits(void) {
    for(int i=0;i<3;++i) {
        edit_box *e=&edits[i];
        e->left=75;e->top=7+i*25;e->width=281;
        e->bg_color=e->border_color=e->focus_border_color=0xffffff;
        e->selec_color=0xa4c4e4;
        e->max=PATH-1;e->text=(unsigned long)fields[i];
        e->pos=e->size=length(fields[i]);e->offset=0;
        e->flags=ed_utf8|(i==editing?ed_focus:0);
    }
}
static void focus_field(int row) {
    edits[editing].flags&=~(ed_focus|ed_mouse_on|ed_select);
    editing=row;
    edits[row].flags|=ed_focus;
}
static void edit_key(unsigned scan,unsigned ch,unsigned mods) {
    edit_box *e=&edits[editing];
    if((mods&12)==4 && (scan==0x2e || scan==0x2d)) { /* Ctrl+C/X */
        if(!(e->flags&ed_select)) return;
        unsigned a=e->pos<e->shift?e->pos:e->shift;
        unsigned b=e->pos>e->shift?e->pos:e->shift;
        if(text_clip_push(fields[editing]+a,b-a)<0) status("Cannot copy selection");
        else if(scan==0x2d) edit_box_replace(e,&canvas,"",0);
    } else if((mods&12)==4 && scan==0x2f) { /* Ctrl+V */
        static char scratch[2*PATH];
        long n=text_clip_read(scratch,PATH);
        if(n<=0 || !edit_box_replace(e,&canvas,scratch,n))
            status("Cannot paste: expected single-line text that fits");
    } else {
        /* BoxLib expects non-extended navigation codes. Keep printable
         * keypad digits distinct from their E0 counterparts. */
        if(scan>=0x47 && scan<=0x53 && ch>=32) scan=0;
        edit_box_key(e,&canvas,ch,scan&255,mods);
    }
}
static void button(int x,int y,int w,const char *s,int enabled) {
    box(x,y,w,21,0x888888);box(x+1,y+1,w-2,19,0xcccccc);
    text(x+5,y+6,s,12,enabled?0x202020:0x777777);
}
static void draw(void) {
    static const char *const names[]={" InFile:","OutFile:","   Path:"};
    box(0,0,W,H,0xe6e6e6);
    for(int i=0;i<3;++i) {
        int y=3+i*25;
        if(i==2) button(5,y,62,names[i],1); else text(6,y+3,names[i],8,0x333333);
        box(72,y,290,21,editing==i?0x3377aa:0xa4c4e4);box(73,y+1,288,19,0xffffff);
        edit_box *e=&edits[i];
        edit_box_draw(e,&canvas);
        if(i==editing && (e->flags&ed_insert))
            box(e->cl_curs_x,y+16,6,2,0x3377aa);
    }
    button(369,3,80,"COMPILE",1);button(369,28,80,"  RUN",1);button(369,53,80," DEBUG",1);
    box(5,78,15,15,0xaaaaaa);box(6,79,13,13,0xffffff);
    if(emit_symbols) box(9,82,7,7,0);
    text(25,81,"Generate debug information",29,0x202020);
    box(4,99,442,222,0x888888);box(5,100,440,220,0xffffff);
    text(8,104,engine_version(),62,0);
    text(8,119,summary,sizeof(summary),0);
    const char *p=ran?log_text():"";
    int row=0;
    while(*p && row<scroll+15) {
        const char *start=p;
        while(*p && *p!='\n' && p-start<71) ++p;
        if(row>=scroll) text(8,136+12*(row-scroll),start,p-start,0);
        ++row;
        if(*p=='\n') ++p;
    }
    present(W,H);
}
static unsigned long timestamp(void) {
    long date=OS(13,0,0,0,0),t=OS(13,3,0,0,0);
    if(date<=0 || t<0) return 0;
    int year=date>>16,month=(date>>8)&255,day=date&255;
    year-=month<=2;
    int era=year/400,y=year-era*400;
    long days=era*146097+y*365+y/4-y/100+(153*(month+(month>2?-3:9))+2)/5+day-1-719468;
    if(days<0) return 0;
    return days*86400+(t>>16)*3600+((t>>8)&255)*60+(t&255);
}
static int same_path(const char *a,const char *b) {
    while(*a && *b) {
        char x=*a++,y=*b++;
        if(x>='A' && x<='Z') x+='a'-'A';
        if(y>='A' && y<='Z') y+='a'-'A';
        if(x!=y) return 0;
    }
    return *a==*b;
}
static int symbol_path(void) {
    const char *base=*output?output:source;
    unsigned n=length(base),dot=n;
    while(dot && base[dot-1]!='/' && base[dot-1]!='.') --dot;
    if(dot && base[dot-1]=='.') n=dot-1;
    if(n+5>PATH) { status("Debug path too long");return 0; }
    memcpy(debug_path,base,n);
    memcpy(debug_path+n,".dbg",5);
    if(same_path(debug_path,source) || same_path(debug_path,output)) {
        status("Choose a debug path different from the source and output");
        return 0;
    }
    return 1;
}
static char *decimal(char *p,unsigned long value) {
    char tmp[20]; unsigned n=0;
    do { tmp[n++]='0'+value%10; value/=10; } while(value);
    while(n) *p++=tmp[--n];
    return p;
}
/* The engine uses 32-bit offsets relative to 4 GiB. Keep these SysV
 * configuration offsets in sync with engine-host.inc. */
typedef struct {
    unsigned passes,errors,depth,trace,memory,include_bytes;
    const char *initial,*dirs;
    unsigned console;
} EngineOptions;
static EngineOptions settings;
/* Expanded startup text includes the fasm2 prelude, -i commands and the
 * FASM 1 identifier comparison rules embedded in the binary. */
static char initial[PATH*8],includes[PATH+16];
static int token_definitions;
static unsigned ninitial,ndirs;
static int have_output;
static void reset_options(int console) {
    settings.passes=100;settings.errors=console?100:8;
    settings.depth=console?10000:2000;settings.trace=console?0:3;
    settings.memory=1024*1024*1024;settings.console=console;
    settings.initial=initial;settings.dirs=includes;
    copy(initial,predefinition_rules(),sizeof initial);
    ninitial=length(initial);ndirs=0;token_definitions=0;
}
static int add_option(char *buf,unsigned *pos,unsigned cap,const char *s,char end) {
    unsigned n=length(s);
    if(!n || n+*pos+2>cap) return 0;
    memcpy(buf+*pos,s,n);*pos+=n;buf[(*pos)++]=end;buf[*pos]=0;
    return 1;
}
static int slash(char ch) { return ch=='/' || ch=='\\'; }

/* Resolve lexical aliases only for write protection. Leave the original
 * names intact inside the assembler for __FILE__ and relative includes. */
static int canonical(char *out,const char *name) {
    unsigned n=0,root;
    if(!*name) return 0;
    if(name[0]>='0' && name[0]<='9' && name[1]==':') {
        if(name[0]!='0') {out[n++]=name[0];out[n++]=':';}
        name+=2;
    } else if(!slash(*name)) {
        if(OS(10,75,out,PATH,0)<=0) return 0;
        n=length(out);
        if(n>1 && out[n-1]=='/') --n;
    }
    root=n>=2 && out[1]==':'?3:1;
    if(n<root) out[n++]='/';
    while(*name) {
        if(slash(*name)) {name++;continue;}
        const char *start=name;
        while(*name && !slash(*name)) ++name;
        unsigned len=name-start;
        if(len==1 && *start=='.') continue;
        if(len==2 && *start=='.' && start[1]=='.') {
            while(n>root && out[n-1]!='/') --n;
            if(n>root) --n;
            continue;
        }
        if(n>root) out[n++]='/';
        if(n+len>=PATH) return 0;
        memcpy(out+n,start,len);n+=len;
    }
    out[n]=0;
    return n>root;
}
static char protected_source[PATH],protected_map[PATH],actual_output[PATH];
int fasm_guard(const char *path,int map) {
    static char resolved[PATH];
    if(!canonical(resolved,path) || same_path(protected_source,resolved)) return 0;
    if(!map && emit_symbols && same_path(protected_map,resolved)) return 0;
    if(have_output && same_path(actual_output,resolved)) return 0;
    if(!have_output) {copy(actual_output,resolved,PATH);have_output=1;}
    return 1;
}
static long assemble(void) {
    have_output=0;
    if(!canonical(protected_source,source) || (emit_symbols &&
       (!canonical(protected_map,debug_path) || same_path(protected_source,protected_map))))
        return -4;
    if(*output && !fasm_guard(output,0)) return -4;
    have_output=0;
    copy(includes+ndirs,"/FASM",sizeof includes-ndirs);
    settings.include_bytes=ndirs+6;
    return compile_source(source,*output?output:0,timestamp(),emit_symbols?debug_path:0,&settings);
}
static int compile(void) {
    ran=0;scroll=0;
    if(!join(source,fields[0]) || !join(output,fields[1])) { status("Enter input and output paths");return 0; }
    if(same_path(source,output)) { status("Choose an output different from the source");return 0; }
    if(emit_symbols && !symbol_path()) return 0;
    status("Assembling...");draw();
    long passes=assemble();
    ran=1;
    if(passes==-2) { status("Output written, cannot write debug information");return 0; }
    if(passes<0) { status("Assembly failed"); return 0; }
    status("Assembly successful");
    unsigned long info[8];
    if(OS(8,output,info,0,0)==0) {
        char *p=summary+length(summary);
        *p++=' ';
        p=decimal(p,passes);
        memcpy(p," passes, ",9);
        p=decimal(p+9,info[0]);
        memcpy(p," bytes.",8);
    }
    return 1;
}
static void execute(int debug) {
    if(child>0 && OS(10,5,child,0,0)==-12) { status("Program is running");return; }
    child=0;
    if(!join(output,fields[1])) {status("Enter an output path");return;}
    char header[8];
    int fd=OS(4,output,0,0,0);
    if(fd<0) {status("Cannot open output file");return;}
    long n=OS(5,fd,header,sizeof(header),0);OS(6,fd,0,0,0);
    int ok=n==8;
    for(int i=0;ok && i<8;++i) ok=header[i]=="K64APP01"[i];
    if(!ok) {status("Run and Debug require a native K64APP01 executable");return;}
    if(debug) {
        // btn_rundbg in the original FASM passes the output path to the
        // debugger. KolDbg accepts quoted paths followed by optional args.
        static char quoted[PATH];
        unsigned n=length(output);
        int spaces=0;
        for(unsigned i=0;i<n;++i) {
            if(output[i]=='"') {status("Invalid debugger path");return;}
            if(output[i]==' ') spaces=1;
        }
        const char *arg=output;
        if(spaces) {
            if(n+3>PATH) {status("Debugger path too long");return;}
            quoted[0]='"';memcpy(quoted+1,output,n);
            quoted[n+1]='"';quoted[n+2]=0;
            arg=quoted;
        }
        child=OS(10,26,"/PROGRAMS/KOLDBG.BIN",arg,0);
        status(child>0?"Debugger started":"Cannot start KolDbg");
    } else {
        child=OS(10,0,output,0,0);
        status(child>0?"Program started":"Cannot start program");
    }
}
static void pointer_event(void) {
    unsigned long pointer=field_pointer();
    unsigned buttons=pointer>>32;
    int x=pointer&65535,y=(pointer>>16)&65535;
    edit_box *e=&edits[editing];
    if(!(buttons&0x100)) {
        unsigned old=e->pos;
        edit_box_mouse(e,&canvas,x,y,buttons);
        if(old!=e->pos) draw();
        return;
    }
    e->flags&=~ed_mouse_on;
    if(y>=78 && y<93 && x>=5 && x<181) emit_symbols=!emit_symbols;
    else if(y>=3 && y<74 && (y-3)%25<21) {
        int row=(y-3)/25;
        if(x>=72 && x<362) {
            focus_field(row);
            e=&edits[row];
            /* The surrounding white padding is part of the hit area. */
            if(x<(int)e->left) x=e->left;
            if(x>(int)(e->left+e->width)) x=e->left+e->width;
            edit_box_mouse(e,&canvas,x,e->top,buttons);
        } else if(x>=369) {
            if(!row) compile(); else execute(row==2);
        } else if(row==2 && x>=5 && x<67) open_file_dialog();
    }
    draw();
}
static int consume_option(const char **arg,const char *prefix) {
    const char *s=*arg;
    while(*prefix) if(*s++!=*prefix++) return 0;
    *arg=s;
    return 1;
}
/* FASM 1.73 takes comma-separated fields. Spaces inside each field are
 * literal, including those in a directory or an output filename. */
static int classic_fields(const char *arg,int *run,int *debug) {
    for(int i=0;i<3;++i) {
        const char *start=arg;
        while(*arg && *arg!=',') ++arg;
        unsigned n=arg-start;
        if(n>=PATH) { status("Assembly path too long");return 0; }
        if(!n && i==2) copy(fields[i],"/",PATH);
        else { memcpy(fields[i],start,n);fields[i][n]=0; }
        if(!*arg) {
            if(!i) { status("Expected input,output,path");return 0; }
            return 1;
        }
        ++arg;
    }
    if(!*arg) return 1;
    if(same_path(arg,"run")) *run=1;
    else if(same_path(arg,"dbg")) *debug=1;
    else { status("Expected run or dbg after the directory");return 0; }
    return 1;
}
void fasm_ui(const char *arg) {
    reset_options(0);
    int run=0,debug=0,ready=0;
    copy(fields[2],"/",PATH);
    if(arg && *arg) {
        while(*arg==' ') ++arg;
        emit_symbols=consume_option(&arg,"-d ");
        if(emit_symbols) while(*arg==' ') ++arg;
        run=consume_option(&arg,"--run ");
        debug=!run && consume_option(&arg,"--debug ");
        int single=run || debug || consume_option(&arg,"--build ");
        const char *p=arg;
        while(*p && *p!=',') ++p;
        /* Explicit native options always consume one whole path. */
        ready=single || !*p ? path_fields(arg) : classic_fields(arg,&run,&debug);
    } else path_fields("/EXAMPLE.ASM");
    reset_edits();
    if(ready && compile() && (run || debug)) execute(debug);
    draw();
    for(;;) {
        if(picker_pid()) {
            const char *chosen=pick_result();
            if(chosen) {ran=0;status("");if(path_fields(chosen)) reset_edits();draw();}
        }
        long picker=picker_pid();
        /* Pointer events signal presses. Sample motion and release only
         * while the edit box owns a drag, including beyond its edges. */
        int dragging=edits[editing].flags&ed_mouse_on;
        long ev=OS(15,picker?259:3,dragging?2:-1,0,picker);
        if((ev&2) || dragging) pointer_event();
        if(ev&1) {
            unsigned long key=field_key();
            unsigned scan=(key>>32)&65535,mods=key>>48;
            if(scan&128) continue;
            if(scan==1) return;
            if(scan==15) focus_field((editing+((mods&3)?2:1))%3);
            else if(scan==28 || scan==0x3f) compile();
            else if(scan==0x40 || scan==0x41) execute(scan==0x41);
            else if(scan==0x149) scroll=scroll<10?0:scroll-10;
            else if(scan==0x151 && ran) { int lines=0;for(const char *p=log_text();*p;++p) if(*p=='\n')++lines;
                 if(scroll+15<lines) scroll+=10; }
            else edit_key(scan,(unsigned)key,mods);
            draw();
        }
    }
}

/* Console invocations follow the fasm2 wrapper. The desktop still opens
 * the original form, unless --cli explicitly requests a terminal. */
static void print_cli(const char *s) {
    unsigned n=length(s);
    while(n) {
        long k=OS(14,1,s,n,0);
        if(k<=0) break;
        s+=k;n-=k;
    }
}
static int usage(int status) {
    print_cli("Usage: fasm [options] source [output]\r\n"
              "  -i command  Insert an initial assembly command (repeatable)\r\n"
              "  --include directory  Add an INCLUDE directory (repeatable)\r\n"
              "  -p passes   -e errors   -r stack depth   -m KiB\r\n"
              "  -v 0|1|2    Diagnostic trace level    -n  No logo or summary\r\n"
              "  -dNAME=VALUE  Define a text symbol (repeatable)\r\n"
              "  -d          Emit KolDbg labels       -s path  Set label file\r\n"
              "  --          End options\r\n");
    return status;
}
static int number(const char *s,unsigned max,unsigned *out) {
    unsigned x=0;
    if(!*s) return 0;
    for(;*s;s++) {
        unsigned d=*s-'0';
        if(d>9 || d>max || x>(max-d)/10) return 0;
        x=x*10+d;
    }
    *out=x;
    return 1;
}
static int argument(const char **cursor,char *out) {
    const char *p=*cursor;
    int quoted=0;
    while(*p==' ' || *p=='\t') ++p;
    if(!*p) return 0;
    unsigned n=0;
    while(*p && (quoted || (*p!=' ' && *p!='\t'))) {
        if(*p=='"') {
            if(!quoted || p[1]!='"') {quoted=!quoted;++p;continue;}
            ++p;
        }
        if(n==PATH-1 || (Byte)*p<32) return -1;
        out[n++]=*p++;
    }
    if(quoted || !n) return -1;
    out[n]=0;*cursor=p;
    return 1;
}
/* -d by itself is the KolibriOS label switch. Tupfiles also use the
 * host assembler's -dNAME=VALUE. Unlike an integer assignment the latter
 * preserves token lists, quoted strings and empty definitions. */
static int identifier(const char *s,unsigned n) {
    if(!n || n>255) return 0;
    for(unsigned i=0;i<n;i++) {
        char c=s[i];
        if((c>='a' && c<='z') || (c>='A' && c<='Z') || c=='_' ||
           (i && c>='0' && c<='9')) continue;
        return 0;
    }
    return 1;
}
static unsigned definition_name(const char *s) {
    unsigned n=0;
    while(s[n] && s[n]!='=') n++;
    return s[n] && identifier(s,n)?n:0;
}
static int initial_text(const char *s,unsigned n) {
    if(n>=sizeof initial-ninitial) return 0;
    memcpy(initial+ninitial,s,n);ninitial+=n;
    initial[ninitial]=0;
    return 1;
}
static int predefine(const char *s) {
    unsigned n=definition_name(s);
    if(!n) return 0;
    const char *value=s+n+1;
    unsigned size=length(value);
    if(!initial_text("define ",7) || !initial_text(s,n) || !initial_text(" ",1) ||
       !initial_text(value,size) || !initial_text("\n",1)) return 0;
    if(!identifier(value,size)) return 1;
    token_definitions=1;
    const char *prefix="define __k64_predefs.";
    return initial_text(prefix,length(prefix)) && initial_text(s,n) && initial_text(" 1\n",3);
}
static int frontend_option(char opt,const char *value) {
    unsigned x;
    if(opt=='d') return predefine(value);
    if(opt=='i') return add_option(initial,&ninitial,sizeof initial,value,'\n');
    if(opt=='s') {copy(debug_path,value,PATH);emit_symbols=1;return 1;}
    unsigned max=opt=='v'?2:opt=='p'?65536:opt=='r'?10000:opt=='m'?1048576:2147483647;
    if(!number(value,max,&x) || (!x && opt!='v')) return 0;
    if(opt=='p') settings.passes=x;
    else if(opt=='e') settings.errors=x;
    else if(opt=='r') settings.depth=x;
    else if(opt=='v') settings.trace=x?2*x-1:0;
    else if(opt=='m') settings.memory=x*1024;
    else return 0;
    return 1;
}
static int cli_options(const char *arg,int *quiet) {
    static char word[PATH];
    int flags=1,rc;
    while((rc=argument(&arg,word))>0) {
        if(!flags || word[0]!='-') {
            if(!*source) copy(source,word,PATH);
            else if(!*output) copy(output,word,PATH);
            else return 0;
            continue;
        }
        if(same_path(word,"--")) {flags=0;continue;}
        if(same_path(word,"--help") || same_path(word,"-h")) return 2;
        if(same_path(word,"--version")) return 3;
        if(same_path(word,"-n")) {*quiet=1;continue;}
        if(same_path(word,"-d")) {
            const char *next=arg;
            if(argument(&next,word)==1 && definition_name(word)) {
                if(!predefine(word)) return 0;
                arg=next;
            } else emit_symbols=1;
            continue;
        }
        if(same_path(word,"--include")) {
            if(argument(&arg,word)!=1 ||
               !add_option(includes,&ndirs,sizeof includes-6,word,';')) return 0;
            continue;
        }
        if(!word[1]) return 0;
        char opt=word[1]|32;
        const char *value=word+2;
        if(!*value) {
            if(argument(&arg,word)!=1) return 0;
            value=word;
        }
        if(!frontend_option(opt,value)) return 0;
    }
    if(token_definitions) {
        const char *rules="__k64_predefs.enable\n";
        if(!initial_text(rules,length(rules))) return 0;
    }
    return !rc && *source;
}
extern long clock_ticks(void);
static void report(unsigned passes,long elapsed) {
    unsigned long info[8];
    if(!have_output || OS(8,actual_output,info,0,0)) return;
    char *p=decimal(summary,passes);
    const char *suffix=passes==1?" pass, ":" passes, ";
    while(*suffix) *p++=*suffix++;
    p=decimal(p,elapsed/100);
    *p++='.';*p++='0'+elapsed/10%10;*p++='0'+elapsed%10;
    memcpy(p," seconds, ",10);p=decimal(p+10,info[0]);
    copy(p,info[0]==1?" byte.\r\n":" bytes.\r\n",16);
    print_cli(summary);
}
static int classic_cli(const char *arg,int *run,int *debug) {
    const char *tail=arg;
    if(consume_option(&tail,"-d ")) while(*tail==' ') ++tail;
    if(*tail=='-' || (tail!=arg && definition_name(tail))) return 0;
    for(const char *p=tail;*p;p++) {
        if(*p=='"') return 0;
        if(*p==',') {
            emit_symbols=tail!=arg;
            if(OS(10,75,fields[2],PATH,0)<=0 ||
               !classic_fields(tail,run,debug) || !join(source,fields[0]) ||
               !join(output,fields[1])) return -1;
            return 1;
        }
    }
    return 0;
}
int fasm_start(const char *arg) {
    if(!arg) arg="";
    while(*arg==' ' || *arg=='\t') ++arg;
    int explicit_cli=consume_option(&arg,"--cli ");
    if(!explicit_cli && same_path(arg,"--cli")) {arg="";explicit_cli=1;}
    if(OS(14,2,0,0,0)!=1) {
        if(!explicit_cli) return -1;
        static char launch[PATH];
        // Reopen this installation in the terminal, even when the short
        // desktop alias is absent. The terminal accepts a quoted path.
        const char *prefix="--exec \"", *suffix="\" --cli ";
        long size=OS(10,31,source,PATH,0);
        if(size<=0 || size>=PATH) return 1;
        unsigned n=length(prefix), tail=length(suffix);
        if(n+size+tail+length(arg)>=PATH) return 1;
        memcpy(launch,prefix,n);
        memcpy(launch+n,source,size);
        n+=size;
        memcpy(launch+n,suffix,tail);
        n+=tail;
        copy(launch+n,arg,PATH-n);
        return OS(10,26,"/PROGRAMS/TERM.BIN",launch,0)>0?0:1;
    }
    reset_options(1);
    int quiet=0,run=0,debug=0;
    int mode=explicit_cli?0:classic_cli(arg,&run,&debug);
    if(mode<0) return usage(1);
    int rc=mode?1:cli_options(arg,&quiet);
    if(!quiet || rc==3) {print_cli(engine_version());print_cli("\r\n");}
    if(rc==3) return 0;
    if(rc!=1) return usage(rc==2?0:1);
    if(emit_symbols && !*debug_path && !symbol_path()) {print_cli(summary);return 1;}
    long began=clock_ticks(),passes=assemble();
    if(passes<0) {
        if(passes==-4) print_cli("Invalid or conflicting source, output or debug paths.\r\n");
        else if(passes==-2) print_cli("Output written, cannot write debug information.\r\n");
        else print_cli("\r\n");
        return passes==-1?2:3;
    }
    if(!quiet) report(passes,clock_ticks()-began);
    if(run || debug) {execute(debug);if(child<=0) {print_cli(summary);return 3;}}
    return 0;
}
