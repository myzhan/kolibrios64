/* PlayNote input is signed little-endian 48 kHz, mono, 16-bit PCM. */
typedef unsigned char Byte;
typedef unsigned long Size;
extern long native_call(long,long,long,long,long);
extern int decode_kp(Byte *,unsigned,const Byte *,unsigned);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
static unsigned u32(const Byte *p) {return p[0]|(p[1]<<8)|(p[2]<<16)|((unsigned)p[3]<<24);}
static int submit_pcm(const Byte *data,Size size) {
    while(size) {
        unsigned count=size<2048?size:2048;
        long r=OS(13,61,data,count,1);
        if(r==-12) {OS(15,0,1,0,0);continue;}
        if(r!=count)return 0;
        data+=count;size-=count;
    }
    return 1;
}
int play_sample(const char *path) {
    if(!path || !path[0])return 1;
    Byte stat[64],buf[2048];
    if(OS(8,path,stat,0,0)<0 || (stat[8]&16))return 2;
    unsigned size=u32(stat);
    if(!size)return 2;
    long fd=OS(4,path,0,0,0);
    if(fd<0)return 2;
    int status=2;
    long n=OS(5,fd,buf,sizeof(buf),0);
    if(n<0)goto close;
    if(n>=16 && u32(buf)==0x4b43504b) {
        unsigned out=u32(buf+4);
        if(u32(buf+8)!=1 || !out || (out&1) || (Size)size+out>64UL*1024*1024)goto close;
        long addr=OS(13,57,(Size)size+out,0,0);
        if(addr<0)goto close;
        Byte *p=(Byte *)addr;
        unsigned pos=0;
        if(OS(7,fd,0,0,0)<0)goto close;
        while(pos<size) {
            n=OS(5,fd,p+pos,size-pos,0);
            if(n<=0)goto close;
            pos+=n;
        }
        Byte tmp=p[12];p[12]=p[15];p[15]=tmp;
        tmp=p[13];p[13]=p[14];p[14]=tmp;
        if(!decode_kp(p+size,out,p+11,size-11))goto close;
        status=submit_pcm(p+size,out)?0:3;
    } else {
        if(size&1)goto close;
        unsigned total=0;
        while(n>0) {
            if((n&1)||!submit_pcm(buf,n)) {status=3;goto close;}
            total+=n;
            n=OS(5,fd,buf,sizeof(buf),0);
        }
        status=total==size && n==0?0:2;
    }
close:
    OS(6,fd,0,0,0);
    return status;
}
