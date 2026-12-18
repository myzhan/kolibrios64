// Native version of Diamond's programs/develop/koldbg. The child is
// owned by this debugger. Only stopped children provide register and
// memory snapshots. A separate IMAGE label identifies the file fallback.
#define KOLDBG
#define IMAGE_ROWS 7
#include "mtdbg.c"
#include "original.h"

enum { WAIT=5, SPAWN_SUSPENDED=61, CHILD_CONTROL=62, CHILD_CONTEXT=71, CHILD_READ=72,
       CHILD_STEP=79, CHILD_STATUS=80, CHILD_RUN_TO=82,
       DETACH=3, SUSPEND=4, RESUME=5, TERMINATE=8, BUSY=-12,
       NONE=0, STOPPED=1, RUNNING, CLOSING, STEPPING,
       CYAN=0x00ffff, YELLOW=0xffff00, GREEN=0x00ff00, SILVER=0xc0c0c0 };
static const char *const names[]={
    "rip","rsp","rflags","rax","rbx","rcx","rdx","rsi","rdi",
    "rbp","r8","r9","r10","r11","r12","r13","r14","r15"
};
extern long set_register(Word,Word,Word);
static const struct { const char *name; Byte index,bits,shift; } aliases[]={
    {"al",3,8,0},{"bl",4,8,0},{"cl",5,8,0},{"dl",6,8,0},
    {"ah",3,8,8},{"bh",4,8,8},{"ch",5,8,8},{"dh",6,8,8},
    {"ax",3,16,0},{"bx",4,16,0},{"cx",5,16,0},{"dx",6,16,0},
    {"si",7,16,0},{"di",8,16,0},{"bp",9,16,0},{"sp",1,16,0},
    {"eax",3,32,0},{"ebx",4,32,0},{"ecx",5,32,0},{"edx",6,32,0},
    {"esi",7,32,0},{"edi",8,32,0},{"ebp",9,32,0},{"esp",1,32,0},
    {"eip",0,32,0}
};
#define ALIASES (sizeof aliases/sizeof *aliases)
static Word child, regs[18], last[18];
static int state, valid, changed, restarting, map_end;
static char executable[4096], args[4096], sidecar[4101];

static Byte memory[128];
static Word live_bytes;

// Keep last good view on invalid addresses and never show stale bytes
// past a short read. The register $ in the shared expression parser is
// always base+offset, including when an address points outside the image.
static int read_live(Word address,int listing) {
    Byte data[sizeof memory];
    long n=native_call(10,CHILD_READ,child,address,(long)data);
    if (n<=0 || (Word)n>sizeof memory) {
        log_line("Cannot read process memory at this address.");
        return 0;
    }
    for (long i=0;i<n;i++) memory[i]=data[i];
    live_bytes=n;
    offset=address-base;
    code=listing;
    return 1;
}

static void inspect(char *arg,int listing) {
    if (state!=STOPPED) { log_line(aRunningErr); return; }
    Word address=base+offset;
    if (!*arg && live_bytes && listing==code) address=base+following;
    if (*arg && !expression(arg,&address)) return;
    if (read_live(address,listing)) pages=0;
}

static int live_page(unsigned event) {
    int sc=(event>>8)&255;
    if (!live_bytes || (sc!=0x49 && sc!=0x51)) return 0;
    Word here=base+offset;
    if (sc==0x51) {
        if (read_live(base+following,code)) {
            if (pages==64) {
                for (int i=1;i<64;i++) previous[i-1]=previous[i];
                --pages;
            }
            previous[pages++]=here;
        }
    } else if (pages) {
        if (read_live(previous[pages-1],code)) --pages;
    } else if (!code && here>=IMAGE_ROWS*16) {
        read_live(here-IMAGE_ROWS*16,0);
    }
    return 1;
}

static void forget_regs(void) {
    if (live_bytes) {
        live_bytes=0;
        pages=0;
        offset=entry-base;
        code=1;
    }
    if (valid) symbols[map_end].name=0;
    valid=0;
}

static void snapshot(void) {
    forget_regs();
    if (native_call(10,CHILD_CONTEXT,child,0,(long)regs)<0) {
        log_line("Register snapshot unavailable.");
        return;
    }
    valid=1;
    map_end=4;
    while (symbols[map_end].name) ++map_end;
    int end=map_end;
    for (int i=0;i<18 && end<SYMBOLS;i++) symbols[end++]=(Symbol){names[i],regs[i]};
    for (unsigned i=0;i<ALIASES && end<SYMBOLS;i++) {
        Word mask=(1ul<<aliases[i].bits)-1;
        Word v=regs[aliases[i].index]>>aliases[i].shift;
        symbols[end++]=(Symbol){aliases[i].name,v&mask};
    }
    symbols[end].name=0;
    if (read_live(regs[0],1)) pages=0;
}

