// KFar viewer keys. Read through a single page so F3 can inspect large files
// without loading an entire disk image into the application heap.
typedef unsigned long Offset;
static struct {
    long fd;
    Offset size,top,start,hit,end;
    unsigned from_results,mark,width,failed,encoding,big_endian,menu,choice;
    unsigned used,hex,wrap,left;
    unsigned char page[4096];
} view;
static int read_at(Offset at) {
    if (at>=view.size) return -1;
    if (at<view.start || at-view.start>=view.used) {
        Offset start=at & ~4095ul;
        if (start!=view.start || !view.used) {
            if (OS(7,view.fd,start,0,0)!=(long)start) goto error;
            view.start=start;
            view.used=0;
        }
        do {
            long n=OS(SYS_READ,view.fd,view.page+view.used,sizeof view.page-view.used,0);
            if (n<=0) goto error;
            view.used+=n;
        } while (at-start>=view.used);
    }
    return view.page[at-view.start];
error:
    view.failed=1;
    view.size=at;
    status="File changed or read failed.";
    return -1;
}
static unsigned view_utf8_size(unsigned c) {
    return c<128 ? 1:c<194 || c>244 ? 0:c<224 ? 2:c<240 ? 3:4;
}
static int view_continuation(unsigned c,unsigned i,int b) {
    if (b<128 || b>=192) return 0;
    return i!=1 || !((c==224 && b<160) || (c==237 && b>=160) ||
                     (c==240 && b<144) || (c==244 && b>=144));
}
#include "encoding.h"
static void close_view(void) {
    if (view.fd>=0) OS(SYS_CLOSE,view.fd,0,0,0);
    view.fd=-1;
    dialog=view.from_results?FIND_RESULTS:BROWSE;
    view.from_results=0;
}
static void detect_charset(void) {
    int first=read_at(0),second=read_at(1);
    view.big_endian=first==0xfe && second==0xff;
    select_charset(view.big_endian || (first==0xff && second==0xfe)?UNICODE_16:NATIVE_UTF8);
}
static void view_path(Offset size) {
    long fd=OS(SYS_OPEN,source_path,0,0,0);
    if (fd<0) {status="Cannot open file."; return;}
    view.fd=fd;
    view.size=size;
    view.from_results=dialog==FIND_RESULTS;
    view.top=view.start=view.used=view.hex=view.left=0;
    view.wrap=1;
    view.failed=view.end=0;
    dialog=VIEW_FILE;
    detect_charset();
}
static void open_view(void) {
    Item *item=current();
    if (!item || item->directory) return;
    if (!item_path(source_path,panes+active,item)) {
        status="Path is too long.";
        return;
    }
    view_path(item->bytes);
}
static unsigned view_rows(void) {return (HEIGHT-48)/16;}
static unsigned view_cols(void) {return (WIDTH-16)/8<1024 ? (WIDTH-16)/8 : 1024;}
static Offset text_row(Offset at, char *out) {
    unsigned col=0,n=0,left=view.wrap?0:view.left;
    unsigned width=view_cols();
    if (out) view.width=0;
    // Bound the scan through a binary file with no line breaks.
    at=text_start(at);
    Offset limit=at+4096;
    while (at<view.size && at<limit) {
        unsigned c,bytes=file_glyph(at,&c);
        if (!bytes) break;
        if (c=='\r' || c=='\n') {
            at+=bytes;
            if (c=='\r' && file_unit(at)=='\n') at+=unit_size();
            break;
        }
        char glyph[5]={0};
        unsigned length=encode_glyph(c<32?(c=='\t'?' ':'.'):c,glyph);
        unsigned cells=name_cells(glyph);
        if (view.wrap && col+cells>width) break;
        if (out && col>=left && col+cells-left<=width) {
            if (view.hit<=at && at<view.end) {
                if (!view.width) view.mark=col-left;
                view.width+=cells;
            }
            for (unsigned i=0;i<length;i++) out[n++]=glyph[i];
        }
        col+=cells;
        at+=bytes;
    }
    if (out) out[n]=0;
    return at;
}
static Offset previous_row(Offset at) {
    if (view.hex) return at<16?0:at-16;
    unsigned step=unit_size();
    Offset p=at&~(Offset)(step-1);
    if (p && file_unit(p-step)=='\n') p-=step;
    if (p && file_unit(p-step)=='\r') p-=step;
    while (p && at-p<4096) {
        int c=file_unit(p-step);
        if (c<0 || c=='\n' || c=='\r') break;
        p-=step;
    }
    while (p<at) {
        Offset next=text_row(p,0);
        if (next>=at || next<=p) break;
        p=next;
    }
    return p;
}
static void view_key(unsigned raw,unsigned mods) {
    status=0;
    if (raw>=0x147 && raw<=0x151) view.end=0;
    if (raw==1 || raw==0x3d || raw==0x44 || raw==0x4c) {close_view();return;}
    if (raw==0x42) {
        if (mods&SHIFT) {view.menu=1;view.choice=view.encoding;}
        else select_charset(view.encoding==WIN_1251?DOS_866:WIN_1251);
        return;
    }
    if (raw==0x3c) {view.wrap^=1;view.left=0;return;}
    if (raw==0x3e) {
        view.hex^=1;
        if (!view.hex && unit_size()==2) view.top&=~1ul;
        return;
    }
    if (raw==0x147) {view.top=0;return;}
    if (raw==0x14b || raw==0x14d) {
        int right=raw==0x14d;
        if (view.hex) {
            if (right && view.top+1<view.size) ++view.top;
            if (!right && view.top) --view.top;
        } else if (!view.wrap) {
            unsigned n=(mods&CTRL)?20:1;
            if (right && view.left+n<4096) view.left+=n;
            if (!right) view.left=view.left>n?view.left-n:0;
        }
        return;
    }
    unsigned count=raw==0x148 || raw==0x150 ? 1:view_rows();
    if (raw==0x14f) view.top=view.size;
    if (raw==0x148 || raw==0x149 || raw==0x14f) {
        while (count-- && view.top) view.top=previous_row(view.top);
    } else if (raw==0x150 || raw==0x151) {
        while (count--) {
            Offset next=view.hex ? view.top+16:text_row(view.top,0);
            if (next>=view.size || next<=view.top) break;
            view.top=next;
        }
    }
}
static void paint_view(void) {
    static const char digits[]="0123456789ABCDEF";
    static char line[4100];
    kfm_box(0,0,WIDTH,HEIGHT,0);
    kfm_box(0,0,WIDTH,19,CYAN_BG);
    clipped(line,source_path,view_cols()-25);
    kfm_text(8,1,0,line);
    decimal(line,view.top);
    kfm_text(WIDTH-192,1,0,line);
    kfm_text(WIDTH-88,1,0,view.encoding==UNICODE_16 && view.big_endian?
             "UTF-16BE":charset_names[view.encoding]);
    Offset at=view.top;
    for (unsigned row=0;row<view_rows() && at<view.size;++row) {
        int y=22+16*row;
        if (view.hex) {
            for (unsigned j=0;j<82;j++) line[j]=' ';
            unsigned tail=66;
            for (unsigned j=0;j<16;j++) line[15-j]=digits[(at>>(j*4))&15];
            for (unsigned j=0;j<16 && at<view.size;j++) {
                int b=read_at(at++);
                if (b<0) break;
                if (view.hit<at && at<=view.end) {
                    if (20+3*j<=view_cols()) kfm_box(8+8*(18+3*j),y,16,16,BLUE_BG);
                    if (66+j<view_cols()) kfm_box(8+8*(66+j),y,8,16,BLUE_BG);
                }
                line[18+3*j]=digits[b>>4]; line[19+3*j]=digits[b&15];
                unsigned c=b>=32 && b<=126?b:'.';
                if (b>=128 && view.encoding<UNICODE_16)
                    c=legacy_codepoints[view.encoding][b-128];
                tail+=encode_glyph(c,line+tail);
            }
            line[tail]=0;
        } else {
            at=text_row(at,line);
            if (view.width) kfm_box(8+8*view.mark,y,8*view.width,16,BLUE_BG);
        }
        kfm_text(8,y,CYAN,line);
    }
    kfm_text(8,FOOTER_Y,YELLOW,status?status:
        view.hex?"F4 Text  Left/Right Byte  PgUp/PgDn Page  F7 Find  Shift+F7 Next  F8 Code  Shift+F8 List  Esc":
        view.wrap?"F2 Unwrap    F4 Hex    PgUp/PgDn Page    F7 Find   Shift+F7 Next   F8 Code  Shift+F8 List  Esc":
                  "F2 Wrap    F4 Hex    Left/Right Column    F7 Find   Shift+F7 Next   F8 Code  Shift+F8 List  Esc");
    if (view.menu) paint_charset();
}
