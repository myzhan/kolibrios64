/* Native port of the three Appearance pages from cmm_apps. */
#include <stdint.h>
extern long native_call(long,long,long,long,long);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
extern long load_bounded(const char *,char *,long);
extern int get_setting(const char *,const char *,char *,int,char *,int);
extern int ini_store(char *,const char *,const char *,int,const char *,int);
extern int install_skin(const char *), wait_result(long), pick_folder(char *);
extern unsigned key_event(void), click_event(void);
extern void present(int,int), draw_text(int,int,int,const char *), read_button_style(void);
extern void draw_button(unsigned *,int,int,int,int);
extern unsigned pixels[] __attribute__((visibility("hidden")));

enum { W=560, H=445, ROWS=16, LIMIT=512, PATH=4096 };
enum { SKINS, WALLS, SAVERS };
enum { PAPER=0xf0f0f0, INK=0x121212, PANEL=0xdce0e7, BLUE=0x326684, WHITE=0xffffff };
static const char ini_path[]="/SETTINGS/SYSTEM.INI";
static const char style[]="style", saver_section[]="screensaver";
static const char *const pages[]={"Skins","Wallpapers","Screensaver"};
static const char *const modes[]={"Stretch","Tiled","Auto"};
static char data[4096], (*entries)[PATH], directory[PATH], available[4097], active[PATH];
static int page, count, current, first, mode, minutes, bytes;
static const char *notice;
static unsigned colors[10], scan[1024], thumbnail[240*180];
static unsigned char record[1024];

