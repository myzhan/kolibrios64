// C-- slots have a leading size and type; only text has an encoding word.
// K64 stores metadata separately. Keep query and copy on one revision.
enum { SLOT_DATA_TYPE_TEXT, SLOT_DATA_TYPE_TEXT_BLOCK, SLOT_DATA_TYPE_IMAGE, SLOT_DATA_TYPE_RAW };
struct CmmClipMeta { dword type,encoding; };
extern "C" long cmm_clip_count(qword *);
extern "C" long cmm_clip_read(dword,void *,qword,qword,CmmClipMeta *);
extern "C" long cmm_clip_convert(void *,void *,dword,dword);

/* K64_CLIP_SLOTS */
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
