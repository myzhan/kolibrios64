/* This source is compiled by the guest compiler together with the inputs. */
typedef unsigned long size_t;
long k64_call(long,long,long,long,long);
void _Exit(int status) { k64_call(0,status,0,0,0); for (;;) {} }
void _exit(int status) { _Exit(status); }
void *malloc(size_t n) {
    long p=k64_call(10,48,n,0,0);
    return p>0?(void *)p:0;
}
void free(void *p) { if (p) k64_call(10,49,(long)p,0,0); }
/* K64_ATEXIT */
void exit(int status) { __run_atexit(); _Exit(status); }
void *realloc(void *p,size_t n) {
    long v=k64_call(10,50,(long)p,n,0);
    return v>0?(void *)v:0;
}
void *memset(void *dst,int c,size_t n) {
    char *d=dst;
    while(n--) *d++=c;
    return dst;
}
void *memcpy(void *dst,const void *src,size_t n) {
    char *d=dst;
    const char *s=src;
    while(n--) *d++=*s++;
    return dst;
}
void *memmove(void *dst,const void *src,size_t n) {
    char *d=dst;
    const char *s=src;
    if (d<s) return memcpy(d,s,n);
    while(n) {n--;d[n]=s[n];}
    return dst;
}
size_t strlen(const char *s) {size_t n=0;while(s[n]) n++;return n;}
int strcmp(const char *a,const char *b) {
    while(*a&&*a==*b) {a++;b++;}
    return (unsigned char)*a-(unsigned char)*b;
}
char *strcpy(char *d,const char *s) {return memcpy(d,s,strlen(s)+1);}
int k64_write(const char *p,size_t n) {
    while(n) {
        long r=k64_call(14,1,(long)p,n>512?512:n,0);
        if(r<=0) return -1;
        p+=r;n-=r;
    }
    return 0;
}
/* K64_STREAMS */
int putchar(int ch) {
    char c=ch;
    return k64_write(&c,1)?-1:ch;
}
int puts(const char *s) {if(k64_write(s,strlen(s))) return -1;return k64_write("\r\n",2);}
int main(int argc,char **argv);
int __k64_start(char *args) {
    char *argv[130],path[4096];
    int argc=1;
    if (k64_call(10,31,(long)path,sizeof(path),0)<0) path[0]=0;
    argv[0]=path;
    while(args&&*args&&argc<129) {
        while(*args==' '||*args=='\t') args++;
        if(!*args) break;
        int quoted=0;
        char *d=args;
        argv[argc++]=d;
        while(*args&&(quoted||(*args!=' '&&*args!='\t'))) {
            if (*args=='"') quoted=!quoted;
            else *d++=*args;
            args++;
        }
        if (*args) args++;
        *d=0;
    }
    argv[argc]=0;
    int status=main(argc,argv);
    __run_atexit();
    return status;
}

void abort(void) { _Exit(1); }
typedef long intptr_t;
/* TCC_VARARGS */

