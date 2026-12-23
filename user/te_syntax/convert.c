// TextEditor syntax converter, adapted from other/t_edit_synt/te_work.inc.
// Preserve 32-bit offsets into the F1 help area even on x86-64.
typedef unsigned char Byte;
typedef unsigned U32;
enum { SYN_MAX=410000, SOURCE_MAX=3*1024*1024 };
typedef struct { Byte word[40]; U32 help; Byte flags,end,escape,color; } Keyword;
typedef struct { U32 colors,count,ui[6],palette[]; } Syntax;
_Static_assert(sizeof(Keyword)==48 && sizeof(Syntax)==32,"SYN layout");

static char *dest;
static int source_used;
static Byte offsets[SYN_MAX/8];
static int marked(unsigned i) { return offsets[i/8] & (1u<<(i%8)); }
static void emit(char c) { if(source_used<SOURCE_MAX) dest[source_used++]=c; }
static void text(const char *s) { while(*s) emit(*s++); }
static void decimal(U32 n) {
    if(n>=10) decimal(n/10);
    emit('0'+n%10);
}
static void print_color(U32 rgb) {
    text("0x");
    for(int i=rgb>0xffffff ? 28 : 20;i>=0;i-=4) emit("0123456789abcdef"[(rgb>>i)&15]);
    emit('\n');
}

// Keep control characters, quotes and CP866 bytes intact across editors.
static void code_string(const Byte *s,unsigned n) {
    for(unsigned i=0;i<n;) {
        if(i) emit(',');
        unsigned first=i;
        while(i<n && s[i]>=32 && s[i]<127 && s[i]!=39) i++;
        if(i==first) decimal(s[i++]);
        else {
            emit(39);
            while(first<i) emit(s[first++]);
            emit(39);
        }
    }
}

static const char *const names[]={
    "color_cursor","color_wnd_capt","color_wnd_work",
    "color_wnd_bord","color_select","color_cur_text"
};
static const char header[]=
    "count_colors_text dd (text-color_wnd_text)/4\n"
    "count_key_words dd (f1-text)/48\n";
static const char macro_wo[]=
    "\nmacro wo txt*,lf1*,p1*,p2*,p3*\n"
    "    local start\n"
    "    start: db txt\n"
    "    rb start+40-$\n"
    "    dd lf1\n"
    "    db p1\n"
    "    dw p2\n"
    "    db p3\n"
    "end macro\n"
    "; word, help, flags, escape*256+end, color\n"
    "text:\n";

static int convert(const Byte *data,unsigned size,char *out) {
    const Syntax *s=(const Syntax *)data;
    if(size<32 || size>SYN_MAX || !s->colors || s->colors>256 ||
       32+4*s->colors>size || s->count>(size-32-4*s->colors)/48) return 0;
    const Keyword *keys=(const Keyword *)(s->palette+s->colors);
    const Byte *help=(const Byte *)(keys+s->count);
    unsigned bytes=size-(help-data);
    for(unsigned i=0;i<(bytes+7)/8;i++) offsets[i]=0;
    // Only offsets before the final terminator refer to valid strings.
    // Preserve shared strings as well as pointers into the middle of one.
    unsigned limit=bytes;
    while(limit && help[limit-1]) limit--;
    for(unsigned i=0;i<s->count;i++) {
        const Keyword *k=&keys[i];
        if(!k->word[0] || k->color>=s->colors) return 0;
        if(k->help) {
            if(k->help>=limit) return 0;
            offsets[k->help/8]|=1u<<(k->help%8);
        }
    }
    dest=out;
    source_used=0;
    text(header);
    for(unsigned i=0;i<6;i++) {
        text(names[i]); text(" dd "); print_color(s->ui[i]);
    }
    text("color_wnd_text:\n");
    for(unsigned i=0;i<s->colors;i++) {
        text("    dd "); print_color(s->palette[i]);
    }
    text(macro_wo);
    for(unsigned i=0;i<s->count;i++) {
        const Keyword *k=&keys[i];
        unsigned n=40;
        while(n && !k->word[n-1]) n--;
        text("wo <"); code_string(k->word,n); text(">,");
        if(k->help) { text("help_"); decimal(k->help); text("-f1"); }
        else emit('0');
        emit(','); decimal(k->flags);
        emit(','); decimal(k->end+256*k->escape);
        emit(','); decimal(k->color); emit('\n');
    }
    text("\nf1:\n");
    for(unsigned i=0;i<bytes;) {
        if(marked(i)) { text("help_"); decimal(i); text(":\n"); }
        unsigned j=i+1;
        while(j<bytes && j-i<56 && !marked(j)) j++;
        text("    db "); code_string(help+i,j-i); emit('\n');
        i=j;
    }
    if(source_used>=SOURCE_MAX) return 0;
    out[source_used]=0;
    return source_used;
}
