// SPDX-License-Identifier: GPL-2.0-only
// Native client based on programs/network/synergyc/synergyc.asm
// by hidnplayr, Copyright (C) KolibriOS team 2010-2013.
// Original Synergy 1.x wire format. The active session is opt-in and
// never starts from an INI file, command line, reconnect or remote frame.
#include <stdint.h>
#include <stddef.h>
extern long native_call(long,long,long,long,long);
extern long input_session(long,long,long);
extern long resolve_start(const char *), resolve_poll(void);
extern long load_bounded(const char *,void *,unsigned long);
extern unsigned key_event(void);
extern int click_event(void);
extern uint64_t clock_ticks(void);
extern void present_canvas(void),draw_text(int,int,unsigned,const char *);
extern uint32_t frame[] __attribute__((visibility("hidden")));
extern void *memcpy(void *,const void *,size_t);
#define OS(op,a,b) native_call(13,(op),(long)(a),(long)(b),0)
enum { SCREEN=9,POINTER=11,DNS_CLOSE=24,CONNECT=45,SEND=46,RECV=47,CLOSE=48,STATE=51,AGAIN=-12 };
enum { END,BEGIN,MOVE,BUTTONS,KEY,WHEEL,QUERY,RESET };
enum { IDLE,RESOLVING,CONNECTING,GREETING,READY };
enum { HOST,PORT,NAME,FIELD_COUNT,MAX_FIELD=55 };
enum { WIDTH=608,HEIGHT=300,BG=0x182532,PANEL=0x263b4c,INK=0xe9edf2,ACCENT=0xade8f4 };
static char fields[FIELD_COUNT][MAX_FIELD+1],ini[4097];
static unsigned selected,caret,port,dirty,phase,inside,buttons,geometry;
static uint64_t deadline;
static int wheel_x,wheel_y;
static const char *status;
enum { RING_ALLOC=45, RING_FREE=46, RX_CAP=16384 };
static uint8_t *rx,tx[4096];
static unsigned head,used,queued,skip;

static unsigned length(const char *s) {
    unsigned n=0;
    while (s[n]) ++n;
    return n;
}
static int same(const char *s,const char *t) {
    while (*s && *s==*t) {++s; ++t;}
    return *s==*t;
}
static char *trim(char *s) {
    while (*s==' ' || *s=='\t') ++s;
    char *end=s+length(s);
    while (end>s && (end[-1]==' ' || end[-1]=='\t')) *--end=0;
    return s;
}
static int valid(unsigned field,unsigned c) {
    if (field==PORT) return c>='0' && c<='9';
    if (field==NAME) return c>=32 && c<127;
    return (c>='A' && c<='Z') || (c>='a' && c<='z') ||
           (c>='0' && c<='9') || c=='.' || c=='-';
}
static void set_field(unsigned field,const char *s) {
    unsigned n=length(s);
    if (n>(field==PORT?5:MAX_FIELD)) {fields[field][0]=0; return;}
    for (unsigned i=0;i<n;i++)
        if (!valid(field,(unsigned char)s[i])) {fields[field][0]=0; return;}
    memcpy(fields[field],s,n+1);
}
static void configure(char *p) {
    set_field(HOST,"");
    set_field(PORT,"24800");
    set_field(NAME,"kolibrios");
    int section=0;
    while (*p) {
        char *s=p;
        while (*p && *p!='\r' && *p!='\n') ++p;
        if (*p) *p++=0;
        s=trim(s);
        if (*s=='[') {
            section=same(s,"[remote]") ? 1 : same(s,"[local]") ? 2 : 0;
            continue;
        }
        if (!*s || *s==';' || *s=='#') continue;
        char *v=s;
        while (*v && *v!='=') ++v;
        if (!*v) continue;
        *v++=0;
        s=trim(s); v=trim(v);
        if (section==1 && same(s,"ip")) set_field(HOST,v);
        if (section==1 && same(s,"port")) set_field(PORT,v);
        if (section==2 && same(s,"name")) set_field(NAME,v);
    }
    selected=HOST; caret=length(fields[HOST]);
}
static void message(const char *s) {status=s; dirty=1;}
static void clear_input(void) {
    buttons=inside=0;
    wheel_x=wheel_y=0;
}
static void disconnect(const char *reason) {
    if (phase!=IDLE) input_session(END,0,0);
    if (phase==RESOLVING) OS(DNS_CLOSE,0,0);
    if (phase>=CONNECTING) OS(CLOSE,0,0);
    if (rx) {native_call(10,RING_FREE,(long)rx,0,0); rx=NULL;}
    phase=IDLE; head=used=queued=skip=geometry=0;
    clear_input();
    message(reason);
}
static void dial(long address) {
    if (address<0) {disconnect("Cannot resolve server."); return;}
    if (!address) return;
    OS(DNS_CLOSE,0,0);
    if (OS(CONNECT,address,port)<0) {disconnect("Cannot open TCP connection."); return;}
    phase=CONNECTING;
    message("Connecting...");
}
static void connect_clicked(uint64_t now) {
    port=0;
    for (const char *p=fields[PORT]; *p; ++p) port=port*10+*p-'0';
    if (!fields[HOST][0] || !fields[NAME][0] || !port || port>65535) {
        message("Enter a server, a port (1-65535) and a screen name.");
        return;
    }
    if (input_session(BEGIN,0,0)<0) {
        message("Input session unavailable. Focus this window and click again.");
        return;
    }
    long base=native_call(10,RING_ALLOC,RX_CAP,0,0);
    if (base<=0) {
        input_session(END,0,0);
        message("Cannot allocate TCP receive buffer.");
        return;
    }
    rx=(uint8_t *)base;
    phase=RESOLVING; deadline=now+1500;
    message("Resolving server...");
    dial(resolve_start(fields[HOST]));
}

