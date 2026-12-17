// Native counterpart of programs/fs/copyr, the single-file SYSTREE helper.
#include "../common/media.h"
enum { W=415, H=66 };
static unsigned canvas[W*H];
unsigned *frame;
static char source[4096], target[4096];

static const char *skip_space(const char *s) {
    while (*s==' ' || *s=='\t') ++s;
    return s;
}

static const char *path_arg(const char *s, char *out) {
    int quote=0;
    for (s=skip_space(s); *s; ++s) {
        if (*s=='"') quote=!quote;
        else if (!quote && (*s==' ' || *s=='\t')) break;
        else *out++=*s;
    }
    *out=0;
    return quote ? 0 : skip_space(s);
}

static int paths(const char *s) {
    if (!s) return 1;
    // SYSTREE supplies two consecutive byte-counted paths.
    unsigned n=0, a=(unsigned char)s[0];
    while (s[n]) ++n;
    if (a && a+2<n && (unsigned char)s[a+1]==n-a-2 &&
        (s[1]=='/' || a<32) && s[0]!='/' && s[0]!='"') {
        for (unsigned i=0;i<a;i++) source[i]=s[i+1];
        for (unsigned i=a+2;i<n;i++) target[i-a-2]=s[i];
        return 1;
    }
    s=path_arg(s,source);
    if (s) s=path_arg(s,target);
    return s && !*s;
}

static const char *copy_file(int valid) {
    if (!valid) return "Invalid path arguments";
    if (!*source) return "Path to source is not given!!!";
    if (!*target) return "Path to destination is not given!!!";
    unsigned long info[16];
    long r=native_call(8,(long)source,(long)info,0,0);
    if (r==-3) return "(read) file not found";
    if (r<0) return "(read) unknown error";
    if (info[1]&16) return "(read) source is a directory";
    r=native_call(11,22,(long)source,(long)target,0);
    switch (r) {
    case 0: return "Success!";
    case -2: return "(write) no space or memory";
    case -3: return "(write) file not found";
    case -5: return "(write) access denied";
    case -12: return "(write) file busy";
    default: return "(write) copy failed";
    }
}

static void draw_text(int x,int y,const char *s,unsigned color,int limit) {
    const unsigned char *font=glyphs();
    for (;*s && limit--;s++,x+=6)
        for (int j=0;j<9;j++)
            for (int i=0;i<6;i++)
                if (font[(unsigned char)*s*9+j] & (1<<i))
                    frame[(y+j)*W+x+i]=color;
}

void media_main(const char *args) {
    if (place(W|(H<<16),160|(160<<16))<0) return;
    frame=canvas;
    int valid=paths(args);
    rect(W,0,0,W,H,0xdddddd);
    for (int i=0;i<2;i++) {
        int y=9+i*16;
        button(W,105,y,290,12,0xebebeb);
        draw_text(25,y+3,i?"DESTINATION:":"SOURCE:",0,13);
        draw_text(109,y+3,i?target:source,0,47);
    }
    present(W,H);
    draw_text(20,46,copy_file(valid),0xff0000,60);
    present(W,H);
    for (;;) {
        long e=native_call(15,3,-1,0,0);
        if ((e&1) && !(key_event()&0x8000)) return;
        if (e&2) {
            unsigned p=click_event(),x=p&65535,y=p>>16;
            if (x>=105 && x<395 && (y-9<12 || y-25<12)) return;
        }
    }
}
