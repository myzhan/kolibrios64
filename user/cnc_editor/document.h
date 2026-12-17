// CNC_editor's command rows own the run of X/Y points immediately after them.
// Keep slices of the immutable input so edits preserve other G-code words,
// comments and numeric spelling. Offsets remain valid when rows are reordered.
#ifndef CNC_DOCUMENT_H
#define CNC_DOCUMENT_H
enum { NC_MAX_ROWS=32768, NC_MAX_BYTES=1024*1024 };
typedef struct {
    int start,end,after;
    int begin[2],stop[2];
    double xy[2];
    unsigned point,selected,changed;
} NcRow;
typedef struct {
    const char *source;
    int count;
    NcRow row[NC_MAX_ROWS];
} NcDocument;

static inline int nc_space(char c) {return c==' ' || c=='\t';}
static inline int nc_digit(char c) {return c>='0' && c<='9';}
static inline int nc_decimal(const char *s,int at,int end,double *result) {
    int negative=at<end && s[at]=='-';
    if(negative || (at<end && s[at]=='+')) at++;
    int digits=0;
    double value=0;
    while(at<end && nc_digit(s[at])) {
        value=value*10+(s[at++]-'0');
        if(value>1000000) return -1;
        digits++;
    }
    if(at<end && s[at]=='.') {
        at++;
        double unit=0.1;
        while(at<end && nc_digit(s[at])) {
            value+=unit*(s[at++]-'0');
            unit*=0.1;
            digits++;
        }
    }
    if(!digits || value>1000000) return -1;
    *result=negative?-value:value;
    return at;
}
static inline int nc_point(const char *s,NcRow *r) {
    int at=r->start;
    for(int axis=0;axis<2;axis++) {
        while(at<r->end && nc_space(s[at])) at++;
        if(at==r->end || (s[at]|32)!=('x'+axis)) return 0;
        at++;
        while(at<r->end && nc_space(s[at])) at++;
        r->begin[axis]=at;
        at=nc_decimal(s,at,r->end,&r->xy[axis]);
        if(at<0) return 0;
        r->stop[axis]=at;
    }
    return at==r->end || nc_space(s[at]) || s[at]==';' || s[at]=='(' ||
           ((s[at]|32)>='a' && (s[at]|32)<='z');
}
static inline int nc_parse(NcDocument *d,const char *src,int size) {
    if(size<0 || size>NC_MAX_BYTES) return 0;
    int count=0;
    // Preflight before replacing the open document.
    for(int i=0;i<size;) {
        if(++count>NC_MAX_ROWS) return 0;
        while(i<size && src[i]!='\r' && src[i]!='\n') if(!src[i++]) return 0;
        if(i<size && src[i]=='\r') i++;
        if(i<size && src[i]=='\n') i++;
    }
    d->source=src;
    d->count=count;
    int pos=0;
    for(int i=0;i<count;i++) {
        NcRow *r=&d->row[i];
        *r=(NcRow){.start=pos};
        while(pos<size && src[pos]!='\r' && src[pos]!='\n') pos++;
        r->end=pos;
        if(pos<size && src[pos]=='\r') pos++;
        if(pos<size && src[pos]=='\n') pos++;
        r->after=pos;
        r->point=nc_point(src,r);
    }
    return 1;
}
static inline int nc_set(NcRow *r,int axis,double v) {
    if(!r->point || (unsigned)axis>1 || !(v>=-1000000 && v<=1000000)) return 0;
    if(v!=r->xy[axis]) {
        r->xy[axis]=v;
        r->changed|=1u<<axis;
    }
    return 1;
}
// Write up to six fractional digits for an edited coordinate.
static inline int nc_number(char *s,double v) {
    long long m=(long long)((v<0?-v:v)*1000000+0.5);
    int n=0;
    if(v<0 && m) s[n++]='-';
    long long place=1000000;
    while(m/place>=10) place*=10;
    for(;place;place/=10) {
        if(place==100000) s[n++]='.';
        s[n++]='0'+(int)(m/place);
        m%=place;
        if(place<=1000000 && !m) break;
    }
    return n;
}
static inline int nc_write(const NcDocument *d,char *out,int capacity) {
    int n=0;
    for(int i=0;i<d->count;i++) {
        const NcRow *r=&d->row[i];
        int pos=r->start;
        for(int axis=0;axis<2;axis++) if(r->changed&(1u<<axis)) {
            if(r->begin[axis]-pos>capacity-n) return -1;
            while(pos<r->begin[axis]) out[n++]=d->source[pos++];
            char number[24];
            int len=nc_number(number,r->xy[axis]);
            if(len>capacity-n) return -1;
            for(int k=0;k<len;k++) out[n++]=number[k];
            pos=r->stop[axis];
        }
        if(r->after-pos>capacity-n) return -1;
        while(pos<r->after) out[n++]=d->source[pos++];
        if(i+1<d->count && r->after==r->end) {
            if(capacity-n<2) return -1;
            out[n++]='\r'; out[n++]='\n';
        }
    }
    return n;
}
// A selection moves as a set of stable runs, never past a command.
static inline int nc_shift(NcDocument *d,int first,int end,int direction) {
    if(first<0 || end>d->count || first>=end || (direction!=1 && direction!=-1)) return 0;
    int moved=0;
    for(int i=direction>0?end-2:first+1;i>=first && i<end;i-=direction) {
        NcRow *from=&d->row[i], *to=from+direction;
        if(from->point && from->selected && to->point && !to->selected) {
            NcRow temp=*to;
            *to=*from;
            *from=temp;
            moved++;
        }
    }
    return moved;
}
#endif
