#ifndef K64_CONIO_H
#define K64_CONIO_H
#include <kolibri.h>
#include <stdio.h>
#include <string.h>

/* Native attached console. The terminal owns the window and keyboard. */
typedef unsigned int dword;
typedef unsigned short word;
typedef int (*con_gets2_callback)(int, char **, int *, int *);
#define CON_COLOR_BLUE 1
#define CON_COLOR_GREEN 2
#define CON_COLOR_RED 4
#define CON_COLOR_BRIGHT 8
#define CON_BGR_BLUE 16
#define CON_BGR_GREEN 32
#define CON_BGR_RED 64
#define CON_BGR_BRIGHT 128
#define CON_IGNORE_SPECIALS 256
#define CON_WINDOW_CLOSED 512
#if defined(K64_CONSOLE_EXTERNAL) && !defined(K64_CONSOLE_IMPLEMENTATION)
int con_init(void);
int con_init_opt(dword,dword,dword,dword,const char *);
void con_exit(int);
dword con_get_flags(void);
dword con_set_flags(dword);
int con_get_font_height(void);
int con_get_cursor_height(void);
int con_set_cursor_height(int);
void con_get_cursor_pos(int *,int *);
int con_get_input(int *,int);
int con_init_console_dll(void);
void con_write_string(const char *,dword);
void con_write_asciiz(const char *);
int con_printf(const char *,...);
void con_set_title(const char *);
void con_cls(void);
void con_set_cursor_pos(int,int);
int con_kbhit(void);
int con_getch(void);
word con_getch2(void);
char *con_gets(char *,int);
char *con_gets2(con_gets2_callback,char *,int);
#else
#ifdef K64_CONSOLE_IMPLEMENTATION
#define K64_CON_API
int con_printf(const char *format,...) {
    va_list args;
    va_start(args,format);
    int n=vprintf(format,args);
    va_end(args);
    return n;
}
#else
#define K64_CON_API static inline
#define con_printf printf
#endif
K64_CON_API int con_init(void) { return k64_call(14,7,1,0,0)<0; }
K64_CON_API int con_init_console_dll(void) { return con_init(); }
K64_CON_API void con_write_string(const char *s,dword n) {
    k64_write(s,n);
}
K64_CON_API void con_write_asciiz(const char *s) { k64_write(s,strlen(s)); }
K64_CON_API void con_set_title(const char *s) {
    char command[68];
    size_t n=strnlen(s,64);
    if(n>63) return;
    for(size_t i=0;i<n;i++) if((unsigned char)s[i]<32 || s[i]==127) return;
    memcpy(command,"\033]2;",4);
    memcpy(command+4,s,n);
    command[4+n]=7;
    k64_write(command,5+n);
}
/* The terminal publishes the snapshot after processing the last output
   chunk. Bound the wait for older frontends without a state reporter. */
static inline long k64_con_state(void) {
    long state;
    for(int i=0;i<100;i++) {
        state=k64_call(14,6,0,0,0);
        if(state!=-12) return state;
        k64_call(10,4,1,0,0);
    }
    return 7 | (2<<16);
}
K64_CON_API int con_init_opt(dword ww,dword wh,dword sw,dword sh,const char *title) {
    /* TERM owns the screen dimensions and scrollback. */
    if(con_init()) return 1;
    if(title) con_set_title(title);
    return 0;
}
K64_CON_API void con_exit(int close_window) {
    printf("\033[3;%dz",close_window ? 2:1);
    k64_call(14,7,0,0,0);
}
K64_CON_API dword con_get_flags(void) {
    long state=k64_con_state();
    return state<0 ? CON_WINDOW_CLOSED : state&511;
}
K64_CON_API dword con_set_flags(dword flags) {
    dword old=con_get_flags();
    if(!(old&CON_WINDOW_CLOSED)) printf("\033[1;%uz",flags&511);
    return old;
}
K64_CON_API int con_get_font_height(void) { return 16; }
K64_CON_API int con_get_cursor_height(void) {
    long state=k64_con_state();
    return state<0 ? 0 : (state>>16)&255;
}
K64_CON_API int con_set_cursor_height(int height) {
    int old=con_get_cursor_height();
    if((unsigned)height<16) printf("\033[2;%dz",height);
    return old;
}
K64_CON_API void con_get_cursor_pos(int *x,int *y) {
    long state=k64_con_state();
    if(state<0) return;
    if(x) *x=(state>>24)&255;
    if(y) *y=(state>>32)&65535;
}
K64_CON_API void con_cls(void) { k64_write("\033[2J",4); }
K64_CON_API void con_set_cursor_pos(int x,int y) {
    printf("\033[%d;%dH",(unsigned)y<9998?y+1:9999,(unsigned)x<9998?x+1:9999);
}
int k64_console_pending(void);
int k64_console_cursor_prefix(void);
int k64_console_key(int,int);
K64_CON_API int con_kbhit(void) { return k64_console_pending(); }
K64_CON_API int con_getch(void) {
    con_init();
    int c=k64_console_key(1,0);
    return c<0 ? 0:c;
}
K64_CON_API word con_getch2(void) {
    con_init();
    int c=k64_console_key(0,0);
    return c<0 ? 0:c;
}

/* The console_coff interface returns a byte count, including SS3/CSI
   sequences for navigation and function keys, reserving 16 bytes per key. */
