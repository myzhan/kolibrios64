// Native keyboard bridge for DGen. Defaults and key names come from the
// upstream rc-vars.h and rc.cpp. Keep E0 separate from the break flag.
struct KeyName { const char *name; int key; };
struct Binding { const char *field; int key; };
#include "bindings.h"

struct Controls {
    int code[24];
    int volume;
    void reset() {
        for(int i=0;i<24;i++) code[i]=defaults[i].key;
        volume=100;
    }
    void event(md *m,int key,bool down) const {
        static const int masks[]={MD_UP_MASK,MD_DOWN_MASK,MD_LEFT_MASK,MD_RIGHT_MASK,
                                   MD_A_MASK,MD_B_MASK,MD_C_MASK,MD_X_MASK,MD_Y_MASK,
                                   MD_Z_MASK,MD_MODE_MASK,MD_START_MASK};
        for(int i=0;i<24;i++) if(code[i]==key) {
            if(down) m->pad[i/12]&=~masks[i%12];
            else m->pad[i/12]|=masks[i%12];
        }
    }
};

static const char rc_path[]="/SETTINGS/DGENRC";
static bool same(const char *a,const char *b) {
    while(*a && toupper(*a)==toupper(*b)) {a++;b++;}
    return *a==*b;
}
static const char *name_for(int code) {
    for(auto entry:names) if(entry.key==code) return entry.name;
    return nullptr;
}
static bool reserved(int code) {
    // The emulator shortcuts must remain usable while playing.
    return (code>=1 && code<=13) || code==15 || code==44 ||
           (code>=59 && code<=62) || code==65 || code==66;
}
static char *trim(char *s) {
    while(*s==' ' || *s=='\t') s++;
    char *end=s+strlen(s);
    while(end>s && (end[-1]==' ' || end[-1]=='\t' || end[-1]=='\r')) *--end=0;
    return s;
}
static bool parse_setting(char *line,Controls &config) {
    char *p=line;
    while(*p && *p!='=' && *p!='#') p++;
    if(*p!='=') return false;
    *p++=0;
    const char *field=trim(line);
    char *end=p;
    while(*end && *end!='#') end++;
    *end=0;
    char *value=trim(p);
    size_t n=strlen(value);
    if(n>=2 && *value=='"' && value[n-1]=='"') {
        value[n-1]=0;
        value++;
    }
    if(same(field,"int_volume")) {
        int level=0;
        if(!*value) return false;
        for(;*value;value++) {
            if(*value<'0' || *value>'9') return false;
            level=level*10+*value-'0';
            if(level>100) return false;
        }
        config.volume=level;
        return true;
    }
    for(int i=0;i<24;i++) if(same(defaults[i].field,field)) {
        for(auto entry:names) if(same(value,entry.name) && !reserved(entry.key)) {
            config.code[i]=entry.key;
            return true;
        }
    }
    return false;
}

struct Settings {
    static constexpr int capacity=16384;
    char input[capacity+1],output[capacity+1];
    int kept;
    bool writable;
    Controls config;

    void load() {
        config.reset();
        kept=0;
        long size=load_bounded(rc_path,input,capacity);
        // Never replace an unreadable or over-limit user's configuration.
        writable=size>=0 || size==-3;
        for(long first=0;first<size;) {
            long end=first;
            while(end<size && input[end]!='\n') end++;
            long n=end-first;
            memcpy(output,input+first,n);
            output[n]=0;
            if((long)strlen(output)!=n) { writable=false; break; }
            if(!parse_setting(output,config)) {
                for(long i=0;i<n;i++) input[kept+i]=input[first+i];
                kept+=n;
                input[kept++]='\n';
            }
            first=end+1;
        }
    }

    bool save(Controls &edited) {
        if(!writable || capacity-kept<1024) return false;
        // Preserve comments and fields belonging to other DGen interfaces.
        memcpy(output,input,kept);
        int n=kept;
        auto append=[&](const char *s) {while(*s) output[n++]=*s++;};
        for(int i=0;i<24;i++) {
            append(defaults[i].field);
            append(" = ");
            append(name_for(edited.code[i]));
            append("\n");
        }
        append("int_volume = ");
        if(edited.volume==100) output[n++]='1';
        if(edited.volume>=10) output[n++]='0'+edited.volume/10%10;
        output[n++]='0'+edited.volume%10;
        output[n++]='\n';
        if(native_call(11,0,(long)rc_path,(long)output,n)<0) return false;
        config=edited;
        return true;
    }
};

