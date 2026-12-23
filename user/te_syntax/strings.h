static int length(const char *s) {int n=0;while(s[n])n++;return n;}
static char *copy(char *p,const char *s) {while(*s)*p++=*s++;*p=0;return p;}
static int lower(int c) {return c>='A' && c<='Z'?c+32:c;}
static int compare(const char *a,const char *b) {
    while(*a && lower(*a)==lower(*b)) {a++;b++;}
    return lower(*a)-lower(*b);
}
static int extension(const char *name,const char *ext) {
    int n=length(name);
    return n>4 && !compare(name+n-4,ext);
}
