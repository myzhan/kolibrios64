// Keep array bounds through #name and #name+offset. A raw address cannot
// implicitly construct a destination because it carries no capacity.
struct CmmOutput {
    byte *data;
    qword capacity;
    template<class T, qword N>
    CmmOutput(T (&dst)[N],qword offset=0):data((byte *)dst),capacity(N) {
        static_assert(sizeof(T)==1,"C-- string output needs a byte array");
        if (offset>=N) capacity=0;
        else { data+=offset; capacity-=offset; }
    }
};
static bool cmm_string_write(CmmOutput dst,addr source,bool append,
                             qword count=~0UL) {
    qword capacity=dst.capacity;
    if (!source || !capacity) return false;
    qword start=0;
    if (append) while (start<capacity && dst.data[start]) ++start;
    if (start==capacity) return false;
    const byte *s=(const byte *)source;
    qword n=0;
    while (n<capacity-start && n<count && s[n]) ++n;
    if (n==capacity-start) return false;
    memmov((addr)dst.data+start,source,(dword)n);
    dst.data[start+n]=0;
    return true;
}
static bool cmm_string_char(CmmOutput dst,byte c) {
    return cmm_string_write(dst,(addr)&c,true,1);
}
static bool cmm_strncat(CmmOutput dst,addr source,qword capacity) {
    if (capacity>dst.capacity) capacity=dst.capacity;
    qword used=0;
    while (used<capacity && dst.data[used]) ++used;
    if (used==capacity) return false;
    dst.data+=used;
    dst.capacity=capacity-used;
    return cmm_string_write(dst,source,false,dst.capacity-1);
}
#define strcpy(dst,s) cmm_string_write(dst,(addr)(s),false)
#define strcat(dst,s) cmm_string_write(dst,(addr)(s),true)
#define chrcat(dst,c) cmm_string_char(dst,(byte)(c))
// strncpy counts source bytes. strncat limits the whole destination.
#define strncpy(dst,s,n) cmm_string_write(dst,(addr)(s),false,(n))
#define strncat(dst,s,n) cmm_strncat(dst,(addr)(s),(n))