// KolDbg tries <basename>.dbg and then .map without reporting a missing
// optional sidecar. Preserve explicit errors for load-symbols.
static void auto_symbols(void) {
    int cut=0,dot=-1;
    for (;executable[cut];++cut) {
        if (executable[cut]=='/') dot=-1;
        if (executable[cut]=='.') dot=cut;
    }
    if (dot>=0) cut=dot;
    copy(sidecar,executable,cut);
    for (int i=0;i<2;i++) {
        copy(sidecar+cut,i?".map":".dbg",4);
        long fd=native_call(4,(long)sidecar,0,0,0);
        if (fd<0) continue;
        native_call(6,fd,0,0,0);
        load_map(sidecar);
        if (symbols[4].name) return;
    }
}

static void launch(void) {
    if (!*executable) { log_line("load <path> [arguments]"); return; }
    long pid=native_call(10,SPAWN_SUSPENDED,(long)executable,(long)args,0);
    if (pid<=0) { log_line("Cannot load program. Check path and native executable header."); return; }
    child=pid;
    state=STOPPED;
    changed=0;
    base=entry=size=offset=pages=0;
    builtins();
    load_image(executable);
    auto_symbols();
    snapshot();
    // OnLoad returns focus to the debugger before accepting commands.
    native_call(13,99,4,0,0);
    const char *msg=LoadSuccMsg;
    begin("");
    while (*msg && *msg!='%') put(*msg++);
    hex(child,16);
    if (*msg) append(msg+3);
    log_line(line);
}

static void load_program(const char *s) {
    if (child) { log_line(aAlreadyLoaded); return; }
    while (*s==' ') ++s;
    int quote=*s=='"';
    if (quote) ++s;
    int n=0;
    while (s[n] && (quote?s[n]!='"':s[n]!=' ')) ++n;
    if (!n || (quote && !s[n]) || n>=(int)sizeof executable) {
        log_line("load <path> [arguments]"); return;
    }
    copy(executable,s,n);
    s+=n+quote;
    while (*s==' ') ++s;
    copy(args,s,sizeof args-1);
    launch();
}

static void save_regs(void) {
    if (valid) {
        for (int i=0;i<18;i++) last[i]=regs[i];
        changed=1;
    }
    forget_regs();
}

// OnProceed in programs/develop/koldbg, with x86-64 REX and SIB bases.
// Unrecognised or incomplete instructions fall back to a single step.
static unsigned proceed_length(const Byte *p,unsigned n) {
    unsigned i=0;
    if (n>15) n=15;
    while (i<n) {
        unsigned b=p[i];
        if (!((b>=0x40 && b<=0x4f) || (b>=0x64 && b<=0x67) ||
              b==0xf2 || b==0xf3 || b==0x26 || b==0x2e || b==0x36 || b==0x3e)) break;
        ++i;
    }
    if (i==n) return 0;
    unsigned op=p[i++];
    if (op==0xe8) i+=4;
    else if (op>=0xe0 && op<=0xe2) ++i;
    else if ((op>=0xa4 && op<=0xa7) || (op>=0xaa && op<=0xaf)) return i;
    else if (op==0xff && i<n && (p[i]&0x38)==0x10) {
        unsigned mod=p[i]>>6,base=p[i++]&7;
        if (mod!=3 && base==4) {
            if (i==n) return 0;
            base=p[i++]&7;
        }
        if (mod==1) ++i;
        if (mod==2 || (!mod && base==5)) i+=4;
    } else return 0;
    return i<=n ? i : 0;
}

static Word proceed_left;
static void trace(int op,Word value) {
    if (native_call(10,op,child,0,value)<0) {
        proceed_left=0;
        log_line("Cannot trace main thread at this address.");
        return;
    }
    save_regs();
    state=STEPPING;
}

static void proceed(void) {
    --proceed_left;
    unsigned length=live_bytes && base+offset==regs[0] ? proceed_length(memory,live_bytes) : 0;
    trace(length?CHILD_RUN_TO:CHILD_STEP,length?regs[0]+length:1);
}

