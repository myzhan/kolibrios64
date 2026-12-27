/* Native libsound. The service receives byte snapshots, never client
 * pointers. Large writes are split across bounded IOCTL packets. */
#include <sound.h>
#include <sys/ksys.h>

static ksys_drv_hand_t mixer,hardware;

static int control(ksys_drv_hand_t driver,unsigned op,void *in,unsigned n,void *out,unsigned m)
{
    if (!driver || (m && !out)) return -1;
    ksys_ioctl_t io={driver,op,in,n,out,m};
    for (int i=0;i<300;i++) {
        int status=_ksys_driver_control(&io);
        if (status!=-12) return status;
        k64_call(10,4,1,0,0);
    }
    return -1;
}

int InitSound(int *version)
{
    if (!version) return -1;
    hardware=_ksys_load_driver("SOUND");
    mixer=_ksys_load_driver("INFINITY");
    if (!hardware || !mixer) return -1;
    return control(mixer,SRV_GETVERSION,0,0,version,4);
}
int GetMasterVol(int *out) { return control(hardware,7,0,0,out,4); }
int SetMasterVol(int level) { return control(hardware,6,&level,4,0,0); }
int GetDevTime(int *out) { return control(hardware,9,0,0,out,4); }

int CreateBuffer(unsigned fmt,int bytes,SNDBUF *out)
{
    unsigned a[2]={fmt,bytes};
    return control(mixer,SND_CREATE_BUFF,a,8,out,4);
}
int DestroyBuffer(SNDBUF h) { return control(mixer,SND_DESTROY_BUFF,&h,4,0,0); }
int StopBuffer(SNDBUF h) { return control(mixer,SND_STOP,&h,4,0,0); }
int GetFormat(SNDBUF h,unsigned *fmt) { return control(mixer,SND_GETFORMAT,&h,4,fmt,4); }
int GetBufferSize(SNDBUF h,int *n) { return control(mixer,SND_GETBUFFSIZE,&h,4,n,4); }
int GetBufferFree(SNDBUF h,int *n) { return control(mixer,SND_GETFREESPACE,&h,4,n,4); }
int GetBufferPos(SNDBUF h,int *p) { return control(mixer,SND_GETPOS,&h,4,p,4); }
int GetPan(SNDBUF h,int *p) { return control(mixer,SND_GETPAN,&h,4,p,4); }
int GetTimeStamp(SNDBUF h,double *p) { return control(mixer,SND_GETTIMESTAMP,&h,4,p,8); }
int SetTimeBase(SNDBUF h,double base)
{
    unsigned a[3]={h};
    memcpy(a+1,&base,8);
    return control(mixer,SND_SETTIMEBASE,a,12,0,0);
}
static int update(SNDBUF h,unsigned op,unsigned value)
{
    unsigned a[2]={h,value};
    return control(mixer,op,a,8,0,0);
}
int SetFormat(SNDBUF h,unsigned fmt) { return update(h,SND_SETFORMAT,fmt); }
int ResetBuffer(SNDBUF h,unsigned flags) { return update(h,SND_RESET,flags); }
int SetBufferPos(SNDBUF h,int pos) { return update(h,SND_SETPOS,pos); }
int SetPan(SNDBUF h,int pan) { return update(h,SND_SETPAN,pan) ? -1 : 1; }
int SetVolume(SNDBUF h,int left,int right)
{
    int a[3]={h,left,right};
    return control(mixer,SND_SETVOLUME,a,12,0,0) ? -1 : 1;
}
int GetVolume(SNDBUF h,int *left,int *right)
{
    int v[2];
    if (!left || !right || control(mixer,SND_GETVOLUME,&h,4,v,8)) return -1;
    *left=v[0];
    *right=v[1];
    return 0;
}
static int transfer(SNDBUF h,unsigned op,void *src,int offset,int size)
{
    struct { unsigned handle,offset; unsigned char bytes[4088]; } packet;
    if (!src || size<0 || offset<0 || size>2147483647-offset) return -1;
    packet.handle=h;
    packet.offset=offset;
    unsigned char *p=src;
    while (size) {
        int n=size>4088 ? 4088 : size;
        memcpy(packet.bytes,p,n);
        if (control(mixer,op,&packet,n+8,0,0)) return -1;
        if (op==SND_SETBUFF) packet.offset+=n;
        size-=n;
        p+=n;
    }
    return 0;
}
int SetBuffer(SNDBUF h,void *p,int offset,int n) { return transfer(h,SND_SETBUFF,p,offset,n); }
int WaveOut(SNDBUF h,void *p,int n) { return transfer(h,SND_OUT,p,0,n); }

/* Wait outside the service, so one synchronous player never blocks
 * other clients from submitting sound or stopping the same stream. */
int DrainBuffer(SNDBUF h)
{
    unsigned old=0;
    for (int idle=0;idle<300;idle++) {
        unsigned progress;
        if (control(mixer,SND_GETSTATE,&h,4,&progress,4)) return -1;
        if (!progress) return 0;
        if (progress!=old) { old=progress; idle=0; }
        k64_call(10,4,1,0,0);
    }
    return -1;
}
int PlayBuffer(SNDBUF h,unsigned flags)
{
    if (update(h,SND_PLAY,flags)) return -1;
    return flags&PLAY_SYNC ? DrainBuffer(h) : 0;
}

unsigned test_wav(WAVEHEADER *h)
{
    static const unsigned rates[]={48000,44100,32000,24000,22050,16000,12000,11025,8000};
    if (!h || h->riff_id!=0x46464952 || h->riff_format!=0x45564157 ||
        h->wFormatTag!=1 || (h->nChannels!=1 && h->nChannels!=2) ||
        (h->wBitsPerSample!=8 && h->wBitsPerSample!=16)) return 0;
    for (unsigned i=0;i<9;i++)
        if (rates[i]==h->nSamplesPerSec)
            return 1+i*2+(h->nChannels==1)+(h->wBitsPerSample==8?18:0);
    return 0;
}
