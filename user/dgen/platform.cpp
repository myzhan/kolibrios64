// DGen 1.33 native AMD64 platform adapter for KolibriOS64.
#include "md.h"
#include "romload.h"
#include "rc-vars.h"

extern "C" long native_call(long,long,long,long,long,long = 0);
extern "C" unsigned clock_ticks();
extern "C" int key_event();
extern "C" long load_bounded(const char *,void *,unsigned long);

struct stream { const char *path; };
FILE *debug_log;
intptr_t dgen_volume=100;
static int output_level=100;
static constexpr unsigned max_rom=8*1024*1024, heap_bytes=max_rom+5*1024*1024;
struct Block { Block *next; unsigned n,busy; };
static Block *heap;

void *malloc(size_t n) {
    if(!n || n>heap_bytes) return nullptr;
    n=(n+15)&~15ul;
    for(Block *b=heap;b;b=b->next) {
        if(b->busy) continue;
        while(b->next && !b->next->busy) {
            b->n+=sizeof(Block)+b->next->n;
            b->next=b->next->next;
        }
        if(b->n<n) continue;
        if(b->n>n+sizeof(Block)) {
            auto tail=(Block *)((char *)(b+1)+n);
            *tail={b->next,unsigned(b->n-n-sizeof(Block)),0};
            b->n=n;
            b->next=tail;
        }
        b->busy=1;
        return b+1;
    }
    return nullptr;
}
void *calloc(size_t count,size_t n) {
    if(!count || n>heap_bytes/count) return nullptr;
    void *p=malloc(count*n);
    return p?memset(p,0,count*n):nullptr;
}
void free(void *p) { if(p) ((Block *)p)[-1].busy=0; }
void *operator new(size_t,void *p) noexcept { return p; }
void abort() { native_call(0,1,0,0,0); __builtin_unreachable(); }
int abs(int x) {return x<0?-x:x;}
int isprint(int x) {return x>=32 && x<127;}
int toupper(int x) {return x>='a' && x<='z'?x-32:x;}
int fprintf(FILE *,const char *,...) {return 0;}
int snprintf(char *dest,size_t n,const char *fmt,...) {
    // md::load only formats the cartridge basename with "%s".
    va_list ap;
    va_start(ap,fmt);
    auto text=va_arg(ap,const char *);
    va_end(ap);
    size_t len=strlen(text);
    if(n) {
        size_t size=len<n?len:n-1;
        memcpy(dest,text,size);
        dest[size]=0;
    }
    return int(len);
}
size_t fread(void *p,size_t n,size_t count,FILE *f) {
    return count==1 && load_bounded(f->path,p,n)==(long)n;
}
size_t fwrite(const void *p,size_t n,size_t count,FILE *f) {
    return count==1 && native_call(11,0,(long)f->path,(long)p,n)>=0;
}
const char *dgen_basename(const char *p) {
    const char *base=p;
    for(;*p;p++) if(*p=='/') base=p+1;
    return base;
}
uint8_t *load_rom(size_t *len,const char *name) {
    auto rom=(uint8_t *)malloc(max_rom+512);
    if(!rom) return nullptr;
    long got=load_bounded(name,rom,max_rom+512);
    if(got<512 || (got&1)) { free(rom); return nullptr; }
    size_t size=got;
    #include "smd.inc"
    if(size>max_rom) { free(rom); return nullptr; }
    // The 68K fast memory map can only address 24-bit SRAM ranges.
    if(rom[0x1b0]=='R' && rom[0x1b1]=='A') {
        uint32_t first,last;
        memcpy(&first,rom+0x1b4,4); memcpy(&last,rom+0x1b8,4);
        first=__builtin_bswap32(first); last=__builtin_bswap32(last);
        if(last<first || last>=0x1000000 || last-first>=0x100000) {
            free(rom); return nullptr;
        }
    }
    *len=size;
    return rom;
}
void unload_rom(uint8_t *rom) {free(rom);}

static void caption(const char *title) {
    native_call(13,35,(long)title,strlen(title),0);
}
static void report(const char *text) {
    caption(text);
    native_call(15,1|16,300,0,0);
}
#include "controls.h"

