/* The original main loop and plotter draw into the native client. Only
 * present when waiting for input so a series never leaks a partial frame. */
static int first_draw=1,button,console_x,console_y;
static ksys_oskey_t key;
static void _ksys_thread_info(ksys_thread_t *t,unsigned id) {
    *t=(ksys_thread_t){WIDTH+9,HEIGHT+28,0};
}
static void _ksys_draw_bar(int x,int y,int w,int h,unsigned color) {
    for(int j=max(0,y);j<min(HEIGHT,y+h);++j)
        for(int i=max(0,x);i<min(WIDTH,x+w);++i) frame[j][i]=color;
}
static void _ksys_draw_line(int x,int y,int u,int v,unsigned color) {
    if((unsigned)x>=WIDTH || (unsigned)y>=HEIGHT || (unsigned)u>=WIDTH || (unsigned)v>=HEIGHT) return;
    int dx=x<u?u-x:x-u,dy=y<v?y-v:v-y,error=dx+dy;
    for(;;) {
        // TCC drawFunction samples a half-open interval. The last
        // floating increment can round onto its excluded right edge.
        if(color!=0xff0000 || x<WIDTH-20) frame[y][x]=color;
        if(x==u && y==v) return;
        int twice=error*2;
        if(twice>=dy) {error+=dy;x+=x<u?1:-1;}
        if(twice<=dx) {error+=dx;y+=y<v?1:-1;}
    }
}
static void text(const char *s,int x,int y,unsigned n,unsigned color) {
    int wide=(color&0x10000000)!=0,w=wide?8:6,h=wide?16:9;
    const unsigned char *font=wide?glyphs():font6;
    if(!n) n=strlen(s);
    for(unsigned k=0;k<n && s[k] && x<WIDTH;++k,x+=w) {
        const unsigned char *glyph=font+(unsigned char)s[k]*h;
        for(int j=0;j<h;j++) if((unsigned)(y+j)<HEIGHT)
            for(int i=0;i<w;++i) if((unsigned)(x+i)<WIDTH && (glyph[j]&(1u<<i)))
                frame[y+j][x+i]=color&0xffffff;
    }
}
static void _ksys_draw_text(const char *s,int x,int y,unsigned n,unsigned color) {
    if(s==lasterror_text) {
        if(diagnostic[0]) s=diagnostic;
        _ksys_draw_bar(0,196,WIDTH,16,WHITE);
        text(s,70,196,0,0x90000000);
    } else text(s,x,y,n,color);
}
static void _ksys_create_window(int x,int y,int w,int h,const char *caption,unsigned rgb,int style) {
    OS(13,35,caption,min(strlen(caption),63),0);
    _ksys_draw_bar(0,0,WIDTH,HEIGHT,rgb);
}
static void _ksys_define_button(int x,int y,int w,int h,int id,unsigned color) {
    _ksys_draw_bar(x,y,w,h,0x707070);
    _ksys_draw_bar(x+1,y+1,w-2,h-2,color);
}
static void edit_box_draw(edit_box *b) {
    unsigned cols=(b->width-8)/8;
    if(b->pos<b->offset) b->offset=b->pos;
    if(b->pos>b->offset+cols) b->offset=b->pos-cols;
    if(b->size<cols) b->offset=0;
    _ksys_draw_bar(b->left,b->top,b->width,21,b->edge);
    _ksys_draw_bar(b->left+1,b->top+1,b->width-2,19,b->background);
    text(b->text+b->offset,b->left+4,b->top+3,cols,b->ink);
    _ksys_draw_bar(b->left+4+8*(b->pos-b->offset),b->top+3,1,16,BLACK);
}
static void edit_box_key_safe(edit_box *b,ksys_oskey_t k) {
    char *s=b->text;
    unsigned pos=b->pos,n=b->size;
    if(k.scan==71) pos=0;
    else if(k.scan==79) pos=n;
    else if(k.scan==75) { if(pos) --pos; }
    else if(k.scan==77) { if(pos<n) ++pos; }
    else if(k.scan==83 || k.code==8) {
        if(k.code==8) { if(!pos) return; --pos; }
        if(pos<n) { for(unsigned i=pos;i<n;i++) s[i]=s[i+1]; --n; }
    } else if(k.code>=32 && k.code<127) {
        if(replacement) { pos=n=0; s[0]=0; }
        if(n==b->max) return;
        for(unsigned i=n+1;i>pos;i--) s[i]=s[i-1];
        s[pos++]=k.code;
        ++n;
    } else return;
    b->size=n; b->pos=pos; replacement=0;
    edit_box_draw(b);
}
static void edit_box_mouse(edit_box *b) {
    // Mouse events are dequeued alongside keys in _ksys_get_event.
}
static int _ksys_get_button(void) {return button;}
static ksys_oskey_t _ksys_get_key(void) {return key;}
static void _ksys_set_event_mask(unsigned mask) { OS(13,72,1,0,0); }
static void _ksys_exit(void) {exit(0);}
static void _ksys_exec(const char *exe,const char *arg) {
    if(*arg && OS(10,26,exe,arg,0)<0)
        text(er_file_not_found,70,196,0,0x90000000);
}
static int _ksys_get_event(void) {
    if(first_draw) {first_draw=0;return KSYS_EVENT_REDRAW;}
    present(WIDTH,HEIGHT);
    for(;;) {
        long e=OS(15,1|2|16|2048,-1,0,0);
        if(e<0 || (e&16)) {button=BTN_QUIT;return KSYS_EVENT_BUTTON;}
        if(e&1) {
            unsigned k=key_event();
            key=(ksys_oskey_t){k,k>>8};
            if(key.scan&128) continue;
            if(key.scan==1) {button=BTN_QUIT;return KSYS_EVENT_BUTTON;}
            if(key.scan==63) key.code=13;
            return KSYS_EVENT_KEY;
        }
        if(e&2) {
            int m=click_event(),x=m&65535,y=(m>>16)-mybox.top;
            if((unsigned)y>=21) continue;
            if(x>=WIDTH-70 && x<WIDTH-20) {button=BTN_EDIT;return KSYS_EVENT_BUTTON;}
            if(x>=mybox.left && x<mybox.left+mybox.width) {
                unsigned pos=mybox.offset+(x-mybox.left)/8;
                mybox.pos=min(mybox.size,pos);
                replacement=0;
                edit_box_draw(&mybox);
                present(WIDTH,HEIGHT);
            }
        }
        if(e&2048) return KSYS_EVENT_REDRAW;
    }
}

