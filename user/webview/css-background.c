// Native WebView single-layer backgrounds. CSS pixels refer to the original
// dimensions; samples come from the bounded, sometimes downsampled cache.
typedef unsigned char Byte;
typedef struct {const Byte *p,*end;} Word;
typedef struct __attribute__((packed)) {
    unsigned image,repeat;
    int x,y,w,h;
} Brush;
typedef struct __attribute__((packed)) {
    Brush brush;
    unsigned owner;
    Byte url[4096];
} Source;
typedef struct __attribute__((packed)) {
    const unsigned *pixels;
    int x,y,w,h,view_w,view_h,tag,original_w,original_h;
} Image;
typedef struct __attribute__((packed)) {
    int left,right,top,bottom,color;
    Byte border[4];
    Brush brush;
} Box;
#define EQ(w,str) bg_eq(w,str,sizeof(str)-1)
static int bg_eq(Word w,const char *name,int len) {
    if (w.end-w.p!=len) return 0;
    while (len--) if ((*w.p++|32)!=*name++) return 0;
    return 1;
}
static void bg_skip(Word *s) {while (s->p<s->end && *s->p<=32) s->p++;}
static int bg_take(Word *s,int ch) {
    if (s->p>=s->end || *s->p!=ch) return 0;
    s->p++;
    return 1;
}
// Color vocabulary and integer blending follow engine/colors.h and
// engine/style.h. Inputs are bounded slices of a downloaded stylesheet.
#define INVALID (-1)
#define CLEAR (-2)
// Original C-- GetColor lowercases its input. Give it a private copy,
// never a pointer into the HTML buffer. CSS keywords are ASCII.
typedef unsigned dword;
typedef unsigned long addr;
typedef unsigned char byte;
static unsigned wv_length(const char *s) {
    unsigned n=0;
    while (s[n]) n++;
    return n;
}
static void strlwr(char *s) {
    for (; *s; s++) if (*s>='A' && *s<='Z') *s+=32;
}
static int css_kw(const char *word,addr list) {
    const char *p=(const char *)list;
    for (int i=1;*p;i++) {
        const char *w=word;
        while (*p && *p!='|' && *p==*w) p++,w++;
        if (!*w && (!*p || *p=='|')) return i;
        while (*p && *p!='|') p++;
        if (*p) p++;
    }
    return 0;
}
#define strlen wv_length
#include "colors-translated.h"
#undef strlen
static int bg_legacy(Word w,int names,int bare_hex) {
    char token[32];
    if (w.end-w.p>=sizeof(token)) return INVALID;
    unsigned n=0;
    if (!names) token[n++]='#';
    while (w.p<w.end) {
        if (!*w.p || *w.p=='#' || n==sizeof(token)-1) return INVALID;
        token[n++]=*w.p++;
    }
    token[n]=0;
    if (bare_hex) return GetColor(token);
    strlwr(token);
    return named_color(token);
}
static int bg_blend(unsigned rgb,int alpha,unsigned base) {
    if (!alpha) return CLEAR;
    if (alpha==255) return rgb;
    unsigned out=0;
    for (unsigned shift=0;shift<24;shift+=8) {
        unsigned a=(rgb>>shift)&255, b=(base>>shift)&255;
        out|=((a*alpha+b*(255-alpha))/255)<<shift;
    }
    return out;
}
static int bg_component(Word *s,int alpha) {
    bg_skip(s);
    int n=0,digits=0;
    while (s->p<s->end && (unsigned)(*s->p-'0')<10) {
        if (n<1000) n=n*10+(*s->p-'0');
        s->p++; digits++;
    }
    n*=100;
    if (bg_take(s,'.')) {
        int factor=10;
        while (s->p<s->end && (unsigned)(*s->p-'0')<10) {
            n+=factor*(*s->p++-'0');
            factor/=10; digits++;
        }
    }
    if (!digits) return INVALID;
    if (bg_take(s,'%')) n=n*255/10000;
    else n=alpha ? n*255/100 : n/100;
    return n>255 ? 255 : n;
}
static int bg_rgb(Word s,unsigned base) {
    unsigned rgb=0;
    int a=255;
    for (int i=0;i<3;i++) {
        int n=bg_component(&s,0);
        if (n<0) return INVALID;
        rgb=(rgb<<8)|n;
        const Byte *stop=s.p;
        bg_skip(&s);
        if (i<2 && !bg_take(&s,',') && s.p==stop) return INVALID;
    }
    if (bg_take(&s,',') || bg_take(&s,'/')) {
        a=bg_component(&s,1);
        if (a<0) return INVALID;
        bg_skip(&s);
    }
    return s.p==s.end ? bg_blend(rgb,a,base) : INVALID;
}
static int bg_color_word(Word s,unsigned base,int bare_hex) {
    if (EQ(s,"transparent")) return CLEAR;
    if (!bg_take(&s,'#')) {
        if (s.end-s.p>=5 && s.end[-1]==')' && bg_eq((Word){s.p,s.p+3},"rgb",3)) {
            s.p+=3;
            if (!bg_take(&s,'a')) bg_take(&s,'A');
            if (!bg_take(&s,'(')) return INVALID;
            s.end--;
            return bg_rgb(s,base);
        }
        return bg_legacy(s,1,bare_hex);
    }
    if (s.end-s.p==3 || s.end-s.p==6) return bg_legacy(s,0,1);
    if (s.end-s.p!=4 && s.end-s.p!=8) return INVALID;
    int n=s.end-s.p;
    unsigned value=0;
    while (s.p<s.end) {
        int c=*s.p++;
        int digit=color_hex_digit(c>='A' && c<='F' ? c+32 : c);
        if (digit<0) return INVALID;
        value=n==4 ? (value<<8)|digit*17 : (value<<4)|digit;
    }
    return bg_blend(value>>8,value&255,base);
}
// Stop at the matching close, including nested rgb() components.
static int bg_function(Word *s) {
    if (!bg_take(s,'(')) return 0;
    unsigned depth=1;
    while (s->p<s->end) {
        int c=*s->p++;
        if (c=='(') depth++;
        if (c==')' && !--depth) return 1;
    }
    return 0;
}
static int bg_is_gradient(Word name) {
    return name.end-name.p>=8 && bg_eq((Word){name.end-8,name.end},"gradient",8);
}
// Upstream chooses one solid fill. The second stop replaces an initial
// hairline. A transparent stop leaves the underlying color visible.
static int bg_gradient(Word s,unsigned base) {
    int first=INVALID,second=INVALID,hairline=0,stops=0;
    while (s.p<s.end) {
        bg_skip(&s);
        if (s.p==s.end) break;
        if (bg_take(&s,',')) continue;
        Word tok={s.p,s.p};
        while (s.p<s.end && *s.p>32 && *s.p!=',' && *s.p!='(') s.p++;
        if (s.p<s.end && *s.p=='(' && !bg_function(&s)) return INVALID;
        tok.end=s.p;
        int c=bg_color_word(tok,base,0);
        if (c==CLEAR) return CLEAR;
        if (c<0) continue;
        if (!stops) first=c;
        if (++stops==2) {
            second=c;
            bg_skip(&s);
            Word pos={s.p,s.p};
            while (pos.end<s.end && *pos.end>32 && *pos.end!=',') pos.end++;
            hairline=EQ(pos,"0") || EQ(pos,"0px") || EQ(pos,"1px") || EQ(pos,"2px");
        }
    }
    return hairline ? second : first;
}
int wv_css_color(const Byte *p,unsigned len,unsigned base) {
    Word w={p,p+len},name={p,p};
    while (name.end<w.end && *name.end!='(' && *name.end>32) name.end++;
    if (bg_is_gradient(name)) {
        Word rest={name.end,w.end};
        if (!bg_function(&rest)) return INVALID;
        int c=bg_gradient((Word){name.end+1,rest.p-1},base);
        return c==CLEAR ? INVALID : c;
    }
    return bg_color_word(w,base,1);
}
// Percentages are bitwise complements. Zero size denotes auto. Negative
// sprite offsets occupy a separate range from the percentage encodings.
enum {CONTAIN=-2001,COVER=-2002,OFFSET=-4096};
static int bg_measure(Word s,int size,int *v) {
    if (size && EQ(s,"auto")) { *v=0; return 1; }
    if (!size) {
        if (EQ(s,"left") || EQ(s,"top")) { *v=~0; return 1; }
        if (EQ(s,"center")) { *v=~50; return 1; }
        if (EQ(s,"right") || EQ(s,"bottom")) { *v=~100; return 1; }
    }
    int negative=!size && bg_take(&s,'-');
    int n=0,count=0;
    while (s.p<s.end && (unsigned)(*s.p-'0')<10) {
        n=n*10+(*s.p++-'0');
        if (n>32768) return 0;
        count++;
    }
    if (!count || (size && !n)) return 0;
    if (EQ(s,"%") && !negative && n<=(size?1000:100)) n=~n;
    else if (!EQ(s,"px") && (s.p!=s.end || n)) return 0;
    *v=negative ? OFFSET-n : n;
    return 1;
}
enum {ALL,IMAGE,REPEAT,POSITION,SIZE};
// Return a blended RGB value, INVALID to keep the previous color, or
// CLEAR to reset a shorthand without an opaque color.
int wv_bg_property(Source *source,const Byte *p,unsigned len,int kind,unsigned owner,unsigned base) {
    Word s={p,p+len},url={0,0};
    Brush b=source->brush;
    if (len>65535) return INVALID;
    if (kind==ALL) b=(Brush){0,3,0,0,0,0};
    int color=INVALID,gradient=INVALID,seen=0,position=0,vertical=0,sizing=kind==SIZE,sizes=0;
    while (s.p<s.end) {
        bg_skip(&s);
        if (s.p==s.end) break;
        if (kind==ALL && bg_take(&s,'/')) { sizing=1; continue; }
        Word word={s.p,s.p};
        while (s.p<s.end && *s.p>32 && *s.p!='(' && *s.p!='/') s.p++;
        word.end=s.p;
        if (word.p==word.end) return INVALID;
        if ((kind==ALL || kind==IMAGE) && EQ(word,"url") && bg_take(&s,'(')) {
            bg_skip(&s);
            int quote=0;
            if (s.p<s.end && (*s.p=='"' || *s.p==39)) quote=*s.p++;
            url.p=s.p;
            while (s.p<s.end && *s.p!=(quote?quote:')')) s.p++;
            url.end=s.p;
            if (quote && !bg_take(&s,quote)) return INVALID;
            if (!quote) while (url.end>url.p && url.end[-1]<=32) url.end--;
            bg_skip(&s);
            if (!bg_take(&s,')') || url.end-url.p>=4096) return INVALID;
            seen=1;
            continue;
        }
        if ((kind==ALL || kind==IMAGE) && bg_is_gradient(word)) {
            const Byte *start=s.p;
            if (!bg_function(&s)) return INVALID;
            gradient=bg_gradient((Word){start+1,s.p-1},base);
            if (gradient==INVALID) return INVALID;
            seen=1;
            continue;
        }
        if ((kind==ALL || kind==IMAGE) && EQ(word,"none")) {seen=1; url.p=0; continue;}
        if (kind==ALL || kind==REPEAT) {
            if (EQ(word,"repeat")) { b.repeat=3; continue; }
            if (EQ(word,"no-repeat")) { b.repeat=0; continue; }
            if (EQ(word,"repeat-x")) { b.repeat=1; continue; }
            if (EQ(word,"repeat-y")) { b.repeat=2; continue; }
        }
        if (sizing && sizes<2) {
            int n;
            if (!sizes && (EQ(word,"contain") || EQ(word,"cover"))) {
                b.w=EQ(word,"contain") ? CONTAIN : COVER;
                b.h=0; sizes=2; continue;
            }
            if (bg_measure(word,1,&n)) {
                if (sizes++) b.h=n; else {b.w=n; b.h=0;}
                continue;
            }
        }
        if (!sizing && (kind==ALL || kind==POSITION) && position<2) {
            int n;
            if (bg_measure(word,0,&n)) {
                if (!position) {
                    vertical=EQ(word,"top") || EQ(word,"bottom");
                    b.x=b.y=~50;
                } else if (EQ(word,"left") || EQ(word,"right")) {
                    if (!vertical) b.y=b.x;
                    vertical=1;
                }
                if (vertical^position) b.y=n; else b.x=n;
                position++;
                continue;
            }
        }
        if (kind!=ALL) return INVALID;
        if (s.p<s.end && *s.p=='(') {
            if (!bg_function(&s)) return INVALID;
            word.end=s.p;
        }
        int ink=bg_color_word(word,base,0);
        if (ink!=INVALID) color=ink;
    }
    if (seen || kind==ALL) {
        unsigned n=url.p ? url.end-url.p : 0;
        for (unsigned i=0;i<n;i++) source->url[i]=url.p[i];
        source->url[n]=0;
        source->owner=owner;
    }
    source->brush=b;
    if (gradient>=0) return gradient;
    if (kind==ALL && color==INVALID) return CLEAR;
    return color;
}
static int bg_axis(int value,int span) {
    if (value<=OFFSET) return value-OFFSET;
    if (value>=0) return value;
    long long n=(long long)span*(~value)/100;
    return n>0x3fffffff ? 0x3fffffff : (int)n;
}
static int bg_sample(int pos,int span,int repeat,int samples) {
    if ((unsigned)pos>=(unsigned)span) {
        if (!repeat) return -1;
        pos%=span;
        if (pos<0) pos+=span;
    }
    return (long long)pos*samples/span;
}
static int bg_ratio(int a,int b,int c) {
    long long n=(long long)a*b/c;
    return n<1 ? 1 : n>0x3fffffff ? 0x3fffffff : n;
}
void wv_bg_paint(const Box *box,const Image *image,unsigned *frame,int stride,int height,int scroll) {
    const Brush *b=&box->brush;
    int x=box->left+box->border[3], y=box->top+box->border[0]-scroll;
    int width=box->right-box->border[1]-x, h=box->bottom-box->border[2]-scroll-y;
    int iw=image->original_w,ih=image->original_h;
    if (width<=0 || h<=0 || iw<=0 || ih<=0 || image->w<=0 || image->h<=0) return;
    int tw,th;
    if (b->w==COVER || b->w==CONTAIN) {
        if (((long long)width*ih >= (long long)h*iw)==(b->w==COVER)) {
            tw=width; th=bg_ratio(tw,ih,iw);
        } else { th=h; tw=bg_ratio(th,iw,ih); }
    } else {
        tw=bg_axis(b->w,width); th=bg_axis(b->h,h);
        if (!tw) tw=th ? bg_ratio(th,iw,ih) : iw;
        if (!th) th=bg_ratio(tw,ih,iw);
    }
    if (tw<=0 || th<=0) return;
    int dx=bg_axis(b->x,width-tw),dy=bg_axis(b->y,h-th);
    int right=x+width<stride ? x+width : stride;
    int bottom=y+h<height ? y+h : height;
    for (int j=y<0?0:y;j<bottom;j++) {
        int sy=bg_sample(j-y-dy,th,b->repeat&2,image->h);
        if (sy<0) continue;
        const unsigned *row=image->pixels+sy*image->w;
        for (int i=x<0?0:x;i<right;i++) {
            int sx=bg_sample(i-x-dx,tw,b->repeat&1,image->w);
            if (sx>=0) frame[j*stride+i]=row[sx];
        }
    }
}
