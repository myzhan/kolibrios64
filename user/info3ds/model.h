// SPDX-License-Identifier: GPL-2.0-only
// 3DS offsets are relative to the file. end skips a complete subtree.
enum { LIMIT=8192, CAP=4<<20 };
typedef struct { U off,size,id,level,end,fold; } Node;
static Node nodes[LIMIT];
static U count,bytes;
static Byte *i3_data;
static U i3_word(const Byte *p) { return p[0]|p[1]<<8; }
static U i3_dword(const Byte *p) { return i3_word(p)|((U)i3_word(p+2)<<16); }
static void put16(Byte *p,U v) { p[0]=v;p[1]=v>>8; }
static void put32(Byte *p,U v) { put16(p,v);put16(p+2,v>>16); }
static const char *description(U id) {
    switch(id) {
#include "chunks.h"
    default: return "Unknown chunk";
    }
}
static int parse(U off,U stop,U level) {
    while(off<stop) {
        if(stop-off<6 || level>=20 || count==LIMIT) return 0;
        U id=i3_word(i3_data+off),size=i3_dword(i3_data+off+2);
        if(size<6 || size>stop-off) return 0;
        Node *n=&nodes[count++];
        n->off=off;n->size=size;n->id=id;n->level=level;n->fold=0;
        U pos=off+6,end=off+size;
        switch(id) {
        case 0x4d4d: case 0x3d3d: case 0x4100: case 0x2100:
        case 0xafff: case 0xa010: case 0xa020: case 0xa030:
        case 0xa200: case 0xa220: case 0xa230: case 0xa040:
        case 0xa041: case 0xa050: case 0xa052: case 0xa053:
        case 0xb000: case 0xb001: case 0xb002: case 0xb003:
        case 0xb004: case 0xb005: case 0xb006: case 0xb007:
            break;
        case 0xa000: case 0x4130:
            while(pos<end && i3_data[pos]) pos++;
            if(pos==end) return 0;
            pos++;
            if(id==0x4130 && (end-pos<2 || 2*i3_word(i3_data+pos)>end-pos-2)) return 0;
            pos=end;
            break;
        case 0x4000:
            while(pos<end && i3_data[pos]) pos++;
            if(pos==end) return 0;
            pos++;
            break;
        case 0x4120: case 0x4110: case 0x4140:
            if(size<8) return 0;
            pos+=2+i3_word(i3_data+pos)*(id==0x4110?12:8);
            if(pos>end) return 0;
            if(id!=0x4120) pos=end;
            break;
        default: pos=end;
        }
        if(pos<end && !parse(pos,end,level+1)) return 0;
        n->end=count;
        off=end;
    }
    return 1;
}
static int index_file(Byte *src,U size) {
    count=bytes=0;
    i3_data=src;
    if(size<6 || i3_word(src)!=0x4d4d || i3_dword(src+2)!=size || !parse(0,size,0)) {
        count=0;
        return 0;
    }
    bytes=size;
    return 1;
}
static int remove_chunk(U at) {
    if(!at || at>=count) return 0;
    Node *n=&nodes[at];
    // The face and vertex arrays share indices with other chunks.
    if(n->id==0x4110 || n->id==0x4120) return 0;
    for(U i=0;i<at;i++)
        if(nodes[i].end>at) put32(i3_data+nodes[i].off+2,nodes[i].size-n->size);
    U size=bytes-n->size;
    for(U i=n->off;i<size;i++) i3_data[i]=i3_data[i+n->size];
    return index_file(i3_data,size);
}
static void header(Byte *p,U id,U size) {
    put16(p,id);put32(p+2,size);
}
// One binary STL triangle becomes three 3DS vertices. Split meshes before
// exceeding the 16-bit vertex count, preserving facet order and winding.
static U from_stl(Byte *dst,const Byte *src,U size) {
    if(size<84) return 0;
    U left=i3_dword(src+80),off=12;
    if(!left || left>(size-84)/50 || 84+left*50!=size) return 0;
    src+=84;
    while(left) {
        U num=left>21845?21845:left,len=32+44*num;
        if(len>CAP-off) return 0;
        Byte *p=dst+off;
        header(p,0x4000,len);
        put32(p+6,0x4c5453);
        header(p+10,0x4100,len-10);
        header(p+16,0x4110,8+36*num);
        put16(p+22,3*num);
        Byte *f=p+24+36*num;
        header(f,0x4120,8+8*num);put16(f+6,num);
        for(U i=0;i<num;i++,src+=50) {
            for(U j=0;j<36;j++) p[24+36*i+j]=src[12+j];
            for(U j=0;j<3;j++) put16(f+8+i*8+2*j,3*i+j);
            put16(f+14+i*8,7);
        }
        off+=len;left-=num;
    }
    header(dst,0x4d4d,off);header(dst+6,0x3d3d,off-6);
    return off;
}
static float number(const Byte *p) {
    union { U u; float f; } a={i3_dword(p)};
    return a.f>=-1e12f && a.f<=1e12f?a.f:0;
}
static U default_color=0x80c0c0;
static const char *node_name(U i) {
    if(nodes[i].id==0x4000) return (const char *)i3_data+nodes[i].off+6;
    if(nodes[i].id==0xafff)
        for(U j=i+1;j<nodes[i].end;j=nodes[j].end)
            if(nodes[j].id==0xa000) return (const char *)i3_data+nodes[j].off+6;
    return description(nodes[i].id);
}
static U diffuse(U i) {
    for(U j=i+1;j<nodes[i].end;j=nodes[j].end) {
        if(nodes[j].id!=0xa020) continue;
        for(U k=j+1;k<nodes[j].end;k=nodes[k].end) {
            Node *n=&nodes[k];
            Byte *p=i3_data+n->off+6;
            if((n->id==0x11 || n->id==0x12) && n->size>=9)
                return (p[0]<<16)|(p[1]<<8)|p[2];
            if((n->id==0x10 || n->id==0x13) && n->size>=18) {
                U rgb=0;
                for(U c=0;c<3;c++) {
                    float x=number(p+4*c);
                    rgb=rgb*256+(x<0?0:x>1?255:(U)(255*x+.5f));
                }
                return rgb;
            }
        }
    }
    return default_color;
}
static void face_colors(U faces,U *colors) {
    U num=i3_word(i3_data+nodes[faces].off+6);
    for(U i=0;i<num;i++) colors[i]=default_color;
    for(U j=faces+1;j<nodes[faces].end;j=nodes[j].end) {
        if(nodes[j].id!=0x4130) continue;
        const char *name=(const char *)i3_data+nodes[j].off+6;
        U len=0;
        while(name[len]) len++;
        for(U i=0;i<count;i++) if(nodes[i].id==0xafff) {
            const char *s=node_name(i);
            U k=0;
            while(k<len && s[k]==name[k]) k++;
            if(k!=len || s[k]) continue;
            U rgb=diffuse(i);
            const Byte *list=(const Byte *)name+len+1;
            for(U a=0;a<i3_word(list);a++) {
                U face=i3_word(list+2+2*a);
                if(face<num) colors[face]=rgb;
            }
            break;
        }
    }
}