static int con_init(void) {
    con_set_title("Graph");
    _ksys_draw_bar(0,0,WIDTH,HEIGHT,WHITE);
    console_x=16; console_y=24;
    return 0;
}
static void con_set_title(const char *title) {OS(13,35,title,strlen(title),0);}
static int output(const char *s) {
    int n=0;
    for(;*s;++s,++n) {
        if(*s=='\n' || console_x+8>WIDTH) {console_x=16;console_y+=18;}
        if(*s=='\n') continue;
        if(*s!='\t') text(s,console_x,console_y,1,0x90000000);
        console_x+=*s=='\t'?32:8;
    }
    return n;
}
int printf(const char *fmt,...) {
    __builtin_va_list args;
    __builtin_va_start(args,fmt);
    char prefix[32];
    unsigned i=0;
    while(*fmt && *fmt!='%' && i+1<sizeof(prefix)) prefix[i++]=*fmt++;
    prefix[i]=0;
    int n=output(prefix);
    if(*fmt=='%' && fmt[1]=='s') {
        n+=output(__builtin_va_arg(args,char *));
        n+=output(fmt+2);
    }
    __builtin_va_end(args);
    return n;
}
int puts(const char *s) { output(s); return output("\n"); }
static void con_exit(int status) {
    present(WIDTH,HEIGHT);
    while(!(OS(15,1,-1,0,0)&1) || (key_event()>>8 & 128)) {}
}
