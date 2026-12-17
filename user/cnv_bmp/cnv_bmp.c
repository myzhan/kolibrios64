//*****************************************************************************
// BMP to RAW convert plugin - for zSea image viewer
// Copyright (c) 2008-2011, Marat Zakiyanov aka Mario79, aka Mario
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
// THIS SOFTWARE IS PROVIDED BY Marat Zakiyanov ''AS IS'' AND ANY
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
// Native translation of media/zsea/plugins/bmp/cnv_bmp.asm. Keep the RAW
// format and row order, bound every RLE command, leave the input immutable.
#include "zsea-raw.h"
typedef unsigned char Byte;
typedef unsigned long Size;
extern long process_call(long,long);
static unsigned word(const Byte *p) { return p[0] | p[1]<<8; }
static unsigned dword(const Byte *p) { return word(p) | word(p+2)<<16; }

int Check_Header(Request *r) {
    if(!r) return 1;
    r->raw=0;
    return r->status=!r->input || r->length<2 || word(r->input)!=0x4d42;
}

// RLE4 and RLE8 use the same command stream. Track x in pixels, including
// odd-nibble boundaries after delta, absolute and alternating encoded runs.
static int rle(Byte *out,unsigned stride,RawHeader *h,const Byte *src,unsigned left) {
    unsigned x=0,y=0;
    while(left>=2) {
        unsigned count=src[0],value=src[1];
        src+=2; left-=2;
        if(!count && value==1) return 1;
        if(y>=h->height) return 0;
        if(!count && !value) { x=0; y++; continue; }
        if(!count && value==2) {
            if(left<2 || src[0]>h->width-x || src[1]>=h->height-y) return 0;
            x+=src[0]; y+=src[1]; src+=2; left-=2;
            continue;
        }
        unsigned n=count?count:value;
        unsigned bytes=count?0:(((n*h->bits+7)/8+1)&~1u);
        if(bytes>left || n>h->width-x) return 0;
        Byte *row=out+(h->height-1-y)*stride;
        for(unsigned i=0;i<n;i++,x++) {
            if(h->bits==8) row[x]=count?value:src[i];
            else {
                unsigned pair=count?value:src[i/2];
                unsigned nibble=(pair>>(i&1?0:4))&15;
                row[x/2]|=nibble<<(x&1?0:4);
            }
        }
        left-=bytes; src+=bytes;
    }
    return 0;
}

int START(Request *r) {
    if(Check_Header(r)) return 1;
    r->status=1;
    const Byte *in=r->input;
    unsigned len=r->length;
    if(len<54) return 1;
    unsigned dib=dword(in+14),offset=dword(in+10);
    if(dib<40 || dib>len-14 || offset<14+dib || offset>len || word(in+26)!=1) return 1;
    unsigned w=dword(in+18),height=dword(in+22),top=height>>31;
    unsigned h=top?0u-height:height,bits=word(in+28),compression=dword(in+30);
    if(!w || !h || w>0x7fffffff || h>0x7fffffff) return 1;
    if(bits!=1 && bits!=4 && bits!=8 && bits!=16 && bits!=24 && bits!=32) return 1;
    unsigned palette=bits<16?1u<<bits:0,colors=palette;
    if(palette && dword(in+46)) colors=dword(in+46);
    if(colors>palette || colors*4>offset-14-dib) return 1;
    unsigned resolution=bits==16?15:bits;
    unsigned x444=0,shift=0,compressed=0;
    if(compression==3) {
        if(offset<66 || (dib!=40 && dib<52)) return 1;
        unsigned red=dword(in+54),green=dword(in+58),blue=dword(in+62);
        if(bits==16) {
            if(red==0xf800 && green==0x7e0 && blue==31) resolution=16;
            else if(red==0xf00 && green==0xf0 && blue==15) x444=1;
            else if(red!=0x7c00 || green!=0x3e0 || blue!=31) return 1;
        } else if(bits==32) {
            if(red==0xff000000 && green==0xff0000 && blue==0xff00) shift=1;
            else if(red!=0xff0000 || green!=0xff00 || blue!=255) return 1;
        } else return 1;
    } else if(compression) {
        if(top || !((compression==1 && bits==8) || (compression==2 && bits==4))) return 1;
        compressed=1;
    }
    Size row=((Size)w*bits+7)/8;
    unsigned header=44+palette*4;
    if(row>(0xffffffffu-header)/h) return 1;
    Size pitch=(row+3)&~3ul;
    if(!compressed && pitch*h>len-offset) return 1;
    unsigned image_size=dword(in+34);
    if(compressed && image_size>len-offset) return 1;
    unsigned size=header+row*h;
    long p=process_call(48,size);
    if(p<=0) return r->status=2;
    RawHeader *raw=(void*)p;
    raw->magic=0x20574152;
    raw->width=w;
    raw->height=h;
    raw->bits=resolution;
    raw->depth=bits<16?bits:bits==16?5:8;
    raw->channels=bits<16?1:3;
    raw->palette_offset=palette?44:0;
    raw->palette_size=palette*4;
    raw->pixels_offset=header;
    raw->pixels_size=row*h;
    raw->transparency_offset=raw->transparency_size=0;
    Byte *table=(Byte*)(raw+1);
    for(unsigned i=0;i<palette*4;i++) table[i]=i<colors*4?in[14+dib+i]:0;
    Byte *out=(Byte*)p+header;
    const Byte *src=in+offset;
    if(compressed) {
        for(unsigned i=0;i<raw->pixels_size;i++) out[i]=0;
        if(!rle(out,row,raw,src,image_size?image_size:len-offset)) {
            process_call(49,p);
            return 1;
        }
    } else for(unsigned y=0;y<h;y++,src+=pitch) {
        Byte *dst=out+(top?y:h-1-y)*row;
        if(x444) {
            // Original process_16b_x4r4g4b4 expands each nibble by a low zero bit.
            for(unsigned i=0;i<w;i++) {
                unsigned v=word(src+i*2);
                unsigned rgb=((v&0xf00)<<3)|((v&0xf0)<<2)|((v&15)<<1);
                dst[i*2]=rgb;
                dst[i*2+1]=rgb>>8;
            }
        } else if(shift) {
            for(unsigned i=0;i<w;i++) {
                for(unsigned j=0;j<3;j++) dst[4*i+j]=src[4*i+j+1];
                dst[4*i+3]=0;
            }
        } else for(unsigned i=0;i<row;i++) dst[i]=src[i];
    }
    r->raw=(Byte*)raw;
    return r->status=0;
}