static int length(const char *p) { int n=0; while (p[n]) ++n; return n; }
static char lower(char c) { return c>='A' && c<='Z'?c+32:c; }
static int same(const char *a,const char *b) {
    while (*a && lower(*a)==lower(*b)) {++a; ++b;}
    return lower(*a)==lower(*b);
}
static const char *leaf(const char *path) {
    const char *s=path;
    while (*path) if (*path++=='/') s=path;
    return s;
}
static char *copy(char *dest,const char *src) {
    while (*src) *dest++=*src++;
    *dest=0;
    return dest;
}
static int load_settings(void) {
    bytes=load_bounded(ini_path,data,sizeof data);
    if (bytes==-3) bytes=0;
    return bytes>=0;
}
static void get(const char *section,const char *key,char *s,int capacity) {
    if (bytes<0 || !get_setting(section,key,data,bytes,s,capacity)) *s=0;
}
static int put(const char *section,const char *key,const char *value) {
    bytes=ini_store(data,section,key,bytes,value,sizeof data);
    return bytes>=0;
}
static int commit(void) { return !OS(11,0,ini_path,data,bytes); }
static void saved(void) {
    unsigned disk[36];
    notice=(!OS(13,29,disk,0,0) && disk[3]==2)?"Saved on RAM disk until shutdown.":"Settings saved.";
}
static void append_entry(const char *base,const char *name) {
    if (count==LIMIT || length(base)+length(name)>=PATH) return;
    copy(copy(entries[count],base),name);
    if (same(entries[count],active)) current=count;
    ++count;
}
static int supported(const char *name) {
    const char *ext="";
    while (*name) if (*name++=='.') ext=name;
    if (page==SKINS) return same(ext,"skn");
    return same(ext,"png") || same(ext,"jpg") || same(ext,"jpeg") || same(ext,"bmp") ||
           same(ext,"gif") || same(ext,"pcx") || same(ext,"tga") || same(ext,"ppm");
}
static void scan_folder(const char *path) {
    char base[PATH+1], alias[13];
    char *end=copy(base,path);
    if (end==base) return;
    if (end[-1]!='/') copy(end,"/");
    long fd=OS(4,path,0,0,0);
    if (fd<0) return;
    while (count<LIMIT && OS(13,105,fd,record,sizeof record)==sizeof record) {
        if (record[0]&16) continue;
        const char *name=(const char *)record+32;
        if (!*name) {
            int n=0;
            for (int i=16;i<27;i++) {
                if (record[i]==' ') continue;
                if (i==24) alias[n++]='.';
                alias[n++]=record[i];
            }
            alias[n]=0;
            name=alias;
        }
        if (supported(name)) append_entry(base,name);
    }
    OS(6,fd,0,0,0);
}
static void preview(void) {
    for (int y=0;y<180;y++) {
        if (OS(13,126,scan,y*768/180,sizeof scan)<0) return;
        for (int x=0;x<240;x++) thumbnail[240*y+x]=scan[x*1024/240];
    }
}
static void select_page(int p) {
    page=p;
    current=first=count=0;
    notice="";
    load_settings();
    if (p==SAVERS) {
        char value[12];
        get(saver_section,"program",active,sizeof active);
        get(saver_section,"timeout",value,sizeof value);
        minutes=0;
        for (int i=0;value[i];i++) {
            if (value[i]<'0'||value[i]>'9'||minutes>90) {minutes=0; break;}
            minutes=minutes*10+value[i]-'0';
        }
        if (!minutes || minutes>90) minutes=10;
        get(saver_section,"available",available,sizeof available);
        if (!*available) copy(available,"3d/crownscr|demos/web|demos/zeroline|demos/spiral");
        append_entry("","");
        for (int i=length(available);i>=0;i--) {
            if (i && available[i-1]!='|') continue;
            char *item=available+i;
            if (*item) append_entry(*item=='/'?"":"/sys/",item);
            if (i) available[i-1]=0;
        }
    } else {
        char fallback[PATH];
        get(style,p==SKINS?"default_skin":"default_wallp",fallback,sizeof fallback);
        get(style,p==SKINS?"skin":"bg_param",active,sizeof active);
        if (p==WALLS && *active=='\\' && length(active)>=4) {
            mode=lower(active[1])=='t';
            copy(active,active+4);
        }
        append_entry("",*fallback=='/'?fallback:p==SKINS?"/SYS/DEFAULT.SKN":"/SYS/HOME.PNG");
        scan_folder(p==SKINS?"/KOLIBRIOS/RES/SKINS":directory);
        if (*active=='/' && !current && !same(entries[0],active)) append_entry("",active);
        if (p==WALLS) preview();
    }
    if (current>=ROWS) first=current-ROWS+1;
}
static void apply(void) {
    const char *file=entries[current];
    notice="Could not save settings.";
    if (page==SKINS) {
        if (install_skin(file)) {notice="Cannot load skin.";return;}
        if (load_settings() && put(style,"skin",file) && commit()) saved();
    } else if (page==WALLS) {
        char arg[PATH];
        if (length(file)+3>=PATH) { notice="Path too long for KIV."; return; }
        const char *name=leaf(file);
        int tile=!current || mode==1 || (mode==2 && name[0]=='T' && name[1]=='_');
        copy(copy(arg,tile?"\\t ":"\\s "),file);
        long pid=OS(10,26,"/sys/media/kiv",arg,0);
        if (pid<=0 || wait_result(pid)) notice="Could not apply or save the wallpaper.";
        else saved();
        preview();
    } else {
        char number[3];
        int i=0;
        if (minutes>=10) number[i++]='0'+minutes/10;
        number[i++]='0'+minutes%10;
        number[i]=0;
        if (load_settings() && put(saver_section,"program",file) && put(saver_section,"timeout",number) &&
            commit() && !OS(13,125,0,0,0)) saved();
    }
}
static void open_item(void) {
    const char *file=entries[current];
    if (page==SAVERS && !current) return;
    long pid=OS(10,26,page==SKINS?"/sys/skincfg":page==WALLS?"/sys/media/kiv":file,
                page==SAVERS?"@ss":file,0);
    if (pid<=0) notice="Cannot open selection.";
}
static void box(int x,int y,int w,int h,unsigned color) {
    for (int j=y;j<y+h;j++)
        for (int i=x;i<x+w;i++) pixels[j*W+i]=color;
}
static void button(int x,int y,int w,const char *label,int selected) {
    draw_button(pixels+y*W+x,0,w,selected?BLUE:PANEL,28);
    draw_text(x+(w-length(label)*8)/2,y+6,selected?WHITE:INK,label);
}
static void draw(void) {
    read_button_style();
    box(0,0,W,H,PAPER);
    for (int i=0;i<3;i++) button(8+i*182,8,178,pages[i],page==SKINS+i);
    box(8,50,260,354,WHITE);
    for (int i=first;i<count && i<first+ROWS;i++) {
        int y=51+(i-first)*22;
        if (current==i) box(9,y,258,22,BLUE);
        const char *s=i?leaf(entries[i]):page==SAVERS?"[Disable]":"[Default]";
        char name[31];
        int n=0;
        while (n<30 && s[n]) {name[n]=s[n];n++;}
        name[n]=0;
        draw_text(16,y+3,current==i?WHITE:INK,name);
    }
    if (page==SKINS) {
        OS(13,120,colors,sizeof colors,0);
        draw_text(292,56,INK,"Components Preview");
        box(292,86,240,134,colors[0]);
        box(294,88,236,26,colors[1]);
        draw_text(302,93,colors[4],"Window");
        box(294,114,236,104,colors[5]);
        draw_text(304,130,colors[8],"Window text");
        draw_button(pixels+166*W+304,0,104,colors[6],28);
        draw_text(332,172,colors[7],"Button");
        button(292,244,240,"Skin Config",0);
    } else if (page==WALLS) {
        for (int y=0;y<180;y++) for (int x=0;x<240;x++)
            pixels[(50+y)*W+292+x]=thumbnail[y*240+x];
        draw_text(292,242,INK,"Picture Mode");
        for (int i=0;i<3;i++) button(292+81*i,264,78,modes[i],mode==i);
        button(292,304,240,"Select folder",0);
        button(292,344,240,"View",0);
    } else {
        char number[3]={'0'+minutes/10,'0'+minutes%10,0};
        draw_text(292,56,INK,"Wait in minutes");
        draw_text(486,56,INK,number);
        box(292,91,240,6,0xaaaaaa);
        box(292+(minutes-1)*228/89,84,12,20,BLUE);
        button(292,128,112,"View",0);
        button(420,128,112,"Set",0);
    }
    draw_text(12,416,INK,notice);
    present(W,H);
}
static void choose(int index) {
    if (index<0 || index>=count) return;
    current=index;
    if (current<first) first=current;
    if (current>=first+ROWS) first=current-ROWS+1;
    notice="";
    if (page!=SAVERS) apply();
}
static void click(unsigned x,unsigned y) {
    if (y>=8 && y<36 && x>=8 && x<554) {select_page(SKINS+(x-8)/182);return;}
    if (x>=8 && x<268 && y>=51 && y<403) {choose(first+(y-51)/22);return;}
    if (x<292 || x>=532) return;
    if (page==SKINS && y>=244 && y<272) open_item();
    if (page==WALLS) {
        if (y>=264 && y<292) {mode=(x-292)/81;apply();}
        if (y>=304 && y<332 && pick_folder(directory)) select_page(WALLS);
        if (y>=344 && y<372) open_item();
    }
    if (page==SAVERS) {
        if (y>=80 && y<110) minutes=1+(x-292)*89/239;
        if (y>=128 && y<156) {
            if (x<404) open_item();
            if (x>=420) apply();
        }
    }
}
void appearance_main(void) {
    long base=OS(13,57,LIMIT*sizeof(*entries),0,0);
    if (base<=0) return;
    entries=(char (*)[PATH])base;
    copy(directory,"/KOLIBRIOS/RES/WALLPAPERS");
    mode=2;
    select_page(SKINS);
    for (;;) {
        draw();
        long e=OS(15,1|2|8|16|2048,-1,0,0);
        if (e<0 || (e&16)) return;
        if (e&1) {
            unsigned k=key_event()>>8;
            if (k==1) return;
            if (k>=59 && k<=61) select_page(SKINS+k-59);
            if (k==15) select_page(page==SAVERS?SKINS:page+1);
            if (k==0x148) choose(current-1);
            if (k==0x150) choose(current+1);
            if (k==0x147) choose(0);
            if (k==0x14f) choose(count-1);
            if (k==0x14b && minutes>1) minutes--;
            if (k==0x14d && minutes<90) minutes++;
            if (k==28) apply();
            if (k==57) open_item();
        }
        if (e&2) {
            unsigned p=click_event();
            if (p!=~0u) click(p&65535,p>>16);
        }
        if (e&8) {
            long steps=OS(13,50,0,0,0);
            if (steps) choose(current+(steps>0?-1:1));
        }
    }
}
