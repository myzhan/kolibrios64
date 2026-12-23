// TextEdit SYN data layout and keyword flags from box_lib/t_edit.asm.
// Each table is read from the guest disk. Never trust counts in the header.
typedef unsigned char Byte;
typedef unsigned int U32;
typedef struct {
    Byte word[40];
    U32 help;
    Byte flags, end, escape, color;
} Keyword;
typedef struct {
    U32 colors, count, cursor, caption, paper, border, selection, current;
    U32 palette[];
} Syntax;
_Static_assert(sizeof(Keyword)==48 && sizeof(Syntax)==32,"SYN layout");

static int alpha(Byte c) {
    return (unsigned)((c|32)-'a')<26 || c=='_';
}
static int ident(Byte c) {
    return alpha(c) || (unsigned)(c-'0')<10;
}

// Bucket entries by first byte. Preserve matching of unsorted custom files.
int te_index(const Syntax *s, unsigned size, U32 *links) {
    if (size<32 || size>410000 || !s->colors || s->colors>256 ||
        32+s->colors*4>size || s->count>(size-32-s->colors*4)/48) return 0;
    const Keyword *keys=(const Keyword *)(s->palette+s->colors);
    for (unsigned i=0;i<256;i++) links[i]=0;
    for (unsigned i=s->count;i;i--) {
        const Keyword *key=&keys[i-1];
        if (key->color>=s->colors || !key->word[0]) continue;
        links[255+i]=links[key->word[0]];
        links[key->word[0]]=i;
    }
    return 1;
}

// Paint whole tokens, keeping strings and comments intact across line breaks.
void te_color(const Syntax *s, const U32 *links, const Byte *text, unsigned len,
                  Byte *ink) {
    const Keyword *keys=(const Keyword *)(s->palette+s->colors);
    for (unsigned p=0;p<len;) {
        unsigned matched=0;
        const Keyword *best=0;
        Byte before=p ? text[p-1] : 0;
        for (U32 i=links[text[p]];i;i=links[255+i]) {
            const Keyword *k=&keys[i-1];
            unsigned f=k->flags;
            if (((f&1) && ident(before)) || ((f&8) && alpha(before))) continue;
            unsigned n=1;
            while (n<40 && k->word[n] && p+n<len && text[p+n]==k->word[n]) ++n;
            if ((n<40 && k->word[n]) || n<=matched) continue;
            Byte after=p+n<len ? text[p+n] : 0;
            if ((f&2) && ident(after)) continue;
            best=k;
            matched=n;
        }
        if (!best) {
            ink[p++]=0;
            continue;
        }
        unsigned end=p+matched;
        if (best->flags&4) {
            Byte stop=best->end==13 ? 10 : best->end;
            while (end<len) {
                Byte c=text[end++];
                if (c==stop) break;
                if (best->escape && c==best->escape && end<len) ++end;
            }
        } else if (best->flags&16) {
            while (end<len && (unsigned)(text[end]-'0')<10) ++end;
        }
        while (p<end) ink[p++]=best->color;
    }
}

// The keyword browser offers an ASCII prefix search. Copy bounded records,
// since the 40-byte name in a SYN record need not have a trailing NUL.
unsigned te_filter(const Syntax *s, const Byte *prefix, unsigned selected, Byte rows[8][41],
                   unsigned size, Byte *help) {
    help[0]=0;
    const Keyword *keys=(const Keyword *)(s->palette+s->colors);
    unsigned count=0, first=selected & ~7u;
    for (unsigned i=0;i<s->count;i++) {
        const Byte *name=keys[i].word;
        unsigned n=0;
        while (n<40 && name[n]>=32 && name[n]<127) ++n;
        if (!n || (n<40 && name[n])) continue;
        unsigned j=0;
        while (j<n && prefix[j]) {
            if (prefix[j]!=name[j] && !(alpha(name[j]) && name[j]!='_' &&
                                        (prefix[j]^name[j])==32)) break;
            ++j;
        }
        if (prefix[j]) continue;
        unsigned row=count++-first;
        if (row>=8) continue;
        for (unsigned p=0;p<n;p++) rows[row][p]=name[p];
        rows[row][n]=0;
        // Help offsets are relative to the byte after the last record.
        // te_index validated the record span, but not the optional strings.
        if (count-1==selected && keys[i].help) {
            const Byte *base=(const Byte *)(keys+s->count);
            unsigned bytes=size-(unsigned)(base-(const Byte *)s);
            unsigned out=0;
            for (unsigned pos=keys[i].help; pos<bytes && out<4*46 && base[pos]; ++pos) {
                Byte ch=base[pos];
                if (ch=='\r') continue;
                if (ch=='\n') {
                    do help[out++]=' '; while (out%46);
                } else help[out++]=ch<32 ? ' ' : ch;
            }
            if (out<4*46) help[out]=0;
        }
    }
    return count;
}
