// lib/obj/iconv.h subset for in-place conversion to the system font.
enum { CH_UTF8, CH_KOI8, CH_CP1251, CH_CP1252, CH_ISO8859_5, CH_CP866, CH_AUTO };
static const char charsets[]="UTF-8\0    KOI8-R\0   CP1251\0   CP1252\0   ISO8859-5\0CP866\0    AUTO";
static int cmm_scalar(const byte *s, dword size, dword &at) {
    byte first=s[at++];
    if (first<128) return first;
    if (first<194 || first>244) return -1;
    unsigned n=first<224 ? 1 : first<240 ? 2 : 3;
    if (n>size-at) return -1;
    int cp=first & (63>>n);
    for (unsigned i=0;i<n;i++) {
        if ((s[at]&192)!=128) return -1;
        cp=(cp<<6)|(s[at++]&63);
    }
    if ((n==2 && cp<2048) || (n==3 && cp<65536) ||
        (cp>=0xd800 && cp<=0xdfff) || cp>0x10ffff) return -1;
    return cp;
}
static int cmm_detect_charset(const byte *s,dword n) {
    dword i=0;
    while (i<n) if (cmm_scalar(s,n,i)<0) {
        // Original Quark CP1251 heuristic, otherwise use the DOS page.
        unsigned count=0;
        for (i=0;i<n;i++)
            if ((s[i]==246 && ++count>5) || (s[i]==239 && i+1<n && s[i+1]==240))
                return CH_CP1251;
        return CH_CP866;
    }
    return CH_UTF8;
}
static addr ChangeCharset(int from,int to,addr buffer) {
    static const byte pages[4][128]={CMM_PAGE_TABLES};
    static const word oem[128]={CMM_OEM_UNICODE};
    if (!buffer || to!=CH_CP866 || (unsigned)from>CH_AUTO) return 0;
    byte *s=(byte *)buffer;
    dword n=cmm_length((const char *)s);
    if (from==CH_AUTO) from=cmm_detect_charset(s,n);
    if (from==CH_CP866) return buffer;
    if (from!=CH_UTF8) {
        for (dword i=0;i<n;i++) if (s[i]>=128) s[i]=pages[from-1][s[i]-128];
        return buffer;
    }
    dword i=0,j=0;
    while (i<n) {
        int cp=cmm_scalar(s,n,i);
        if (!j && cp==0xfeff) continue;
        if ((unsigned)cp<128) { s[j++]=(byte)cp; continue; }
        byte c='?';
        for (int k=0;k<128;k++) if (oem[k]==cp) { c=(byte)(128+k); break; }
        s[j++]=c;
    }
    s[j]=0;
    return buffer;
}
