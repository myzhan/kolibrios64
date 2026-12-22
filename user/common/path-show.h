// BoxLib PathShow keeps six leading cells, three dots and the end of
// the path. Use complete characters for the native UTF-8 file manager.
// A null width function selects one-byte OEM text. Return source bytes.
static unsigned path_show_format(char *out,unsigned capacity,const char *src,
                                 unsigned cells,int exact,
                                 unsigned (*width)(const char *)) {
    unsigned n=0,total=0;
    if (!src || !capacity) return 0;
    while (src[n]) {
        total+=width ? width(src+n) : 1;
        ++n;
        if (width) while (((unsigned char)src[n]&192)==128) ++n;
    }
    if (!width && cells>=capacity) { cells=capacity-1; exact=0; }
    unsigned head=n,tail=n,dots=0;
    if (n>=capacity || total>cells || (total==cells && exact && cells>=10)) {
        // In narrow fields prefer a useful suffix over a partial prefix.
        dots=cells>3 && capacity>3 ? 3 : 0;
        unsigned keep=cells>=10 && total>=cells ? 6 : 0;
        unsigned used=0;
        head=0;
        while (head<n && used<keep) {
            unsigned w=width ? width(src+head) : 1;
            if (used+w>keep) break;
            used+=w;
            ++head;
            if (width) while (((unsigned char)src[head]&192)==128) ++head;
        }
        used+=dots;
        while (tail>head && used<cells) {
            unsigned prev=tail-1;
            if (width) while (prev>head && ((unsigned char)src[prev]&192)==128) --prev;
            unsigned w=width ? width(src+prev) : 1;
            if (used+w>cells) break;
            used+=w;
            tail=prev;
        }
    }
    // A byte-limited UTF-8 work area may run out of space before the
    // display runs out of cells. Drop the prefix first, then keep as
    // much of the complete suffix as fits alongside the dots.
    if (head+dots+(n-tail)>=capacity) {
        head=0;
        while (tail<n && dots+n-tail>=capacity) {
            ++tail;
            if (width) while (((unsigned char)src[tail]&192)==128) ++tail;
        }
    }
    for (unsigned i=0;i<head;i++) out[i]=src[i];
    for (unsigned i=0;i<dots;i++) out[head+i]='.';
    for (unsigned i=tail;i<n;i++) out[head+dots+i-tail]=src[i];
    out[head+dots+n-tail]=0;
    return n;
}
