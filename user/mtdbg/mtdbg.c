// Offline MTDBG commands, GNU map input and MOVIEOS colors based on
// programs/develop/mtdbg/{mtdbg.asm,symbols.inc,gui.inc,cmd_hist.inc}.
typedef unsigned char Byte;
typedef unsigned long Word;
typedef struct { const char *name; Word value; } Symbol;
extern int evaluate(const char *, const Symbol *, Word *);
extern long native_call(long,long,long,long,long);
extern unsigned key_event(void);
extern void draw_text(int,int,unsigned,const char *), present(int,int);
extern unsigned pixels[] __attribute__((visibility("hidden")));

#ifndef IMAGE_ROWS
#define IMAGE_ROWS 12
#endif
enum { W=768,H=464,BG=0x1d272f,LINE=0x00b9a0,INK=0xffffff,
       VALUE=0xec9300,NAME=0x22b14c, COLS=92,
#ifdef KOLDBG
       LOG=320, // Retain a full 256-entry breakpoint listing plus context.
#else
       LOG=11,
#endif
       LIMIT=64*1024*1024, MAP_BYTES=64*1024*1024, REG_ROOM=64,
       GLOBAL_OFFSET=0x8000000, GLOBAL_LIMIT=256*1024*1024 };
typedef struct {
    Word pid;
    char name[32];
    unsigned threads, mode;
} Task;
_Static_assert(sizeof(Task)==48 && sizeof(Word)==8, "K64 process layout");
// Always leave room for a stopped child's registers and aliases.
static Symbol basic[4+REG_ROOM+1],*symbols;
static int map_end;
static char *map,path[4096],input[COLS+1];
static char messages[LOG][COLS+1],line[COLS+1];
static int len,caret,logged,pos,code;
static Word base,size,entry,offset,following,previous[64];
static int pages;
static Byte *image;
static Word rx_bytes,global_bytes,rw_offset;
static unsigned *addresses;

static void put(char c) {
    if (pos<COLS) line[pos++]=c;
    line[pos]=0;
}
static void append(const char *s) { while (*s && pos<COLS) put(*s++); }
static void begin(const char *s) { line[pos=0]=0; append(s); }
static void hex(Word n,int digits) {
    while (digits) put("0123456789ABCDEF"[(n>>(4*--digits))&15]);
}
static void number(Word n) {
    if (n>=10) number(n/10);
    put('0'+n%10);
}
static void copy(char *dst,const char *s,int max) {
    while (max-- && *s) *dst++=*s++;
    *dst=0;
}
static void log_line(const char *s) {
    copy(messages[logged++%LOG],s,COLS);
}
static int equal(const char *a,const char *b) {
    while (*a && *a==*b) { ++a; ++b; }
    return *a==*b;
}
static Word little(const Byte *p,int n) {
    Word value=0;
    while (n) value=(value<<8)|p[--n];
    return value;
}
static void release(void *ptr) {
    if (ptr) native_call(10,49,(long)ptr,0,0);
}

// Keep the old view alive until a complete replacement has been validated.
// One open descriptor covers sizing, reads and the EOF check.
static Byte *read_owned(const char *name,Word limit,Word *length) {
    long fd=native_call(4,(long)name,0,0,0);
    if (fd<0) return 0;
    long n=native_call(7,fd,0,2,0);
    Byte *data=0;
    if (n<=0 || (Word)n>limit || native_call(7,fd,0,0,0)) goto done;
    long storage=native_call(10,48,n+1,0,0);
    if (storage<=0) goto done;
    data=(Byte *)storage;
    long used=0;
    for (;;) {
        long got=native_call(5,fd,(long)(data+used),n+1-used,0);
        if (got<0 || got>n-used || (!got && used<n)) {
            release(data);
            data=0;
            break;
        }
        if (!got) {
            data[n]=0;
            *length=n;
            break;
        }
        used+=got;
    }
done:
    native_call(6,fd,0,0,0);
    return data;
}

