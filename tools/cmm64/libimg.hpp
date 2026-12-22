// Source bindings for lib/obj/libimg.h. All image handles and data pointers
// are native addresses. The i386 field offsets are not a wire format.
enum { IMAGE_BPP24=2, IMAGE_BPP32=3, IMAGE_BPP1=6, IMAGE_BPP8g=7,
       LIBIMG_FORMAT_BMP=1, LIBIMG_FORMAT_GIF=4, LIBIMG_FORMAT_PNG=5, LIBIMG_FORMAT_JPEG=6, LIBIMG_FORMAT_PNM=11,
       FLIP_VERTICAL=1, FLIP_HORIZONTAL=2,
       ROTATE_90_CW=1, ROTATE_180=2, ROTATE_270_CW=3,
       ROTATE_90_CCW=ROTATE_270_CW, ROTATE_270_CCW=ROTATE_90_CW,
       LIBIMG_SCALE_TILE=2, LIBIMG_SCALE_STRETCH=3,
       LIBIMG_INTER_NONE=0, LIBIMG_INTER_BILINEAR=1, LIBIMG_INTER_DEFAULT=1 };
static void cmm_load_img(int) {} // statically linked
struct libimg_image {
    dword checksum,w,h;
    addr next,previous;
    dword type;
    addr imgsrc,palette,extended;
    dword flags,delay;
    addr image;
    void set_vars();
    template<class P> bool load(P path);
    bool convert_into(unsigned format);
    void replace_color(dword a,dword b);
    void replace_2colors(dword a,dword b,dword c,dword d);
    void draw(int x,int y,int width,int height,int sx,int sy);
};
static unsigned img_channels(unsigned type) {
    return type==IMAGE_BPP32 ? 4 : type==IMAGE_BPP24 ? 3 : type==IMAGE_BPP8g ? 1 : 0;
}
static addr img_create(unsigned w,unsigned h,unsigned type) {
    if (!w || !h || w>65535 || h>65535) return 0;
    qword n=(qword)w*h*img_channels(type);
    if (type==IMAGE_BPP1) {
        // Rows end on byte boundaries. Reserve enough for either orientation
        // so a quarter turn preserves the application's cached pixel pointer.
        qword normal=((w+7)/8)*h,turned=((h+7)/8)*w;
        n=(normal>turned ? normal : turned)+8;
    }
    if (!n) return 0;
    auto p=(libimg_image *)cmm_try_allocate(sizeof(libimg_image)+n);
    if (!p) return 0;
    for (qword i=0;i<sizeof(*p)+n;i++) ((byte *)p)[i]=0;
    p->w=w; p->h=h; p->type=type;
    p->imgsrc=(addr)(p+1);
    if (type==IMAGE_BPP1) {
        p->palette=p->imgsrc+n-8;
        ((cmm_packed_dword *)p->palette)[1]=0xffffffffu;
    }
    return p->image=(addr)p;
}
static libimg_image *img_first(addr image) {
    auto p=(libimg_image *)image;
    while (p && p->previous) p=(libimg_image *)p->previous;
    return p;
}
static void img_destroy(addr image) {
    auto p=img_first(image);
    while (p) {
        auto next=(libimg_image *)p->next;
        cmm_release(p);
        p=next;
    }
}
// Build a complete replacement before releasing any source frame. Keep
// the caller's current frame selected, including when editing mid-animation.
template<class Transform> static addr img_map_frames(addr src,addr dst,Transform transform) {
    auto p=img_first(src);
    if (!p || (dst && (p->next || ((libimg_image *)dst)->previous || ((libimg_image *)dst)->next))) return 0;
    libimg_image *tail=nullptr;
    addr selected=0;
    for (;p;p=(libimg_image *)p->next) {
        auto frame=(libimg_image *)transform((addr)p);
        if (!frame) { img_destroy((addr)tail); return 0; }
        if (tail) { tail->next=(addr)frame; frame->previous=(addr)tail; }
        frame->flags=p->flags;
        frame->delay=p->delay;
        if ((addr)p==src) selected=(addr)frame;
        tail=frame;
    }
    return selected;
}
static dword img_pixel(const libimg_image *p,unsigned x,unsigned y) {
    unsigned channels=img_channels(p->type);
    byte *v=(byte *)p->imgsrc+(y*p->w+x)*channels;
    if (p->type==IMAGE_BPP1) {
        byte bits=v[y*((p->w+7)/8)+x/8];
        return 0xff000000u|((cmm_packed_dword *)p->palette)[(bits>>(7-x%8))&1];
    }
    if (channels==1) return 0xff000000u|(*v*0x10101u);
    if (channels==4) return *(cmm_packed_dword *)v;
    return 0xff000000u|(v[2]<<16)|(v[1]<<8)|v[0];
}
static void img_store(libimg_image *p,unsigned x,unsigned y,dword color) {
    unsigned channels=img_channels(p->type);
    byte *v=(byte *)p->imgsrc+(y*p->w+x)*channels;
    if (p->type==IMAGE_BPP1 || channels==1) {
        unsigned gray=((color&255)+((color>>8)&255)+((color>>16)&255))/3;
        if (channels==1) *v=gray;
        else {
            byte &bits=v[y*((p->w+7)/8)+x/8];
            byte mask=128>>(x%8);
            bits=(bits&~mask)|(gray>=127 ? mask : 0);
        }
        return;
    }
    v[0]=color; v[1]=color>>8; v[2]=color>>16;
    if (channels==4) v[3]=color>>24;
}
static libimg_image *img_output(addr dst,unsigned w,unsigned h,unsigned type) {
    if (!dst) return (libimg_image *)img_create(w,h,type);
    auto p=(libimg_image *)dst;
    return p->w==w && p->h==h && p->type==type && p->imgsrc ? p : nullptr;
}
static addr img_convert_layer(addr src,addr dst,unsigned type,addr palette,unsigned flags) {
    auto s=(libimg_image *)src;
    if (!s || (!img_channels(type) && type!=IMAGE_BPP1) || palette || flags) return 0;
    auto d=img_output(dst,s->w,s->h,type);
    if (!d) return 0;
    for (unsigned y=0;y<s->h;y++)
        for (unsigned x=0;x<s->w;x++) img_store(d,x,y,img_pixel(s,x,y));
    return (addr)d;
}
static addr img_convert(addr src,addr dst,unsigned type,addr palette,unsigned flags) {
    return img_map_frames(src,dst,[=](addr frame) {
        return img_convert_layer(frame,dst,type,palette,flags);
    });
}
// Clip corresponding source and destination intervals before forming any
// addresses. Use signed 64-bit endpoints even for extreme negative origins.
static bool img_clip(int &x,int &sx,int &w,unsigned dw,unsigned sw) {
    long lo=x<sx ? -(long)x : -(long)sx;
    if (lo<0) lo=0;
    long hi=w;
    if (hi>(long)dw-x) hi=(long)dw-x;
    if (hi>(long)sw-sx) hi=(long)sw-sx;
    if (lo>=hi) return false;
    x+=(int)lo; sx+=(int)lo; w=(int)(hi-lo);
    return true;
}
static void img_draw(addr src,int x,int y,int w,int h,int sx,int sy) {
    auto s=(libimg_image *)src;
    if (!s || !img_clip(x,sx,w,frame_w,s->w) || !img_clip(y,sy,h,frame_h,s->h)) return;
    for (int j=0;j<h;j++)
        for (int i=0;i<w;i++) frame[(y+j)*frame_w+x+i]=img_pixel(s,sx+i,sy+j)&0xffffff;
    cmm_dirty=1;
}
static dword img_over(dword dst,dword src) {
    unsigned a=src>>24,b=dst>>24;
    if (!a) return dst;
    if (a==255 || !b) return src;
    unsigned sa=a*255,da=b*(255-a),sum=sa+da;
    dword out=((sum+127)/255)<<24;
    for (unsigned shift=0;shift<24;shift+=8)
        out|=((((src>>shift)&255)*sa+((dst>>shift)&255)*da+sum/2)/sum)<<shift;
    return out;
}
static addr img_blend(addr dst,addr src,int x,int y,int sx,int sy,int w,int h) {
    auto d=(libimg_image *)dst,s=(libimg_image *)src;
    if (!d || !s || !img_clip(x,sx,w,d->w,s->w) || !img_clip(y,sy,h,d->h,s->h)) return 0;
    for (int j=0;j<h;j++) for (int i=0;i<w;i++) {
        int u=d==s && x>sx ? w-i-1 : i;
        int v=d==s && y>sy ? h-j-1 : j;
        img_store(d,x+u,y+v,img_over(img_pixel(d,x+u,y+v),img_pixel(s,sx+u,sy+v)));
    }
    return dst;
}
static dword img_lerp(dword a,dword b,unsigned t) {
    dword out=0;
    for (unsigned shift=0;shift<32;shift+=8)
        out|=((((a>>shift)&255)*(256-t)+((b>>shift)&255)*t+128)>>8)<<shift;
    return out;
}
static addr img_scale_layer(addr src,unsigned x,unsigned y,unsigned w,unsigned h,addr dst,
                      unsigned mode,unsigned inter,unsigned width,unsigned height) {
    auto s=(libimg_image *)src;
    if (!s || src==dst || !w || !h || x>=s->w || y>=s->h || w>s->w-x || h>s->h-y ||
        !width || !height || inter>1 || (mode!=LIBIMG_SCALE_STRETCH && mode!=LIBIMG_SCALE_TILE)) return 0;
    auto d=img_output(dst,width,height,s->type);
    if (!d) return 0;
    for (unsigned j=0;j<height;j++) for (unsigned i=0;i<width;i++) {
        dword c;
        if (mode==LIBIMG_SCALE_TILE) c=img_pixel(s,x+i%w,y+j%h);
        else if (!inter) c=img_pixel(s,x+i*w/width,y+j*h/height);
        else {
            unsigned fx=width==1 ? 0 : (unsigned)((qword)i*(w-1)*256/(width-1));
            unsigned fy=height==1 ? 0 : (unsigned)((qword)j*(h-1)*256/(height-1));
            unsigned u=x+(fx>>8),v=y+(fy>>8);
            unsigned r=u+(u+1<x+w),b=v+(v+1<y+h);
            c=img_lerp(img_lerp(img_pixel(s,u,v),img_pixel(s,r,v),fx&255),
                       img_lerp(img_pixel(s,u,b),img_pixel(s,r,b),fx&255),fy&255);
        }
        img_store(d,i,j,c);
    }
    return (addr)d;
}

