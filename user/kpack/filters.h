/* Shared KPCK branch filters. The caller supplies Byte and memcpy. */
static unsigned load32(const Byte *p) { return p[0]|(p[1]<<8)|(p[2]<<16)|((unsigned)p[3]<<24); }
static void store32(Byte *p,unsigned v) { for(int i=0;i<4;++i) { p[i]=v; v>>=8; } }
static unsigned align16(unsigned n) { return (n+15)&~15u; }

/* Return the offset of the next relative operand. The second KPCK filter
 * also recognizes conditional jumps. The caller skips converted operands. */
static unsigned next_operand(const Byte *in,unsigned size,unsigned pos,int branches) {
    while(pos<size) {
        unsigned ch=in[pos++];
        if(branches) {
            while(ch==15 && pos<size) {
                ch=in[pos++];
                if(ch>=128 && ch<144) return pos;
            }
        }
        if(ch==232 || ch==233) return pos;
    }
    return size;
}
static unsigned filter(const Byte *src,Byte *dst,unsigned size,int branches,Byte *tag) {
    Byte reserved[256]={0};
    unsigned count=0;
    for(int pass=0;pass<2;++pass) {
        if(pass) memcpy(dst,src,size);
        for(unsigned pos=0;pos<size;) {
            pos=next_operand(src,size,pos,branches);
            if(size-pos<4) break;
            unsigned target=load32(src+pos)+pos+4;
            if(target>=size || target>=0x1000000) { reserved[src[pos]]=1; continue; }
            if(pass) {
                dst[pos]=*tag; dst[pos+1]=target>>16; dst[pos+2]=target>>8; dst[pos+3]=target;
            } else ++count;
            pos+=4;
        }
        if(!pass) {
            int t=0; while(t<256 && reserved[t]) ++t;
            if(!count || t==256) return 0;
            *tag=t;
        }
    }
    return count;
}
static int restore(Byte *out,unsigned size,int branches,unsigned count,Byte tag) {
    unsigned pos=0;
    while(count) {
        pos=next_operand(out,size,pos,branches);
        if(size-pos<4) return 0;
        if(out[pos]!=tag) continue;
        unsigned target=((unsigned)out[pos+1]<<16)|(out[pos+2]<<8)|out[pos+3];
        if(target>=size) return 0;
        store32(out+pos,target-(pos+4));
        pos+=4; --count;
    }
    return 1;
}
