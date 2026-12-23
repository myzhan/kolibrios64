// Host adapter appended to the same translation unit as the native port.
// Use the original packs, and exercise every starting position in all directions.
extern "C" {
void *fopen(const char *, const char *);
unsigned long fread(void *, unsigned long, unsigned long, void *);
int fclose(void *);
int puts(const char *);
void exit(int) __attribute__((noreturn));
}
static void require(bool ok) { if(!ok) __builtin_trap(); }
alignas(16) static Byte arena[3*1024*1024];
long native_call(long id,long op,long a,long,long) {
    if(id==13 && op==57 && a==sizeof arena) return (long)arena;
    require(id==15 && op==0);
    return 0;
}
long load_bounded(const char *path,void *buf,unsigned long limit) {
    const char *name=path;
    while(*path) { if(*path=='/') name=path+1; ++path; }
    char file[32]={};
    for(int i=0;name[i];i++) file[i]=(name[i]>='A' && name[i]<='Z')?name[i]+32:name[i];
    void *fp=fopen(file,"rb");
    require(fp);
    long n=fread(buf,1,limit,fp);
    fclose(fp);
    return n;
}
int di(double d) { return (int)__builtin_nearbyint(d); }
void message(const char*) {}
void present(int w,int h) { require(w==384 && h==384); }
int click_event() { return -1; }
int key_event() { return 0; }
int wait_event() {
    require(levelCount==48 && gameMode==MODE_MENU);
    key_press(13);
    require(gameMode==MODE_LEVELS);
    key_press(184);
    require(levelPage==1 && levelIndex==30);
    key_press(183);
    require(levelPage==0 && levelIndex==0);
    int keys[]={176,177,178,179};
    for(int i=0;i<levelCount;i++) {
        for(int key:keys) {
            gameMode=MODE_GAME;
            openLevel(i);
            require(levels[i].fileds[player.position.Y][player.position.X]==FIELD_HERO);
            key_press(key);
            key_press(32);
            key_press(key);
            require((unsigned)player.position.X<16 && (unsigned)player.position.Y<16);
        }
    }
    puts("PASS Laser Tank 48 boards, page selection, four starting directions, shots and moves");
    exit(0);
}
int main() { laser_main(); return 1; }
