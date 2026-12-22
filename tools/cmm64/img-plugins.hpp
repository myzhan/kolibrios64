// Consume the same private RAW / RAW1 blocks as zSea. Plugin blocks use
// PROCESS_BLOCK_FREE, whereas returned images belong to the C-- allocator.
static addr img_jpeg_raw(const NativeRaster::RawHeader *raw) {
    unsigned ch=raw->channels;
    if (raw->magic!=0x20574152 || (ch!=1 && ch!=3) || raw->depth!=8 ||
        raw->bits!=ch*8 || raw->pixels_offset!=(ch==1 ? 1068u : 44u) ||
        (qword)raw->width*raw->height*ch!=raw->pixels_size) return 0;
    auto p=(libimg_image *)img_create(raw->width,raw->height,ch==1 ? IMAGE_BPP8g : IMAGE_BPP24);
    if (!p) return 0;
    memmov(p->imgsrc,(addr)raw+raw->pixels_offset,raw->pixels_size);
    return (addr)p;
}

static addr img_gif_raw(const byte *input,unsigned length,const byte *block) {
    using namespace NativeRaster;
    auto anim=(const Animation *)block;
    unsigned w=anim->width,h=anim->height;
    qword bytes=(qword)w*h*4;
    if (length<13 || anim->magic!=0x31574152 || !anim->count || !w || !h ||
        w>65535 || h>65535 || bytes>0x4000000u/anim->count) return 0;
    auto frames=(const Frame *)(anim+1);
    unsigned bg=0;
    if ((input[10]&128) && input[11]<(2u<<(input[10]&7)) && length>=16u+3u*input[11]) {
        const byte *rgb=input+13+3*input[11];
        bg=0xff000000u|(rgb[0]<<16)|(rgb[1]<<8)|rgb[2];
    }
    ImgBuffer canvas(bytes);
    if (!canvas.p) return 0;
    auto base=(dword *)canvas.p;
    for (unsigned j=0;j<w*h;j++) base[j]=frames[0].flags&1 ? 0 : bg;
    libimg_image *first=nullptr,*tail=nullptr;
    qword offset=16+16UL*anim->count;
    for (unsigned i=0;i<anim->count;i++) {
        const Frame &f=frames[i];
        if (f.offset!=offset) break;
        auto raw=(const RawHeader *)(block+offset);
        unsigned fw=raw->width,fh=raw->height;
        if (raw->magic!=0x20574152 || raw->bits!=8 || raw->channels!=1 ||
            raw->palette_offset!=44 || raw->palette_size!=1024 || raw->pixels_offset!=1068 ||
            !fw || !fh || fw>w || fh>h || f.x>w-fw || f.y>h-fh || raw->pixels_size!=fw*fh) break;
        auto layer=(libimg_image *)img_create(w,h,IMAGE_BPP32);
        if (!layer) break;
        if (tail) tail->next=(addr)layer;
        else first=layer;
        layer->previous=(addr)tail;
        layer->flags=anim->count>1;
        layer->delay=f.delay;
        tail=layer;
        // Compose the displayed frame against the pre-frame state. Disposal
        // 3 keeps that state, 2 clears only the frame rectangle after display.
        memmov(layer->imgsrc,(addr)base,(dword)bytes);
        unsigned disposal=(f.flags>>2)&7;
        auto colors=(const dword *)(raw+1);
        auto index=block+offset+raw->pixels_offset;
        auto dest=(dword *)layer->imgsrc;
        for (unsigned y=0;y<fh;y++) for (unsigned x=0;x<fw;x++) {
            unsigned at=(f.y+y)*w+f.x+x,c=*index++;
            if (!(f.flags&1) || f.key!=c) dest[at]=0xff000000u|colors[c];
            if (disposal==2) base[at]=(f.flags&1) ? 0 : bg;
            else if (disposal!=3) base[at]=dest[at];
        }
        if (i+1==anim->count) return (addr)first;
        offset=(offset+1068+fw*fh+3)&~3UL;
    }
    img_destroy((addr)first);
    return 0;
}
static addr img_plugin(const byte *input,unsigned size,bool gif) {
    using namespace NativeRaster;
    const char *path=gif ? "/LIB/CNV_GIF.K64" : "/LIB/CNV_JPEG.K64";
    long handle=cmm_call(10,23,(addr)path,0,0);
    if (handle<=0) return 0;
    Request request={input,nullptr,0,size};
    int (*start)(Request *);
    const cmm_packed_dword *version;
    addr result=0;
    if (cmm_import(handle,"version",version) && *version==0x10002 &&
        cmm_import(handle,"START",start) && !start(&request) && !request.status && request.raw) {
        result=gif ? img_gif_raw(input,size,request.raw) : img_jpeg_raw((const RawHeader *)request.raw);
    }
    if (request.raw) cmm_call(10,49,(addr)request.raw,0,0);
    cmm_call(10,25,handle,0,0);
    return result;
}
