/* Guest libc for LP64. The generator prepends the original ctype table. */
static unsigned class_of(int c) {
    return (unsigned)c<256 ? __is[c+1] : 0;
}
/* The runtime is linked as a single unit. A program defining one of
   these names (e.g. TCC Graph) must not pull a duplicate strong definition.
   Keep libc parsing on the private C-locale table even when overridden. */
#define CTYPE_DEFAULT(name, expression) \
    __attribute__((weak)) int name(int c) {return (expression);}
CTYPE_DEFAULT(isalnum, class_of(c)&1)
CTYPE_DEFAULT(isalpha, class_of(c)&2)
CTYPE_DEFAULT(iscntrl, class_of(c)&4)
CTYPE_DEFAULT(isdigit, class_of(c)&8)
CTYPE_DEFAULT(isgraph, class_of(c)&16)
CTYPE_DEFAULT(islower, class_of(c)&32)
CTYPE_DEFAULT(isprint, class_of(c)&64)
CTYPE_DEFAULT(ispunct, class_of(c)&128)
CTYPE_DEFAULT(isspace, class_of(c)&256)
CTYPE_DEFAULT(isupper, class_of(c)&512)
CTYPE_DEFAULT(isxdigit, class_of(c)&1024)
CTYPE_DEFAULT(isblank, c==' ' || c=='\t')
CTYPE_DEFAULT(isascii, (unsigned)c<128)
CTYPE_DEFAULT(toascii, c&127)
#undef CTYPE_DEFAULT

static int libc_digit(int c) {return class_of(c)&8;}
static int libc_alpha(int c) {return class_of(c)&2;}
static int libc_space(int c) {return class_of(c)&256;}
static int libc_hex(int c) {return class_of(c)&1024;}

void *calloc(size_t count,size_t size) {
    if(size && count>(size_t)-1/size) return 0;
    void *p=malloc(count*size);
    return p?memset(p,0,count*size):0;
}
int memcmp(const void *a,const void *b,size_t n) {
    const unsigned char *x=a,*y=b;
    while(n--) {
        if(*x!=*y) return *x-*y;
        ++x; ++y;
    }
    return 0;
}
void *memchr(const void *a,int c,size_t n) {
    const unsigned char *p=a;
    while(n--) {
        if(*p==(unsigned char)c) return (void *)p;
        ++p;
    }
    return 0;
}
size_t strnlen(const char *s,size_t n) {
    size_t i=0;
    while(i<n && s[i]) ++i;
    return i;
}
int strncmp(const char *a,const char *b,size_t n) {
    while(n--) {
        if(*a!=*b || !*a) return (unsigned char)*a-(unsigned char)*b;
        ++a; ++b;
    }
    return 0;
}
/* Original tccpe.c maps stricmp/strnicmp to the POSIX functions.
   In the C locale high bytes compare as unsigned values, including FF. */
int strncasecmp(const char *a,const char *b,size_t n) {
    while(n--) {
        unsigned x=(unsigned char)*a++,y=(unsigned char)*b++;
        if(x>='A' && x<='Z') x+='a'-'A';
        if(y>='A' && y<='Z') y+='a'-'A';
        if(x!=y || !x) return (int)x-(int)y;
    }
    return 0;
}
int strcasecmp(const char *a,const char *b) {
    return strncasecmp(a,b,(size_t)-1);
}
char *strncpy(char *dst,const char *src,size_t n) {
    size_t len=strnlen(src,n);
    memcpy(dst,src,len);
    if(len<n) memset(dst+len,0,n-len);
    return dst;
}
char *strncat(char *dst,const char *src,size_t n) {
    size_t offset=strlen(dst),len=strnlen(src,n);
    memcpy(dst+offset,src,len);
    dst[offset+len]=0;
    return dst;
}
char *strcat(char *dst,const char *src) {
    strcpy(dst+strlen(dst),src);
    return dst;
}
char *strdup(const char *s) {
    size_t n=strlen(s)+1;
    char *d=malloc(n);
    return d?memcpy(d,s,n):0;
}
char *strchr(const char *s,int c) {
    do {
        if((unsigned char)*s==(unsigned char)c) return (char *)s;
    } while(*s++);
    return 0;
}
char *strrchr(const char *s,int c) {
    char *last=0;
    do {
        if((unsigned char)*s==(unsigned char)c) last=(char *)s;
    } while(*s++);
    return last;
}
char *strstr(const char *s,const char *sub) {
    size_t n=strlen(sub);
    if(!n) return (char *)s;
    while(*s) {
        if(*s==*sub && !strncmp(s,sub,n)) return (char *)s;
        ++s;
    }
    return 0;
}
size_t strspn(const char *s,const char *set) {
    size_t n=0;
    while(s[n] && strchr(set,s[n])) ++n;
    return n;
}
size_t strcspn(const char *s,const char *set) {
    size_t n=0;
    while(s[n] && !strchr(set,s[n])) ++n;
    return n;
}
char *strpbrk(const char *s,const char *set) {
    s+=strcspn(s,set);
    return *s?(char *)s:0;
}
char *strtok_r(char *s,const char *delim,char **next) {
    if(!s) s=*next;
    if(!s) return 0;
    s+=strspn(s,delim);
    char *end=s+strcspn(s,delim);
    if(*end) *end++=0;
    *next=end;
    return *s?s:0;
}
char *strtok(char *s,const char *delim) {
    static char *next;
    return strtok_r(s,delim,&next);
}

