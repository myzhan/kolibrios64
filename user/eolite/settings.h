// Eolite include/settings.h. APP.INI is shared with other programs. Always
// reload it immediately before editing and leave unknown settings intact.
extern int get_setting(const char *,const char *,char *,int,char *,int);
extern int ini_store(char *,const char *,const char *,int,const char *,int);
extern char *ini_position(char *,const char *,const char *,int);
static const char config_path[]="/SETTINGS/APP.INI";
static char config[65536],default_path[PATH_LIMIT];
static int win_x,win_y,win_w,win_h,bytes;
static unsigned settings,font_size,line_height,smoothing;
enum { DEVICE_NAMES=8 };
static const char *const option_keys[]={"BigIcons","ColoredLines","BoldFont","ShowDeviceName",
    "FontSize","LineHeight","WinX","WinY","WinW","WinH"};
static unsigned number_setting(int i,unsigned lo,unsigned hi,unsigned fallback) {
    char s[16];
    if (bytes<=0 || !get_setting("Eolite",option_keys[i],config,bytes,s,sizeof s) || !*s) return fallback;
    unsigned value=0;
    for (char *p=s;*p;p++) {
        if (*p<'0' || *p>'9') return fallback;
        value=value*10+(*p-'0');
        if (value>hi) return fallback;
    }
    return value<lo?fallback:value;
}
static void read_preferences(void) {
    char smooth[16];
    bytes=load_bounded("/SETTINGS/SYSTEM.INI",config,sizeof config);
    smoothing=!(bytes>0 && get_setting("system","font smoothing",config,bytes,smooth,sizeof smooth)
                && !compare_text(smooth,"off"));
    bytes=load_bounded(config_path,config,sizeof config);
    settings=0;
    for (int i=0;i<4;i++) settings|=number_setting(i,0,1,i&1)<<i;
    font_size=number_setting(4,9,22,13);
    line_height=number_setting(5,18,64,19);
    win_x=number_setting(6,0,32767,100);
    win_y=number_setting(7,0,32767,30);
    win_w=number_setting(8,550,32767,550);
    win_h=number_setting(9,320,32767,517);
    if (bytes<=0 || !get_setting("Eolite","DefaultPath",config,bytes,default_path,PATH_LIMIT) || !*default_path)
        copy_text(default_path,PATH_LIMIT,"/sys");
    if (OS(SYS_SYSTEM,31,win_w|(win_h<<16),win_x|(win_y<<16),0)<0) {
        // A saved rectangle can land outside the new desktop.
        win_x=100;win_y=30;win_w=550;win_h=517;
        OS(SYS_SYSTEM,31,win_w|(win_h<<16),win_x|(win_y<<16),0);
    }
    OS(SYS_SYSTEM,72,1,0,0);
}
static int persist(int all) {
    long pos=OS(SYS_SYSTEM,40,0,0,0);
    int x=win_x,y=win_y;
    // The reported origin is the client, but PLACE expects the frame.
    if (pos>=0 && (pos>>16)>=24) {x=pos&65535;y=(pos>>16)-24;}
    if (!all && x==win_x && y==win_y && WIDTH==win_w && HEIGHT==win_h) return 1;
    bytes=load_bounded(config_path,config,sizeof config);
    if (bytes==-3) bytes=0;
    if (bytes<0) return 0;
    unsigned values[]={!!(settings&BIG),!!(settings&STRIPES),!!(settings&BOLD),!!(settings&DEVICE_NAMES),
                       font_size,line_height,x,y,WIDTH,HEIGHT};
    for (int i=all?0:6;i<10;i++) {
        char value[16];
        ft_number(value,values[i]);
        bytes=ini_store(config,"Eolite",option_keys[i],bytes,value,sizeof config);
        if (bytes<0) return 0;
    }
    if (all) {
        unsigned n=ft_length(default_path,PATH_LIMIT);
        if (!n || n==PATH_LIMIT) return 0;
        for (unsigned i=0;i<n;i++) if ((unsigned char)default_path[i]<32) return 0;
        bytes=ini_store(config,"Eolite","DefaultPath",bytes,".",sizeof config);
        if (bytes<=0 || bytes+n-1>sizeof config) return 0;
        char *at=ini_position(config,"Eolite","DefaultPath",bytes);
        if (!at || *at!='.') return 0;
        for (char *p=config+bytes-1;p>at;p--) p[n-1]=*p;
        memcpy(at,default_path,n);
        bytes+=n-1;
    }
    if (OS(SYS_MUTATE,0,config_path,config,bytes)<0) return 0;
    win_x=x;win_y=y;win_w=WIDTH;win_h=HEIGHT;
    return 1;
}
void eolite_exit(void) { if (panes) persist(0); }

#include "font.h"
static void apply_settings(unsigned flags) {
    settings=flags;
    large_icons=!!(flags&BIG);
    row_height=line_height;
    if (row_height<(large_icons?32:18)) row_height=large_icons?32:18;
    if (row_height<(int)font_size) row_height=font_size;
    prepare_font();
    unsigned limit=pane_track(panes).limit;
    if (panes->first>limit) panes->first=limit;
    move_selection(panes,0);
}
static void load_settings(void) { apply_settings(settings); }
static unsigned pending,new_font,new_height;
static void begin_options(void) {
    choice=0;pending=settings;new_font=font_size;new_height=line_height;
    begin_edit(default_path,0);
    dialog=OPTIONS;
}
static struct {
    unsigned work,paper,ink,edge,pressed,button,wave,focus,selected,odd,line,slider,shadow;
    int dark;
} colors;
static void set_colors(void) {
    unsigned sc[10];
    colors.work=0xddd7cf;colors.edge=EDGE;colors.pressed=0xb5d9ed;colors.button=0xf3efe9;
    colors.paper=PAPER;colors.ink=INK;colors.wave=0x00699c;colors.focus=0x92b1d9;
    colors.selected=INK;colors.odd=0xf4f5f5;colors.line=0xddd7cf;colors.slider=0xcdcfcf;
    colors.shadow=0xbdb8b1;colors.dark=0;
    if (OS(SYS_SYSTEM,120,sc,sizeof sc,0)!=sizeof sc) return;
    unsigned work=sc[5],r=work>>16&255,g=work>>8&255,b=work&255;
    colors.work=work;
    colors.shadow=mix(0,work,35);
    if (r*r+g*g+b*b>=195*195) return;
    colors.dark=1;
    colors.paper=work;colors.ink=sc[8];colors.line=colors.edge=sc[9];
    colors.wave=mix(sc[9],work,65);
    colors.pressed=colors.focus=sc[6]==work?sc[9]:sc[6];
    colors.button=mix(sc[3],work,55);
    colors.selected=sc[7];
    colors.odd=mix(0xffffff,work,15);
    colors.slider=mix(0xced0d0,work,35);
}
