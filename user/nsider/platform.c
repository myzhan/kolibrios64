/* Platform bindings for the upstream game and drawing routines. */
extern long nsider_syscall(long,long,long,long,long,long);
extern int keyboard_sample(void);
extern long load_bounded(const char *,void *,unsigned long);
extern void *memcpy(void *,const void *,unsigned long);
#define OS(n,a,b,c,d,e) nsider_syscall(n,(long)(a),(long)(b),(long)(c),(long)(d),(long)(e))
extern long acquire_screen(void);
extern void *memset(void *,int,unsigned long);
enum { STRIPE_ROWS=32 };
static int side;
static unsigned *surface;
static void _ksys_delay(int ticks) { OS(15,0,ticks,0,0,0); }
static void upload_board(void) {
    int changed=0;
    for (int x=0;x<Width;++x) {
        unsigned *dst=surface+(x);
        for (int y=0;y<Height;++y,dst+=Width) {
            unsigned value=(unsigned)BufferDraw[x][y];
            if (!DRAW_TECH || *dst!=value) { *dst=value; changed=1; }
            BufferDraw[x][y]=GLOBAL_BACKGROUNDCOLOR;
        }
    }
    if (!changed) return;
    /* Preserve the stock 600-square playing field. Shrink it uniformly
       when the desktop is shorter, leaving the game coordinates intact. */
    unsigned *stripe=surface+Width*Height;
    for (int top=0;top<ScreenY;top+=STRIPE_ROWS) {
        int rows=ScreenY-top;
        if (rows>STRIPE_ROWS) rows=STRIPE_ROWS;
        memset(stripe,0,ScreenX*rows*sizeof(unsigned));
        for (int row=0;row<rows;++row) {
            int y=top+row-OffsetY;
            if ((unsigned)y>=(unsigned)side) continue;
            unsigned *dst=stripe+row*ScreenX+OffsetX;
            unsigned *src=surface+(y*Height/side)*Width;
            if (side==Width) memcpy(dst,src,Width*sizeof(unsigned));
            else for (int x=0;x<side;++x) dst[x]=src[x*Width/side];
        }
        if (OS(13,28,1,stripe,top,rows)<0) { GAME_TYPE=-1; return; }
    }
    if (OS(13,28,2,0,0,0)<0) GAME_TYPE=-1;
}
static long replace_file(const char *path, const void *data,unsigned n) {
    long result=OS(11,6,path,0,0,0);
    if (result<0) return result;
    result=OS(11,7,data,n,0,0);
    if (result>=0) result=OS(11,8,0,0,0,0);
    if (result<0) OS(11,9,0,0,0,0);
    return result;
}
/* The original profile interleaves each polygon size with its 9x400 tiles. */
struct __attribute__((packed)) ProfileLevel { int sides; unsigned char cells[9*LEVEL_MAXLEN]; };
static struct __attribute__((packed)) {
    char magic;
    int color,background,foreground,draw_mode;
    unsigned char unlocked;
    struct ProfileLevel levels[3];
} profile;
static const char *profile_path(void) {
    return SAVE_FOLDER_TYPE?"1:/PROFILE.BIN":"/PROFILE.BIN";
}
static void profile_message(char *message) {
    DrawText(100,300,message,GLOBAL_FRONTCOLOR);
    Update();
    _ksys_delay(200);
    MENU_SELECTED=1;
}
static void SaveData(void) {
    profile.magic='N'; profile.color=COLOR_INDEX;
    profile.background=GLOBAL_BACKGROUNDCOLOR; profile.foreground=GLOBAL_FRONTCOLOR;
    profile.draw_mode=DRAW_TECH; profile.unlocked=MAX_LEVEL;
    for (int i=0;i<3;++i) {
        profile.levels[i].sides=LevelProps[i][2];
        memcpy(profile.levels[i].cells,Levels[i],sizeof profile.levels[i].cells);
    }
    long r=replace_file(profile_path(),&profile,sizeof profile);
    profile_message(r<0?"error (cannot save data)":"saved successfully");
}
static int valid_profile(void) {
    if (profile.magic!='N' || (unsigned)profile.color>=7 || (unsigned)profile.draw_mode>1 ||
        profile.unlocked<3 || profile.unlocked>10) return 0;
    for (int i=0;i<3;++i) {
        if (profile.levels[i].sides<3 || profile.levels[i].sides>10) return 0;
        for (unsigned j=0;j<sizeof profile.levels[i].cells;++j)
            if (profile.levels[i].cells[j]>5) return 0;
    }
    return 1;
}
static void LoadData(void) {
    if (load_bounded(profile_path(),&profile,sizeof profile)!=sizeof profile || !valid_profile()) {
        profile_message("error (cannot load data)");
        return;
    }
    COLOR_INDEX=profile.color; GLOBAL_BACKGROUNDCOLOR=profile.background;
    GLOBAL_FRONTCOLOR=profile.foreground; DRAW_TECH=profile.draw_mode;
    CURRENT_LEVEL=MAX_LEVEL=profile.unlocked;
    HeroSides=LevelProps[CURRENT_LEVEL][2];
    HeroColor=RAINBOW_TABLE[COLOR_INDEX][0];
    GLOBAL_BLOCKCOLOR=RAINBOW_TABLE[COLOR_INDEX][1]; GLOBAL_BATUTCOLOR=RAINBOW_TABLE[COLOR_INDEX][2];
    GLOBAL_PITCOLOR=RAINBOW_TABLE[COLOR_INDEX][3]; GLOBAL_FLAGCOLOR=RAINBOW_TABLE[COLOR_INDEX][4];
    for (int i=0;i<3;++i) {
        LevelProps[i][2]=profile.levels[i].sides;
        memcpy(Levels[i],profile.levels[i].cells,sizeof profile.levels[i].cells);
    }
    profile_message("loaded successfully");
}
static void SaveArray(void) {
    static char output[3*9*LEVEL_MAXLEN];
    const char intro[]="unsigned char NEW_LEVEL[9][LEVEL_MAXLEN]=\n{";
    unsigned n=sizeof intro-1;
    memcpy(output,intro,n);
    for (int y=0;y<9;++y) {
        output[n++]='{';
        for (int x=0;x<LEVEL_MAXLEN;++x) {
            if (x) output[n++]=',';
            output[n++]='0'+Levels[CURRENT_LEVEL][y*LEVEL_MAXLEN+x];
        }
        output[n++]='}';
        if (y<8) output[n++]=',';
        output[n++]='\n';
    }
    output[n++]='}'; output[n++]=';';
    if (replace_file(SAVE_FOLDER_TYPE?"1:/LEVEL2D.TXT":"/LEVEL2D.TXT",output,n)<0) {
        DrawText(100,300,"error (cannot save data)",GLOBAL_FRONTCOLOR); Update(); _ksys_delay(200);
    }
}
