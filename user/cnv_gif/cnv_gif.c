//*****************************************************************************
// GIF to RAW1 convert plugin - for zSea image viewer
// Copyright (c) 2009, Evgeny Grechnikov aka Diamond
// All rights reserved.
//
// Redistribution and use in source and binary forms, with or without
// modification, are permitted provided that the following conditions are met:
//	 * Redistributions of source code must retain the above copyright
//	   notice, this list of conditions and the following disclaimer.
//	 * Redistributions in binary form must reproduce the above copyright
//	   notice, this list of conditions and the following disclaimer in the
//	   documentation and/or other materials provided with the distribution.
//	 * Neither the name of the <organization> nor the
//	   names of its contributors may be used to endorse or promote products
//	   derived from this software without specific prior written permission.
//
// THIS SOFTWARE IS PROVIDED BY Evgeny Grechnikov ''AS IS'' AND ANY
// EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
// WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
// DISCLAIMED. IN NO EVENT SHALL <copyright holder> BE LIABLE FOR ANY
// DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
// (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
// LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
// ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
// (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
// SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
//*****************************************************************************
// Based on gif_lite.inc (c) Ivuskin Andrey aka Willow and Diamond 2004-2007
//*****************************************************************************
// Some small changes (c) 2011 Marat Zakiyanov aka Mario79, aka Mario
//*****************************************************************************
// Native translation of media/zsea/plugins/gif/cnv_gif.asm. Use a single
// freeable RAW1 block. Preserve 16-byte frame entries and use offsets
// from the start of RAW1 in place of the original absolute 32-bit pointers.
#include "zsea-raw.h"
typedef unsigned char Byte;
typedef unsigned long Size;
typedef struct { unsigned magic,count,width,height; } Animation;
typedef struct { unsigned offset,x,y; unsigned short delay; Byte flags,key; } Frame;
_Static_assert(sizeof(Frame)==16 && sizeof(Animation)==16,"RAW1 layout");
typedef struct {
    Byte *workspace,*temp;
    unsigned bytes,frames,scratch;
} Layout;
extern long process_call(long,long);
extern int unpack(void*,const Byte*,const Byte*,Byte*,unsigned,unsigned);

