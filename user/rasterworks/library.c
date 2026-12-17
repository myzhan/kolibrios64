// SPDX-License-Identifier: GPL-2.0-or-later
// Native port of programs/develop/libraries/fontRasterWorks_unicode/
// RasterWorks.asm. Copyright (C) KolibriOS team 2016.
#include "rasterworks.h"
extern long native_call(long,long,long,long,long);
extern long render_glyphs(void *,const void *,unsigned,unsigned);

unsigned strWidth(unsigned count,unsigned height) { return count*(height>>1); }
unsigned charsFit(unsigned area,unsigned height) { return height<2?0:area/(height>>1); }
unsigned countUTF8Z(const char *text,int bytes) {
    const Byte *p=(const Byte*)text;
    unsigned count=0;
    if(!p || bytes < -1) return 0;
    while(bytes && *p) {
        unsigned lead=*p++;
        if(bytes>0) bytes--;
        if(lead<128) { count++; continue; }
        if(lead<194 || lead>244) continue;
        unsigned need=lead<224?1:lead<240?2:3;
        if(bytes>=0 && (unsigned)bytes<need) break;
        unsigned i=0;
        while(i<need && (p[i]&192)==128) i++;
        int valid=i==need && !(lead==224 && *p<160) && !(lead==237 && *p>=160) &&
                  !(lead==240 && *p<144) && !(lead==244 && *p>=144);
        count+=valid;
        p+=i;
        if(bytes>0) bytes-=i;
    }
    return count;
}
// verSub removes the first rows in vertical runs. horAdd widens runs
// towards the right. Keep runs on separate scan lines at canvas edges.
static void strokes(unsigned *src,unsigned w,unsigned h,unsigned flags,unsigned thickness) {
    if(flags&BOLD) {
        for(unsigned y=0;y<h;y++) {
            unsigned left=0;
            for(unsigned x=0;x<w;x++) {
                unsigned *p=src+y*w+x;
                if(*p) left=thickness;
                else if(left) { *p=~0u; left--; }
            }
        }
    } else {
        for(unsigned x=0;x<w;x++) {
            unsigned left=thickness;
            for(unsigned y=0;y<h;y++) {
                unsigned *p=src+y*w+x;
                if(!*p) left=thickness;
                else if(left) { *p=0; left--; }
            }
        }
    }
    if(flags&ITALIC) {
        for(unsigned y=0;y<h;y++) {
            unsigned shift=(h-1-y)/4;
            unsigned *line=src+y*w;
            for(unsigned x=w;x--;) line[x]=x>=shift?line[x-shift]:0;
        }
    }
}
// Weighted interval coverage for verScale and ClearType. Each output
// interval spans source_length units, each input sample output_length.
static unsigned coverage(const Byte *src,unsigned stride,unsigned source_length,
                         unsigned output_length,unsigned i) {
    unsigned long start=(unsigned long)i*source_length,end=start+source_length;
    unsigned value=0;
    while(start<end) {
        unsigned sample=start/output_length;
        unsigned long next=(sample+1UL)*output_length;
        if(next>end) next=end;
        value+=(next-start)*src[sample*stride];
        start=next;
    }
    return value/source_length;
}
static void paint(Canvas *canvas,unsigned x,unsigned y,unsigned *src,unsigned w,unsigned h,
                  unsigned width,unsigned height,unsigned cell,unsigned argb,unsigned flags) {
    Byte *vertical=(Byte*)(src+w*h),*subpixel=vertical+w;
    unsigned bpp=(flags&BGRX)?4:3;
    unsigned thickness=(height+15)/16;
    for(unsigned row=0;row<height && row<canvas->height-y;row++) {
        Byte *out=canvas->pixels+(((unsigned long)y+row)*canvas->width+x)*bpp;
        for(unsigned i=0;i<w;i++)
            vertical[i]=coverage((Byte*)(src+i),w*4,h,height,row);
        unsigned channels=width*3;
        for(unsigned i=0;i<channels;i++)
            subpixel[i+1]=coverage(vertical,1,w,channels,i);
        subpixel[0]=subpixel[1];
        subpixel[channels+1]=subpixel[channels];
        int rule=((flags&UNDERLINE) && row+thickness>=height) ||
                 ((flags&STRIKE) && row<=height/2 && row+thickness>height/2);
        for(unsigned i=0;i<width;i++,out+=bpp) {
            for(unsigned c=0;c<3;c++) {
                // RasterWorks' 5:6:5 subpixel filter, reversed for BGR.
                Byte *p=subpixel+i*3+3-c;
                unsigned mask=(p[-1]*5+p[0]*6+p[1]*5)>>4;
                if(rule && i<width-cell) mask=255;
                unsigned alpha=(mask*(argb>>24)+127)/255;
                unsigned ink=(argb>>(c*8))&255;
                out[c]=(ink*alpha+out[c]*(255-alpha)+127)/255;
            }
        }
    }
}
Layout drawText(Canvas *canvas,unsigned x,unsigned y,const void *text,
                unsigned characters,unsigned argb,unsigned params) {
    unsigned height=params&255,cell=(params>>8)&255,enc=(params>>16)&255,flags=params>>24;
    Layout error={0,0};
    if(!canvas || !text || !height || !characters || characters>2048 ||
       enc<1 || enc>3 || y>=canvas->height || canvas->width>0x7fffffff ||
       canvas->height>0x7fffffff) return error;
    if(!cell) cell=height/2;
    if(cell>21) cell=21;
    unsigned limit=canvas->width;
    if(flags&AREA) {
        unsigned a=x&65535,b=x>>16;
        x=a<b?a:b;
        unsigned right=a>b?a:b;
        if(right<limit) limit=right;
    }
    if(x>=limit) return error;
    // One extra cell is reserved for the end bearing, including slant.
    unsigned n=characters+1,available=limit-x;
    if(cell>available/n) cell=available/n;
    if(!cell) return error;
    unsigned width=cell*n;
    if(flags&CENTER) x+=(available-width)/2;
    else if(flags&RIGHT) x=limit-width;
    Layout result={cell,x};
    if(!(argb>>24)) return result;
    unsigned scale=(cell*3+7)/8;
    unsigned w=scale*8*n,h=scale*16;
    unsigned bytes=8+w*h*4+w+width*3+2;
    long address=native_call(10,48,bytes,0,0);
    if(address<=0) return error;
    unsigned *buf=(unsigned*)address;
    buf[0]=w; buf[1]=h;
    unsigned mode=(enc<<28)|(1<<27)|((scale-1)<<24)|0xffffff;
    long rc=render_glyphs(buf,text,characters,mode);
    if(rc>=0) {
        unsigned thickness=(flags&BOLD)?(cell+7)/8:(height+15)/16;
        // A thin stem must survive even at tiny or extreme aspect ratios.
        if(!(flags&BOLD) && thickness>=scale) thickness=scale-1;
        strokes(buf+2,w,h,flags,thickness);
        paint(canvas,x,y,buf+2,w,h,width,height,cell,argb,flags);
    }
    native_call(10,49,address,0,0);
    return rc<0?error:result;
}