static void loop(md *m,bool pal,char *slot) {
    const int hz=pal?50:60, height=pal?240:224;
    bmap screen={(uint8_t *)calloc(336*256,4),336,height+16,336*4,32};
    auto pixels=(unsigned *)calloc(640*height*2,4);
    int16_t audio[1920];
    sndinfo sound={audio,unsigned(48000/hz)};
    if(!screen.data || !pixels) return;
    if(native_call(13,31,640|(height*2<<16),192|(120<<16),0)<0) return;
    char *digit=slot+strlen(slot)-1;
    stream gst={slot};
    Settings settings;
    settings.load();
    output_level=settings.config.volume;
    bool paused=false;
    unsigned start=clock_ticks(),step=0;
    while(true) {
        unsigned now=clock_ticks();
        int delay=int(start+step/hz-now);
        long events=native_call(15,1|16|(1<<25),paused?-1:(delay>0?delay:0),0,0);
        if(events<0 || (events&16)) break;
        if(events&(1<<25)) m->pad[0]=m->pad[1]=MD_PAD_UNTOUCHED;
        if(events&1) {
            int scan=(key_event()>>8)&511;
            settings.config.event(m,scan&0x17f,!(scan&128));
            if(scan==62) {
                m->pad[0]=m->pad[1]=MD_PAD_UNTOUCHED;
                native_call(13,81,0,0,0);
                auto menu=(unsigned *)malloc(640*height*2*4);
                if(!menu) continue;
                bool resume=configure(settings,menu,2*height);
                free(menu);
                if(!resume) break;
                if(paused) native_call(1,(long)pixels,192,224,640,2*height);
                start=clock_ticks(); step=0;
            }
            if(scan==1) break;
            if(scan==15) { m->reset(); paused=false; caption("DGen 1.33"); }
            if(scan==44) {
                paused=!paused;
                caption(paused?"DGen 1.33 - Paused":"DGen 1.33");
                native_call(13,81,0,0,0);
                start=clock_ticks(); step=0;
            }
            if(scan>=2 && scan<=11) *digit='0'+(scan-1)%10;
            if(scan==65) *digit=*digit=='0'?'9':*digit-1;
            if(scan==66) *digit=*digit=='9'?'0':*digit+1;
            if(scan==59) m->fix_rom_checksum();
            if(scan==60) caption(m->export_gst(&gst)?"DGen - Save failed":"DGen - Saved");
            if(scan==61) caption(m->import_gst(&gst)?"DGen - Load failed":"DGen - Loaded");
            if(scan==12) output_level=output_level>=5?output_level-5:0;
            if(scan==13) output_level=output_level<=95?output_level+5:100;
        }
        if(paused) continue;
        now=clock_ticks();
        int late=int(now-start-step/hz);
        if(late<0) continue;
        if(late>10 || step>=600000) {start=now;step=0;}
        m->one_frame(&screen,nullptr,&sound);
        step+=100;
        // Apply the volume to the complete PSG, DAC and FM mix.
        if(output_level!=100)
            for(unsigned i=0;i<sound.len*2;i++) audio[i]=audio[i]*output_level/100;
        if(native_call(13,62,0,0,0)<4) native_call(13,61,(long)audio,sound.len*4,2);
        // DGen's rasterizer keeps eight scanlines and 16 bytes of padding.
        for(int y=0;y<height;y++) {
            auto src=(unsigned *)(screen.data+(y+8)*screen.pitch+16);
            unsigned *row=pixels+1280*y;
            for(int x=0;x<320;x++) row[2*x]=row[2*x+1]=src[x];
            memcpy(row+640,row,640*4);
        }
        native_call(1,(long)pixels,192,224,640,2*height);
    }
    native_call(13,81,0,0,0);
}
extern "C" void dgen_main(const char *args) {
    long base=native_call(13,57,heap_bytes,0,0);
    if(base<=0) return;
    heap=(Block *)base;
    *heap={nullptr,unsigned(heap_bytes-sizeof *heap),0};
    native_call(13,72,1,0,0);
    caption("DGen 1.33");
    if(!args || !*args) args="/KOLIBRIOS/EMUL/DGEN/TEST ROM.GEN";
    while(*args==' ') args++;
    if(*args=='"') args++;
    char path[1024];
    unsigned len=0;
    while(*args && *args!='"' && len+6<sizeof path) path[len++]=*args++;
    if(!len || (*args && *args!='"')) return;
    path[len]=0;
    auto m=new(calloc(1,sizeof(md))) md(false,'U');
    if(!m->okay() || m->load(path)) { report("DGen - Invalid cartridge"); return; }
    bool pal=m->cart_head.countries[0]=='E';
    if(pal) {
        m->region='E';
        m->pal=true;
        m->init_pal();
        m->init_sound();
        m->reset();
    }
    memcpy(path+len,".srm",5);
    stream sram={path};
    if(m->has_save_ram()) m->get_save_ram(&sram);
    memcpy(path+len,".gs0",5);
    loop(m,pal,path);
    memcpy(path+len,".srm",5);
    if(m->has_save_ram()) m->put_save_ram(&sram);
    m->~md();
}
