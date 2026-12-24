// programs/fs/kfar/kfar.asm: match_mask_rev_lowercase and
// match_single_mask_rev_lowercase. Match from the end, with one saved
// asterisk instead of recursive calls on the kernel's small user stack.
static const char *previous(const char *start,const char *p) {
    do --p; while (p>start && ((unsigned char)*p&192)==128);
    return p;
}
static unsigned raw_scalar(const char *p,const char *end) {
    unsigned c=(unsigned char)*p++;
    if (c<128) return c;
    c &= c<224 ? 31 : c<240 ? 15 : 7;
    while (p<end) c=(c<<6)|(*p++&63);
    return c;
}
static unsigned fold_scalar(unsigned c) {
    if (c<128) return lower(c);
    return (c>=0x410 && c<=0x42f) ? c+32 : c==0x401 ? 0x451 : c;
}
static unsigned scalar(const char *p,const char *end) {
    return fold_scalar(raw_scalar(p,end));
}
static int single_mask(const char *name,const char *end,const char *start,const char *m) {
    const char *star=0,*retry=0;
    while (end>name) {
        if (m>start && m[-1]=='*') {
            star=--m; retry=end;
            if (m==start) return 1;
            continue;
        }
        const char *prev=previous(name,end);
        unsigned ch=scalar(prev,end);
        int match=0;
        if (m>start && m[-1]==']') {
            const char *list=m-1;
            while (list>start && list[-1]!='[') --list;
            if (list==start || list==m-1) return 0;
            const char *p=m-1;
            while (p>list) {
                const char *q=previous(list,p);
                unsigned hi=scalar(q,p),lo=hi;
                if (q-list>=2 && q[-1]=='-') {
                    p=q-1; q=previous(list,p); lo=scalar(q,p);
                }
                if (lo<=ch && ch<=hi) match=1;
                p=q;
            }
            m=list-1;
        } else if (m>start) {
            const char *q=previous(start,m);
            match=*q=='?' || scalar(q,m)==ch;
            m=q;
        }
        if (match) end=prev;
        else {
            if (!star || retry==name) return 0;
            m=star;
            end=retry=previous(name,retry);
        }
    }
    while (m>start && m[-1]=='*') --m;
    return m==start;
}
static int match_mask_range(const char *name,unsigned len,const char *mask) {
    const char *end=name+len;
    int hit=0,exclude=0;
    for (;;) {
        const char *start=mask;
        while (*mask && *mask!=',' && *mask!=';' && *mask!='|') ++mask;
        if (mask!=start && single_mask(name,end,start,mask)) {
            if (exclude) return 0;
            hit=1;
        }
        if (!*mask) return hit;
        if (*mask=='|') {
            if (!hit || exclude) return 0;
            exclude=1;
        }
        ++mask;
    }
}
static int match_mask(const char *name,const char *mask) {
    unsigned len=0;
    while (name[len]) ++len;
    return match_mask_range(name,len,mask);
}
