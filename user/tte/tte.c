// SPDX-License-Identifier: GPL-3.0-or-later
// TinyTextEditor (C) Daniel Morales, 2017. KolibriOS adaptations by
// Siemargl and maxcodehack. generate.py imports the upstream editor.
#include "document-runtime.h"

typedef long time_t;
enum { WIDTH=640, HEIGHT=400, COLS=80, ROWS=23, FILE_LIMIT=256*1024, LINE_LIMIT=8192,
       WHITE=0xcccccc, BLACK=0, MATCH=0x5599ff };
extern long load_bounded(const char *,void *,size_t);
extern unsigned key_event(void);
extern long clock_ticks(void);
extern void draw_text(int,int,unsigned,const char *), present(int,int);
extern unsigned pixels[] __attribute__((visibility("hidden")));

static int isspace(int c) {return c==' ' || (c>=9 && c<=13);}
static int isprint(int c) {return c>=32 && c<=255 && c!=127;}
static int iscntrl(int c) {return !isprint(c);}
static char *strstr(const char *s,const char *query) {
    size_t n=strlen(query);
    while (*s && strncmp(s,query,n)) ++s;
    return *s || !n ? (char *)s : NULL;
}
static void *memmove(void *dst,const void *src,size_t n) {
    if ((size_t)dst<(size_t)src) return memcpy(dst,src,n);
    char *d=dst;
    const char *s=src;
    while (n) {--n;d[n]=s[n];}
    return dst;
}

// The document runtime caches blocks through 8 KiB. Keep larger row
// arrays, copy buffers and save buffers reusable across repeated edits.
static Block *large[8];
static int bucket(size_t n) {
    int i=0;
    while (((size_t)16384<<i)<n && i<7) i++;
    return i;
}
static void *allocate(size_t n) {
    if (n>2097152) quit(1);
    if (n>8192) {
        int i=bucket(n);
        Block *block=large[i];
        if (block) {large[i]=block->next;return block+1;}
        n=16384UL<<i;
    }
    void *p=malloc(n);
    if (!p) quit(1);
    return p;
}
static void release(void *ptr) {
    if (!ptr) return;
    Block *b=(Block *)ptr-1;
    if (b->size<10) {free(ptr);return;}
    int i=bucket(b->size);
    b->next=large[i];large[i]=b;
}
static void *realloc(void *ptr,size_t n) {
    if (!ptr) return allocate(n);
    size_t old=((Block *)ptr)[-1].size;
    if (old<10) old=16UL<<old;
    if (old>=n) return ptr;
    void *next=allocate(n);
    memcpy(next,ptr,old);
    release(ptr);
    return next;
}
#define malloc allocate
#define free release

static void editorRefreshScreen(void),editorSave(void),editorUpdateWindowSize(void);
static int editorReadKey(void);
static void editorSetStatusMessage(const char *,...);
static char *editorPrompt(char *,void (*)(char *,int));
struct editor_row;
static void editorRowAppendString(struct editor_row *,char *,size_t);
static void editorInsertNewline(void);
#include "original.h"

static int prompting;
static char *editorPrompt(char *msg,void (*callback)(char *,int)) {
    prompting=1;
    char *line=prompt_line(msg,callback);
    prompting=0;
    return line;
}

static void editorUpdateWindowSize(void) {
    ec.screen_rows=ROWS;
    ec.screen_cols=COLS;
}

static void append_text(char **p,char *end,const char *s) {
    while (*p<end && *s) *(*p)++=*s++;
}
static void decimal(char **p,char *end,unsigned n) {
    if (n>9) decimal(p,end,n/10);
    if (*p<end) *(*p)++='0'+n%10;
}
static void editorSetStatusMessage(const char *format,...) {
    va_list ap;
    va_start(ap,format);
    char *p=ec.status_msg,*end=p+sizeof(ec.status_msg)-1;
    while (*format && p<end) {
        if (*format!='%') {*p++=*format++;continue;}
        ++format;
        if (*format=='d') decimal(&p,end,va_arg(ap,int));
        else if (*format=='s') append_text(&p,end,va_arg(ap,const char *));
        if (*format) ++format;
    }
    *p=0;
    va_end(ap);
    ec.status_msg_time=clock_ticks();
}

static void name_file(const char *path) {
    char caption[64];
    size_t n=strlen(path);
    if (n>42) path+=n-42;
    strcpy(caption,path);
    strcat(caption," - TinyTextEditor");
    OS(13,35,caption,strlen(caption),0);
    // Extension matching is case insensitive. Preserve the original FAT
    // name in the save request even if the disk used uppercase aliases.
    char lower[4096];
    size_t i=0;
    for (;ec.file_name[i];i++) lower[i]=tolower(ec.file_name[i]);
    lower[i]=0;
    char *old=ec.file_name;
    ec.file_name=lower;
    editorSelectSyntaxHighlight();
    ec.file_name=old;
}

