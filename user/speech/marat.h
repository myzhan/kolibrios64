// Read the KolibriOS Marat sample bank. Its first table maps single CP866
// bytes to ordered syllable tables. Each syllable points to a RIFF recording.
#ifndef MARAT_H
#define MARAT_H
typedef unsigned char Byte;
typedef unsigned U;
enum { BANK_CAP=5*1024*1024, CHUNK=1024 };
typedef struct {
    const Byte *bank,*samples,*text;
    U size,frames,phase,pause,pending;
    short pcm[CHUNK];
} Voice;

static inline Byte cp_lower(Byte c) {
    if((c>='A' && c<='Z') || (c>=128 && c<=143)) return c+32;
    if(c>=144 && c<=159) return c+80;
    return c==240?241:c;
}
static inline U little(const Byte *p) {
    return p[0]|p[1]<<8|p[2]<<16|(U)p[3]<<24;
}
static inline int voice_select(Voice *v) {
    const Byte *b=v->bank,*s=v->text;
    U n=v->size,table=0;
    if(n<12 || n>BANK_CAP) return -1;
    for(U i=0;i<=n-8 && i<256*8;i+=8) {
        U key=little(b+i);
        if(!key) break;
        if(key>=n) return -1;
        if(b[key]==cp_lower(*s)) {table=little(b+i+4);break;}
    }
    if(!table) {v->text++;return 0;}
    for(U j=0;j<256 && table<=n-8;j++,table+=8) {
        U key=little(b+table);
        if(!key || key>n-3) return -1;
        int len=b[key+1]?2:1;
        if(b[key+len] || b[key]!=cp_lower(s[0]) || (len==2 && b[key+1]!=cp_lower(s[1]))) continue;
        U off=little(b+table+4);
        if(n-off<46 || off>n) return -1;
        const Byte *p=b+off;
        if(little(p)!=0x46464952 || little(p+8)!=0x45564157 || little(p+12)!=0x20746d66 ||
           little(p+16)!=18 || little(p+20)!=0x10001 || little(p+24)!=22050 ||
           p[34]!=16 || p[35] || little(p+38)!=0x61746164) return -1;
        U bytes=little(p+42);
        if(!bytes || bytes>n-off-46 || bytes%2 || bytes>2000000) return -1;
        v->samples=p+46;v->frames=bytes/2;v->phase=0;v->text+=len;
        return len;
    }
    return -1;
}
static inline int voice_start(Voice *v,const Byte *bank,U size,const Byte *text) {
    v->bank=bank;v->size=size;v->text=text;
    v->pause=v->frames=v->phase=v->pending=0;
    while(*v->text) {
        int r=voice_select(v);
        if(r) return r>0;
    }
    return 0;
}
static inline int sample16(const Byte *p) {return (short)(p[0]|p[1]<<8);}
// 22050/48000 = 147/320. Keep the numerator integral across output blocks.
static inline int voice_fill(Voice *v) {
    int count=0;
    while(count<CHUNK) {
        if(v->pause) {v->pcm[count++]=0;v->pause--;continue;}
        U pos=v->phase/320;
        if(pos>=v->frames) {
            if(!*v->text) break;
            Byte c=*v->text;
            int r=voice_select(v);
            if(r<0) return -1;
            if(!r) v->pause=(c==',' || c=='.' || c==';')?7200:c==' '?1800:0;
            continue;
        }
        int f=v->phase%320;
        int a=sample16(v->samples+pos*2);
        int b=pos+1<v->frames?sample16(v->samples+pos*2+2):a;
        v->pcm[count++]=(short)((a*(320-f)+b*f)/320);
        v->phase+=147;
    }
    return count*2;
}
#endif
