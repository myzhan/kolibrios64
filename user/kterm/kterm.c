// SPDX-License-Identifier: GPL-2.0-only
// Native port of KolibriOS team's kterm 0.3.0 (2025-2026).
// https://git.kolibrios.org/b00bl1k/kterm commit 3490117a33fe7950090ca4efe070bf3e6d2e1333
// Port IDs here are native COM numbers. COM1 belongs to the boot logger.
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct { u32 size, baud; u8 bits, stop, parity, flow; } Config;
typedef struct { u32 id, busy; char driver[16], description[64]; } Port;
extern int serial_port_enum(Port *,u32,u32 *,u32 *);
extern int serial_port_open(u32,Config *,u32 *);
extern int serial_port_setup(u32,Config *);
extern int serial_port_read(u32,char *,u32 *);
extern int serial_port_write(u32,char *,u32 *);
extern int serial_port_close(u32);
extern int serial_port_get_version(u32 *);
extern int wait_input(long), key_event(void), click_event(void), wheel(void);
extern u32 wall_time(void);
extern void draw_text(int,int,u32,const char *), present_canvas(void);
extern const u32 *glyphs(void);
extern u32 *pixels(void);

enum { W=392, H=222, ROWS=8, COLS=45, HISTORY=1024, AGAIN=-12 };
enum { BG=0xf3f3f3, EDGE=0x777777, WHITE=0xffffff, INK=0x111111, BTN=0x888888 };
static u32 *canvas;
static Config config = {12,9600,8,0,0,0};
static Port ports[8];
static u32 nports, port=2, handle, suffix=1;
static int settings, popup, focus, replace, closing;
static u32 edit[3], ending;
static char lines[HISTORY][COLS+1], input[256], tx[258], status[64];
static int first, count, offset, len, cursor;
static u32 pending, sent;
static const char *message="Not connected";

