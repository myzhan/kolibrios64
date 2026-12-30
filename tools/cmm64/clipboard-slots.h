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
    long n=cmm_clip_read(index,0,0,revision,&meta);
    if (n<=0 || n>(meta.type==1 ? 64 : 8)*1024*1024) return 0;
    bool text=meta.type==0 || meta.type==4;
    if (latest && (!text || n>3*65535)) return 0;
    dword offset=text ? 12 : 8;
    byte *p=(byte *)cmm_try_allocate(offset+n+1);
    if (!p) return 0;
    if (cmm_clip_read(index,p+offset,n,revision,&meta)!=n) {
        cmm_release(p);
        return 0;
    }
    dword *header=(dword *)p;
    header[0]=(dword)n+offset;
    header[1]=meta.type==4 ? SLOT_DATA_TYPE_TEXT_BLOCK :
              !meta.type ? SLOT_DATA_TYPE_TEXT :
              meta.type==1 ? SLOT_DATA_TYPE_IMAGE : SLOT_DATA_TYPE_RAW;
    if (text) header[2]=meta.encoding;
    p[offset+n]=0;
    return (addr)p;
}
static addr Clipboard__GetSlotData(dword index) { return cmm_clip_slot(index,false); }
static int Clipboard__DeleteLastSlot() { return cmm_call(13,7,0,0,0)!=0; }
static int Clipboard__SetSlotData(dword bytes,addr data) {
    if (!data || bytes<8) return 1;
    const dword *header=(const dword *)data;
    if (bytes!=header[0]) return 1;
    if (header[1]==SLOT_DATA_TYPE_TEXT || header[1]==SLOT_DATA_TYPE_TEXT_BLOCK) {
        if (bytes<=12 || header[2]>3) return 1;
        return cmm_call(13,header[1]==SLOT_DATA_TYPE_TEXT ? 131 : 206,data+12,bytes-12,header[2])!=0;
    }
    if (header[1]!=SLOT_DATA_TYPE_RAW && header[1]!=SLOT_DATA_TYPE_IMAGE) return 1;
    return cmm_call(13,6,data+8,bytes-8,header[1]==SLOT_DATA_TYPE_IMAGE ? 1:2)!=0;
}
static int cmm_copy_text(const char *s) {
    if (!s || !*s) return 1;
    return cmm_call(13,131,(addr)s,cmm_length(s),1)!=0;
}
#define Clipboard__CopyText(text) cmm_copy_text((const char *)(text))
