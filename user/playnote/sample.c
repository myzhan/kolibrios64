/* The PCM backend shared by Beat and PlayNote. Compile this file on its own
 * for Beat, which supplies its own window and schedules successive samples. */
typedef unsigned char Byte;
typedef unsigned long Size;

extern long native_call(long, long, long, long, long);
extern int decode_kp(Byte *, unsigned, const Byte *, unsigned);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
enum {
    SYS_OPEN=4, SYS_READ=5, SYS_CLOSE=6, SYS_STAT=8, SYS_SYSTEM=13, SYS_WAIT=15,
    HEAP_RESIZE=57, PCM_WRITE=61, BUSY=-12, BLOCK=2048,
    PLAY_OK=0, BAD_FILE=2, DEVICE_ERROR=3
};

/* PCM is signed 48 kHz little-endian 16-bit mono. The kernel copies
 * accepted bytes into the device queue before PCM_WRITE returns. */
static int submit_pcm(const Byte *data, Size size)
{
    while (size) {
        Size count=size<BLOCK ? size : BLOCK;
        long n=OS(SYS_SYSTEM,PCM_WRITE,data,count,1);
        if (n==BUSY) {
            OS(SYS_WAIT,0,1,0,0);
            continue;
        }
        if (n<=0 || (n&1) || (Size)n>count) return DEVICE_ERROR;
        data+=n;
        size-=n;
    }
    return PLAY_OK;
}

static int read_all(long fd, Byte *p, Size size)
{
    while (size) {
        long n=OS(SYS_READ,fd,p,size,0);
        if (n<=0 || (Size)n>size) return 0;
        p+=n;
        size-=n;
    }
    return 1;
}

static unsigned u32(const Byte *p)
{
    return p[0]|(p[1]<<8)|(p[2]<<16)|((unsigned)p[3]<<24);
}

static int play_packed(long fd, const Byte *first, Size count, Size size)
{
    const Size limit=64UL*1024*1024;
    if (count<16 || u32(first+8)!=1) return BAD_FILE;
    unsigned out=u32(first+4);
    if (!out || (out&1) || out>limit || size>limit-out) return BAD_FILE;
    long addr=OS(SYS_SYSTEM,HEAP_RESIZE,size+out,0,0);
    if (addr<0) return BAD_FILE;
    Byte *p=(Byte *)addr;
    int result=BAD_FILE;
    for (Size i=0; i<count; ++i) p[i]=first[i];
    if (read_all(fd,p+count,size-count)) {
        /* KPCK stores the range coder's initial word in reverse byte order. */
        Byte t=p[12]; p[12]=p[15]; p[15]=t;
        t=p[13]; p[13]=p[14]; p[14]=t;
        if (decode_kp(p+size,out,p+11,(unsigned)size-11))
            result=submit_pcm(p+size,out);
    }
    OS(SYS_SYSTEM,HEAP_RESIZE,0,0,0);
    return result;
}

int play_sample(const char *path)
{
    Size stat[8];
    if (OS(SYS_STAT,path,stat,0,0)<0 || (stat[1]&16) || !stat[0]) return BAD_FILE;
    long fd=OS(SYS_OPEN,path,0,0,0);
    if (fd<0) return BAD_FILE;
    Size size=stat[0], left=size;
    Byte buf[BLOCK];
    int result=BAD_FILE;
    while (left) {
        Size count=left<sizeof buf ? left : sizeof buf;
        if (!read_all(fd,buf,count)) {
            result=BAD_FILE;
            break;
        }
        if (left==size && count>=4 && u32(buf)==0x4b43504b) {
            result=play_packed(fd,buf,count,size);
            break;
        }
        if (size&1) break;
        result=submit_pcm(buf,count);
        if (result!=PLAY_OK) break;
        left-=count;
    }
    OS(SYS_CLOSE,fd,0,0,0);
    return result;
}