static addr img_scale(addr src,unsigned x,unsigned y,unsigned w,unsigned h,addr dst,
                      unsigned mode,unsigned inter,unsigned width,unsigned height) {
    return img_map_frames(src,dst,[=](addr frame) {
        return img_scale_layer(frame,x,y,w,h,dst,mode,inter,width,height);
    });
}
extern "C" int cmm_inflate(const byte *,qword,byte *,qword);
static unsigned img_be(const byte *p) {
    return ((unsigned)p[0]<<24)|(p[1]<<16)|(p[2]<<8)|p[3];
}
static unsigned img_crc(const byte *p,unsigned size) {
    unsigned crc=~0u;
    while (size--) {
        crc^=*p++;
        for (int i=0;i<8;i++) crc=(crc>>1)^((0u-(crc&1))&0xedb88320u);
    }
    return ~crc;
}
static int img_abs(int a) { return a<0 ? -a : a; }
static byte img_paeth(int a,int b,int c) {
    int pa=img_abs(b-c),pb=img_abs(a-c),pc=img_abs(a+b-2*c);
    return pa<=pb && pa<=pc ? a : pb<=pc ? b : c;
}
// Non-interlaced PNG. Validate chunks before allocating the decoded surface.
// The temporary buffers are released on every exit, including bad filters.
struct ImgBuffer {
    byte *p;
    explicit ImgBuffer(qword n):p((byte *)cmm_try_allocate(n)) {}
    ~ImgBuffer() { cmm_release(p); }
};
// Windows BITMAPINFOHEADER family, BI_RGB. The high byte of a 32-bit
// BI_RGB pixel is padding, not an alpha channel.
static addr img_read_bmp(const byte *p,unsigned n) {
    if (n<54) return 0;
    unsigned offset=*(const cmm_packed_dword *)(p+10);
    unsigned dib=*(const cmm_packed_dword *)(p+14);
    unsigned w=*(const cmm_packed_dword *)(p+18);
    int rows=(int)*(const cmm_packed_dword *)(p+22);
    unsigned bits=*(const cmm_packed_word *)(p+28);
    if (offset>n || offset<54 || dib<40 || dib>offset-14 ||
        !w || w>65535 || !rows || rows< -65535 || rows>65535 ||
        *(const cmm_packed_word *)(p+26)!=1 || (bits!=24 && bits!=32) ||
        *(const cmm_packed_dword *)(p+30)) return 0;
    unsigned h=rows<0 ? -rows : rows;
    unsigned stride=(w*(bits/8)+3)&~3u;
    if ((qword)stride*h>n-offset) return 0;
    auto out=(libimg_image *)img_create(w,h,IMAGE_BPP24);
    if (!out) return 0;
    for (unsigned y=0;y<h;y++) {
        const byte *row=p+offset+stride*(rows<0 ? y : h-y-1);
        for (unsigned x=0;x<w;x++) {
            const byte *v=row+x*(bits/8);
            img_store(out,x,y,v[0]|(v[1]<<8)|(v[2]<<16));
        }
    }
    return (addr)out;
}
static bool img_space(byte c) { return c==' ' || (c>=9 && c<=13); }
static unsigned img_number(const byte *&p,const byte *end) {
    while (p!=end) {
        if (*p=='#') {
            while (p!=end && *p!=10 && *p!=13) ++p;
        } else if (img_space(*p)) ++p;
        else break;
    }
    unsigned value=0;
    while (p!=end && *p>='0' && *p<='9') {
        value=value*10+*p++-'0';
        if (value>65535) return 0;
    }
    if (p==end || !img_space(*p)) return 0;
    ++p; // exactly one delimiter before binary data, which may start with whitespace
    return value;
}
static addr img_read_pnm(const byte *p,unsigned n) {
    const byte *end=p+n;
    unsigned ch=p[1]=='5' ? 1 : 3;
    p+=2;
    if (p==end || !img_space(*p)) return 0;
    unsigned w=img_number(p,end),h=img_number(p,end),maximum=img_number(p,end);
    if (!w || !h || !maximum || maximum>255 || (qword)w*h*ch>(qword)(end-p)) return 0;
    auto out=(libimg_image *)img_create(w,h,IMAGE_BPP24);
    if (!out) return 0;
    for (unsigned y=0;y<h;y++) for (unsigned x=0;x<w;x++,p+=ch) {
        unsigned r=p[0],g=p[ch==1 ? 0 : 1],b=p[ch-1];
        if (r>maximum || g>maximum || b>maximum) { img_destroy((addr)out); return 0; }
        img_store(out,x,y,((r*255/maximum)<<16)|((g*255/maximum)<<8)|(b*255/maximum));
    }
    return (addr)out;
}
static addr img_plugin(const byte *,unsigned,bool);
static addr img_decode(addr data,dword size,unsigned options) {
    const byte *p=(const byte *)data;
    if (options || !p || size<2) return 0;
    if (p[0]==0xff && p[1]==0xd8) return img_plugin(p,size,false);
    if (size>=6 && p[0]=='G' && p[1]=='I' && p[2]=='F') return img_plugin(p,size,true);
    if (p[0]=='B' && p[1]=='M') return img_read_bmp(p,size);
    if (p[0]=='P' && (p[1]=='5' || p[1]=='6')) return img_read_pnm(p,size);
    if (size<45 || img_be(p)!=0x89504e47 || img_be(p+4)!=0x0d0a1a0a ||
        img_be(p+8)!=13 || img_be(p+12)!=0x49484452 || p[26] || p[27] || p[28]) return 0;
    unsigned w=img_be(p+16),h=img_be(p+20),depth=p[24],kind=p[25];
    if (!w || !h || w>65535 || h>65535 || (qword)w*h>0xffffff) return 0;
    unsigned ch=kind==0 || kind==3 ? 1 : kind==2 ? 3 : kind==4 ? 2 : kind==6 ? 4 : 0;
    if (!ch || (depth!=8 && !(ch==1 && (depth==1 || depth==2 || depth==4)))) return 0;
    const byte *pal=nullptr,*alpha=nullptr;
    unsigned count=0,trans=0,n=0;
    ImgBuffer packed(size);
    if (!packed.p) return 0;
    bool done=false,closed=false;
    for (unsigned at=8;size-at>=12;) {
        unsigned len=img_be(p+at),tag=img_be(p+at+4);
        const byte *v=p+at+8;
        if (len>size-at-12 || img_crc(v-4,len+4)!=img_be(v+len)) return 0;
        if (tag==0x49484452) {
            if (at!=8) return 0;
        } else if (tag==0x504c5445) {
            if (pal || n || !len || len%3 || len>768 || kind==0 || kind==4 ||
                (kind==3 && len/3>(1u<<depth))) return 0;
            pal=v; count=len/3;
        } else if (tag==0x74524e53) {
            if (alpha || n || !len || (kind==3 ? len>count : kind==0 ? len!=2 : kind!=2 || len!=6)) return 0;
            alpha=v; trans=len;
        } else if (tag==0x49444154) {
            if (closed || (kind==3 && !pal)) return 0;
            memmov((addr)packed.p+n,(addr)v,len);
            n+=len;
        } else if (tag==0x49454e44) {
            done=!len && at==size-12;
            break;
        } else if (!(v[-4]&32)) return 0;
        else if (n) closed=true;
        at+=12+len;
    }
    if (!done || !n) return 0;
    unsigned stride=(w*ch*depth+7)/8+1;
    ImgBuffer raw((qword)stride*h);
    if (!raw.p || cmm_inflate(packed.p,n,raw.p,(qword)stride*h)) return 0;
    auto out=(libimg_image *)img_create(w,h,IMAGE_BPP32);
    if (!out) return 0;
    for (unsigned y=0;y<h;y++) {
        byte *row=raw.p+y*stride+1;
        byte filter=row[-1];
        if (filter>4) { img_destroy((addr)out); return 0; }
        for (unsigned i=0;filter && i<stride-1;i++) {
            int a=i>=ch ? row[i-ch] : 0,b=y ? (row-stride)[i] : 0;
            int c=y && i>=ch ? (row-stride)[i-ch] : 0;
            row[i]+=filter==1 ? a : filter==2 ? b : filter==3 ? (a+b)/2 : img_paeth(a,b,c);
        }
        for (unsigned x=0;x<w;x++) {
            unsigned r,g,b,a=255;
            if (ch==1) {
                unsigned bit=x*depth,mask=(1u<<depth)-1;
                unsigned index=(row[bit/8]>>(8-depth-bit%8))&mask;
                if (kind==3) {
                    if (index>=count) { img_destroy((addr)out); return 0; }
                    r=pal[index*3]; g=pal[index*3+1]; b=pal[index*3+2];
                    if (index<trans) a=alpha[index];
                } else {
                    r=g=b=index*255/mask;
                    if (alpha && !alpha[0] && alpha[1]==index) a=0;
                }
            } else {
                const byte *v=row+x*ch;
                if (kind==4) { r=g=b=v[0]; a=v[1]; }
                else {
                    r=v[0]; g=v[1]; b=v[2];
                    if (kind==6) a=v[3];
                    else if (alpha && !(alpha[0]|alpha[2]|alpha[4]) &&
                             r==alpha[1] && g==alpha[3] && b==alpha[5]) a=0;
                }
            }
            img_store(out,x,y,(a<<24)|(r<<16)|(g<<8)|b);
        }
    }
    return (addr)out;
}
template<class P> static addr img_from_file(P path) {
    addr data;
    dword size;
    cmm_read_file(path,data,size);
    addr img=img_decode(data,size,0);
    cmm_release((void *)data);
    return img;
}
void libimg_image::set_vars() {
    if (image) *this=*(libimg_image *)image;
}
template<class P> bool libimg_image::load(P path) {
    addr result=img_from_file(path);
    if (!result) return false;
    img_destroy(image);
    image=result;
    set_vars();
    return true;
}
bool libimg_image::convert_into(unsigned format) {
    addr result=img_convert(image,0,format,0,0);
    if (!result) return false;
    img_destroy(image);
    image=result;
    set_vars();
    return true;
}
void libimg_image::replace_2colors(dword a,dword b,dword c,dword d) {
    if (type!=IMAGE_BPP32 || !imgsrc) return;
    auto pixels=(cmm_packed_dword *)imgsrc;
    for (unsigned i=0;i<w*h;i++) {
        if (pixels[i]==a) pixels[i]=b;
        else if (pixels[i]==c) pixels[i]=d;
    }
}
void libimg_image::replace_color(dword a,dword b) { replace_2colors(a,b,a,b); }
void libimg_image::draw(int x,int y,int width,int height,int sx,int sy) {
    img_draw(image,x,y,width,height,sx,sy);
}