K64_CON_API int con_get_input(int *buffer,int bytes) {
    if(!buffer || bytes<16 || con_init()) return 0;
    char *out=(char *)buffer;
    int n=0;
    while(bytes-n>=16) {
        int key=k64_console_key(0,n!=0);
        if(key<0) break;
        int scan=key>>8;
        const char *s=NULL;
        if(scan>=0x3b && scan<=0x3e) {
            out[n++]=27;
            out[n++]='O';
            out[n++]='P'+scan-0x3b;
            continue;
        }
        switch(scan) {
        case 0x3f:s="15~";break;
        case 0x40:s="17~";break;
        case 0x41:s="18~";break;
        case 0x42:s="19~";break;
        case 0x43:s="20~";break;
        case 0x44:s="21~";break;
        case 0x57:s="23~";break;
        case 0x58:s="24~";break;
        case 0x47:s="H";break;
        case 0x48:s="A";break;
        case 0x49:s="5~";break;
        case 0x4b:s="D";break;
        case 0x4c:s="E";break;
        case 0x4d:s="C";break;
        case 0x4f:s="F";break;
        case 0x50:s="B";break;
        case 0x51:s="6~";break;
        case 0x52:s="2~";break;
        case 0x53:s="3~";break;
        }
        if(!s) out[n++]=(char)key;
        else {
            out[n++]=27;
            /* DEC application cursor mode only changes the four
               arrows, Home and End. Editing/function keys retain CSI. */
            int cursor=(*s>='A' && *s<='D') || *s=='H' || *s=='F';
            out[n++]=cursor ? k64_console_cursor_prefix() : '[';
            while(*s) out[n++]=*s++;
        }
    }
    return n;
}
/* Console callbacks edit byte offsets, Terminal positions are character
   cells. Backspace at the tail also removes a soft wrap. */
static inline int k64_con_cells(const char *text,int n) {
    int cells=0;
    for(int i=0;i<n;i++)
        if((text[i]&0xc0)!=0x80) cells++;
    return cells;
}
static inline void k64_con_erase(int cells) {
    char bs[64];
    memset(bs,8,sizeof bs);
    while(cells>0) {
        int count=cells>64 ? 64 : cells;
        con_write_string(bs,count);
        cells-=count;
    }
}
/* CSI D stops at column zero. Locate the insertion point relative to
   the visible tail so scrolling during a completion is accounted for.
   If the edit starts above the viewport, keep the physical cursor at
   the tail. The next edit can still erase and replace the entire line. */
static inline int k64_con_retreat(int cells) {
    enum { columns=74 }; /* user/common/console.inc CONSOLE_TEXT_COLUMNS */
    int x=-1,y=-1;
    con_get_cursor_pos(&x,&y);
    if(y<0) return 0;
    if(cells>x) {
        int rows=1+(cells-x-1)/columns;
        if(rows>y) return 0;
        y-=rows;
        x+=rows*columns;
    }
    con_set_cursor_pos(x-cells,y);
    return 1;
}
K64_CON_API char *con_gets2(con_gets2_callback callback,char *dst,int n) {
    if(!dst || n<=0 || con_init()) return NULL;
    int used=0,pos=0,inside=0;
    dst[0]=0;
    while(used<n-1) {
        int key=k64_console_key(0,0);
        if(key<0) return NULL;
        int c=key&255, scan=key>>8, from=used, erase=0;
        /* console.asm calls the callback and accepts Enter with the
           screen cursor *after* the suffix, even when editing inside. */
        if(inside) con_write_string(dst+pos,used-pos);
        if(c==13) {
            dst[used++]='\n';
            dst[used]=0;
            putchar('\n');
            return dst;
        }
        if(c==27) {
            erase=k64_con_cells(dst,used);
            pos=used=from=0;
        } else if(!c && scan==0x47) pos=0;
        else if(!c && scan==0x4f) pos=used;
        else if(!c && scan==0x4b) {
            if(pos) do { pos--; } while(pos && (dst[pos]&0xc0)==0x80);
        } else if(!c && scan==0x4d) {
            if(pos<used) do { pos++; } while(pos<used && (dst[pos]&0xc0)==0x80);
        } else if(c==8 || (!c && scan==0x53)) {
            if(c!=8 || pos) {
                if(c==8) do { pos--; } while(pos && (dst[pos]&0xc0)==0x80);
                if(pos<used) {
                    from=pos;
                    erase=k64_con_cells(dst+pos,used-pos);
                    int end=pos+1;
                    while(end<used && (dst[end]&0xc0)==0x80) end++;
                    memmove(dst+pos,dst+end,used-end+1);
                    used-=end-pos;
                }
            }
        } else if(c>=32) {
            from=pos;
            erase=k64_con_cells(dst+pos,used-pos);
            memmove(dst+pos+1,dst+pos,used-pos+1);
            dst[pos++]=c;
            used++;
        } else if(callback) {
            /* con_getch2 returns scan:character. test_gets2 and other
               console clients expect the unhandled scan in the low
               byte. Pushed bytes with no hardware scan remain bytes. */
            int code=(!c || (c==9 && scan)) ? scan : key;
            int old=k64_con_cells(dst,used);
            int action=callback(code,&dst,&n,&pos);
            if(!dst || n<=0 || pos<0 || pos>=n) return NULL;
            size_t len=strnlen(dst,n);
            if(len>=(size_t)n || pos>(int)len) return NULL;
            used=len;
            if(action==3) return dst;
            from=action ? 0 : used;
            if(action==1) erase=old;
        }
        dst[used]=0;
        if(erase) k64_con_erase(erase);
        if(from<used) con_write_string(dst+from,used-from);
        inside=pos<used && used<n-1 && k64_con_retreat(k64_con_cells(dst+pos,used-pos));
    }
    return dst;
}
K64_CON_API char *con_gets(char *dst,int n) { return con_gets2(NULL,dst,n); }
#undef K64_CON_API
#endif
#endif