static void builtins(void) {
    if (map) {
        release(map);
        release(symbols);
        map=0;
    }
    addresses=0;
    symbols=basic;
    map_end=4;
    symbols[0]=(Symbol){"base",base};
    symbols[1]=(Symbol){"entry",entry};
    symbols[2]=(Symbol){"size",size};
    symbols[3]=(Symbol){"$",base+offset};
    symbols[4].name=0;
}
// A compact KTCC executable initializes its writable area at startup.
// Unlike segmented images the compact header alone says nothing about
// globals. Only project data when the 224-byte KTCC startup is present.
// With imports or -stack the startup follows the outer image metadata.
static Word compact_data(const Byte *data,Word n,Word start) {
    if (start<40 || n-start<224-40) return 0;
    Word prefix=start-40;
    const Byte *stub=data+prefix;
    if (little(stub,8)!=0x313050504134364bUL || little(stub+8,4)!=24 ||
        little(stub+12,4)!=40 || little(stub+16,8)!=1 ||
        little(stub+40,8)!=0xfc8949f0e48348fcUL || // cld, and rsp,-16, mov r12,rdi
        little(stub+66,8)!=0x100600000UL || little(stub+80,2)!=0xa4f3) return 0;
    Word rx=prefix+little(stub+32,4),copy_bytes=little(stub+36,4);
    if (rx<prefix+224 || rx>n || n-rx!=copy_bytes || copy_bytes>0x1ef000) return 0;
    return rx;
}

static void auto_symbols(void);
static void load_image(const char *name) {
    if (!*name) { log_line("Provide a file path."); return; }
    Word n;
    Byte *data=read_owned(name,LIMIT,&n);
    if (!data) { log_line("Cannot read image (empty, missing or larger than 64 MiB)."); return; }
    Word start=0,address=0,rx=0,rw=0,delta=GLOBAL_OFFSET;
    if (n>=8 && little(data,8)==0x313050504134364bUL) { // K64APP01
        if (n<24) goto invalid;
        Word flags=little(data+16,8);
        Word header=(flags&4)?48:(flags&10)?40:24;
        start=little(data+12,4);
        if (flags>15 || little(data+8,4)!=header || start<header || start>=n) goto invalid;
        address=0x100400000UL;
        if (header>=40) {
            // Match app.inc's shared import and stack fields.
            if (!(flags&2) && (little(data+24,8) || little(data+32,4))) goto invalid;
            Word stack=little(data+36,4);
            if (flags&8) {
                if (!stack || (stack&4095) || stack>128*1024*1024) goto invalid;
            } else if (stack) goto invalid;
        }
        if (flags&4) {
            // Mirror app_image_segments before exposing either region.
            rx=little(data+40,4);
            rw=little(data+44,4);
            if ((rx&4095) || start>=rx || rx>n || n-rx>rw || rw>GLOBAL_LIMIT) goto invalid;
            address=0x400000000UL;
        } else if (n>2*1024*1024) goto invalid;
        else if ((rx=compact_data(data,n,start))) {
            delta=0x200000;
            rw=0x1ef000;  // KTCC RW_LIMIT, excluding the argument page and stack.
        }
    }
    release(image);
    image=data;
    rx_bytes=rx;
    global_bytes=rw;
    rw_offset=delta;
    pages=0;
    base=address; size=n; entry=address+start; offset=start; code=address!=0;
    if (path!=name) copy(path,name,sizeof path-1);
    builtins();
    begin("Loaded "); append(path); log_line(line);
    if (base) auto_symbols();
    return;
invalid:
    release(data);
    log_line("Invalid K64APP01 header or entry offset.");
}

