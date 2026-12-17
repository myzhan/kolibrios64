/* Native KPack file operations. File data is staged before replacing the
 * selected output. Each compression pass reads the same original bytes. */
typedef unsigned char Byte;
extern long native_call(long,long,long,long,long);
extern void lzma_set_dict_size(unsigned);
extern unsigned lzma_compress(const void *,void *,unsigned,void *);
extern int decode_kp(Byte *,unsigned,const Byte *,unsigned);
extern void *memcpy(void *,const void *,unsigned long);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
#define HEAP_LIMIT (64UL*1024*1024)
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
static int save(const char *path,const Byte *bytes,unsigned length) {
    if(OS(11,6,path,0,0)<0) return 0;
    while(length) {
        unsigned chunk=length>32768?32768:length;
        if(OS(11,7,bytes,chunk,0)<0) break;
        bytes+=chunk; length-=chunk;
    }
    if(!length && OS(11,8,0,0,0)==0) return 1;
    OS(11,9,0,0,0); return 0;
}
static const char *unpack_file(Byte *in,unsigned bytes,const char *dest) {
    if(bytes<16 || load32(in)!=0x4b43504b) return "File is not packed.";
    unsigned size=load32(in+4),method=load32(in+8);
    if(!size || (method!=1 && method!=65 && method!=129)) return "Unknown packing method.";
    unsigned footer=method==1?0:5;
    if(bytes<16+footer) return "File is damaged.";
    unsigned long space=(unsigned long)align16(bytes)+size;
    if(space>HEAP_LIMIT || OS(13,57,space,0,0)<0) return "Not enough memory.";
    Byte *out=in+align16(bytes);
    store32(in+12,__builtin_bswap32(load32(in+12)));
    if(!decode_kp(out,size,in+11,bytes-11-footer)) return "File is damaged.";
    if(footer && !restore(out,size,method==129,load32(in+bytes-5),in[bytes-1])) return "File is damaged.";
    return save(dest,out,size)?"Unpacked successful":"Cannot save output file.";
}
static char ratio_message[38];
static const char *pack_file(Byte *src,unsigned bytes,const char *dest) {
    if(bytes<17) return "Packed file would be larger.";
    unsigned dict=4096,logdict=12;
    while(dict<bytes && dict<(1u<<20)) { dict*=2; ++logdict; }
    unsigned srcstep=align16(bytes), cap=align16(bytes+bytes/8+1024);
    unsigned long required=2UL*srcstep+2UL*cap+0x509000+dict*19UL/2;
    if(required>HEAP_LIMIT || OS(13,57,required,0,0)<0) return "Not enough memory.";
    Byte *tmp=src+srcstep,*best=tmp+srcstep,*candidate=best+cap,*work=candidate+cap;
    lzma_set_dict_size(logdict);
    unsigned best_size=0,best_method=0;
    for(int pass=0;pass<3;++pass) {
        Byte tag=0; unsigned count=0;
        if(pass && !(count=filter(src,tmp,bytes,pass==2,&tag))) continue;
        unsigned n=lzma_compress(pass?tmp:src,candidate+11,bytes,work)+11;
        store32(candidate+12,__builtin_bswap32(load32(candidate+12)));
        if(pass) { store32(candidate+n,count); candidate[n+4]=tag; n+=5; }
        if(!best_size || n<best_size) {
            Byte *swap=best; best=candidate; candidate=swap;
            best_size=n; best_method=pass==1?65:(pass==2?129:1);
        }
    }
    if(best_size>=bytes) return "Packed file would be larger.";
    store32(best,0x4b43504b); store32(best+4,bytes); store32(best+8,best_method);
    if(!save(dest,best,best_size)) return "Cannot save output file.";
    const char *prefix="OK! Compression ratio: ";
    int i=0; while(prefix[i]) { ratio_message[i]=prefix[i]; ++i; }
    unsigned percent=(unsigned)(100UL*best_size/bytes);
    ratio_message[i++]='0'+percent/10; ratio_message[i++]='0'+percent%10;
    ratio_message[i++]='%'; ratio_message[i]=0; return ratio_message;
}
const char *kpack_file(const char *input,const char *dest,int decompress) {
    long fd=OS(4,input,0,0,0);
    if(fd<0) return "Cannot open input file.";
    long size=OS(7,fd,0,2,0);
    const char *message="Cannot read input file.";
    if(size>0 && (unsigned long)size<HEAP_LIMIT && OS(7,fd,0,0,0)==0) {
        long addr=OS(13,57,align16(size),0,0);
        if(addr<0) message="Not enough memory.";
        else {
            Byte *src=(Byte *)addr;
            unsigned read=0;
            while(read<(unsigned)size) {
                unsigned n=size-read;
                long got=OS(5,fd,src+read,n>32768?32768:n,0);
                if(got<=0) break;
                read+=got;
            }
            OS(6,fd,0,0,0); fd=-1;
            if(read==size) message=decompress?unpack_file(src,size,dest):pack_file(src,size,dest);
        }
    }
    if(fd>=0) OS(6,fd,0,0,0);
    OS(13,57,0,0,0);
    return message;
}

