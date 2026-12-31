/* Preserve the stock loader, allocation, sorting and parser. Its token[80]
 * and recursive evaluator assume valid input and serror is a no-op. Bound
 * untrusted files before the SDK read, and keep original byte positions
 * for diagnostics even when normalizing whitespace and decimal commas. */
static char raw[FILE_LIMIT+1], normalized[2*FILE_LIMIT+1], diagnostic[96];
static int replacement;
static int syntax_at(const char *p) {
    unsigned line=1,column=1;
    for(const char *s=raw;s<p;++s) {
        if(*s=='\n') { ++line; column=1; }
        else ++column;
    }
    sprintf(diagnostic,er_wrong_syntax,line,column);
    return 1;
}

static const char *number_end(const char *p) {
    const char *s=p;
    while(isdigit(*p)) ++p;
    if(*p=='.' || *p==',') {
        ++p;
        while(isdigit(*p)) ++p;
    }
    return p-s<sizeof(token) ? p : s;
}

static int prepare_file(unsigned bytes,ksys_bdfe_t *info) {
    const char *p=raw;
    char *out=normalized;
    int bounds=0,points=0,series=0,operations=0;
    double extent[4];
    raw[bytes]=0;
    while(p<raw+bytes) {
        if(isalpha(*p)) { *out++=*p++; continue; }
        if(*p==';') {
            if(bounds!=4 || points%2) return syntax_at(p);
            points=0;
            *out++=*p++;
            continue;
        }
        if(*p=='=') {
            if(points || bounds!=4 || ++series>128) return syntax_at(p);
            *out++=*p++;
            int depth=0,operand=1,unary=0;
            while(*p && *p!=';') {
                if(isalpha(*p)) {++p; continue;}
                if(++operations>2048) return syntax_at(p);
                if(!operand) {
                    if(*p==')' && depth>0) --depth;
                    else if(strchr("+-*/%^",*p)) {operand=1; unary=0;}
                    else return syntax_at(p);
                    *out++=*p++;
                    continue;
                }
                if(!unary && (*p=='-' || *p=='+')) {
                    unary=1; *out++=*p++; continue;
                }
                if(isdigit(*p)) {
                    const char *end=number_end(p);
                    if(end==p) return syntax_at(p);
                    while(p<end) { *out++=*p==','?'.':*p; ++p; }
                    operand=0;
                    continue;
                }
                if(isalpha2(*p)) {
                    char name[sizeof(token)];
                    unsigned n=0;
                    while(isalpha2(*p) || isdigit(*p)) {
                        if(n+1>=sizeof(name)) return syntax_at(p);
                        *out++=name[n++]=*p++;
                    }
                    name[n]=0;
                    if(n==1 && (name[0]|32)=='x') {operand=0; continue;}
                    if(!look_up(name)) return syntax_at(p);
                    while(isalpha(*p)) ++p;
                }
                if(*p!='(' || ++depth>64) return syntax_at(p);
                *out++=*p++;
                unary=0;
            }
            if(operand || depth) return syntax_at(p);
            continue;
        }
        const char *start=p;
        if(*p=='+' || *p=='-') ++p;
        const char *end=number_end(p);
        if(end==p || (end==p+1 && !isdigit(*p))) return syntax_at(start);
        if(*end && !isalpha(*end) && *end!=';' && *end!='=') return syntax_at(end);
        // convert() requires whitespace after integers, including the last
        // coordinate before a semicolon in a mixed graph.
        char *field=out;
        if(*start=='+') ++start;
        while(start<end) *out++=*start++;
        *out++=' ';
        p=end;
        double x=convert(field,NULL);
        if(!isfinite(x) || x==ERROR || x==ERROR_END) return syntax_at(p);
        if(bounds<4) extent[bounds++]=x;
        else {
            if(!points && ++series>128) return syntax_at(p);
            if(++points>32768) return syntax_at(p);
        }
    }
    if(bounds!=4 || !series || points%2) return syntax_at(p);
    for(int k=0;k<=2;k+=2) {
        double a=extent[k],b=extent[k+1],step=(b-a)/562;
        if(b<=a || isequal(a,b) || a+step==a || b-step==b) {
            strcpy(diagnostic,er_invalid_graph_size);
            return 1;
        }
    }
    info->size=(unsigned)(out-normalized);
    return 0;
}

static int _ksys_file_get_info(const char *name,ksys_bdfe_t *info) {
    diagnostic[0]=0;
    replacement=1;
    int n=load_bounded(name,raw,FILE_LIMIT);
    return n<0 || prepare_file(n,info);
}
static int _ksys_file_read_file(const char *name,unsigned pos,unsigned n,char *out,unsigned *read) {
    (void)name;
    memcpy(out,normalized+pos,n);
    *read=n;
    return 0;
}
char *strchr(const char *s,int c) {
    while(*s && *s!=c) ++s;
    return *s==c ? (char *)s : NULL;
}
