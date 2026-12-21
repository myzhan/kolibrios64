// C-- slots have a leading size and type; only text has an encoding word.
// K64 stores metadata separately. Keep query and copy on one revision.
enum { SLOT_DATA_TYPE_TEXT, SLOT_DATA_TYPE_TEXT_BLOCK, SLOT_DATA_TYPE_IMAGE, SLOT_DATA_TYPE_RAW };
struct CmmClipMeta { dword type,encoding; };
extern "C" long cmm_clip_count(qword *);
extern "C" long cmm_clip_read(dword,void *,qword,qword,CmmClipMeta *);
extern "C" long cmm_clip_convert(void *,void *,dword,dword);

static dword Clipboard__GetSlotCount() {
    qword revision;
    return (dword)cmm_clip_count(&revision);
}
static addr cmm_clip_slot(dword index,bool latest) {
    qword revision;
    long count=cmm_clip_count(&revision);
    if (count<=0) return 0;
    if (latest) index=(dword)count-1;
    if (index>=(dword)count) return 0;
    CmmClipMeta meta;
    long n=cmm_clip_read(index,nullptr,0,revision,&meta);
    if (n<=0 || n>8*1024*1024 || (latest && (meta.type || n>3*65535))) return 0;
    dword offset=meta.type ? 8 : 12;
    byte *p=(byte *)cmm_try_allocate(offset+n+1);
    if (!p) return 0;
    if (cmm_clip_read(index,p+offset,n,revision,&meta)!=n) {
        cmm_release(p);
        return 0;
    }
    dword *header=(dword *)p;
    header[0]=(dword)n+offset;
    header[1]=!meta.type ? SLOT_DATA_TYPE_TEXT :
              meta.type==1 ? SLOT_DATA_TYPE_IMAGE : SLOT_DATA_TYPE_RAW;
    if (!meta.type) header[2]=meta.encoding;
    p[offset+n]=0;
    return (addr)p;
}
static addr Clipboard__GetSlotData(dword index) { return cmm_clip_slot(index,false); }
static int Clipboard__DeleteLastSlot() { return cmm_call(13,7,0,0,0)!=0; }
static int Clipboard__SetSlotData(dword bytes,addr data) {
    if (!data || bytes<8) return 1;
    const dword *header=(const dword *)data;
    if (bytes!=header[0]) return 1;
    if (header[1]==SLOT_DATA_TYPE_TEXT) {
        if (bytes<=12 || header[2]>3) return 1;
        return cmm_call(13,131,data+12,bytes-12,header[2])!=0;
    }
    if (header[1]!=SLOT_DATA_TYPE_RAW && header[1]!=SLOT_DATA_TYPE_IMAGE) return 1;
    return cmm_call(13,6,data+8,bytes-8,header[1]==SLOT_DATA_TYPE_IMAGE ? 1:2)!=0;
}
template<class P> static void Clipboard__CopyText(P text) {
    const char *s=(const char *)text;
    if (s && *s) cmm_call(13,131,(addr)s,cmm_length(s),1);
}
static long cmm_to_oem(char *text,dword n,dword encoding) {
    if (!n || encoding==1) return n;
    void *tmp=cmm_try_allocate(n);
    if (!tmp) return -1;
    long result=cmm_clip_convert(text,tmp,n,encoding);
    cmm_release(tmp);
    return result;
}
static void utf8rutodos(addr p) {
    char *s=(char *)p;
    long n=cmm_to_oem(s,cmm_length(s),0);
    s[n<0 ? 0:n]=0;
}