static void box(int x,int y,int w,int h,u32 c) {
    for(int j=0;j<h;j++) for(int i=0;i<w;i++) canvas[(y+j)*W+x+i]=c;
}
static void panel(int x,int y,int w,int h,u32 c) {
    box(x,y,w,h,EDGE);
    box(x+1,y+1,w-2,h-2,c);
}
static void icon(int x,int y,int n) {
    panel(x,y,24,24,WHITE);
    const u32 *src=glyphs()+n*18*18;
    for(int j=0;j<18;j++) for(int i=0;i<18;i++) canvas[(y+j+3)*W+x+i+3]=*src++;
}
static char *number(char *p,u32 v) {
    if(v>=10) p=number(p,v/10);
    *p++='0'+v%10;
    *p=0;
    return p;
}
static void connected(void) {
    char *p=status;
    *p++='P'; *p++='o'; *p++='r'; *p++='t';
    p=number(p,handle);
    *p++=' ';
    p=number(p,config.baud);
    *p++=' '; *p++='0'+config.bits; *p++='n'; *p++='1'; *p=0;
    message=status;
}
static void problem(int e) {
    message=e==AGAIN ? "The port is already in use" :
            e==-3 ? "Invalid serial port" : e==-1 ? "Invalid port configuration" :
            "Serial port unavailable";
}
static int max_offset(void) { return count>ROWS ? count-ROWS : 0; }
static void scroll(int delta) {
    offset+=delta;
    if(offset<0) offset=0;
    if(offset>max_offset()) offset=max_offset();
}
static char *next_row(void) {
    if(count==HISTORY) first=(first+1)%HISTORY;
    else count++;
    return lines[(first+count-1)%HISTORY];
}
static void log_line(char direction,const char *data,int n) {
    u32 t=wall_time();
    int x=0;
    char *row=next_row();
    for(int shift=16;shift>=0;shift-=8) {
        int v=(t>>shift)&255;
        row[x++]='0'+v/10; row[x++]='0'+v%10;
        row[x++]=shift ? ':' : ' ';
    }
    row[x++]=direction; row[x++]=' ';
    while(n--) {
        if(x==COLS) {
            row[x]=0;
            row=next_row();
            x=0;
        }
        u8 c=*data++;
        row[x++]=c<32 || c>=128 ? '.' : c;
    }
    row[x]=0;
    offset=0;
}
static void draw_settings(void) {
    panel(12,2,368,218,BG);
    draw_text(22,10,INK,"Port settings");
    draw_text(212,10,INK,"Transmitted text");
    for(int i=0;i<3;i++) {
        int y=32+i*30;
        char s[12];
        draw_text(22,y+3,INK,i==0?"Port:":i==1?"Baudrate:":"Data bits:");
        panel(106,y,70,22,i==focus?0xdceafa:WHITE);
        number(s,edit[i]);
        draw_text(110,y+3,INK,s);
        panel(212,y+4,13,13,WHITE);
        if(ending==(u32)i) box(215,y+7,7,7,BTN);
        draw_text(232,y+3,INK,i==0?"Append nothing":i==1?"Append LF":"Append CRLF");
    }
    icon(178,31,3);
    box(22,181,348,1,EDGE);
    panel(244,189,58,24,BTN); panel(308,189,62,24,BTN);
    draw_text(265,193,WHITE,"Ok"); draw_text(315,193,WHITE,"Cancel");
    if(popup) {
        panel(106,55,194,nports*17+4,WHITE);
        for(u32 i=0;i<nports;i++) {
            char s[12];
            int y=57+17*i;
            if(edit[0]==ports[i].id) box(107,y,192,17,0xe1e1e1);
            char *p=number(s,ports[i].id);
            *p++=':'; *p=0;
            draw_text(110,y,INK,s);
            draw_text(134,y,INK,ports[i].driver);
            if(ports[i].busy) draw_text(282,y,INK,"*");
        }
    } else if(handle && edit[0]!=port) draw_text(22,145,INK,"Disconnect before switching ports");
}
static void paint(void) {
    box(0,0,W,H,BG);
    icon(5,5,0); icon(34,5,1); icon(63,5,2);
    panel(5,34,382,130,WHITE);
    int start=max_offset()-offset;
    for(int i=0;i<ROWS && i+start<count;i++)
        draw_text(7,35+16*i,INK,lines[(first+i+start)%HISTORY]);
    panel(370,34,17,130,0xe5e5e5);
    draw_text(375,35,INK,"^"); draw_text(375,147,INK,"v");
    int thumb=max_offset() ? 52+72*start/max_offset() : 52;
    panel(371,thumb,15,22,0xcccccc);
    panel(5,169,337,22,WHITE);
    int skip=cursor>40 ? cursor-40 : 0;
    char visible[42];
    int i=0;
    while(i<41 && skip+i<len) { visible[i]=input[skip+i]; i++; }
    visible[i]=0;
    draw_text(8,172,INK,visible);
    box(8+8*(cursor-skip),172,1,16,INK);
    panel(346,169,41,22,BTN);
    draw_text(350,172,WHITE,"Send");
    box(5,196,382,1,EDGE);
    draw_text(5,201,INK,message);
    if(settings) draw_settings();
    present_canvas();
}
static void show_settings(void) {
    settings=1; popup=0; focus=0; replace=1;
    edit[0]=port; edit[1]=config.baud; edit[2]=config.bits; ending=suffix;
}
static void apply_settings(void) {
    if(handle && port!=edit[0]) return;
    if(edit[0]<1 || edit[0]>8 || !edit[1] || edit[2]<5 || edit[2]>8) {
        settings=0;
        problem(edit[0]<1 || edit[0]>8 ? -3 : -1);
        return;
    }
    Config c={12,edit[1],edit[2],0,0,0};
    int e=handle ? serial_port_setup(handle,&c) : 0;
    settings=0;
    if(e) { problem(e); return; }
    config=c; port=edit[0]; suffix=ending;
    if(handle) connected(); else message="Not connected";
}
static void send_text(void) {
    if(!len || !handle || pending || closing) return;
    for(int i=0;i<len;i++) tx[i]=input[i];
    pending=len;
    if(suffix==2) tx[pending++]='\r';
    if(suffix) tx[pending++]='\n';
    sent=0; len=cursor=0;
}
static void disconnect(void) {
    handle=pending=sent=closing=0;
    message="Not connected";
}
// Keep a separate TX buffer while the UART drains. Never include the
// timestamp in the bytes passed to the driver, even on a short write.
static int service(void) {
    if(!handle) return 0;
    int changed=0;
    if(pending) {
        u32 n=pending-sent;
        int e=serial_port_write(handle,tx+sent,&n);
        if(!e) {
            sent+=n;
            if(sent==pending) {
                log_line('>',tx,pending);
                pending=sent=0;
                changed=1;
            }
        } else if(e!=AGAIN) closing=1, pending=0;
    }
    if(closing && !pending) {
        if(serial_port_close(handle)!=AGAIN) { disconnect(); return 1; }
        return changed;
    }
    char buf[255];
    u32 n=sizeof buf;
    int e=serial_port_read(handle,buf,&n);
    if(!e && n) { log_line('<',buf,n); return 1; }
    if(e && e!=AGAIN) { serial_port_close(handle); disconnect(); return 1; }
    return changed;
}
static void click(int x,int y) {
    if(settings) {
        if(popup) {
            popup=0;
            if(x>=106 && x<300 && y>=57 && y<57+(int)nports*17)
                edit[0]=ports[(y-57)/17].id;
        } else if(y>=189 && y<213) {
            if(x>=244 && x<302) apply_settings();
            if(x>=308 && x<370) settings=0;
        } else if(x>=178 && x<202 && y>=31 && y<55) {
            u32 total;
            nports=0;
            if(!serial_port_enum(ports,sizeof ports,&total,&nports)) popup=nports!=0;
        } else if(y>=32 && y<122) {
            if(x>=212 && x<370) ending=(y-32)/30;
            if(x>=106 && x<176) { focus=(y-32)/30; replace=1; }
        }
    } else if(y>=5 && y<29) {
        if(x>=5 && x<29) show_settings();
        else if(x>=34 && x<58) {
            if(handle) closing=1;
            else {
                int e=serial_port_open(port,&config,&handle);
                if(e) problem(e); else connected();
            }
        } else if(x>=63 && x<87) first=count=offset=0;
    } else if(y>=169 && y<191) {
        if(x>=346 && x<387) send_text();
        else if(x>=8 && x<342) {
            int pos=(cursor>40 ? cursor-40 : 0)+(x-4)/8;
            cursor=pos<len ? pos : len;
        }
    } else if(x>=370 && x<387 && y>=34 && y<164) {
        if(y<52) scroll(1);
        else if(y>=146) scroll(-1);
        else offset=(145-y)*max_offset()/93;
    }
}
static int key(int k) {
    int c=k&255, scan=(k>>8)&255;
    if(scan&128) return 0;
    if(settings) {
        if(scan==1) { if(popup) popup=0; else settings=0; }
        else if(c==13) apply_settings();
        else if(c==9) { focus=(focus+1)%3; replace=1; }
        else if(c==8) { edit[focus]/=10; replace=0; }
        else if(c>='0' && c<='9') {
            if(replace) edit[focus]=0;
            replace=0;
            if(edit[focus]<(focus==2?1:100000)) edit[focus]=edit[focus]*10+c-'0';
        }
    } else if(scan==1) return 1;
    else if(c==13) send_text();
    else if(scan==73) scroll(ROWS);
    else if(scan==81) scroll(-ROWS);
    else if(scan==75 && cursor) cursor--;
    else if(scan==77 && cursor<len) cursor++;
    else if(scan==71) cursor=0;
    else if(scan==79) cursor=len;
    else if((c==8 && cursor) || (scan==83 && cursor<len)) {
        if(c==8) cursor--;
        len--;
        for(int i=cursor;i<len;i++) input[i]=input[i+1];
    } else if(c>=32 && c<127 && len<255) {
        for(int i=len;i>cursor;i--) input[i]=input[i-1];
        input[cursor++]=c; len++;
    }
    return 0;
}
void kterm_main(void) {
    u32 version=0;
    canvas=pixels();
    if(serial_port_get_version(&version) || (version>>16)>1 || !(version&65535))
        message="Unsupported serial driver version";
    paint();
    for(;;) {
        int ev=wait_input(pending || closing ? 1 : handle ? 10 : -1);
        if(ev<0) break;
        if((ev&1) && key(key_event())) break;
        if(ev&2) {
            int p=click_event();
            if(p!=-1) click(p&65535,p>>16);
        }
        if(ev&8) scroll(-wheel());
        int dirty=service();
        if(dirty || ev) paint();
    }
    if(handle) serial_port_close(handle);
}