// The file includes the immutable initializer at base+rx_bytes. Its
// writable alias starts at base+rw_offset, followed by zero-filled BSS.
// Reconstruct one row at a time without allocating the entire BSS.
static Word view_end(void) {
    return offset>=rw_offset ? rw_offset+global_bytes : size;
}
static const Byte *image_row(Word at) {
    static Byte row[16];
    if (at<size) return image+at;
    Word index=at-rw_offset;
    for (unsigned i=0;i<sizeof row;i++)
        row[i]=index+i<size-rx_bytes ? image[rx_bytes+index+i] : 0;
    return row;
}
static char *spaces(char *s) { while (*s==' ' || *s=='\t') ++s; return s; }
// Keep expression lookup in declaration order. MTDBG's symbols.inc also
// indexes by address for find_symbol and find_near_symbol. Use 32-bit
// indices within the map and retain full 64-bit addresses. For aliases,
// place the first symbol (KTCC's function name) at the rightmost position.
static int later(unsigned a,unsigned b) {
    Word x=symbols[a].value,y=symbols[b].value;
    return x>y || (x==y && a<b);
}
static void sift(unsigned root,unsigned end) {
    unsigned value=addresses[root];
    while (root*2+1<end) {
        unsigned next=root*2+1;
        if (next+1<end && later(addresses[next+1],addresses[next])) ++next;
        if (!later(addresses[next],value)) break;
        addresses[root]=addresses[next];
        root=next;
    }
    addresses[root]=value;
}
static void index_addresses(void) {
    unsigned count=map_end-4;
    for (unsigned i=0;i<count;i++) addresses[i]=i+4;
    for (unsigned i=count/2;i;i--) sift(i-1,count);
    while (count>1) {
        unsigned high=addresses[0];
        addresses[0]=addresses[--count];
        addresses[count]=high;
        sift(0,count);
    }
}
static const Symbol *near_symbol(Word address) {
    if (!addresses) return 0;
    unsigned lo=0,hi=map_end-4;
    while (lo<hi) {
        unsigned mid=lo+(hi-lo)/2;
        if (symbols[addresses[mid]].value<=address) lo=mid+1;
        else hi=mid;
    }
    if (!lo) return 0;
    const Symbol *s=&symbols[addresses[lo-1]];
    // Never carry an RX label across the hole before globals.
    if (s->value<base || (address-base>=rw_offset && s->value-base<rw_offset)) return 0;
    return s;
}
static void location(Word address,int columns) {
    begin("");
    const Symbol *s=near_symbol(address);
    if (!s) return;
    append(s->name);
    Word delta=address-s->value;
    if (delta) {
        append("+0x");
        int digits=1;
        for (Word t=delta;t>=16;t>>=4) ++digits;
        hex(delta,digits);
    }
    if (pos>columns) copy(line+columns-3,"...",3);
}
static void operand_address(Word address) {
    hex(address,16);
    const Symbol *s=near_symbol(address);
    if (s && s->value==address) {
        append(" <"); append(s->name); put('>');
        if (pos>43) { copy(line+39,"...>",4); pos=43; }
    }
}
static void read_map(const char *name,int optional) {
    Word n;
    char *text=(char *)read_owned(name,MAP_BYTES,&n);
    if (!text) { if (!optional) log_line("Cannot load map (limit 64 MiB)."); return; }
    // Count candidate rows before inserting terminators. An embedded NUL
    // would otherwise silently truncate a binary or damaged map.
    Word rows=0;
    for (char *p=text;p<text+n;) {
        char *s=spaces(p);
        if (s[0]=='0' && s[1]=='x') ++rows;
        while (*p && *p!='\n' && *p!='\r') ++p;
        if (p<text+n && !*p) { release(text); log_line("Invalid map file."); return; }
        ++p;
    }
    Word capacity=rows+4+REG_ROOM+1;
    long storage=native_call(10,48,capacity*sizeof(Symbol)+rows*sizeof(unsigned),0,0);
    if (storage<=0) { release(text); log_line("Insufficient memory for symbols."); return; }
    Symbol *next=(Symbol *)storage;
    int section=1,count=4;
    for (char *p=text; *p;) {
        char *s=spaces(p);
        while (*p && *p!='\n' && *p!='\r') p++;
        if (*p) *p++=0;
        if (*s=='.') {
            char *q=s;
            while (*q && *q!=' ' && *q!='\t') ++q;
            *q=0;
            section=equal(s,".text") || equal(s,".data") || equal(s,".bss");
        } else if (section && s[0]=='0' && s[1]=='x') {
            Word v=0;
            int digits=0;
            for (s+=2; *s; ++s) {
                int c=*s;
                if (c>='0' && c<='9') c-='0';
                else if ((c|32)>='a' && (c|32)<='f') c=(c|32)-'a'+10;
                else break;
                ++digits;
                v=(v<<4)|c;
            }
            if (!digits || digits>16 || (*s!=' ' && *s!='\t')) continue;
            s=spaces(s);
            char *q=s;
            while (*q && *q!=' ' && *q!='\t') ++q;
            *q=0;
            if (*s) next[count++]=(Symbol){s,v};
        }
    }
    if (count==4) {
        release(next);
        release(text);
        log_line("No symbols found.");
        return;
    }
    builtins();
    for (int i=0;i<4;i++) next[i]=basic[i];
    map=text;
    symbols=next;
    map_end=count;
    symbols[count].name=0;
    addresses=(unsigned *)(next+capacity);
    index_addresses();
    begin("Symbols loaded: "); number(count-4); log_line(line);
}
static void load_map(const char *name) { read_map(name,0); }

