#ifndef K64_BEAT_KOLIBRISYS_H
#define K64_BEAT_KOLIBRISYS_H
#include <stdarg.h>
#include <sys/ksys.h>

/* Native windows already address the client area. Keep the title pointer
   intact instead of evaluating the original (int)header expression. */
#define _ksys_get_skin_height() 0
#define _ksys_draw_window(x,y,w,h,bg,style,grad,cap,title) \
    _ksys_create_window(x,y,w,176,header,bg,style)
#define _ksys_window_redraw(n) ((n)==1 ? _ksys_start_draw() : _ksys_end_draw())
#define _ksys_make_button _ksys_define_button
#define _ksys_write_text(x,y,c,s,n) _ksys_draw_text(s,x,y,n,c)
#define _ksys_set_wanted_events _ksys_set_event_mask
#define _ksys_get_button_id _ksys_get_button

static void beat_button(int x,int y,int w,int h,unsigned style,unsigned id,unsigned color)
{
    _ksys_define_button(x,y,w-1,h-1,id|(style<<24),color);
}

static void beat_number(int x,int y,unsigned format,unsigned style,unsigned color,unsigned value)
{
    _ksys_draw_number(value,x,y,(format>>16)&63,color|(style<<24));
}

/* argv[0] can now be a bare name or a path of up to 4095 bytes.
   Prefer adjacent samples. A build outside the source directory can
   still play the copies shipped with the SDK. */
static void beat_path(char *dst,const char *exe,const char *name)
{
    const char *slash=strrchr(exe,'/');
    size_t dir=slash ? slash-exe+1 : 0;
    ksys_bdfe_t info;
    if (dir+strlen(name)<4096) {
        memcpy(dst,exe,dir);
        strcpy(dst+dir,name);
        if (!_ksys_file_info(dst,&info)) return;
    }
    if (!strcmp(name,"PlayNote")) *dst=0;
    else {
        strcpy(dst,"/kolibrios/develop/tcc/beat/");
        strcat(dst,name);
    }
}

static int beat_start(char *arg,unsigned encoding,const char *program)
{
    static const char *player;
    ksys_bdfe_t info;
    /* Probe the three stock locations once, without launching error
       windows for the dummy sample. Retain the K64 alias as a fallback. */
    if (!strcmp(arg,"/sys/loool.raw")) {
        if (*program && !_ksys_file_info(program,&info)) player=program;
        else if (!player && !strcmp(program,"/sys/Media/PlayNote") &&
                 !_ksys_file_info("/programs/playnote.bin",&info))
            player="/programs/playnote.bin";
        else return 0;
        return 1;
    }
    return _ksys_exec(player ? player : program,arg);
}

extern char startButtonBit,redraw_flag,counter,meter;
static unsigned beat_key,beat_modifiers;

static unsigned beat_wait(unsigned period)
{
    static unsigned due,interval;
    if (counter>meter) counter=meter;
    if (!startButtonBit) interval=0;
    else if (interval!=period) {
        interval=period;
        due=_ksys_get_tick_count()+period;
    }
    for (;;) {
        unsigned event;
        if (!interval) event=_ksys_wait_event();
        else {
            unsigned now=_ksys_get_tick_count();
            int left=due-now;
            if (left<=0) {
                due+=interval;
                if ((int)(due-now)<=0) due=now+interval;
                return KSYS_EVENT_NONE;
            }
            event=_ksys_wait_event_timeout(left);
            if (!event) continue;
        }
        if (event==KSYS_EVENT_KEY) {
            ksys_oskey_t key=_ksys_get_key();
            unsigned scan=key.ctrl_key;
            if (key.state || (scan&128)) continue;
            beat_modifiers=_ksys_get_control_key_state()&12;
            beat_key=scan==1 ? 27 : key.code;
            if (scan==0x4b || scan==0x4d) {
                beat_key=scan==0x4b ? 0xb0 : 0xb3;
                if (beat_modifiers) beat_key-=0x60;
            }
            if (!beat_key) continue;
        }
        /* An input or expose event between deadlines must not trigger
           an extra sound at the top of Beat.c's playback loop. */
        redraw_flag=startButtonBit;
        return event;
    }
}
#define _ksys_wait_for_event beat_wait
#define _ksys_get_key() (beat_key<<8)
static short beat_ctrl(void) { return beat_modifiers; }

/* Beat_lib.h mixes i386-only static inlines with portable UI code.
   Leave the declarations intact so KTCC can discard the unused inlines,
   and direct calls to the corresponding full-width native helpers.
   The selected parameter starts with char, unsigned or void in a declaration. */
#define BEAT_TYPE_char _,BEAT_PICK_1,
#define BEAT_TYPE_unsigned _,BEAT_PICK_1,
#define BEAT_TYPE_void _,BEAT_PICK_1,
#define BEAT_SECOND(a,b,...) b
#define BEAT_PICK_1(decl,call) decl
#define BEAT_PICK_0(decl,call) call
#define BEAT_PICK(type) BEAT_SECOND(type,BEAT_PICK_0)
#define setCurrentPathToARawFile(d,e,n) BEAT_PICK(BEAT_TYPE_##d)(setCurrentPathToARawFile,beat_path)(d,e,n)
#define startApp(a,e,p) BEAT_PICK(BEAT_TYPE_##e)(startApp,beat_start)(a,e,p)
#define getControlKeysOnAKeyboard(t) BEAT_PICK(BEAT_TYPE_##t)(getControlKeysOnAKeyboard,beat_ctrl)(t)
#define showButton(x,y,w,h,s,i,c) BEAT_PICK(BEAT_TYPE_##s)(showButton,beat_button)(x,y,w,h,s,i,c)
#define deleteButton(i) BEAT_PICK(BEAT_TYPE_##i)(deleteButton,_ksys_delete_button)(i)
#define showNumber(x,y,f,s,c,v) BEAT_PICK(BEAT_TYPE_##f)(showNumber,beat_number)(x,y,f,s,c,v)
#define showLine(x,y,u,v,c) BEAT_PICK(BEAT_TYPE_##c)(showLine,_ksys_draw_line)(x,y,u,v,c)

/* The remaining two active interrupt sites in Beat_lib.h are the
   debug writer (__volatile__) and the system palette read (volatile). */
#define tiny_vsnprintf vsnprintf
#define __asm__
#define __volatile__(...) _ksys_debug_putc(*str++)
#define volatile(...) _ksys_get_system_colors((ksys_colors_table_t *)color_table)
#endif