static unsigned be16(const uint8_t *p) {return (unsigned)p[0]*256+p[1];}
static uint32_t be32(const uint8_t *p) {return (be16(p)<<16)|be16(p+2);}
static void put16(uint8_t *p,unsigned n) {p[0]=n>>8; p[1]=n;}
static void put32(uint8_t *p,unsigned n) {put16(p,n>>16);put16(p+2,n);}
static int tag(const uint8_t *p,const char *name) {
    return p[0]==name[0] && p[1]==name[1] && p[2]==name[2] && p[3]==name[3];
}
// dispatch() reserves enough room for a complete response, including the
// 4-byte big-endian length prefix and the longest allowed local screen name.
static uint8_t *reply(const char *type,unsigned n) {
    uint8_t *p=tx+queued;
    put32(p,n);
    memcpy(p+4,type,4);
    queued+=n+4;
    return p+4;
}
static void screen_info(unsigned size) {
    unsigned pointer=(unsigned)OS(POINTER,0,0);
    geometry=size;
    uint8_t *out=reply("DINF",18);
    put32(out+4,0);
    put16(out+8,size);
    put16(out+10,size>>16);
    put16(out+12,0);
    put16(out+14,pointer);
    put16(out+16,pointer>>16);
}
static int position(const uint8_t *p) {
    return input_session(MOVE,be16(p),be16(p+2))==0;
}
static int wheel(int *remainder,int change) {
    int total=*remainder+change;
    *remainder=total%120;
    int steps=total/120;
    return steps>127 ? 127 : steps< -127 ? -127 : steps;
}
static int dispatch(const uint8_t *p,unsigned n) {
    if (phase==GREETING) {
        if (n!=11 || !tag(p,"Syne") || p[4]!='r' || p[5]!='g' || p[6]!='y' ||
            be16(p+7)!=1 || !be16(p+9)) return 0;
        unsigned bytes=length(fields[NAME]);
        uint8_t *out=reply("Syne",15+bytes);
        memcpy(out,p,11);
        put32(out+11,bytes);
        memcpy(out+15,fields[NAME],bytes);
        phase=READY;
        message("Connected. Waiting for screen entry.");
        return 1;
    }
    if (tag(p,"QINF")) {
        if (n!=4) return 0;
        screen_info((unsigned)OS(SCREEN,0,0));
    } else if (tag(p,"CALV")) {
        if (n!=4) return 0;
        reply("CALV",4);
        reply("CNOP",4);
    } else if (tag(p,"CINN")) {
        if (n!=14 || input_session(RESET,0,0)<0) return 0;
        clear_input();
        if (!position(p+4)) return 0;
        inside=1;
        message("Sharing keyboard and pointer. Press physical Esc to stop.");
    } else if (tag(p,"COUT")) {
        if (n!=4 || input_session(RESET,0,0)<0) return 0;
        clear_input();
        message("Connected. Server left this screen.");
    } else if (tag(p,"CBYE") || tag(p,"EUNK") || tag(p,"EBSY") ||
               tag(p,"EICV") || tag(p,"EBAD")) {
        disconnect("Server ended or refused the session.");
        return 1;
    } else if (!inside) {
        return 1;
    } else if (tag(p,"DMMV")) {
        if (n!=8 || !position(p+4)) return 0;
        reply("CNOP",4);
    } else if (tag(p,"DMDN") || tag(p,"DMUP")) {
        static const uint8_t mousecodes[]={0,1,4,2,8,16};
        if (n!=5) return 0;
        if (p[4]>0 && p[4]<=5) {
            unsigned bit=mousecodes[p[4]];
            if (p[2]=='D') buttons|=bit; else buttons&=~bit;
            if (input_session(BUTTONS,buttons,0)<0) return 0;
        }
        reply("CNOP",4);
    } else if (tag(p,"DKDN") || tag(p,"DKUP") || tag(p,"DKRP")) {
        int repeat=p[2]=='R';
        if (n!=(repeat ? 12 : 10)) return 0;
        unsigned scan=be16(p+(repeat?10:8));
        // Preserve the E0 flag. The up bit comes from the command alone.
        if ((scan&~0x17fu) || !(scan&127)) return 1;
        if (p[2]=='U') scan|=128;
        if (input_session(KEY,scan,0)<0) return 0;
    } else if (tag(p,"DMWM")) {
        if (n!=6 && n!=8) return 0;
        int dx=n==8 ? wheel(&wheel_x,(int16_t)be16(p+4)) : 0;
        int dy=wheel(&wheel_y,(int16_t)be16(p+n-2));
        if ((dx || dy) && input_session(WHEEL,dy,dx)<0) return 0;
    }
    // Like the original, never export or import clipboard contents.
    return 1;
}

