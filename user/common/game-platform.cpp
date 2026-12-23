/* Native drawing, events, file I/O and allocation for the original main loop. */
extern "C" void *memcpy(void *dst,const void *src,size_t n) {
    auto d=(Byte *)dst; auto s=(const Byte *)src;
    for(size_t i=0;i<n;++i) d[i]=s[i];
    return dst;
}
extern "C" void *memmove(void *dst,const void *src,size_t n) {
    if((size_t)dst<=(size_t)src) return memcpy(dst,src,n);
    auto d=(Byte *)dst; auto s=(const Byte *)src;
    while(n) { --n; d[n]=s[n]; }
    return dst;
}
extern "C" void *memset(void *dst,int v,size_t n) {
    auto d=(Byte *)dst; for(size_t i=0;i<n;++i) d[i]=v;
    return dst;
}
extern "C" size_t strlen(const char *s) { size_t n=0; while(s[n]) ++n; return n; }
extern "C" char *strcpy(char *d,const char *s) { return (char *)memcpy(d,s,strlen(s)+1); }
extern "C" char *strrchr(char *s,int c) {
    char *found=nullptr; do { if(*s==c) found=s; } while(*s++); return found;
}
struct alignas(16) Block { size_t size; Block *next; bool used; };
static Block *heap;
static void *allocate(size_t size) {
    constexpr size_t capacity=1024*1024;
    if(!heap) {
        long address=native_call(13,36,capacity,0,0);
        if(address<0) { native_call(0,1,0,0,0); __builtin_unreachable(); }
        heap=(Block *)address; heap->size=capacity-sizeof(Block);
    }
    size=(size+15)&~15UL;
    for(Block *b=heap;b;b=b->next) {
        if(b->used || b->size<size) continue;
        if(b->size>=size+sizeof(Block)+16) {
            Block *rest=(Block *)((Byte *)(b+1)+size);
            rest->size=b->size-size-sizeof(Block); rest->used=false; rest->next=b->next;
            b->size=size; b->next=rest;
        }
        b->used=true; return b+1;
    }
    native_call(0,1,0,0,0); __builtin_unreachable();
}
void *operator new(size_t n) { return allocate(n); }
void *operator new[](size_t n) { return allocate(n); }
void operator delete(void *p) noexcept {
    if(!p) return;
    ((Block *)p)[-1].used=false;
    for(Block *b=heap;b&&b->next;) {
        if(!b->used && !b->next->used) {
            b->size+=sizeof(Block)+b->next->size; b->next=b->next->next;
        } else b=b->next;
    }
}
void operator delete[](void *p) noexcept { ::operator delete(p); }
void operator delete(void *p,size_t) noexcept { ::operator delete(p); }
static void (*exit_hooks[16])();
static int hook_count;
extern "C" int atexit(void (*hook)()) {
    if(hook_count==16) return -1;
    exit_hooks[hook_count++]=hook; return 0;
}

