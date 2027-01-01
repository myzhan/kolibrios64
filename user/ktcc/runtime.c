/* This source is compiled by the guest compiler together with the inputs. */
typedef unsigned long size_t;
long k64_call(long,long,long,long,long);
void _Exit(int status) { k64_call(0,(unsigned)status,0,0,0); for (;;) {} }
void _exit(int status) { _Exit(status); }
void *malloc(size_t n) {
    long p=k64_call(10,48,n,0,0);
    return p>0?(void *)p:0;
}
void free(void *p) { if (p) k64_call(10,49,(long)p,0,0); }
/* K64_ATEXIT */
void __k64_close_streams(void);
void exit(int status) { __run_atexit(); __k64_close_streams(); _Exit(status); }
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
/* console_coff/console.asm keeps DECCKM in cursor_esc. The native
   terminal supplies scan codes, so the reader needs this state here.
   Only track bytes delivered to the console. CSI can span calls, stdio
   buffers and the 512-byte transport boundary. Never rewrite the output. */
static int console_app_cursor;
int k64_console_cursor_prefix(void) { return console_app_cursor ? 'O' : '['; }
static void console_output(const char *p,size_t n) {
    enum { TEXT, ESC, CSI, PRIVATE, FLAGS, VALUE, OSC, OSC_ESC };
    static unsigned state,number,literal;
    while(n--) {
        unsigned char c=*p++;
        if(state==TEXT && c!=27) continue;
        if(state==OSC || state==OSC_ESC) {
            if(c==7 || (state==OSC_ESC && c=='\\')) state=TEXT;
            else state=c==27 ? OSC_ESC : OSC;
        } else if(c==27) state=ESC;
        else if(state==ESC) state=c=='[' ? CSI : c==']' ? OSC : TEXT;
        else if(state==CSI) {
            number=0;
            state=c=='?' ? PRIVATE : c=='1' ? FLAGS : TEXT;
        } else if(state==FLAGS) state=c==';' ? VALUE : TEXT;
        else if(state==PRIVATE || state==VALUE) {
            if(c>='0' && c<='9' && number<1000) {
                number=number*10+c-'0';
                continue;
            }
            /* CSI 1;flags z is con_set_flags on the native terminal. */
            if(state==VALUE && c=='z' && number<=511) literal=number&256;
            if(state==PRIVATE && !literal && number==1 && (c=='h' || c=='l'))
                console_app_cursor=c=='h';
            state=TEXT;
        }
    }
}
int k64_write(const char *p,size_t n) {
    while(n) {
        long r=k64_call(14,1,(long)p,n>512?512:n,0);
        if(r<=0) return -1;
        console_output(p,r);
        p+=r;n-=r;
    }
    return 0;
}
/* K64_STREAMS */
long k64_clip_count(unsigned long *revision) {
    Transfer r=k64_call6(13,4,0,0,0,0,0);
    if (revision) *revision=r.bytes;
    return r.status;
}

void abort(void) { _Exit(1); }
typedef long intptr_t;
/* TCC_VARARGS */

/* K64_FORMAT_PRINT */

/* The original formatter emits one byte at a time. Batch file and terminal
   writes, retaining embedded NULs and reporting short writes to the caller. */
struct print_stream { FILE *file; int used,failed; char bytes[512]; };
static void flush_print(struct print_stream *s) {
    if(!s->failed && s->used && fwrite(s->bytes,1,s->used,s->file)!=s->used)
        s->failed=1;
    s->used=0;
}
static void put_print(char c,void *opaque,size_t idx,size_t maxlen) {
    struct print_stream *s=opaque;
    s->bytes[s->used++]=c;
    if(s->used==sizeof(s->bytes)) flush_print(s);
}
static int render(FILE *file,char *dst,size_t cap,const char *fmt,__va_list_struct *ap) {
    if(file && !byte_stream(file)) return -1;
    if(!file) return _vsnprintf(_out_buffer,dst,cap,fmt,ap);
    struct print_stream s;
    s.file=file;
    s.used=s.failed=0;
    int n=_vsnprintf(put_print,(char *)&s,0,fmt,ap);
    flush_print(&s);
    return s.failed?-1:n;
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

int vasprintf(char **out,const char *fmt,__va_list_struct *ap) {
    if(!out || !fmt) { errno=EINVAL; return -1; }
    *out=0;
    __va_list_struct measure=*ap;
    int length=render(0,0,0,fmt,&measure);
    if(length<0) { errno=EOVERFLOW; return -1; }
    size_t size=(size_t)length+1;
    char *text=malloc(size);
    if(!text) { errno=ENOMEM; return -1; }
    if(render(0,text,size,fmt,ap)!=length) {
        free(text);
        errno=EOVERFLOW;
        return -1;
    }
    *out=text;
    return length;
}
int asprintf(char **out,const char *fmt,...) {
    __va_list_struct ap;
    __va_start(&ap,__builtin_frame_address(0));
    return vasprintf(out,fmt,&ap);
}

/* A descriptor write does not take ownership. Keep messages within the
   kernel's atomic pipe limit together, including embedded zero bytes. */
int vdprintf(int fd,const char *fmt,__va_list_struct *ap) {
    FILE endpoint;
    FILE *f=__k64_descriptor(fd);
    if(!f) {
        long mode=(unsigned)fd<0x7e000000?k64_call(10,89,fd,0,0):-1;
        if(mode<0 || !(mode&WR)) { errno=EBADF; return -1; }
        memset(&endpoint,0,sizeof(endpoint));
        endpoint.flags=ENDPOINT|WR;
        endpoint.endpoint=fd;
        f=&endpoint;
    }
    if(!((f->flags|(f->flags>>FD_SHIFT))&WR)) { errno=EBADF; return -1; }
    char *text;
    int length=vasprintf(&text,fmt,ap);
    if(length<0) return -1;
    if(length && __k64_stream_io(f,text,length,1)!=length) length=-1;
    free(text);
    return length;
}
int dprintf(int fd,const char *fmt,...) {
    __va_list_struct ap;
    __va_start(&ap,__builtin_frame_address(0));
    return vdprintf(fd,fmt,&ap);
}

/* Keep both 64-bit results of THREAD_REGION_OPEN. Legacy callers
 * distinguish errors from byte counts by the returned pointer. */
int _ksys_shm_open(const char *name,int mode,int size,char **area) {
    if(!area) return 33;
    Transfer r=k64_call6(10,67,(long)name,mode,size,0,0);
    if(r.status<0) {
        *area=0;
        if(r.status==-3) return 5;
        if(r.status==-4 || r.status==-5) return 10;
        if(r.status==-2) return 30;
        return 33;
    }
    *area=(char *)r.status;
    return (int)((r.bytes+4095)&~4095UL);
}
void _ksys_shm_close(const char *name) {
    k64_call(10,68,(long)name,0,0);
}

/* K64_DRIVER_TYPES */
size_t _ksys_get_ram_size(void) {
    return k64_call6(13,85,0,0,0,0,0).bytes >> 10;
}
static ksys_ufile_t ksys_file_block(Transfer r) {
    ksys_ufile_t file={0,0};
    if(r.status>0) {
        file.data=(void *)r.status;
        file.size=r.bytes;
    }
    return file;
}
ksys_ufile_t _ksys_load_file(const char *path) {
    return ksys_file_block(k64_call6(10,51,(long)path,0,0,0,0));
}
ksys_ufile_t _ksys_load_file_enc(const char *path,unsigned encoding) {
    return ksys_file_block(k64_call6(10,73,(long)path,encoding,0,0,0));
}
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