// Nonblocking send/receive like VNCC. A TCP read may contain a partial
// length prefix, a partial payload, or several complete Synergy commands.
static int flush_queue(void) {
    if (!queued) return 1;
    long n=OS(SEND,tx,queued);
    if (n==AGAIN) return 1;
    if (n<=0 || (unsigned long)n>queued) return 0;
    queued-=n;
    for (unsigned i=0;i<queued;i++) tx[i]=tx[i+n];
    return 1;
}
static int receive(void) {
    // Both views alias the same pages. Even when a frame crosses the
    // end of the first view, TCP and the decoder see contiguous bytes.
    unsigned space=RX_CAP-used;
    if (!space) return 1;
    long n=OS(RECV,rx+(head+used)%RX_CAP,space);
    if (n==AGAIN) return 1;
    if (n<=0 || (unsigned long)n>space) return 0;
    used+=n;
    return 1;
}
static void consume(unsigned n) {
    head=(head+n)%RX_CAP;
    used-=n;
}

static int decode(uint64_t now) {
    for (int budget=0;budget<128 && queued<=sizeof tx-80;budget++) {
        unsigned available=used;
        if (skip) {
            unsigned part=skip<available ? skip : available;
            consume(part);
            skip-=part;
            if (skip) break;
            continue;
        }
        if (available<4) break;
        unsigned n=be32(rx+head);
        if (n<4 || n>16*1024*1024 || (phase==GREETING && n!=11)) return 0;
        if (n>RX_CAP-4) {
            if (available<8) break;
            if (!tag(rx+head+4,"DCLP")) return 0;
            // Discard large clipboard transfers without allocating for them.
            consume(4);
            skip=n;
            continue;
        }
        if (available<n+4) break;
        const uint8_t *body=rx+head+4;
        consume(4+n);
        if (!dispatch(body,n)) return 0;
        if (phase==IDLE) break;
        deadline=now+3000;
    }
    return 1;
}
static void pump(uint64_t now) {
    if (phase==IDLE) return;
    if (input_session(QUERY,0,0)<0) {disconnect("Sharing stopped locally."); return;}
    if (now>=deadline) {disconnect("Connection timed out."); return;}
    if (phase==RESOLVING) {dial(resolve_poll()); return;}
    if (phase==CONNECTING) {
        long state=OS(STATE,0,0);
        if (state<0) disconnect("TCP connection failed.");
        else if (state==1) {phase=GREETING; message("Connected. Waiting for handshake...");}
        return;
    }
    if (!flush_queue() || !receive()) {disconnect("Server disconnected."); return;}
    if (!decode(now)) {disconnect("Invalid message or input rejected. Sharing stopped."); return;}
    if (geometry && geometry!=(unsigned)OS(SCREEN,0,0) && queued<=sizeof tx-22)
        screen_info((unsigned)OS(SCREEN,0,0));
    if (!flush_queue()) disconnect("Server disconnected.");
}
static void box(int x,int y,int w,int h,unsigned color) {
    for (int j=0;j<h;j++)
        for (int i=0;i<w;i++) frame[(y+j)*WIDTH+x+i]=color;
}
enum { BUTTON_X=384,BUTTON_Y=248,BUTTON_W=204,BUTTON_H=34,
       FIELD_X=132,FIELD_Y=53,STEP=36,FIELD_W=456,FIELD_H=28 };