#ifndef GAME_MEMORY_ONLY
static Dword seed;
void rtlSrand(Dword v) { seed=v?v:1; }
Dword rtlRand() {
    for(int i=0;i<32;++i) seed=(seed<<1)|__builtin_parity(seed&0x80000776u);
    return seed;
}
void rtlDebugOutString(const char *) {}
Dword kos_GetSystemClock() { return (Dword)clock_ticks(); }
void native_note() { native_call(13,42,0x33,10,0); }
long kos_FileSystemAccess(kosFileInfo *f) {
    if(f->rwMode==FO_READ) {
        long fd=native_call(4,(long)f->fileURL,0,0,0);
        if(fd<0) return fd;
        long n=native_call(5,fd,(long)f->bufferPtr,f->dataCount,0);
        native_call(6,fd,0,0,0); return n==f->dataCount?0:-1;
    }
    long result=native_call(11,6,(long)f->fileURL,0,0);
    if(result<0) return result;
    result=native_call(11,7,(long)f->bufferPtr,f->dataCount,0);
    if(result==0) result=native_call(11,8,0,0,0);
    if(result<0) native_call(11,9,0,0,0);
    return result;
}
static Dword *const framebuffer=(Dword *)0x100600000UL;
static int w,h,dirty,redraw,mode,cached_key,button_id,nb;
struct Button { int x,y,w,h,id; };
static Button buttons[12];
static void flush() { if(dirty && w && h) { present(w,h); dirty=0; } }
int kos_GetSkinHeight() { return 24; }
void kos_SetKeyboardDataMode(int m) { mode=m; }
void kos_SetWindowCaption(const char *s) {
    size_t n=strlen(s); native_call(13,35,(long)s,n>63?63:n,0);
}
static void resize(int width,int height,int left,int top) {
    width-=9; height-=kos_GetSkinHeight()+4;
    if(width==w && height==h) return;
    if(width<1 || width>GAME_MAX_W || height<1 || height>GAME_MAX_H) return;
    int pos=left+(top<<16);
    if(w) {
        long xy=native_call(13,40,0,0,0);
        if(xy>=0) pos=(int)xy-(24<<16);
    }
    w=width; h=height;
    native_call(13,31,w+(h<<16),pos,0);
}
void kos_ChangeWindow(int,int,int width,int height) { resize(width,height,100,100); redraw=1; }
void kos_DefineAndDrawWindow(int left,int top,int width,int height,int,int bg,int,int,const char *title) {
    resize(width,height,left,top);
    if(title) kos_SetWindowCaption(title);
    nb=0; kos_DrawBar(0,0,w,h,bg);
}
void kos_ProcessInfo(sProcessInfo *p,int) { p->processInfo.window_state=0; }
void kos_WindowRedrawStatus(int state) { if(state==2) flush(); }
void kos_DrawBar(int x,int y,int width,int height,Dword color) {
    int right=x+width<w?x+width:w, bottom=y+height<h?y+height:h;
    for(int j=y<0?0:y;j<bottom;++j) for(int i=x<0?0:x;i<right;++i)
        framebuffer[j*w+i]=color;
    dirty=1;
}
void kos_PutImage(const RGB *src,int width,int height,int x,int y) {
    if(x<0 || y<0 || x+width>w || y+height>h) return;
    for(int j=0;j<height;++j) for(int i=0;i<width;++i) {
        const RGB &p=*src++; framebuffer[(y+j)*w+x+i]=p.b|(p.g<<8)|(p.r<<16);
    }
    dirty=1;
}
void kos_WriteTextToWindow(int x,int y,int type,Dword ink,const char *s,int n) {
    const int step=type==0x10?8:6, rows=step==8?16:9;
    const Byte *font=glyphs()+(step==8?256*9:0);
    if(type&0x80) n=strlen(s);
    for(int k=0;k<n && s[k];++k,x+=step) {
        const Byte *ch=font+(Byte)s[k]*rows;
        for(int j=0;j<rows && y+j<h;++j) for(int i=0;i<step && x+i<w;++i)
            if(x+i>=0 && y+j>=0 && (ch[j]&(step==8?(128>>i):(1<<i))))
                framebuffer[(y+j)*w+x+i]=ink;
    }
    dirty=1;
}
static char *digits(char *s,Dword v,int pad=0) {
    char reverse[12]; int n=0;
    do { reverse[n++]='0'+v%10; v/=10; } while(v);
    while(n<pad && n<10) reverse[n++]='0';
    while(n) *s++=reverse[--n];
    *s=0; return s;
}
void kos_DisplayNumberToWindow(Dword value,Dword pad,int x,int y,Dword color,int,bool) {
    char s[12]; digits(s,value,pad); kos_WriteTextToWindow(x,y,0,color,s,strlen(s));
}
void sprintk(char *out,const PRINTK *p) {
    unsigned arg=0;
    for(const char *s=p->fmtline;*s;++s) {
        if(*s=='%' && s[1]=='U' && arg<11) { out=digits(out,p->args[arg++]); ++s; }
        else { if(*s=='%' && s[1]=='%') ++s; *out++=*s; }
    }
    *out=0;
}
void kos_DefineButton(int x,int y,int width,int height,int id,Dword color) {
    if(nb<12) buttons[nb++]={x,y,width,height,id};
    kos_DrawBar(x,y,width,height,color);
}
bool kos_GetButtonID(Dword &id) { id=button_id; return true; }
int kos_WaitForEvent(Dword timeout) {
    flush();
    if(redraw) { redraw=0; return 1; }
    long deadline=clock_ticks()+timeout;
    for(;;) {
        long delay=timeout==0xffffffffU?-1:deadline-clock_ticks();
        if(delay<0 && timeout!=0xffffffffU) delay=0;
        long got=native_call(15,3,delay,0,0);
        if(!got) return 0;
        if(got&1) {
            int k=key_event();
            if(!((k>>8)&128)) { cached_key=k; return 2; }
        }
        if(got&2) {
            int xy=click_event(),x=xy&65535,y=xy>>16;
            for(int i=0;i<nb;++i) {
                const Button &b=buttons[i];
                if(x>=b.x && y>=b.y && x<b.x+b.w && y<b.y+b.h) { button_id=b.id; return 3; }
            }
        }
        if(timeout!=0xffffffffU && clock_ticks()>=deadline) return 0;
    }
}
int kos_CheckForEvent() { return kos_WaitForEvent(0); }
bool kos_GetKey(Byte &out) {
    int k=cached_key; cached_key=0;
    if(!k) { out=0; return false; }
    out=mode==KM_SCANS?k>>8:k;
    if(mode==KM_CHARS) {
        switch(k>>8) {
        case 1: out=27; break;
        case 14: out=8; break;
        case 28: out=13; break;
        case 0x150: out=177; break;
        case 0x148: out=178; break;
        case 0x14d: out=179; break;
        case 0x14b: out=176; break;
        }
    }
    return true;
}
void kos_Pause(Dword ticks) { flush(); native_call(15,0,ticks,0,0); }
[[noreturn]] void kos_ExitApp() {
    while(hook_count) exit_hooks[--hook_count]();
    native_call(0,0,0,0,0); __builtin_unreachable();
}
#endif
