// kfar.asm encodings.menu and viewer.inc .f8, .shift_f8. The original
// translates the legacy encodings to DOS glyphs. Convert to Unicode here
// because the native text renderer and the shared F7 query use UTF-8.
enum { DOS_866, WIN_1251, KOI8_R, UNICODE_16, NATIVE_UTF8, ENCODINGS };
static const char *const charset_names[]={"CP866","CP1251","KOI8-R","UTF-16LE","UTF-8"};
static unsigned byte_at(unsigned at);
static int file_byte(Offset at) {
    return dialog==EDIT_FILE?(int)byte_at(at):read_at(at);
}
static unsigned unit_size(void) {
    return dialog!=EDIT_FILE && view.encoding==UNICODE_16?2:1;
}
static int file_unit(Offset at) {
    int lo=file_byte(at);
    if (lo<0 || unit_size()==1) return lo;
    int hi=file_byte(at+1);
    if (hi<0) return -1;
    return view.big_endian?(lo<<8)|hi:(hi<<8)|lo;
}
static Offset text_start(Offset at) {
    if (unit_size()==1) return at;
    if (!at && file_unit(0)==0xfeff) return 2;
    if (at&1) at++;
    return at>view.size?view.size:at;
}
static unsigned encode_glyph(unsigned c,char *out) {
    if (c>0x10ffff) c='?';
    unsigned n=c<128?1:c<2048?2:c<65536?3:4;
    for (unsigned i=n;i>1;--i) {out[i-1]=128|(c&63);c>>=6;}
    out[0]=c|(n==1?0:n==2?192:n==3?224:240);
    return n;
}
// Return the source byte count independently of the UTF-8 display width.
// Invalid units advance without matching a literal question mark.
static unsigned file_glyph(Offset at,unsigned *symbol) {
    int c=file_byte(at);
    *symbol=~0u;
    if (c<0) return 0;
    if (dialog!=EDIT_FILE && view.encoding<UNICODE_16) {
        *symbol=c<128?c:legacy_codepoints[view.encoding][c-128];
        return 1;
    }
    if (unit_size()==2) {
        int first=file_unit(at);
        if (first<0) return 1;
        if (first<0xd800 || first>=0xe000) {*symbol=first;return 2;}
        if (first>=0xdc00) return 2;
        int last=file_unit(at+2);
        if (last<0xdc00 || last>=0xe000) return 2;
        *symbol=0x10000+((first-0xd800)<<10)+(last-0xdc00);
        return 4;
    }
    char glyph[4]={(char)c};
    unsigned bytes=view_utf8_size(c);
    if (!bytes) return 1;
    for (unsigned i=1;i<bytes;i++) {
        int b=file_byte(at+i);
        if (!view_continuation(c,i,b)) return 1;
        glyph[i]=b;
    }
    *symbol=raw_scalar(glyph,glyph+bytes);
    return bytes;
}
static void select_charset(unsigned code) {
    view.encoding=code;
    view.menu=view.left=view.end=0;
    if (code==UNICODE_16 && !view.hex && (view.top&1) && view.top<view.size) ++view.top;
}
static void charset_key(unsigned raw) {
    if (raw==1) view.menu=0;
    else if (raw==0x148) view.choice=(view.choice+ENCODINGS-1)%ENCODINGS;
    else if (raw==0x150) view.choice=(view.choice+1)%ENCODINGS;
    else if (raw==0x1c || raw==0x11c) select_charset(view.choice);
    else if (raw==0x20) select_charset(DOS_866);
    else if (raw==0x11) select_charset(WIN_1251);
    else if (raw==0x26) select_charset(KOI8_R);
    else if (raw==0x16) select_charset(UNICODE_16);
    else if (raw==0x14) select_charset(NATIVE_UTF8);
}
static void paint_charset(void) {
    static const char *const labels[]={"DOS text (CP866)","Windows text (CP1251)",
        "Linux text (KOI8-R)","Unicode (UTF-16)","Text (UTF-8)"};
    kfm_box(dialog_x(),dialog_y(),DIALOG_W,DIALOG_H,PANEL);
    dialog_text(16,10,TITLE,"Encoding tables");
    for (unsigned i=0;i<ENCODINGS;++i) {
        int y=34+22*i;
        if (view.choice==i) kfm_box(dialog_x()+12,dialog_y()+y-2,DIALOG_W-24,20,SELECTED);
        dialog_text(20,y,TEXT,labels[i]);
    }
    dialog_text(16,150,MUTED,"Up/Down selects. Enter applies. Esc cancels.");
}
static void charset_click(int packed) {
    int x=(packed&65535)-dialog_x()-12,y=(packed>>16)-dialog_y()-32;
    if (x>=0 && x<DIALOG_W-24 && y>=0 && y<22*ENCODINGS) select_charset(y/22);
}