static void paint(void) {
    box(0,0,WIDTH,HEIGHT,BG);
    draw_text(20,16,ACCENT,"Synergy 1.x    Keyboard and mouse sharing");
    for (unsigned i=0;i<FIELD_COUNT;i++) {
        int y=FIELD_Y+STEP*i;
        draw_text(20,y+6,INK,i==HOST?"Server":i==PORT?"Port":"Screen name");
        box(FIELD_X,y,FIELD_W,FIELD_H,PANEL);
        draw_text(FIELD_X+6,y+6,INK,fields[i]);
        if (phase==IDLE && selected==i)
            box(FIELD_X+6+8*caret,y+5,1,18,ACCENT);
    }
    draw_text(20,171,0xffd38e,"Use a trusted network. This connection has no encryption.");
    draw_text(20,193,INK,"The server can control your keyboard and mouse.");
    draw_text(20,218,ACCENT,status);
    draw_text(20,257,INK,phase==IDLE?"Tab changes field. Esc exits.":"Physical Esc stops sharing.");
    box(BUTTON_X,BUTTON_Y,BUTTON_W,BUTTON_H,phase==IDLE ? 0x246d67 : 0x95472e);
    draw_text(BUTTON_X+20,BUTTON_Y+9,0xffffff,phase==IDLE?"Connect and enable":"Disconnect");
    present_canvas();
    dirty=0;
}
static void click(int xy,uint64_t ticks) {
    if (xy<0) return;
    unsigned x=xy&65535,y=(unsigned)xy>>16;
    if (x>=BUTTON_X && x<BUTTON_X+BUTTON_W && y>=BUTTON_Y && y<BUTTON_Y+BUTTON_H) {
        if (phase==IDLE) connect_clicked(ticks);
        else disconnect("Disconnected.");
        return;
    }
    if (phase!=IDLE || x<FIELD_X || x>=FIELD_X+FIELD_W || y<FIELD_Y) return;
    unsigned row=(y-FIELD_Y)/STEP;
    if (row<FIELD_COUNT && (y-FIELD_Y)%STEP<FIELD_H) {
        selected=row;
        caret=x<FIELD_X+6 ? 0 : (x-FIELD_X-2)/8;
        unsigned n=length(fields[row]);
        if (caret>n) caret=n;
        dirty=1;
    }
}
static int edit(unsigned key) {
    unsigned scan=(key>>8)&255,ch=key&255;
    if (phase!=IDLE || (scan&128)) return 0;
    if (scan==1) return 1;
    char *p=fields[selected];
    unsigned n=length(p);
    if (scan==15 || scan==0x50 || scan==0x48) {
        selected=(selected+(scan==0x48?FIELD_COUNT-1:1))%FIELD_COUNT;
        caret=length(fields[selected]);
    } else if (scan==0x47) caret=0;
    else if (scan==0x4f) caret=n;
    else if (scan==0x4b && caret) --caret;
    else if (scan==0x4d && caret<n) ++caret;
    else if ((scan==14 && caret) || (scan==0x53 && caret<n)) {
        if (scan==14) --caret;
        for (unsigned i=caret;i<n;i++) p[i]=p[i+1];
    } else if (valid(selected,ch) && n<(selected==PORT?5:MAX_FIELD)) {
        for (unsigned i=n+1;i>caret;i--) p[i]=p[i-1];
        p[caret++]=ch;
    }
    dirty=1;
    return 0;
}

void synergy_main(void) {
    long n=load_bounded("/SYS/NETWORK/SYNERGYC.INI",ini,sizeof ini-1);
    ini[n<0?0:n]=0;
    configure(ini);
    message("Not connected.");
    for (;;) {
        if (dirty) paint();
        long events=native_call(15,3,phase==IDLE?-1:1,0,0);
        if (events<0) {disconnect("Window closed."); return;}
        uint64_t ticks=clock_ticks();
        if ((events&1) && edit(key_event())) return;
        if (events&2) click(click_event(),ticks);
        pump(ticks);
    }
}
