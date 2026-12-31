/* Freestanding LP64 subset for the calls used by tcc_current. */
void exit(int status) { OS(0,status,0,0,0); __builtin_unreachable(); }
void *malloc(size_t n) {
    long p=OS(10,48,n,0,0);
    return p>0 ? (void *)p : NULL;
}
void *realloc(void *old,size_t n) {
    long p=OS(10,50,old,n,0);
    return p>0 ? (void *)p : NULL;
}
void free(void *p) { if(p) OS(10,49,p,0,0); }
void *memset(void *p,int c,size_t n) {
    for(size_t i=0;i<n;i++) ((char *)p)[i]=c;
    return p;
}
void *memcpy(void *p,const void *q,size_t n) {
    for(size_t i=0;i<n;i++) ((char *)p)[i]=((const char *)q)[i];
    return p;
}
size_t strlen(const char *s) { const char *p=s; while(*p) ++p; return p-s; }
char *strcpy(char *d,const char *s) { return memcpy(d,s,strlen(s)+1); }
char *strncpy(char *d,const char *s,size_t n) {
    for(size_t i=0;i<n;i++) d[i]=*s ? *s++ : 0;
    return d;
}
int strcmp(const char *a,const char *b) {
    while(*a && *a==*b) ++a,++b;
    return (unsigned char)*a-(unsigned char)*b;
}
void qsort(void *p,size_t n,size_t width,int (*compare)(const void *,const void *)) {
    char *base=p;
    for(size_t gap=n/2;gap;gap/=2)
        for(size_t i=gap;i<n;i++)
            for(size_t j=i;j>=gap;j-=gap) {
                char *a=base+(j-gap)*width,*b=base+j*width;
                if(compare(a,b)<=0) break;
                for(size_t k=0;k<width;k++) { char c=a[k]; a[k]=b[k]; b[k]=c; }
            }
}

double fabs(double x) { return __builtin_fabs(x); }
double floor(double x) {
    if(!(fabs(x)<0x1p52)) return x;
    long i=(long)x;
    return i-(x<i);
}
double round(double x) { return x<0 ? -floor(.5-x) : floor(x+.5); }
double atan(double x) { return atan2(x,1); }
double asin(double x) { return atan2(x,sqrt((1-x)*(1+x))); }
double acos(double x) { return atan2(sqrt((1-x)*(1+x)),x); }
double tan(double x) { return sin(x)/cos(x); }
double log(double x) { return log2(x)*M_LN2; }
double log10(double x) { return log2(x)*.301029995663981195; }
extern double positive_power(double,double);
double exp(double x) { return positive_power(M_E,x); }
double pow(double x,double y) {
    if(!y || x==1) return 1;
    if(!x) return y<0 ? INFINITY : 0;
    if(x<0 && floor(y)!=y) return NAN;
    double p=positive_power(fabs(x),y);
    return x<0 && fmod(fabs(y),2)==1 ? -p : p;
}

static char *decimal(char *p,unsigned n) {
    if(n>=10) p=decimal(p,n/10);
    *p++='0'+n%10;
    return p;
}
// The stock axis formatter has a 30-byte buffer for a pair of labels.
// Use scientific notation for coordinates outside the short fixed range.
static char *label_number(char *p,double n) {
    if(n<0) { *p++='-'; n=-n; }
    int e=0;
    if(n>=1e7 || (n && n<.01)) {
        while(n>=10) { n/=10; ++e; }
        while(n<1) { n*=10; --e; }
    }
    unsigned value=(unsigned)(n*100+.5);
    p=decimal(p,value/100);
    *p++='.'; *p++='0'+value/10%10; *p++='0'+value%10;
    if(e) { *p++='e'; if(e<0) { *p++='-'; e=-e; } p=decimal(p,e); }
    return p;
}
// Only the formats used in main.c. Diagnostics are formatted separately
// into a larger buffer during preflight, before the stock 50-byte debuf.
int sprintf(char *out,const char *format,...) {
    __builtin_va_list args;
    __builtin_va_start(args,format);
    char *p=out;
    while(*format) {
        if(*format!='%') *p++=*format++;
        else {
            ++format;
            if(*format=='d' || *format=='u') p=decimal(p,__builtin_va_arg(args,unsigned));
            if(*format=='.') { p=label_number(p,__builtin_va_arg(args,double)); format+=2; }
            if(*format=='c') *p++=__builtin_va_arg(args,int);
            ++format;
        }
    }
    *p=0;
    __builtin_va_end(args);
    return p-out;
}