static void open_document(const char *path) {
    char *source=malloc(FILE_LIMIT);
    long n=load_bounded(path,source,FILE_LIMIT);
    int lines=0;
    if (n<0 && n!=-3) goto error;
    for (long i=0;i<n;++i) {
        if (!source[i]) goto error;
        if (source[i]=='\n' || i==n-1) ++lines;
    }
    if (lines>LINE_LIMIT) goto error;
    ec.file_name=malloc(strlen(path)+1);
    strcpy(ec.file_name,path);
    name_file(path);
    for (long i=0;i<n;) {
        long begin=i;
        while (i<n && source[i]!='\n') i++;
        long end=i;
        if (end>begin && source[end-1]=='\r') {fileIsOd0a=1;--end;}
        editorInsertRow(ec.num_rows,source+begin,end-begin);
        i++;
    }
    ec.dirty=0;
    free(source);
    if (n==-3) editorSetStatusMessage("New file");
    return;
error:
    free(source);
    editorSetStatusMessage("Cannot open as text. Limit: 256 KiB, 8192 lines.");
}

static int save_as;
static void editorSave(void) {
    char *target=ec.file_name;
    if (save_as || !target) {
        save_as=0;
        target=editorPrompt("Save as: %s (ESC to cancel)",NULL);
        if (!target) {editorSetStatusMessage("Save aborted");return;}
    }
    int n;
    char *data=editorRowsToString(&n);
    long result=n>FILE_LIMIT ? -10 : OS(11,0,target,data,n);
    free(data);
    if (result<0) {
        if (target!=ec.file_name) free(target);
        editorSetStatusMessage(result==-5 ? "Read-only file. Press F2 to save a copy." :
                               result==-10 ? "Text with line endings exceeds 256 KiB." :
                               "Can't save file. Check the path and free space.");
        return;
    }
    if (target!=ec.file_name) {
        free(ec.file_name);
        ec.file_name=target;
        name_file(target);
    }
    ec.dirty=0;
    editorSetStatusMessage("%d bytes written to disk",n);
}

static void bar(void) {
    for (int i=ROWS*16*WIDTH;i<(ROWS+1)*16*WIDTH;i++) pixels[i]=WHITE;
    char text[81]=" Editing: ";
    const char *name=ec.file_name?ec.file_name:"New file";
    char *p=text+10,*end=text+80;
    append_text(&p,p+20,name);
    if (ec.dirty) append_text(&p,end," (modified)");
    *p=0;
    draw_text(0,ROWS*16,BLACK,text);
    p=text;
    int cols=ec.cursor_y<ec.num_rows?ec.row[ec.cursor_y].size:0;
    decimal(&p,end,ec.cursor_y<ec.num_rows?ec.cursor_y+1:ec.num_rows);
    append_text(&p,end,"/");decimal(&p,end,ec.num_rows);
    append_text(&p,end," lines  ");decimal(&p,end,ec.cursor_x<cols?ec.cursor_x+1:cols);
    append_text(&p,end,"/");decimal(&p,end,cols);append_text(&p,end," cols ");
    *p=0;
    draw_text(WIDTH-8*(p-text),ROWS*16,BLACK,text);
    draw_text(0,(ROWS+1)*16,WHITE,ec.status_msg);
}

static void clear(void) {
    memset(pixels,0,WIDTH*HEIGHT*4);
}
static void editorRefreshScreen(void) {
    static const unsigned palette[]={BLACK,0xff5555,0x55ff55,0xffff55,MATCH,0xff55ff,0x55ffff,WHITE};
    editorScroll();
    clear();
    for (int y=0;y<ROWS;y++) {
        int i=y+ec.row_offset;
        if (i>=ec.num_rows) {
            draw_text(0,16*y,WHITE,"~");
            if (!ec.num_rows && y==ROWS/3) draw_text(232,16*y,WHITE,"TinyTextEditor " TTE_VERSION);
            continue;
        }
        editor_row *row=&ec.row[i];
        int x=0;
        while (x<COLS && x+ec.col_offset<row->render_size) {
            char span[COLS+1];
            int start=x;
            unsigned char style=row->highlight[x+ec.col_offset];
            do {
                unsigned char ch=row->render[x+ec.col_offset];
                span[x-start]=ch<32?'?':ch;
                x++;
            } while (x<COLS && x+ec.col_offset<row->render_size &&
                     row->highlight[x+ec.col_offset]==style);
            span[x-start]=0;
            draw_text(start*8,y*16,palette[editorSyntaxToColor(style)-30],span);
        }
    }
    bar();
    int row=ec.cursor_y-ec.row_offset,col=ec.render_x-ec.col_offset;
    if ((unsigned)row<ROWS && (unsigned)col<COLS) {
        int pos=(row*16+15)*WIDTH+col*8;
        for (int i=0;i<8;i++) pixels[pos+i]=0xffffff;
    }
    present(WIDTH,HEIGHT);
}