/* C-locale collation uses byte order. As with the original KTCC routine,
 * terminate a shortened key whenever space is available. */
size_t strxfrm(char *dst,const char *src,size_t n) {
    size_t len=strlen(src);
    if(n) {
        size_t copy=len<n?len:n-1;
        memcpy(dst,src,copy);
        dst[copy]=0;
    }
    return len;
}
char *strrev(char *s) {
    if(!s || !*s) return s;
    char *a=s,*b=s+strlen(s)-1;
    while(a<b) {
        char v=*a;
        *a++=*b;
        *b--=v;
    }
    return s;
}

int errno;
static int digit_value(unsigned char c) {
    if(libc_digit(c)) return c-'0';
    if(libc_alpha(c)) return (c|32)-'a'+10;
    return 36;
}
static unsigned long parse_integer(const char *s,char **end,int base,int uns) {
    if(end) *end=(char *)s;
    if(base && (base<2 || base>36)) {errno=22; return 0;}
    while(libc_space(*s)) ++s;
    int negative=*s=='-';
    if(negative || *s=='+') ++s;
    if((base==0 || base==16) && s[0]=='0' && (s[1]=='x' || s[1]=='X') && libc_hex(s[2])) {
        s+=2;
        base=16;
    }
    if(!base) base=*s=='0'?8:10;
    unsigned long limit=uns?~0UL:(~0UL>>1)+negative;
    unsigned long value=0,cutoff=limit/base;
    int overflow=0,digit;
    const char *first=s;
    while((digit=digit_value(*s))<base) {
        if(value>cutoff || (value==cutoff && (unsigned)digit>limit%base)) overflow=1;
        else value=value*base+digit;
        ++s;
    }
    if(end && s!=first) *end=(char *)s;
    if(overflow) {errno=34; return uns?limit:negative?-limit:limit;}
    return negative?-value:value;
}
long strtol(const char *s,char **end,int base) {return parse_integer(s,end,base,0);}
unsigned long strtoul(const char *s,char **end,int base) {return parse_integer(s,end,base,1);}
long long strtoll(const char *s,char **end,int base) {return strtol(s,end,base);}
unsigned long long strtoull(const char *s,char **end,int base) {return strtoul(s,end,base);}
int atoi(const char *s) {return strtol(s,0,10);}
long atol(const char *s) {return strtol(s,0,10);}
long long atoll(const char *s) {return strtol(s,0,10);}

/* Keep comparator and record width on the stack so callbacks may sort
 * another array. Byte swaps work for packed and unaligned records. */
typedef int (*k64_compare)(const void *,const void *);
static void swap_record(unsigned char *a,unsigned char *b,size_t width) {
    while(width--) {
        unsigned char c=*a;
        *a++=*b;
        *b++=c;
    }
}
static void sift_down(unsigned char *base,size_t root,size_t count,
                      size_t width,k64_compare compare) {
    while(root<count/2) {
        size_t child=root*2+1;
        if(child+1<count && compare(base+child*width,base+(child+1)*width)<0)
            child++;
        if(compare(base+root*width,base+child*width)>=0) break;
        swap_record(base+root*width,base+child*width,width);
        root=child;
    }
}
void qsort(void *data,size_t count,size_t width,k64_compare compare) {
    unsigned char *base=data;
    if(count<2 || !width || count>(size_t)-1/width) return;
    for(size_t i=count/2;i>0;i--) sift_down(base,i-1,count,width,compare);
    while(count>1) {
        --count;
        swap_record(base,base+count*width,width);
        sift_down(base,0,count,width,compare);
    }
}
void *bsearch(const void *key,const void *data,size_t count,size_t width,k64_compare compare) {
    const unsigned char *base=data;
    if(!width || count>(size_t)-1/width) return 0;
    size_t lo=0,hi=count;
    while(lo<hi) {
        size_t mid=lo+(hi-lo)/2;
        const void *record=base+mid*width;
        int order=compare(key,record);
        if(!order) return (void *)record;
        if(order<0) hi=mid;
        else lo=mid+1;
    }
    return 0;
}
