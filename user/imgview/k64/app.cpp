// Native ImageView. main.cpp brings in the original controls, rendering
// and Load* entry points. Formatted input uses the same classes, with
// their row buffers and file access backed by the K64 process heap.
#include "main.cpp"
#include "formats/bmp.cpp"
#include "formats/pcx.cpp"
#include "formats/tga.cpp"

static_assert(sizeof(tagBITMAPFILEHEADER)==14 && sizeof(tagBITMAPINFOHEADER)==40);
static_assert(sizeof(sTGAHeader)==18 && sizeof(PCXHeader)==70);

static int cur_image,count;
static char directory[PATH];
static int prefix;
static int length(const char *s) { int i=0; while(s[i]) ++i; return i; }
static char *copy(char *p,const char *s) { while(*s) *p++=*s++; *p=0; return p; }
static int lower(int c) { return c>='A' && c<='Z'?c+32:c; }
static int same(const char *p,const char *q) {
    while(*p && lower(*p)==lower(*q)) { ++p; ++q; }
    return !*p && !*q;
}
enum { BMP=1,TGA,PCX };
static int image_format(const char *s) {
    int n=length(s);
    if(n<5) return 0;
    s+=n-4;
    return same(s,".bmp")?BMP:same(s,".tga")?TGA:same(s,".pcx")?PCX:0;
}

// Scan in filesystem order. Keep just the requested name instead of the
// original 64 KiB directory snapshot and 8-bit file count.
static int scan(int target) {
    Byte entry[1024];
    int fd=OS(4,directory,0,0,0);
    if(fd<0) return 0;
    int i=0,selected=0;
    while(OS(13,105,fd,entry,sizeof entry)==sizeof entry) {
        if(entry[0]&16) continue;
        char *name=(char*)entry+32;
        char alias[13];
        if(!*name) {
            char *p=alias;
            for(int j=16;j<24 && entry[j]!=' ';++j) *p++=entry[j];
            if(entry[24]!=' ') *p++='.';
            for(int j=24;j<27 && entry[j]!=' ';++j) *p++=entry[j];
            *p=0;
            name=alias;
        }
        if(!image_format(name) || prefix+length(name)>=PATH) continue;
        ++i;
        if(target==i || (!target && same(params+prefix,name))) {
            if(target) copy(params+prefix,name);
            selected=i;
        }
    }
    OS(6,fd,0,0,0);
    count=i;
    cur_image=selected;
    return selected;
}
static void load_folder(const char *s) {
    if(!s || !*s || length(s)>=PATH) return;
    copy(params,s);
    prefix=0;
    for(int i=0;params[i];i++) if(params[i]=='/') prefix=i+1;
    if(!prefix) copy(directory,"/");
    else {
        for(int i=0;i<prefix;i++) directory[i]=params[i];
        directory[prefix]=0;
    }
    count=cur_image=0;
    scan(0);
}

static int reserve(long bytes) {
    bytes=(bytes+15)&~15L;
    long base=OS(13,57,bytes+4L*W*H,0,0);
    if(base<=0) return 0;
    decoded=(Byte*)base;
    frame=(Pixel*)(base+bytes);
    client_prefix=bytes;
    return 1;
}
// Validate dimensions before reserving BGRX storage. Use the same
// header in the actual decoder, even if the file changes during a read.
static bool decode(int fd, int kind) {
    Byte h[128];
    long size=OS(7,fd,0,2,0);
    int header=kind==BMP?54:kind==TGA?18:128;
    if(!kind || size<header || size>64L*1024*1024 ||
       OS(7,fd,0,0,0) || !read_exact(fd,h,header)) return false;
    int w,hgt;
    if(kind==BMP) {
        if(get16(h)!=0x4d42) return false;
        w=get32(h+18);
        hgt=get32(h+22);
        if(hgt<0 && hgt>=-MAX_SIDE) hgt=-hgt;
    } else if(kind==TGA) {
        w=get16(h+12);
        hgt=get16(h+14);
    } else {
        w=(int)get16(h+8)-get16(h+4)+1;
        hgt=(int)get16(h+10)-get16(h+6)+1;
    }
    if(w<1 || w>MAX_SIDE || hgt<1 || hgt>MAX_SIDE) return false;
    long bytes=4L*w*hgt;
    if(!reserve(bytes+(kind==BMP?0:size))) return false;
    if(kind==BMP) {
        bmp_fd=fd;
        LoadBMP(h,size);
    } else {
        Byte *filebuff=decoded+bytes;
        for(int i=0;i<header;++i) filebuff[i]=h[i];
        if(!read_exact(fd,filebuff+header,size-header)) return false;
        if(kind==TGA) LoadTGA(filebuff,size);
        else LoadPCX(filebuff,size);
        reserve(bytes);
    }
    return image_opened;
}