static unsigned word(const Byte *p) { return p[0] | p[1]<<8; }
int Check_Header(Request *r) {
    if(!r) return 1;
    const Byte *p=r->input;
    r->raw=0;
    return r->status=!p || r->length<6 || p[0]!='G' || p[1]!='I' ||
        p[2]!='F' || p[3]!='8' || (p[4]!='7' && p[4]!='9') || p[5]!='a';
}
static const Byte *skip(const Byte *p,const Byte *end) {
    while(p<end) {
        unsigned n=*p++;
        if(!n) return p;
        if(end-p<n) return 0;
        p+=n;
    }
    return 0;
}
static unsigned entries(unsigned flags) {
    return flags&128 ? 2u<<(flags&7) : 0;
}
static void deinterlace(Byte *dest,const Byte *src,unsigned width,unsigned height) {
    for(unsigned pass=0;pass<4;pass++) {
        unsigned step=pass?16>>pass:8;
        for(unsigned y=pass?step/2:0;y<height;y+=step) {
            for(unsigned x=0;x<width;x++) dest[y*width+x]=*src++;
        }
    }
}
static int decode(Request *r,Layout *plan,Byte *out) {
    const Byte *p=r->input,*end=p+r->length;
    if(end-p<13) return 0;
    unsigned width=word(p+6),height=word(p+8),global=entries(p[10]);
    p+=13;
    if(!width || !height || end-p<global*3) return 0;
    const Byte *table=p;
    p+=global*3;
    unsigned count=0,delay=0,flags=0,key=0;
    Size offset=16;
    if(out) {
        Animation *animation=(void*)out;
        animation->magic=0x31574152;
        animation->count=plan->frames;
        animation->width=width;
        animation->height=height;
        offset+=16ul*plan->frames;
    }
    while(p<end) {
        unsigned code=*p++;
        if(code==0x3b) {
            if(!count) return 0;
            if(out) return count==plan->frames && offset==plan->bytes;
            plan->frames=count;
            plan->bytes=offset;
            return 1;
        }
        if(code==0x21) {
            if(p==end) return 0;
            unsigned label=*p++;
            if(label==0xf9) {
                if(end-p<6 || p[0]!=4 || p[5]) return 0;
                flags=p[1]; delay=word(p+2); key=p[4];
                p+=6;
            } else {
                p=skip(p,end);
                if(!p) return 0;
                if(label==1) flags=delay=key=0; // plain text consumes GCE
            }
            continue;
        }
        if(code!=0x2c || end-p<9) return 0;
        unsigned x=word(p),y=word(p+2),w=word(p+4),h=word(p+6);
        unsigned interlace=p[8]&64,local=entries(p[8]),pixels=w*h;
        if(!pixels || pixels>=0x4000000 || x+w>width || y+h>height) return 0;
        p+=9;
        unsigned colors=local?local:global;
        const Byte *palette=local?p:table;
        if(!colors || end-p<local*3 || ((flags&1) && key>=colors)) return 0;
        p+=local*3;
        if(p==end || *p<2 || *p>8) return 0;
        const Byte *stream=p;
        p=skip(p+1,end);
        if(!p) return 0;
        // Align following RAW headers for typed access, keeping the last
        // record unpadded so the serialized length follows its pixel area.
        offset=(offset+3)&~3ul;
        Size next=offset+1068+pixels;
        if(!out) {
            if(interlace && pixels>plan->scratch) plan->scratch=pixels;
            offset=next+16;
            if(offset>0xffffffffu) return 0;
        } else {
            if(count>=plan->frames || next>plan->bytes ||
               (interlace && pixels>plan->scratch)) return 0;
            Frame *f=(Frame*)(out+16)+count;
            f->offset=offset; f->x=x; f->y=y;
            f->delay=delay; f->flags=flags; f->key=key;
            RawHeader *raw=(void*)(out+offset);
            raw->magic=0x20574152;
            raw->width=w; raw->height=h; raw->bits=8;
            raw->depth=8; raw->channels=1;
            raw->palette_offset=44; raw->palette_size=1024;
            raw->pixels_offset=1068; raw->pixels_size=pixels;
            raw->transparency_offset=raw->transparency_size=0;
            Byte *pal=(Byte*)(raw+1);
            for(unsigned i=0;i<256;i++) {
                for(unsigned j=0;j<3;j++) pal[4*i+j]=i<colors?palette[3*i+2-j]:0;
                pal[4*i+3]=0;
            }
            Byte *dst=pal+1024;
            if(unpack(plan->workspace,stream,p,interlace?plan->temp:dst,pixels,colors)) return 0;
            if(interlace) deinterlace(dst,plan->temp,w,h);
            offset=next;
            if(count+1<plan->frames) while(offset&3) {
                if(offset>=plan->bytes) return 0;
                out[offset++]=0;
            }
        }
        count++;
        delay=flags=key=0;
    }
    return 0;
}
int START(Request *r) {
    if(Check_Header(r)) return 1;
    Layout plan;
    plan.scratch=0;
    if(!decode(r,&plan,0)) return r->status=1;
    long scratch=process_call(48,0x4100+plan.scratch);
    if(scratch<=0) return r->status=2;
    plan.workspace=(Byte*)scratch;
    plan.temp=plan.workspace+0x4100;
    long output=process_call(48,plan.bytes);
    if(output<=0) r->status=2;
    else if(!decode(r,&plan,(Byte*)output)) {
        process_call(49,output);
        r->status=1;
    } else r->raw=(Byte*)output;
    process_call(49,scratch);
    return r->status;
}