// Preserve the handle and pixel address. ImageEdit keeps a cached imgsrc
// and exchanges its own width and height after quarter turns.
static void img_flip_layer(libimg_image *p,unsigned flags) {
    for (unsigned y=0;y<p->h;y++) for (unsigned x=0;x<p->w;x++) {
        unsigned u=flags&FLIP_HORIZONTAL ? p->w-1-x : x;
        unsigned v=flags&FLIP_VERTICAL ? p->h-1-y : y;
        if (v<y || (v==y && u<=x)) continue;
        dword c=img_pixel(p,x,y);
        img_store(p,x,y,img_pixel(p,u,v));
        img_store(p,u,v,c);
    }
}
static int img_flip(addr image,unsigned flags) {
    auto first=img_first(image);
    if (!first || !flags || flags>3) return 0;
    for (auto p=first;p;p=(libimg_image *)p->next)
        if (!img_channels(p->type) && p->type!=IMAGE_BPP1) return 0;
    for (auto p=first;p;p=(libimg_image *)p->next) img_flip_layer(p,flags);
    return 1;
}
static int img_rotate(addr image,unsigned turn) {
    if (turn==ROTATE_180) return img_flip(image,FLIP_HORIZONTAL|FLIP_VERTICAL);
    auto first=img_first(image);
    if (!first || (turn!=ROTATE_90_CW && turn!=ROTATE_270_CW)) return 0;
    unsigned ch=img_channels(first->type);
    if (!ch && first->type!=IMAGE_BPP1) return 0;
    for (auto p=first;p;p=(libimg_image *)p->next)
        if (p->type!=first->type || p->w!=first->w || p->h!=first->h) return 0;
    unsigned size=ch ? first->w*first->h*ch : ((first->h+7)/8)*first->w;
    ImgBuffer tmp(size);
    if (!tmp.p) return 0;
    for (auto p=first;p;p=(libimg_image *)p->next) {
        if (!ch) for (unsigned i=0;i<size;i++) tmp.p[i]=0;
        libimg_image dest=*p;
        dest.w=p->h; dest.h=p->w; dest.imgsrc=(addr)tmp.p;
        for (unsigned y=0;y<p->h;y++) for (unsigned x=0;x<p->w;x++) {
            unsigned u=turn==ROTATE_90_CW ? p->h-1-y : y;
            unsigned v=turn==ROTATE_90_CW ? x : p->w-1-x;
            img_store(&dest,u,v,img_pixel(p,x,y));
        }
        memmov(p->imgsrc,dest.imgsrc,size);
        p->w=dest.w; p->h=dest.h;
    }
    return 1;
}