static void step(const char *arg,int op) {
    Word count=1;
    if (!child) { log_line(NeedDebuggee); return; }
    if (state!=STOPPED) { log_line(aRunningErr); return; }
    if (*arg && !expression(arg,&count)) return;
    if (op==CHILD_RUN_TO) { trace(op,count); return; }
    if (!count || count>0xffffffffull) { log_line("Invalid step count."); return; }
    if (op==CHILD_STEP) { trace(op,count); return; }
    snapshot();
    if (!valid) return;
    proceed_left=count;
    proceed();
}

static void control(int op,int reload) {
    if (!child) { log_line(NeedDebuggee); return; }
    if (state==CLOSING) { log_line("Waiting for termination."); return; }
    if (op==RESUME && state==RUNNING) { log_line(aRunningErr); return; }
    if (native_call(10,CHILD_CONTROL,child,op,0)<0) {
        log_line("Child control unavailable."); return;
    }
    proceed_left=0;
    if (op==SUSPEND) {
        state=STOPPED;
        snapshot();
        log_line(aSuspended);
        return;
    }
    save_regs();
    if (op==DETACH) {
        child=0;
        state=NONE;
        log_line("Program detached.");
    } else if (op==TERMINATE) {
        restarting=reload;
        state=CLOSING;
    } else {
        state=RUNNING;
        log_line("Running.");
    }
}

static int poll_exit(void) {
    if (state==STEPPING && native_call(10,CHILD_STATUS,child,0,0)==STOPPED) {
        state=STOPPED;
        snapshot();
        if (valid && proceed_left) proceed();
        else {
            proceed_left=0;
            log_line("Step complete.");
        }
        return 1;
    }
    if (!child || native_call(10,WAIT,child,0,0)==BUSY) return 0;
    child=0;
    state=NONE;
    forget_regs();
    proceed_left=0;
    log_line(TerminatedMsg);
    if (restarting) { restarting=0; launch(); }
    return 1;
}

static void register_command(char *name) {
    if (state!=STOPPED) { log_line(child?aRunningErr:NeedDebuggee); return; }
    snapshot();
    if (!valid || !*name) return;
    char *p=name;
    while (*p && *p!=' ' && *p!='\t' && *p!='=') {
        if (*p>='A' && *p<='Z') *p+='a'-'A';
        ++p;
    }
    char *rhs=spaces(p);
    int assign=*rhs=='=';
    if (assign) rhs=spaces(rhs+1);
    *p=0;
    int index=0;
    unsigned bits=64,shift=0;
    while (index<18 && !equal(names[index],name)) ++index;
    for (unsigned i=0;i<ALIASES && index==18;i++) if (equal(aliases[i].name,name)) {
        index=aliases[i].index;
        bits=aliases[i].bits;
        shift=aliases[i].shift;
    }
    if (index==18 || (assign && !*rhs)) { log_line("Use r <register> [= expression]."); return; }
    Word mask=~0ul>>(64-bits);
    if (*rhs) {
        Word v;
        if (!expression(rhs,&v)) return;
        v=(v&mask)<<shift;
        if (bits<32) v|=regs[index]&~(mask<<shift);
        long rc=set_register(child,index,v);
        if (rc<0) {
            log_line(rc==BUSY ? "Thread is in a system call." : "Register update rejected.");
            return;
        }
        save_regs();
        snapshot();
        if (!valid) return;
    }
    begin(name); append(" = "); hex((regs[index]>>shift)&mask,bits/4); log_line(line);
}

static int command(char *cmd) {
    char *op=spaces(cmd), *end=op;
    while (*end && *end!=' ' && *end!='\t') {
        if (*end>='A' && *end<='Z') *end+='a'-'A';
        ++end;
    }
    char sep=*end;
    *end=0;
    char *arg=spaces(end+(sep!=0));
    if (!*op) return 0;
    if (equal(op,aHelp) || equal(op,aHlp)) {
        log_line("load <path> [args]   doload   reload   g   stop   terminate   detach   quit");
        log_line("r [register]   ? <hex expression>   load-symbols <file>   ps");
        log_line("d [address] / u [address]   paused memory / code    PgUp/PgDn   page");
        log_line("p [count] / F8   step over    g <address>   run to    j <address>   view");
        log_line("s [hex count] / F7   step main thread    r <register>=<expression>");
    } else if (equal(op,aLoad)) load_program(arg);
    else if (equal(op,aDoLoad)) load_program("/PROGRAMS/SCANCODE.BIN");
    else if (equal(op,aReload)) {
        if (child) control(TERMINATE,1); else launch();
    } else if (equal(op,aDetach)) control(DETACH,0);
    else if (equal(op,aSuspend)) control(SUSPEND,0);
    else if (equal(op,aTerminate)) control(TERMINATE,0);
    else if (equal(op,aStep)) step(arg,CHILD_STEP);
    else if (equal(op,aProceed)) step(arg,0);
    else if (equal(op,aJump) && child) inspect(arg,code);
    else if (equal(op,aResume)) {
        if (*arg) step(arg,CHILD_RUN_TO); else control(RESUME,0);
    } else if (equal(op,aLoadSymbols)) {
        forget_regs();
        load_map(arg);
        if (state==STOPPED) snapshot();
    } else if (equal(op,aReg)) {
        register_command(arg);
    } else if (equal(op,aQuit) || equal(op,aExit)) return 1;
    else if (child && (equal(op,aDump) || equal(op,"u"))) inspect(arg,*op=='u');
    else if (equal(op,aCalc) || equal(op,aDump) || equal(op,"u") || equal(op,"ps")) {
        *end=sep;
        return image_command(op);
    } else log_line("Unsupported command. Type help.");
    return 0;
}

