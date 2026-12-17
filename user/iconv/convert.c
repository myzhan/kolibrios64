// K64 extension of the original iconv.c dispatch. The caller provides
// 64-bit counters and pointers (System V ABI). Stop on a complete scalar
// boundary, including when an output span ends with exactly one free byte.
    while (*inbytesleft) {
        if (!*outbytesleft) return -12;
        const unsigned char *src=(const unsigned char *)*inbuf;
        if (from==UTF_8 && *src>0xf4) return -10;
        int available=*inbytesleft>4?4:(int)*inbytesleft;
        ucs4_t wc;
        int converted=mbtowc(0,&wc,src,available);
        if (converted==RET_TOOFEW(0)) return strict?-13:-10;
        if (converted<1 || wc>0x10ffff || (wc>=0xd800 && wc<0xe000)) return -10;
        int room=*outbytesleft>4?4:(int)*outbytesleft;
        int written=wctomb(0,(unsigned char *)*outbuf,wc,room);
        if (written==RET_TOOSMALL) return -12;
        if (written<0) {
            if (strict) return -11;
            written=0; // Original iconv silently skips unmappable scalars.
        }
        *inbuf+=converted;
        *inbytesleft-=converted;
        *outbuf+=written;
        *outbytesleft-=written;
    }
    return 0;
}
long iconv(iconv_t cd,const char **src,size_t *left,char **dst,size_t *space) {
    return convert(cd,src,left,dst,space,0);
}
long iconv_strict(iconv_t cd,const char **src,size_t *left,char **dst,size_t *space) {
    return convert(cd,src,left,dst,space,1);
}
