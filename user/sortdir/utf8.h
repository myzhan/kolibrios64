// Native extension to sort.asm for long names. Compare without converting
// unrepresentable Unicode characters into the same CP866 replacement byte.
typedef const unsigned char *SortName;
typedef int (*SortCompare)(SortName,SortName,unsigned long,unsigned long,unsigned);

static unsigned sort_letter(SortName *p) {
    unsigned c=*(*p)++;
    if(c>='A' && c<='Z') return c+32;
    // CP866 folds А..Я and Ё. Other UTF-8 sequences keep byte order.
    if((c==0xd0 || c==0xd1) && (**p&0xc0)==0x80) {
        unsigned cp=(c-0xd0)*64+(**p&63);
        (*p)++;
        if(cp>=16 && cp<=47) cp+=32;
        if(cp==1) cp=81;
        return 0xd000+cp;
    }
    return c<0xd0?c:c<<8;
}
static int sort_text(SortName a,SortName b) {
    for(;;) {
        int x=sort_letter(&a),y=sort_letter(&b);
        if(x!=y || !x) return x-y;
    }
}
static SortName sort_suffix(SortName a) {
    SortName ext=0;
    while(*a) {
        if(*a=='.') ext=a+1;
        a++;
    }
    return ext?ext:a;
}
// Same mode numbers as SortDir. Caller keeps directories ahead of files,
// and supplies the appropriate timestamp or full 64-bit size as the key.
static int sort_utf8(SortName a,SortName b,unsigned long ka,unsigned long kb,unsigned mode) {
    unsigned field=mode&~1u;
    if(mode>13 || field==8) return 0;
    int cmp=0;
    if(field==2) cmp=sort_text(sort_suffix(a),sort_suffix(b));
    else if(field>=4) cmp=(ka<kb)-(ka>kb);
    if(!cmp) cmp=sort_text(a,b);
    return mode&1?-cmp:cmp;
}