static void render(void) {
    for (int i=0;i<W*H;i++) pixels[i]=BG;
    for (int x=4;x<W-4;x++)
        pixels[24*W+x]=pixels[130*W+x]=pixels[277*W+x]=pixels[430*W+x]=CYAN;
    const char *status=state==STOPPED ? aSuspended : state==RUNNING ? "Running" :
                       state==STEPPING ? "Stepping" : state==CLOSING ? "Terminating" : "No program loaded";
    draw_text(8,4,YELLOW,status);
    if (child) {
        begin("PID "); hex(child,16); append("  "); append(executable);
        draw_text(192,4,SILVER,line);
    }
    for (int i=0;i<18;i++) {
        int x=8+256*(i/6), y=29+16*(i%6);
        draw_text(x,y,CYAN,names[i]);
        begin("");
        if (valid) hex(regs[i],16); else append("----------------");
        draw_text(x+64,y,valid && changed && regs[i]!=last[i] ? YELLOW : SILVER,line);
    }
    draw_text(8,135,GREEN,live_bytes ? (code?"LIVE    DISASSEMBLY":"LIVE    DATA") :
                                      (code?"IMAGE   DISASSEMBLY":"IMAGE   DATA"));
    if (size) {
        begin("Entry "); hex(entry,16); append("   Size "); hex(size,8);
        draw_text(208,135,SILVER,line);
    }
    following=offset;
    Word left=live_bytes ? live_bytes : size-offset;
    for (int row=0;row<IMAGE_ROWS && left;++row) {
        const Byte *p=live_bytes ? memory+(following-offset) : image+following;
        int y=157+16*row;
        begin(""); hex(base+following,16);
        draw_text(8,y,valid && regs[0]==base+following?YELLOW:CYAN,line);
        begin("");
        int count=left>16 ? 16 : (int)left;
        if (code) {
            count=instruction(p,left,base+following);
            draw_text(408,y,INK,line);
        } else {
            for (int i=0;i<count;++i) put(p[i]>=32 && p[i]<=126 ? p[i] : '.');
            draw_text(544,y,INK,line);
        }
        begin("");
        for (int i=0;i<count;++i) { hex(p[i],2); put(' '); }
        draw_text(152,y,SILVER,line);
        following+=count;
        left-=count;
    }
    int first=logged>9 ? logged-9 : 0;
    for (int i=first;i<logged;i++) draw_text(8,282+(i-first)*16,INK,messages[i%LOG]);
    draw_text(8,438,GREEN,">");
    draw_text(24,438,INK,input);
    for (int x=0;x<8;x++) pixels[455*W+24+8*caret+x]=YELLOW;
    present(W,H);
}

void koldbg_main(const char *name) {
    builtins();
    log_line("SunSys Debugger ver 0.01+    KolDbg    x86-64");
    log_line("Type help for commands. Use load <path> [arguments] to start suspended.");
    if (name && *name) load_program(name);
    int dirty=1;
    for (;;) {
        if (dirty) render();
        long event=native_call(15,1|2048,state==STEPPING?1:child?20:-1,0,0);
        if (event<0) return;
        dirty=poll_exit() || (event&2048);
        if (event&1) {
            unsigned input_event=key_event();
            if (((input_event>>8)&255)==0x41) step("",CHILD_STEP);
            else if (((input_event>>8)&255)==0x42) step("",0);
            else if (!live_page(input_event) && key(input_event)) return;
            dirty=1;
        }
    }
}