// The original MTDBG load command searches for the sibling .dbg file.
// Also accept KolDbg's .map fallback. Dots in directories do not count.
static void auto_symbols(void) {
    static char sidecar[sizeof path+4];
    int cut=0,dot=-1;
    for (;path[cut];++cut) {
        if (path[cut]=='/') dot=-1;
        if (path[cut]=='.') dot=cut;
    }
    if (dot>=0) cut=dot;
    copy(sidecar,path,cut);
    for (int i=0;i<2;i++) {
        copy(sidecar+cut,i?".map":".dbg",4);
        read_map(sidecar,1);
        if (map) break;
    }
}
static int expression(const char *arg,Word *n) {
    symbols[3].value=base+offset;
    int status=evaluate(arg,symbols,n);
    if (status) log_line(status==2 ? "Division by zero." : "Expression syntax error or unknown symbol.");
    return !status;
}
static void task_list(void) {
    Task tasks[11];
    long count=native_call(13,1,(long)tasks,sizeof tasks,0);
    if (count<0) { log_line("Process snapshot unavailable."); return; }
    for (long i=0;i<count && i<11;i++) {
        begin("PID "); hex(tasks[i].pid,16); append("   threads ");
        number(tasks[i].threads); append("   ");
        for (int j=0; j<32 && tasks[i].name[j]; j++) put(tasks[i].name[j]);
        log_line(line);
    }
}

