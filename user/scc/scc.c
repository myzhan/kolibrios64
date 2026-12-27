// Workbench layout and shortcuts from programs/develop/scc/SCC.ASM.
#include "compiler.c"

static char directory[PATH_SIZE],filename[PATH_SIZE];
static int focus,replace_field;

enum { KEY=1, POINTER=2, CLOSE=16, REDRAW=2048 };
enum { BUILD=2, PATH_FIELD, FILE_FIELD, RUN };
typedef struct {
    int x,y,w,h,id;
    char label[12];
} Button;

static const Button buttons[]={
    {10,14,66,23,PATH_FIELD,"Path ->"},
    {10,44,66,23,FILE_FIELD,"File ->"},
    {476,14,114,24,BUILD,"F5 Compile"},
    {476,44,114,24,RUN,"F6 Run"}
};
#define BUTTON_COUNT (sizeof(buttons)/sizeof(buttons[0]))

static void bar(int x,int y,int w,int h,unsigned color) {
    os(SYSTEM,157,(x<<16)|w,(y<<16)|h,color);
}
static void text(int x,int y,unsigned color,const char *s) {
    if (*s) scc_sys(SYSTEM,159,(x<<16)|y,0x10000000|color,(long)s,length(s),0);
}
static void draw_button(const Button *b) {
    int x=b->x,y=b->y,w=b->w,h=b->h;
    unsigned bg=b->id==RUN && !compiled ? 0x454b57 : 0x6688dd;
    bar(x,y,w,h,bg);
    bar(x,y,w,1,0xffffff);
    bar(x,y+1,1,h-2,0xffffff);
    bar(x+w-1,y+1,1,h-1,0x808080);
    bar(x,y+h-1,w-1,1,0x808080);
    x+=(w-(int)length(b->label)*8)/2+1;
    y+=h/2-6;
    unsigned shadow=0;
    for (int bit=0;bit<24;bit+=8) shadow|=(((bg>>bit)&255)*230/255)<<bit;
    text(x+1,y+1,shadow,b->label);
    text(x,y,0xffffff,b->label);
}
static void draw_field(int index,const char *s) {
    int y=14+index*30,n=(int)length(s);
    bar(78,y,388,24,0);
    bar(78,y+23,388,1,index==focus ? 0x00ffff : 0x999999);
    if (n>47) s+=n-47;
    text(84,y+4,0x00ffff,s);
}
static void draw(void) {
    bar(0,0,600,316,0x20242b);
    for (unsigned i=0;i<BUTTON_COUNT;++i) draw_button(&buttons[i]);
    draw_field(0,directory);
    draw_field(1,filename);
    bar(10,80,580,204,0x303030);
    for (int i=0;i<=row;i++) text(16,86+i*16,0xffffff,log_lines[i]);
    text(10,292,0xa4c7ea,"Tab selects a field   Enter compiles   Ctrl+A replaces   Esc closes");
}
static void build(void) {
    input[0]=output[0]=command[0]=0;
    row=col=compiled=0;
    for (int i=0;i<12;i++) log_lines[i][0]=0;
    verbose=1;
    int len=(int)length(directory);
    if (!*filename || !append(input,directory,PATH_SIZE) ||
        (len && input[len-1]!='/' && !append(input,"/",PATH_SIZE)) ||
        !append(input,filename,PATH_SIZE)) {
        error_msg("invalid input path");
        return;
    }
    compile();
}
static int click(void) {
    Result mouse=scc_sys(3,0x434c4e54,0,0,0,0,0);
    if (!(mouse.extra&0x100)) return 0;
    int x=(unsigned short)mouse.value,y=(unsigned short)(mouse.value>>16);
    if (x>=78 && x<466 && y>=14 && y<68) return y<42 ? PATH_FIELD : FILE_FIELD;
    for (unsigned i=0;i<BUTTON_COUNT;++i) {
        const Button *b=&buttons[i];
        if (x>=b->x && x<b->x+b->w && y>=b->y && y<b->y+b->h) return b->id;
    }
    return 0;
}
static int workbench(void) {
    const char *title="Small C compiler for KolibriOS64";
    if (os(SYSTEM,31,(316<<16)|600,(170<<16)|192,0)<0) return 1;
    os(SYSTEM,35,title,length(title),0);
    *put(directory,"/KOLIBRIOS/DEVELOP/SCC/EXAMPLE/")=0;
    *put(filename,"EXAMPLE")=0;
    replace_field=1;
    report("Small C for KolibriOS64\r\n");
    report("Copyright 1982-1998 J. E. Hendrix, H T Walheim\r\n");
    report("KolibriOS port 2008 - jacekm.pl@gmail.com\r\n\r\n");
    report("Press F5 to build the original example.");
    draw();
    for (;;) {
        long event=os(15,KEY|POINTER|CLOSE|REDRAW,-1,0,0);
        if (event<0 || (event&CLOSE)) return 0;
        int id=0;
        if (event&KEY) {
            Result key=scc_sys(2,0,0,0,0,0,0);
            int scan=key.extra&255,ascii=key.value&255;
            if (scan&128) continue;
            if (scan==1) return 0;
            if (scan==63 || scan==28) id=BUILD;
            else if (scan==64) id=RUN;
            else if (scan==15) id=focus ? PATH_FIELD : FILE_FIELD;
            else if (scan==30 && ((key.extra>>8)&4)) replace_field=1;
            else if (scan==14 || (ascii>=32 && ascii<127 && ascii!=34)) {
                char *s=focus ? filename : directory;
                int n=replace_field ? 0 : (int)length(s);
                if (scan==14) { if (n) --n; }
                else if (n<PATH_SIZE-1) s[n++]=ascii;
                s[n]=0;
                replace_field=compiled=0;
            }
        } else if (event&POINTER) id=click();
        if (id==BUILD) build();
        if (id==PATH_FIELD || id==FILE_FIELD) { focus=id-PATH_FIELD; replace_field=1; }
        if (id==RUN && compiled && os(PROCESS,SPAWN_CHECKED,output,"",0)<0)
            error_msg("cannot launch output");
        draw();
    }
}

int scc_main(const char *args) {
    attached=os(CONSOLE,2,0,0,0)==1;
    if (!attached) {
        if (!args || !*args) return workbench();
        const char *prefix="--exec /PROGRAMS/SCC.BIN ";
        if (length(args)+length(prefix)>=sizeof(command)) return 1;
        *put(put(command,prefix),args)=0;
        return os(PROCESS,SPAWN_CHECKED,"/PROGRAMS/TERM.BIN",command,0)<0;
    }
    if (!args || !*args || same(args,"-h") || same(args,"--help")) {
        report("Small C for KolibriOS64\r\nscc [-m] [-dNAME[=value]] [-I dir] [-o output.bin] source[.c]\r\n");
        return 0;
    }
    // getarg removes quoting in place. Keep the process argument block intact.
    char tail[sizeof(command)];
    if (length(args)>=sizeof(tail)) return error_msg("argument list too long");
    *put(tail,args)=0;
    return ask(tail) ? compile() : error_msg("usage: scc [-o output.bin] source.c");
}
