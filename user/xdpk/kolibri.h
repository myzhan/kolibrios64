/* SPDX-License-Identifier: BSD-2-Clause
 * XD Pascal KolibriOS unit for programs that use the native window API.
 * The GUI declarations match the KTCC sys/gui.h ABI. */
#ifndef XDPK_KOLIBRI_H
#define XDPK_KOLIBRI_H

typedef struct { unsigned short height,width; } xp_tsize;
typedef union { unsigned val; struct { short y,x; }; } xp_tpoint;
typedef union {
    unsigned val;
    struct { unsigned char flag,code,scancode; };
} xp_tkeyboardinput;
#pragma pack(push,1)
typedef struct {
    unsigned char mousebutton;
    unsigned short id;
    unsigned char hiid;
} xp_tbuttoninput;
#pragma pack(pop)

enum {
    xp_window_border_size=5,
    xp_ws_skinned_fixed=0x04000000, xp_ws_skinned_sizable=0x03000000,
    xp_ws_fixed=0, xp_ws_sizable=0x02000000, xp_ws_no_draw=0x01000000,
    xp_ws_transparent_fill=0x40000000, xp_ws_gradient_fill=0x80000000u,
    xp_ws_client_coords=0x20000000, xp_ws_caption=0x10000000,
    xp_caption_movable=0, xp_caption_nonmovable=0x01000000,
    xp_redraw_event=1, xp_key_event=2, xp_button_event=3, xp_mouse_event=6,
    xp_em_redraw=1, xp_em_key=2, xp_em_button=4, xp_em_mouse=32,
    xp_dt_x1=0, xp_dt_x2=0x01000000, xp_dt_x3=0x02000000, xp_dt_x4=0x03000000,
    xp_dt_x5=0x04000000, xp_dt_x6=0x05000000, xp_dt_x7=0x06000000, xp_dt_x8=0x07000000,
    xp_dt_cp866_6x9=0, xp_dt_cp866_8x16=0x10000000,
    xp_dt_utf16le_8x16=0x20000000, xp_dt_utf8_8x16=0x30000000,
    xp_dt_transparent_fill=0, xp_dt_fill_opaque=0x40000000, xp_dt_zstring=0x80000000u,
    xp_bs_transparent_fill=0x40000000, xp_bs_no_frame=0x20000000
};

#ifndef XP_FILES
extern long k64_call6(long,long,long,long,long,long,long);
#endif
/* Match the native ksys_thread_t union, including 64-bit addresses. */
typedef struct { int left,top,width,height; } xp_tbox;
typedef union {
    struct {
        unsigned long cpuusage;
        unsigned short winstackpos,reserved0,reserved1;
        char name[12];
        unsigned long memaddress,memusage;
        long identifier;
        xp_tbox window;
        unsigned short threadstate,reserved2;
        xp_tbox client;
        unsigned char windowstate,eventmask,keyboardmode;
    };
    unsigned char bytes[1024];
} xp_tthreadinfo;
extern int _ksys_thread_info(xp_tthreadinfo *,int);
static int xp_keyboard_mode;
static int xp_getthreadinfo(int slot,xp_tthreadinfo *info) {
    int status=_ksys_thread_info(info,slot);
    if(slot==-1 && status>=0) info->keyboardmode=xp_keyboard_mode;
    return status;
}
extern void _ksys_exit(void);
extern void _ksys_delay(unsigned);
extern void _ksys_start_draw(void);
extern void _ksys_end_draw(void);
extern void _ksys_create_window(unsigned,unsigned,unsigned,unsigned,const char *,unsigned,unsigned);
extern void _ksys_define_button(unsigned,unsigned,unsigned,unsigned,unsigned,unsigned);
extern xp_tpoint _ksys_screen_size(void);
extern xp_tpoint _ksys_get_mouse_pos(int);
extern xp_tkeyboardinput _ksys_get_key(void);
extern unsigned _ksys_get_button(void);
extern unsigned _ksys_get_mouse_eventstate(void);
extern unsigned _ksys_get_mouse_buttons(void);
extern unsigned _ksys_set_event_mask(unsigned);
extern unsigned _ksys_wait_event(void);
extern unsigned _ksys_check_event(void);
extern unsigned _ksys_wait_event_timeout(unsigned);

static void xp_exitthread(void) { _ksys_exit(); }
static void xp_sleep(int ticks) { if(ticks>0) _ksys_delay(ticks); }
/* The original int 40h speaker buffers contain packed (duration, divider)
 * records with a zero-duration terminator. K64 accepts up to 64 records
 * per sequence and can bind playback to the lifetime of the owner. */
static void xp_beepnotes(void *buf) {
    unsigned char *notes=buf;
    if(!notes) return;
    unsigned count=0;
    while(count<64 && notes[3*count]) count++;
    if(count) k64_call(13,60,(long)notes,count,0x53455132);
    else k64_call(13,83,1,0,0);
}

static xp_tsize xp_getscreensize(void) {
    xp_tpoint corner=_ksys_screen_size();
    xp_tsize size;
    size.width=corner.x+1;
    size.height=corner.y+1;
    return size;
}