extern const char *pick_result(void);
extern long picker_pid(void);
extern void open_file_dialog(void);
extern void present(int,int);
extern int click_event(void),key_event(void);
extern const Byte *glyphs(void);
static unsigned *const pixels=(unsigned *)0x100600000UL;
enum { PATH=4096 };
static char fields[3][PATH],path_in[PATH],path_out[PATH];
static int editing,help;
static const char *message;
static unsigned length(const char *s) { unsigned n=0; while(s[n]) ++n; return n; }
static int copy(char *out,const char *s,unsigned cap) {
    unsigned n=length(s); if(n>=cap) return 0;
    memcpy(out,s,n+1); return 1;
}
static int join_path(char *out,const char *name) {
    if(!*name) return 0;
    if(*name=='/' || (name[0] && name[1]==':' && name[2]=='/')) return copy(out,name,PATH);
    unsigned n=length(fields[2]);
    if(!n || n+length(name)+(fields[2][n-1]!='/')>=PATH) return 0;
    copy(out,fields[2],PATH);
    if(out[n-1]!='/') out[n++]='/';
    return copy(out+n,name,PATH-n);
}
static void select_path(const char *s) {
    if(length(s)>=PATH) return;
    const char *name=s;
    for(const char *p=s;*p;++p) if(*p=='/') name=p+1;
    if(name!=s) {
        unsigned n=name-s-1;
        if(!n) n=1;
        memcpy(fields[2],s,n); fields[2][n]=0;
    }
    copy(fields[0],name,PATH); copy(fields[1],name,PATH);
}
static void box(int x,int y,int w,int h,unsigned color) {
    for(int j=0;j<h;++j) for(int i=0;i<w;++i) pixels[(y+j)*490+x+i]=color;
}
static void text(int x,int y,const char *s,int max,unsigned ink) {
    const Byte *font=glyphs();
    while(*s && max-->0) {
        const Byte *ch=font+(Byte)*s++*9;
        for(int j=0;j<9;++j) for(int i=0;i<5;++i)
            if(ch[j]&(1<<i)) pixels[(y+j)*490+x+i]=ink;
        x+=6;
    }
}
static void button(int x,int y,int w,const char *s) {
    box(x,y,w,20,0x888888); box(x+1,y+1,w-2,18,0xcccccc);
    text(x+5,y+5,s,(w-7)/6,0x333333);
}
static void draw(void) {
    static const char *const labels[]={" InFile:","OutFile:","   Path:"};
    box(0,0,490,350,0xe6e6e6);
    for(int i=0;i<3;++i) {
        int y=3+25*i;
        if(i==2) button(6,y,64,labels[i]); else text(8,y+4,labels[i],8,0x333333);
        box(75,y,302,20,editing==i?0x336699:0xa4c4e4); box(76,y+1,300,18,0xffffff);
        int n=length(fields[i]); text(79,y+5,fields[i]+(n>48?n-48:0),48,0);
    }
    button(382,3,103," Compress"); button(382,28,103,"Decompress"); button(465,53,18,"?");
    box(5,80,478,261,0x777777); box(7,82,474,257,0xffffff);
    text(12,89,"KPack - Kolibri Packer, version 0.22",76,0);
    text(12,102,"Uses LZMA v4.32 compression library",76,0);
    if(help) {
        text(12,128,"Written by diamond in 2006-2009 specially for KolibriOS",76,0);
        text(12,141,"LZMA is copyright (c) 1999-2005 by Igor Pavlov",76,0);
        text(12,167,"Select input with Path, enter an output name and choose an operation.",76,0);
    } else if(message) text(12,128,message,76,0);
    present(490,350);
}
static void run(int unpack) {
    help=0;
    if(!join_path(path_in,fields[0]) || !join_path(path_out,fields[1])) {
        message="Enter input and output filenames."; draw(); return;
    }
    message=unpack?"Decompressing...":"Compressing..."; draw();
    message=kpack_file(path_in,path_out,unpack); draw();
}
void kpack_main(const char *arg) {
    copy(fields[2],"/",PATH); draw();
    if(*arg) { select_path(arg); run(0); }
    for(;;) {
        if(picker_pid()) {
            const char *selected=pick_result();
            if(selected) { select_path(selected); draw(); }
        }
        long picker=picker_pid();
        long events=OS(15,picker?259:3,-1,0,picker);
        if(events&2) {
            int xy=click_event(),x=xy&65535,y=xy>>16;
            if(xy<0 || y<3) continue;
            if(x>=75 && x<377 && y<73) editing=(y-3)/25;
            else if(x>=382 && x<485 && y<23) run(0);
            else if(x>=382 && x<485 && y>=28 && y<48) run(1);
            else if(x>=465 && x<483 && y>=53 && y<73) help=!help;
            else if(x>=6 && x<70 && y>=53 && y<73) open_file_dialog();
            draw();
        }
        if(events&1) {
            int event=key_event(),scan=event>>8,ch=event&255;
            if(scan&128) continue;
            char *s=fields[editing]; unsigned n=length(s);
            if(scan==1) return;
            if(scan==15) editing=(editing+1)%3;
            else if(scan==14 && n) s[n-1]=0;
            else if(scan==0x153) s[0]=0;
            else if(scan==28 || scan==0x3f) run(0);
            else if(scan==0x40) run(1);
            else if(ch>=32 && ch<127 && n<PATH-1) { s[n]=ch; s[n+1]=0; }
            draw();
        }
    }
}
