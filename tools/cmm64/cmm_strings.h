// Kolibri C-- lib/strings.h. Keep byte addresses full-width even though
// lengths and the one-based strrchr result are dwords.
static byte cmm_fold(byte c) {
    return c>='A' && c<='Z' ? (byte)(c+32) : c;
}
static void cmm_lower(byte *s) {
    for (; *s; ++s) *s=cmm_fold(*s);
}
static dword cmm_strnlen(const byte *s,dword n) {
    dword i=0;
    while (i<n && s[i]) ++i;
    return i;
}
static int cmm_str_compare(const byte *a,const byte *b,dword n,int fold) {
    while (n--) {
        byte x=*a++, y=*b++;
        if (fold) { x=cmm_fold(x); y=cmm_fold(y); }
        if (x!=y || !x) return (int)x-y;
    }
    return 0;
}
static addr cmm_strchr(const byte *s,byte c) {
    for (; *s; ++s) if (*s==c) return (addr)s;
    return 0;
}
static dword cmm_strrchr(const byte *s,byte c) {
    dword pos=0,i=0;
    do {
        ++i;
        if (*s==c) pos=i;
    } while (*s++);
    return pos;
}
static addr cmm_find(const byte *s,const byte *needle,int fold) {
    if (!*needle) return 0;
    for (; *s; ++s) {
        const byte *p=s,*q=needle;
        while (*q && *p && (fold ? cmm_fold(*p)==cmm_fold(*q) : *p==*q)) {
            ++p;
            ++q;
        }
        // WebView reads the URL immediately after strstri(data,"URL=").
        if (!*q) return (addr)(fold ? p : s);
    }
    return 0;
}
static void cmm_replace_char(byte *s,byte from,byte to,int length) {
    for (int i=0;i<length;++i) if (s[i]==from) s[i]=to;
}
#define replace_char(s,a,b,n) cmm_replace_char((byte *)(s),(a),(b),(n))
#define strlwr(s) cmm_lower((byte *)(s))
#define strnlen(s,n) cmm_strnlen((const byte *)(s),(n))
#define strncmp(a,b,n) cmm_str_compare((const byte *)(a),(const byte *)(b),(n),0)
#define strcmpi(a,b) cmm_str_compare((const byte *)(a),(const byte *)(b),~0u,1)
#define strchr(s,c) cmm_strchr((const byte *)(s),(c))
#define strrchr(s,c) cmm_strrchr((const byte *)(s),(c))
#define strstr(s,t) cmm_find((const byte *)(s),(const byte *)(t),0)
#define strstri(s,t) cmm_find((const byte *)(s),(const byte *)(t),1)

// Whitespace in lib/strings.h excludes vertical tab and form feed.
static int __isWhite(int c) { return c==13 || c==32 || c==10 || c==9; }
static addr cmm_strchrw(const byte *s,addr n) {
    for (; n && *s; --n,++s) if (__isWhite(*s)) return (addr)s;
    return 0;
}
static dword cmm_chrlnum(const byte *s,byte c,addr n) {
    dword result=0;
    for (; n && *s; --n,++s) result+=*s==c;
    return result;
}
static void cmm_trim(byte *s,int left,int right) {
    byte *out=s,*end=s;
    if (left) while (__isWhite(*s)) ++s;
    while (*s) {
        byte c=*s++;
        *out++=c;
        if (!__isWhite(c)) end=out;
    }
    *(right ? end : out)=0;
}
#define strchrw(s,n) cmm_strchrw((const byte *)(s),(n))
#define chrlnum(s,c,n) cmm_chrlnum((const byte *)(s),(c),(n))
#define strltrim(s) cmm_trim((byte *)(s),1,0)
#define strrtrim(s) cmm_trim((byte *)(s),0,1)
#define strtrim(s) cmm_trim((byte *)(s),1,1)