static int emit(FILE *file,char *dst,size_t cap,size_t at,const char *s,size_t n) {
    if(file) return fwrite(s,1,n,file)==n?0:-1;
    if(at<cap) {
        if(n>=cap-at) n=cap-at-1;
        memcpy(dst+at,s,n);
        dst[at+n]=0;
    }
    return 0;
}
static int render(FILE *file,char *dst,size_t cap,const char *fmt,__va_list_struct *ap) {
    if(cap) dst[0]=0;
    int count=0;
    while(*fmt) {
        const char *str=fmt;
        while (*fmt && *fmt!='%') fmt++;
        if (fmt!=str) {
            if(emit(file,dst,cap,count,str,fmt-str)) return -1;
            count+=fmt-str;
        }
        if (!*fmt) break;
        fmt++;
        char pad=*fmt=='0'?'0':' ';
        int width=0,wide=0;
        while(*fmt>='0'&&*fmt<='9') {
            width=width*10+*fmt++-'0';
            if (width>4096) return -1;
        }
        while(*fmt=='l'||*fmt=='z') {wide=1;fmt++;}
        if(!*fmt) return -1;
        char c=*fmt++,buf[32],*end=buf+sizeof(buf);
        int n;
        unsigned long v=0;
        if(c!='%') v=*(unsigned long*)__va_arg(ap,__va_gen_reg,8,8);
        if(c=='s') {
            str=v?(char*)v:"(null)";
            n=strlen(str);
        } else if(c=='%'||c=='c') {
            *--end=c=='%'?'%':v;
            str=end;n=1;
        } else {
            int neg=0;
            unsigned base=10;
            if (c=='d'||c=='i') {
                long signed_value=wide?(long)v:(int)v;
                neg=signed_value<0;
                v=neg?0UL-(unsigned long)signed_value:(unsigned long)signed_value;
            } else {
                if (c=='p') wide=1;
                if (!wide) v=(unsigned)v;
                if (c=='x'||c=='X'||c=='p') base=16;
                else if (c=='o') base=8;
                else if (c!='u') return -1;
            }
            do {
                *--end=(c=='X'?"0123456789ABCDEF":"0123456789abcdef")[v%base];
                v/=base;
            } while(v);
            if (neg) *--end='-';
            str=end;n=buf+sizeof(buf)-end;
        }
        if(pad=='0' && width>n && (c=='d'||c=='i') && *str=='-') {
            if(emit(file,dst,cap,count++,str++,1)) return -1;
            --n; --width;
        }
        while(width-->n) {
            if(emit(file,dst,cap,count,&pad,1)) return -1;
            count++;
        }
        if(emit(file,dst,cap,count,str,n)) return -1;
        count+=n;
    }
    return count;
}

void debug_printf(const char *fmt,...) {
    char text[1025];
    __va_list_struct ap;
    __va_start(&ap,__builtin_frame_address(0));
    int n=render(0,text,sizeof(text),fmt,&ap);
    if(n>0) k64_call(13,39,(long)text,n>1024?1024:n,0);
}
int printf(const char *fmt,...) {
    __va_list_struct ap;
    __va_start(&ap,__builtin_frame_address(0));
    return render(stdout,0,0,fmt,&ap);
}
int fprintf(FILE *file,const char *fmt,...) {
    __va_list_struct ap;
    __va_start(&ap,__builtin_frame_address(0));
    return render(file,0,0,fmt,&ap);
}
int snprintf(char *dst,size_t cap,const char *fmt,...) {
    __va_list_struct ap;
    __va_start(&ap,__builtin_frame_address(0));
    return render(0,dst,cap,fmt,&ap);
}

int vprintf(const char *fmt,__va_list_struct *ap) {
    return render(stdout,0,0,fmt,ap);
}
int vfprintf(FILE *file,const char *fmt,__va_list_struct *ap) {
    return render(file,0,0,fmt,ap);
}
int vsnprintf(char *dst,size_t cap,const char *fmt,__va_list_struct *ap) {
    return render(0,dst,cap,fmt,ap);
}
int vsprintf(char *dst,const char *fmt,__va_list_struct *ap) {
    return render(0,dst,(size_t)-1,fmt,ap);
}
int sprintf(char *dst,const char *fmt,...) {
    __va_list_struct ap;
    __va_start(&ap,__builtin_frame_address(0));
    return vsprintf(dst,fmt,&ap);
}

/* K64_DRIVER_TYPES */
ksys_drv_hand_t _ksys_load_driver(const char *name) {
    long id=k64_call(13,144,(long)name,0,0);
    return id>0?id:0;
}
ksys_drv_hand_t _ksys_load_driver_opt(const char *path,const char *args) {
    long id=k64_call(13,145,(long)path,(long)args,0);
    return id>0?id:0;
}
int _ksys_driver_control(ksys_ioctl_t *io) {
    return k64_call6(13,146,(long)io,0,0,0,0).status;
}
int _ksys_work_driver(ksys_ioctl_t *io) {
    if(!io) return -1;
    Transfer r=k64_call6(13,146,(long)io,0,0,0,0);
    return r.status || r.bytes!=io->out_data_size ? -1 : 0;
}

void __assert_fail(const char *expr,const char *file,int line,const char *func) {
    fprintf(stderr,"assertion failed: %s\n%s:%d in %s\n",expr,file,line,func);
    abort();
}