static int room(int key) {
    int rows=ec.num_rows;
    int at_end=ec.cursor_y==rows;
    size_t add_bytes=0;
    if (key==CTRL_KEY('v') && ec.copied_char_buffer) {
        add_bytes=strlen(ec.copied_char_buffer);
        rows+=at_end;
    } else if (key=='\r') ++rows;
    else if (key=='\t' || isprint(key)) {add_bytes=1;rows+=at_end;}
    else return 1;
    size_t n=add_bytes+rows*(1+fileIsOd0a);
    for (int i=0;i<ec.num_rows;i++) n+=ec.row[i].size;
    return n<=FILE_LIMIT && rows<=LINE_LIMIT;
}

static void help(int version) {
    static const char *const lines[]={
        "Ctrl-Q, Ctrl-Z    Exit", "Ctrl-S            Save    F2   Save as", "Ctrl-F            Search (Esc, Enter, arrows)",
        "Ctrl-E / Ctrl-D   Flip line upwards / downwards", "Ctrl-C            Copy line",
        "Ctrl-X            Cut line", "Ctrl-V            Paste line", "F1                Help",
        "tte [FILE]       -h, --help       -v, --version"
    };
    clear();
    draw_text(80,64,WHITE,"TinyTextEditor " TTE_VERSION);
    if (!version) for (int i=0;i<9;i++) draw_text(80,112+20*i,WHITE,lines[i]);
    draw_text(80,336,WHITE,"Press any key to close");
    present(WIDTH,HEIGHT);
    for (;;) {
        long event=OS(15,1|16,-1,0,0);
        if (event<0 || (event&16) || !(key_event()&0x8000)) return;
    }
}

static int editorReadKey(void) {
    static int ctrl;
    for (;;) {
        long delay=-1;
        if (!prompting && ec.status_msg[0]) {
            delay=ec.status_msg_time+500-clock_ticks();
            if (delay<=0) {
                ec.status_msg[0]=0;
                editorRefreshScreen();
                delay=-1;
            }
        }
        long event=OS(15,1|16|2048,delay,0,0);
        if (event<0) quit(1);
        if (event&16) return prompting?27:CTRL_KEY('q');
        if (event&2048) editorRefreshScreen();
        if (!(event&1)) continue;
        unsigned key=key_event();
        int scan=(key>>8)&255,c=key&255;
        if ((scan&127)==0x1d) {ctrl=!(scan&128);continue;}
        if (scan&128) continue;
        if (!prompting && scan==0x3c) {save_as=1;return CTRL_KEY('s');}
        if (scan==0x3b) {help(0);ctrl=0;editorRefreshScreen();continue;}
        if (ctrl) {
            switch (scan) {
            case 0x10: case 0x2c:return CTRL_KEY('q');
            case 0x1f:return CTRL_KEY('s');
            case 0x21:return CTRL_KEY('f');
            case 0x12:return CTRL_KEY('e');
            case 0x20:return CTRL_KEY('d');
            case 0x2e:return CTRL_KEY('c');
            case 0x2d:return CTRL_KEY('x');
            case 0x23:return CTRL_KEY('h');
            case 0x26:return CTRL_KEY('l');
            case 0x2f:c=CTRL_KEY('v');break;
            default:continue;
            }
        } else switch (scan) {
        case 1:return 27;
        case 14:return BACKSPACE;
        case 15:c='\t';break;
        case 28:c='\r';break;
        case 0x47:return HOME_KEY;
        case 0x4f:return END_KEY;
        case 0x53:return DEL_KEY;
        case 0x49:return PAGE_UP;
        case 0x51:return PAGE_DOWN;
        case 0x48:return ARROW_UP;
        case 0x50:return ARROW_DOWN;
        case 0x4b:return ARROW_LEFT;
        case 0x4d:return ARROW_RIGHT;
        default:if (!isprint(c)) continue;
        }
        if (prompting || room(c)) return c;
        editorSetStatusMessage("Limit reached: 256 KiB or 8192 lines.");
        editorRefreshScreen();
    }
}

void tte_main(const char *path) {
    if (!strcmp(path,"-h") || !strcmp(path,"--help")) {help(0);return;}
    if (!strcmp(path,"-v") || !strcmp(path,"--version")) {help(1);return;}
    initEditor();
    editorSetStatusMessage(" Ctrl-Q, ^Z to quit | Ctrl-S to save | (tte -h | --help for more info)");
    if (*path) open_document(path);
    for (;;) {
        editorRefreshScreen();
        editorProcessKeypress();
    }
}
