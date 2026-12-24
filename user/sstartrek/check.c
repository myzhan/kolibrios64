// Run the K64 adapters and the complete game against a deterministic console.
#define SST_HOST
#include "sstartrek.c"
extern long write(int, const void *, usize);
extern _Noreturn void _Exit(int);
#define require(test) do { if (!(test)) { write(2,#test "\n",sizeof(#test)); _Exit(1); } } while(0)

static const char *keys;
static char transcript[65536], saved[8192];
static usize printed, saved_size;
unsigned system_seed(void) { return 123456; }
unsigned system_clock(int id) { return id ? 0x123000 : (2026<<16)+0x0c01; }
long read_key(unsigned char *c) {
    if (!*keys) { write(2,transcript,printed); _Exit(2); }
    *c=*keys++;
    return 1;
}
_Noreturn void game_exit(int code) { _Exit(code+3); }
long console_out(const char *p,usize n) {
    if (n>23) n=23;
    require(printed+n<sizeof transcript);
    for (usize i=0;i<n;i++) transcript[printed++]=p[i];
    return n;
}
long save_output(const char *path,const void *p,usize n) {
    require(!strcmp(path,"test.trk") && n<=sizeof saved);
    saved_size=n;
    for (usize i=0;i<n;i++) saved[i]=((const char *)p)[i];
    return n;
}
long load_bounded(const char *path,void *p,usize cap) {
    if (strcmp(path,"test.trk") || saved_size>cap) return -1;
    for (usize i=0;i<saved_size;i++) ((char *)p)[i]=saved[i];
    return saved_size;
}
int main(void) {
    keys="regular short novice abc\nSRSCAN\nlrs\nchart\ncommands\nscore\nhelp warp\n"
         "\n\n\nfreeze test\nquit\ny\nfrozen test\nstatus\nquit\nn\n";
    require(sst_run(NULL)==0);
    require(strstr(transcript,"-SUPER- STAR TREK"));
    require(strstr(transcript,"Torpedoes     10"));
    require(strstr(transcript,"TOTAL SCORE"));
    require(strstr(transcript,"Mnemonic:  WARP"));
    require(strstr(transcript,"thawed"));
    require(saved_size && !strcmp(passwd,"abc"));
    require(quadx>=1 && quadx<=8 && quady>=1 && quady<=8);
    require(quad[sectx][secty]==IHE);
    require(strstr(transcript,"Great Bird"));
    // A targeted hit must remove just the enemy and leave torpedoes intact.
    linecount=0;
    alldone=0;
    nenhere=klhere=1;
    kx[1]=1;
    ky[1]=sectx==1 && secty==1 ? 2 : 1;
    quad[1][ky[1]]=IHK;
    kpower[1]=20;
    kdist[1]=1;
    d.remkl=2;
    d.killk=0;
    d.galaxy[quadx][quady]=105;
    double hits[2]={0,100};
    hittem(hits);
    require(!nenhere && !klhere && d.killk==1 && d.remkl==1 && torps==10);
    require(d.galaxy[quadx][quady]==5);
    // Neither a flipped byte nor a short file may partially restore state.
    for (int i=0;i<2;i++) {
        if (i) saved_size--;
        saved[16]^=1;
        keys="test\n";
        chew();
        thaw();
        require(!*passwd && d.killk==1 && d.remkl==1);
    }
    require(strstr(transcript,"Invalid or damaged game file."));
    return 0;
}