static xp_tpoint xp_getwindowmousepos(void) { return _ksys_get_mouse_pos(1); }
/* The default Pascal keyboard mode reports presses. A focus change can
 * enqueue synthetic releases, including the key that opened a dialog. */
static xp_tkeyboardinput xp_key;
static int xp_key_ready;
static void xp_setkeyboardinputmode(int mode) {
    if(mode!=0 && mode!=1) return;
    xp_keyboard_mode=mode;
    if(!mode && xp_key_ready && (xp_key.scancode&128)) xp_key_ready=0;
}
static xp_tkeyboardinput xp_next_key(void) {
    xp_tkeyboardinput k;
    do k=_ksys_get_key(); while(!xp_keyboard_mode && !k.flag && (k.scancode&128));
    return k;
}
static xp_tkeyboardinput xp_getkey(void) {
    xp_tkeyboardinput k;
    if(xp_key_ready) k=xp_key;
    else k=xp_next_key();
    xp_key_ready=0;
    /* In kmScan, Code is the scan byte including its release bit. */
    if(xp_keyboard_mode && !k.flag) k.code=k.scancode;
    return k;
}

/* The KTCC button service handles left presses and the title bar. Mirror
 * its hit rectangles to report the original right and middle button codes. */
typedef struct { unsigned x,y,w,h,id; } xp_hit;
static xp_hit xp_hits[256];
static unsigned xp_hit_count,xp_painting,xp_mask=7;
static unsigned xp_pending_id,xp_pending_mouse,xp_mouse_valid,xp_mouse_state;

static void xp_begindraw(void) {
    xp_painting=1;
    _ksys_start_draw();
}

static void xp_drawwindow(int x,int y,int w,int h,xp_string title,unsigned bg,
                          unsigned style,unsigned capstyle) {
    char text[256];
    unsigned n=xp_length(&title);
    for(unsigned i=0;i<n;i++) text[i]=title.data[i];
    text[n]=0;
    if(xp_painting) xp_hit_count=0;
    /* The native desktop owns caption movement and the frame style. */
    (void)capstyle;
    _ksys_create_window(x,y,w,h,text,bg,style>>24);
}

static void xp_enddraw(void) {
    _ksys_end_draw();
    xp_painting=0;
}

static void xp_drawbutton(int x,int y,int w,int h,unsigned bg,unsigned style,unsigned id) {
    id&=0xffffff;
    _ksys_define_button(x,y,w,h,id|style,bg);
    for(unsigned i=0;i<xp_hit_count;i++) {
        if(xp_hits[i].id!=id) continue;
        xp_hit_count--;
        for(;i<xp_hit_count;i++) xp_hits[i]=xp_hits[i+1];
        break;
    }
    if(!(style&0x80000000u) && w>0 && h>0 && xp_hit_count<256) {
        xp_hit *b=xp_hits+xp_hit_count++;
        b->x=x; b->y=y; b->w=w; b->h=h; b->id=id;
    }
}

static void xp_drawtext(int x,int y,xp_string s,unsigned fg,unsigned bg,unsigned flags,int count) {
    /* Reserve two trailing zero bytes for the UTF-16 terminator. */
    char text[258]={0};
    int wide=(flags&0x30000000)==xp_dt_utf16le_8x16;
    int n=0;
    if(wide) {
        while(n<256 && (s.data[n] || s.data[n+1])) n+=2;
    } else n=xp_length(&s);
    for(int i=0;i<n;i++) text[i]=s.data[i];
    if(wide) n/=2;
    if(!(flags&xp_dt_zstring) && count<=0) return;
    if(count>n) count=n;
    unsigned position=((unsigned)x<<16)|((unsigned)y&65535);
    k64_call6(13,159,position,(fg&0xffffff)|(flags&0xf7000000u),
              (long)text,count,bg&0xffffff);
}

static int xp_seteventmask(unsigned mask) {
    xp_mask=mask;
    return _ksys_set_event_mask(mask);
}
static int xp_getmousebuttons(void) {
    return xp_mouse_valid ? xp_mouse_state&7 : _ksys_get_mouse_buttons();
}
static xp_tbuttoninput xp_getbutton(void) {
    xp_tbuttoninput button;
    button.id=xp_pending_id;
    button.hiid=xp_pending_id>>16;
    button.mousebutton=xp_pending_mouse;
    xp_pending_id=xp_pending_mouse=0;
    return button;
}
static int xp_event(unsigned event) {
    xp_mouse_valid=event==xp_mouse_event;
    if(event==xp_button_event) {
        xp_pending_id=_ksys_get_button();
        xp_pending_mouse=0;
    } else if(event==xp_mouse_event) {
        xp_mouse_state=_ksys_get_mouse_eventstate();
        unsigned pressed=(xp_mouse_state>>8)&6;
        if(pressed && (xp_mask&xp_em_button)) {
            xp_tpoint pos=xp_getwindowmousepos();
            for(unsigned i=xp_hit_count;i;i--) {
                xp_hit *b=xp_hits+i-1;
                if(pos.x-b->x<b->w && pos.y-b->y<b->h) {
                    xp_pending_id=b->id;
                    xp_pending_mouse=pressed&2?2:4;
                    return xp_button_event;
                }
            }
        }
    }
    return event;
}
extern unsigned long clock(void);
static int xp_wait_event(int ticks) {
    unsigned long start=ticks>0?clock():0;
    if(xp_key_ready && (xp_mask&xp_em_key)) return xp_key_event;
    for(;;) {
        unsigned event;
        if(ticks<0) event=_ksys_wait_event();
        else if(!ticks) event=_ksys_check_event();
        else {
            unsigned long elapsed=clock()-start;
            if(elapsed>=(unsigned)ticks) return 0;
            event=_ksys_wait_event_timeout(ticks-elapsed);
        }
        if(event!=xp_key_event) return xp_event(event);
        xp_key=xp_next_key();
        if(!xp_key.flag) {
            xp_key_ready=1;
            return xp_event(event);
        }
    }
}
static int xp_waitevent(void) { return xp_wait_event(-1); }
static int xp_checkevent(void) { return xp_wait_event(0); }
static int xp_waiteventbytime(int ticks) { return xp_wait_event(ticks); }