enum class Drag { None, Horizontal, Vertical };
static Drag drag;
static int grab;
static void open_imgfile(void) {
    drag=Drag::None;
    hscrl_value=vscrl_value=image_opened=0;
    int fd=OS(4,params,0,0,0);
    if(fd>=0) {
        image_opened=decode(fd,image_format(params));
        OS(6,fd,0,0,0);
    }
    if(!image_opened) { image_width=image_height=0; reserve(0); return; }
    // As in open_imgfile(), size the window for the file up to the
    // current logical screen. Keep the old canvas if placement fails.
    int screen=OS(13,9,0,0,0);
    int w=clamp(image_width+31,150,screen&65535);
    int h=clamp(image_height+72,136,(screen>>16)-56);
    if(w>=150 && h>=136 && (w*h<=W*H || OS(13,57,client_prefix+4L*w*h,0,0)>0)) {
        if(OS(13,31,w|(h<<16),0,0)>=0) {
            W=w; H=h; retry_resize=0;
            OS(13,99,7,0,150|(136<<16));
        }
        reserve(client_prefix);
    }
}
static void choose(const char *s) {
    if(!s || !*s || length(s)>=PATH) return;
    load_folder(s);
    open_imgfile();
}
static void navigate(int dir) {
    int next=cur_image+dir;
    if(next<1) next=count;
    if(next>count) next=1;
    if(next && scan(next)) open_imgfile();
}
static char *number(char *s,unsigned x) {
    if(x>=10) s=number(s,x/10);
    *s++='0'+x%10; *s=0;
    return s;
}
static void status(void) {
    char text[PATH+40];
    char *p=copy(text,*params?params+prefix:"Open BMP, PCX or TGA");
    if(image_opened) {
        p=number(copy(p,"... ["),cur_image);
        p=number(copy(p,"/"),count);
        copy(p,"]");
    } else if(*params) copy(p," - unsupported or damaged image");
    const Byte *font=glyphs();
    int skip=length(text)-(W-4)/6;
    p=text+(skip>0?skip:0);
    for(int x=2;*p && x<=W-6;x+=6,p++) {
        const Byte *c=font+9*(Byte)*p;
        for(int j=0;j<9;j++) for(int i=0;i<6;i++)
            if(c[j]&(1<<i)) frame[(H-12+j)*W+x+i]=0;
    }
}
// Dispatch directly from the button geometry registered by draw_window.
static void action(int id) {
    switch(id) {
        case btn_open: choose(pick_image()); break;
        case btn_prev: navigate(-1); break;
        case btn_next: navigate(1); break;
        case btn_fit: scale=!scale; break;
        case scrl_left: hscrl_value-=32; break;
        case scrl_right: hscrl_value+=32; break;
        case scrl_up: vscrl_value-=32; break;
        case scrl_down: vscrl_value+=32; break;
    }
}
static void mouse(unsigned long event) {
    int x=event&65535,y=(event>>16)&65535,buttons_down=event>>32;
    if((buttons_down&256) || !(buttons_down&1)) drag=Drag::None;
    if(x>=W || y>=H) return;
    if(buttons_down&256) {
        for(int i=0;i<button_count;i++) {
            const Button &b=buttons[i];
            if(x>=b.x && x<b.x+b.width && y>=b.y && y<b.y+b.height) {
                action(b.id);
                return;
            }
        }
        if(x>=W-16 && y>=33 && y<H-31 && vscrl_max) {
            drag=Drag::Vertical;
            grab=y-vscrl_coord_y;
        } else if(y>=H-31 && y<H-16 && x>=2 && x<W-16 && hscrl_max) {
            drag=Drag::Horizontal;
            grab=x-hscrl_coord_x;
        }
        if(grab<0 || grab>=35) grab=17;
    }
    if(drag==Drag::Vertical) {
        int travel=vscrl_coord_max-vscrl_coord_min-35;
        vscrl_value=clamp(y-vscrl_coord_min-grab,0,travel)*vscrl_max/travel;
    } else if(drag==Drag::Horizontal) {
        int travel=hscrl_coord_max-hscrl_coord_min-35;
        hscrl_value=clamp(x-hscrl_coord_min-grab,0,travel)*hscrl_max/travel;
    }
}
extern "C" void imgview_main(const char *arg) {
    if(OS(13,31,450|(326<<16),0,0)<0 || create_canvas(0,450,326,150,136)<0) return;
    choose(arg);
    for(;;) {
        draw_window();
        long events=OS(15,1|2|8|2048|(retry_resize?0:RESIZE_EVENT),retry_resize?25:-1,0,0);
        if(events<0) return;
        if(((events&RESIZE_EVENT) || retry_resize) && resize_canvas()) drag=Drag::None;
        if(events&1) {
            int key=(key_event()>>8)&255;
            if(key==1) return;
            if(key==61 || key==24) action(btn_open);
            if(key==73 || key==81) action(key==73?btn_prev:btn_next);
            if(key==33 || key==57) action(btn_fit);
            if(key==75 || key==77) action(key==75?scrl_left:scrl_right);
            if(key==72 || key==80) action(key==72?scrl_up:scrl_down);
        }
        if(events&2) mouse(pointer_event());
        if(events&8) vscrl_value-=32*clamp(OS(13,50,0,0,0),-127,127);
    }
}