#ifdef KOLDBG
// KolDbg owns execution control and delegates only image inspection here.
static int command(char *);
static int image_command(char *cmd) {
#else
static int command(char *cmd) {
#endif
    char *op=spaces(cmd), *arg=op;
    while (*arg && *arg!=' ' && *arg!='\t') {
        if (*arg>='A' && *arg<='Z') *arg+='a'-'A';
        ++arg;
    }
    if (*arg) *arg++=0;
    arg=spaces(arg);
    Word n;
    if (!*op) return 0;
    if (equal(op,"quit") || equal(op,"exit")) return 1;
    if (equal(op,"h") || equal(op,"help")) {
        log_line("load <file>    reload    load-symbols <.dbg or .map>    ps    quit");
        log_line("Native images automatically load .dbg or .map labels. The header shows name+offset.");
        log_line("d [address]    hex dump              u [address]    basic x86-64 listing");
        log_line("? <expression>    hex constants, symbols, base, entry, size, $, + - * / ( )");
        log_line("PgUp/PgDn   page      Up/Down   command history      Esc   clear / quit");
        log_line("Offline images only. Live registers, execution control and breakpoints unavailable.");
    } else if (equal(op,"?")) {
        if (expression(arg,&n)) {
            begin("= "); hex(n,16); append("h    "); number(n); log_line(line);
        }
    } else if (equal(op,"load")) load_image(arg);
    else if (equal(op,"reload")) load_image(path);
    else if (equal(op,"load-symbols")) load_map(arg);
    else if (equal(op,"ps")) task_list();
    else if (equal(op,"d") || equal(op,"u")) {
        if (!size) { log_line("No image loaded."); return 0; }
        if (*arg) {
            if (!expression(arg,&n)) return 0;
            if (n>=base && (n-base<size || n-base-rw_offset<global_bytes)) offset=n-base;
            else if (n<size) offset=n;
            else { log_line("Address outside image."); return 0; }
        }
        pages=0;
        code=*op=='u';
    } else log_line("Unsupported command. Type help for the available offline commands.");
    return 0;
}

// Only claim an instruction when all required bytes and operand forms
// are present. Unknown or truncated forms remain explicit data bytes.
static void reg_name(unsigned r,int wide) {
    static const char names[]="axcxdxbxspbpsidi";
    if (r<8) { put(wide?'r':'e'); put(names[r*2]); put(names[r*2+1]); }
    else { put('r'); number(r); if (!wide) put('d'); }
}
static int instruction(const Byte *p, Word left, Word address) {
    unsigned rex=0,i=0;
    if (left>=2 && (p[0]&0xf0)==0x40) rex=p[i++];
    unsigned op=p[i++],wide=rex&8;
    unsigned reg=(op&7)+((rex&1)<<3);
    if (!rex && op==0x0f && i<left && p[i]==5) { append("syscall"); return 2; }
    if (!rex && op==0xc3) { append("ret"); return 1; }
    if (!rex && op==0x90) { append("nop"); return 1; }
    if (!rex && op==0xfc) { append("cld"); return 1; }
    if (!rex && op==0xc9) { append("leave"); return 1; }
    if (op>=0x50 && op<=0x5f) {
        append(op<0x58 ? "push " : "pop "); reg_name(reg,1); return i;
    }
    if (op>=0xb8 && op<=0xbf) {
        int width=wide?8:4;
        if (i+width<=left) {
            append("mov "); reg_name(reg,wide); append(", ");
            hex(little(p+i,width),2*width);
            return i+width;
        }
    }
    if ((op==0xe8 || op==0xe9) && i+4<=left) {
        append(op==0xe8 ? "call " : "jmp ");
        operand_address(address+i+4+(int)little(p+i,4)); return i+4;
    }
    if ((op==0xeb || (op&0xf0)==0x70) && i<left) {
        static const char *const branch[]={"jo","jno","jb","jae","je","jne","jbe","ja",
            "js","jns","jp","jnp","jl","jge","jle","jg"};
        append(op==0xeb ? "jmp" : branch[op&15]); put(' ');
        operand_address(address+i+1+(signed char)p[i]); return i+1;
    }
    if (i<left && (op==0x89 || op==0x8b || op==0x31 || op==0x33 || op==0x85 ||
                   op==0x01 || op==0x29 || op==0x39 || op==0x8d)) {
        unsigned modrm=p[i++], src=((modrm>>3)&7)+((rex&4)<<1), dst=(modrm&7)+((rex&1)<<3);
        if ((modrm&0xc7)==5 && (op==0x8d || op==0x8b) && i+4<=left) {
            append(op==0x8d ? "lea " : "mov "); reg_name(src,wide); append(", [");
            operand_address(address+i+4+(int)little(p+i,4)); put(']'); return i+4;
        }
        if (modrm>=0xc0 && op!=0x8d) {
            append(op==0x85 ? "test " : op==0x01 ? "add " : op==0x29 ? "sub " :
                   op==0x39 ? "cmp " : op>=0x89 ? "mov " : "xor ");
            int reverse=op==0x8b || op==0x33;
            reg_name(reverse?src:dst,wide); append(", "); reg_name(reverse?dst:src,wide);
            return i;
        }
    }
    if (op==0x83 && i+2<=left && p[i]>=0xc0) {
        static const char *const alu[]={"add ","or ","adc ","sbb ","and ","sub ","xor ","cmp "};
        append(alu[(p[i]>>3)&7]); reg_name((p[i]&7)+((rex&1)<<3),wide); append(", ");
        int immediate=(signed char)p[i+1];
        if (immediate<0) { put('-'); immediate=-immediate; }
        hex(immediate,2); return i+2;
    }
    append("db "); hex(*p,2); return 1;
}
#ifndef KOLDBG
static void render(void) {
    for (int i=0;i<W*H;i++) pixels[i]=BG;
    for (int x=4;x<W-4;x++) pixels[28*W+x]=pixels[244*W+x]=pixels[430*W+x]=LINE;
    begin(code ? "CODE   " : "DATA   "); append("BASE "); hex(base,16);
    append("    ENTRY "); hex(entry,16); append("    SIZE "); hex(size,8);
    draw_text(8,6,VALUE,line);
    location(base+offset,22);
    draw_text(584,6,NAME,line);
    following=offset;
    if (!size) draw_text(8,36,NAME,"Use load <path> to inspect a native K64APP01 or raw file.");
    for (int row=0; row<IMAGE_ROWS && following<view_end(); row++) {
        Word left=view_end()-following;
        const Byte *p=image_row(following);
        int y=36+row*17;
        begin(""); hex(base+following,16);
        draw_text(8,y,row?LINE:VALUE,line);
        begin("");
        if (code) {
            int count=instruction(p,left,base+following);
            draw_text(412,y,INK,line);
            begin("");
            for (int i=0;i<count;i++) { hex(p[i],2); put(' '); }
            draw_text(150,y,VALUE,line);
            following+=count;
        } else {
            int count=left>16 ? 16 : (int)left;
            for (int i=0;i<count;i++) { hex(p[i],2); put(' '); }
            draw_text(150,y,VALUE,line);
            begin("");
            for (int i=0;i<count;i++) put(p[i]>=32 && p[i]<=126 ? p[i] : '.');
            draw_text(548,y,INK,line);
            following+=count;
        }
    }
    int first=logged>LOG ? logged-LOG : 0;
    for (int i=first;i<logged;i++) draw_text(8,250+(i-first)*16,INK,messages[i%LOG]);
    draw_text(8,438,NAME,">");
    draw_text(24,438,INK,input);
    for (int x=0;x<8;x++) pixels[455*W+24+8*caret+x]=VALUE;
    present(W,H);
}
#endif
// Port of cmd_hist.inc / cmdhist.inc. Private 4 KiB blocks keep links
// stable as the list grows and are released with the debugger process.
typedef struct HistoryEntry {
    struct HistoryEntry *older,*newer;
    char text[COLS+1];
} HistoryEntry;
enum { HISTORY_PER_PAGE=4096/sizeof(HistoryEntry) };
static HistoryEntry *history_page,*latest,*browsing;
static unsigned history_used;
static char draft[COLS+1];
static int draft_caret;

static void remember_command(void) {
    if (!history_page || history_used==HISTORY_PER_PAGE) {
        long address=native_call(10,48,4096,0,0); // PROCESS_BLOCK_ALLOC
        if (address<=0) { log_line("Cannot extend command history."); return; }
        history_page=(HistoryEntry *)address;
        history_used=0;
    }
    HistoryEntry *item=&history_page[history_used++];
    item->older=latest;
    item->newer=0;
    if (latest) latest->newer=item;
    copy(item->text,input,COLS);
    latest=item;
}

static void recall_command(int older) {
    if (!browsing) {
        if (!older || !latest) return;
        copy(draft,input,COLS);
        draft_caret=caret;
        browsing=latest;
    } else if (older) {
        if (!browsing->older) return;
        browsing=browsing->older;
    } else browsing=browsing->newer;
    copy(input,browsing ? browsing->text : draft,COLS);
    for (len=0;input[len];++len) {}
    caret=browsing ? len : draft_caret;
}

static int key(unsigned event) {
    int sc=(event>>8)&255, ch=event&255;
    if (sc&128) return 0;
    if (sc==1) {
        if (!len && !browsing) return 1;
        browsing=0;
        input[len=caret=0]=0;
    } else if (sc==0x1c) {
        if (!len) return 0;
        browsing=0;
        remember_command();
        begin("> "); append(input); log_line(line);
        if (command(input)) return 1;
        input[len=caret=0]=0;
    } else if (sc==0x48 || sc==0x50) {
        recall_command(sc==0x48);
    } else if (sc==0x51 && following<view_end()) {
        if (pages==64) {
            for (int i=1;i<64;i++) previous[i-1]=previous[i];
            --pages;
        }
        previous[pages++]=offset;
        offset=following;
    } else if (sc==0x49) {
        // Preserve instruction boundaries when reversing a previous page.
        if (pages) offset=previous[--pages];
        else if (offset>=rw_offset)
            offset=offset-rw_offset>IMAGE_ROWS*16 ? offset-IMAGE_ROWS*16 : rw_offset;
        else if (!code) offset=offset>IMAGE_ROWS*16 ? offset-IMAGE_ROWS*16 : 0;
        else offset=offset>entry-base ? entry-base : 0;
    } else if (sc==0x4b && caret) caret--;
    else if (sc==0x4d && caret<len) caret++;
    else if (sc==0x47) caret=0;
    else if (sc==0x4f) caret=len;
    else if ((sc==14 && caret) || (sc==0x53 && caret<len)) {
        if (sc==14) caret--;
        for (int i=caret;i<len;i++) input[i]=input[i+1];
        len--;
    } else if (ch>=32 && ch<=126 && len<COLS) {
        for (int i=len;i>=caret;i--) input[i+1]=input[i];
        input[caret++]=ch; len++;
    }
    return 0;
}

#ifndef KOLDBG
void mtdbg_main(const char *name) {
    builtins();
    log_line("MTDBG     Native image inspection     Type help for commands or quit to close.");
    log_line("Hexadecimal expressions: ? (10 + 2) * 4      Live debugging unavailable.");
    if (name && *name) load_image(name);
    for (;;) {
        render();
        if (native_call(15,1,-1,0,0)<0 || key(key_event())) return;
    }
}
#endif