extern "C" const unsigned char *glyphs();
static void rect(unsigned *pixels,int x,int y,int w,int h,unsigned color) {
    for(int i=0;i<h;i++) for(int j=0;j<w;j++) pixels[(y+i)*640+x+j]=color;
}
static void label(unsigned *pixels,int x,int y,const char *s,unsigned color,int scale=2) {
    auto font=glyphs();
    for(;*s;s++,x+=6*scale) {
        const unsigned char *glyph=font+(unsigned char)*s*9;
        for(int row=0;row<9;row++) for(int col=0;col<6;col++)
            if(glyph[row]&(1<<col))
                rect(pixels,x+col*scale,y+row*scale,scale,scale,color);
    }
}
static void panel(unsigned *pixels,int h,const Controls &working,int selected,bool capture,
                  const char *notice) {
    static const char *actions[]={"Up","Down","Left","Right","A","B","C","X","Y","Z","Mode","Start"};
    const unsigned ink=0xe9edf2, accent=0x69e2ce;
    rect(pixels,0,0,640,h,0x122033);
    label(pixels,28,16,"DGen 1.33",accent);
    label(pixels,204,16,"Player 1",ink);
    label(pixels,416,16,"Player 2",ink);
    for(int i=0;i<12;i++) {
        int y=54+24*i;
        if(!(i&1)) rect(pixels,18,y-3,604,24,0x192b40);
        label(pixels,28,y,actions[i],selected%12==i?accent:ink);
        for(int pad=0;pad<2;pad++) {
            int x=204+pad*212, j=12*pad+i;
            bool active=j==selected;
            if(active) rect(pixels,x-8,y-3,192,24,capture?0xf8c674:accent);
            label(pixels,x,y,active && capture?"Press key":name_for(working.code[j]),active?0x122033:ink);
        }
    }
    char level[]="Volume   100";
    level[9]=working.volume==100?'1':' ';
    level[10]=working.volume>=10?'0'+working.volume/10%10:' ';
    level[11]='0'+working.volume%10;
    label(pixels,28,352,level,accent);
    label(pixels,204,352,"- / +  Adjust     F5  Defaults",ink);
    label(pixels,28,388,notice?notice:"Arrows  Select     Enter  Change key",notice?0xffce87:ink);
    label(pixels,28,416,"F4  Save & resume  Esc  Cancel",ink);
    native_call(1,(long)pixels,192,224,640,h);
}

// Return false for a close request, never for cancelling an edit.
static bool configure(Settings &settings,unsigned *pixels,int h) {
    Controls working=settings.config;
    working.volume=output_level;
    int selected=0;
    bool capture=false;
    const char *notice=nullptr;
    for(;;) {
        panel(pixels,h,working,selected,capture,notice);
        long e=native_call(15,1|16,-1,0,0);
        if(e<0 || (e&16)) return false;
        if(!(e&1)) continue;
        int key=(key_event()>>8)&511;
        if(!key || key&128) continue;
        notice=nullptr;
        if(capture) {
            if(key==1) {capture=false;continue;}
            if(!name_for(key) || reserved(key)) {
                notice="Reserved key. Choose another or Esc.";
                continue;
            }
            // Swap instead of silently leaving a control unbound.
            for(int i=0;i<24;i++) if(working.code[i]==key) working.code[i]=working.code[selected];
            working.code[selected]=key;
            capture=false;
        } else if(key==1) return true;
        else if(key==62) {
            if(settings.save(working)) {
                output_level=working.volume;
                return true;
            }
            notice="Cannot write /SETTINGS/DGENRC";
        } else if(key==63) working.reset();
        else if(key==328) selected=selected/12*12+(selected+11)%12;
        else if(key==336) selected=selected/12*12+(selected+1)%12;
        else if(key==331 || key==333) selected=(selected+12)%24;
        else if(key==28 || key==284) capture=true;
        else if(key==12) working.volume=working.volume>=5?working.volume-5:0;
        else if(key==13) working.volume=working.volume<=95?working.volume+5:100;
    }
}