/* File-system extensions to the original System.pas file calls.
 * Keep file names in the same UTF-8 spelling that the path calls take. */
typedef struct {
    xp_tfileattributes info;
    xp_string name;
} xp_tdirectoryentry;

#ifdef XP_FILES
static int xp_setfileattributes(char *path,xp_tfileattributes *info) {
    xp_transfer r=xp_fs(35,path,info,sizeof *info,k64_generation(),0);
    return xp_fs_error(r.status,1);
}
static int xp_setfilesize(char *path,int low,int high) {
    if(high) return 9;
    xp_transfer r=xp_fs(17,path,(void *)(unsigned long)(unsigned)low,0,k64_generation(),0);
    return xp_fs_error(r.status,1);
}
static int xp_createdirectory(char *path) {
    xp_transfer r=xp_fs(1,path,0,0,k64_generation(),0);
    return xp_fs_error(r.status,1);
}
static int xp_removedirectory(char *path) {
    xp_transfer r=xp_fs(15,path,0,0,k64_generation(),0);
    return xp_fs_error(r.status,1);
}
static int xp_deletefile(char *path) {
    xp_transfer r=xp_fs(2,path,0,0,k64_generation(),0);
    return xp_fs_error(r.status,1);
}
static int xp_renamefile(char *source,char *dest) {
    /* Original 70.10 resolves a relative destination in the source's parent. */
    xp_transfer r=xp_fs(37,source,dest,0,k64_generation(),0);
    return xp_fs_error(r.status,1);
}
static int xp_fileexists(char *path) {
    xp_tfileattributes info;
    return !xp_getfileattributes(path,&info) && !(info.attributes&24);
}
static int xp_directoryexists(char *path) {
    xp_tfileattributes info;
    return !xp_getfileattributes(path,&info) && (info.attributes&16);
}
static int xp_directory_page(int op,char *path,int index,xp_tdirectoryentry *entry,int *total) {
    struct {
        unsigned version,copied,total,reserved[5];
        xp_tfileattributes info;
        char name[520];
    } page;
    memset(entry,0,sizeof *entry);
    *total=0;
    if(index<0) return 9;
    xp_transfer r=xp_fs(op,path,&page,(3UL<<32)|1,k64_generation(),index);
    if(r.status<0) return xp_fs_error(r.status,0);
    *total=page.total;
    if(!page.copied) return 6;
    unsigned n=0;
    while(n<256 && page.name[n]) n++;
    if(n==256) return 9; /* Never hand back a truncated file name. */
    entry->info=page.info;
    entry->name=xp_bytes(page.name,n);
    return 0;
}
static int xp_readdirectory(char *path,int index,xp_tdirectoryentry *entry,int *total) {
    return xp_directory_page(33,path,index,entry,total);
}
static int xp_readfolder(char *path,int index,xp_tdirectoryentry *entry,int *total) {
    /* 70.1 namespace including devices, partitions and dot records. */
    return xp_directory_page(41,path,index,entry,total);
}
static xp_string xp_getcurrentdir(void) {
    xp_string dir={{0}};
    long n=k64_call(10,75,(long)dir.data,sizeof dir.data,0);
    if(n<=0 || n>sizeof dir.data) { xp_io_error=-2; dir.data[0]=0; }
    return dir;
}
static int xp_setcurrentdir(char *path) {
    return k64_call(10,74,(long)path,0,0)>=0;
}
static int xp_setappdirascurrent(void) {
    if(!xp_argc || !xp_argv[0]) return 0;
    char path[4096];
    unsigned end=0;
    for(unsigned i=0;xp_argv[0][i];i++) {
        if(i+1>=sizeof path) return 0;
        path[i]=xp_argv[0][i];
        if(path[i]=='/') end=i+1;
    }
    if(!end) return 0;
    if(end>1 && path[end-2]!=':') end--;
    path[end]=0;
    return xp_setcurrentdir(path);
}
#endif
#endif
