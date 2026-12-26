/* Guest stdio. Each stream owns a byte position and a copy of its path.
   File reads/writes go directly to SYS_MUTATE. No user buffer needs a flush. */
typedef struct K64File {
    unsigned flags;
    int eof, error, pushed; /* zero when empty, otherwise unsigned byte + 1 */
    long pos, generation;
    char path[];
} FILE;
typedef long fpos_t;
enum { RD=1, WR=2, APP=4, CON=8 };
static FILE console_in={RD|CON}, console_out={WR|CON}, console_err={WR|CON};
FILE *stdin=&console_in, *stdout=&console_out, *stderr=&console_err;
typedef struct { long status; size_t bytes; } Transfer;
extern Transfer k64_call6(long,long,long,long,long,long,long);
extern long k64_generation(void);

unsigned shell_get_pid(void) {
    Transfer info=k64_call6(14,2,0,0,0,0,0);
    return info.status==1 && info.bytes<=0xffffffffUL?(unsigned)info.bytes:0;
}

static Transfer file_call(FILE *f,long op,const void *buf,size_t length) {
    /* R9 is a byte offset only for positioned I/O. GET_BDFE uses it
       for filename encoding and rejects a current position above 3. */
    long offset=(op==18 || op==31)?f->pos:0;
    return k64_call6(11,op|(1UL<<32),(long)f->path,(long)buf,length,f->generation,offset);
}
static long file_size(FILE *f) {
    /* Original 70.5 metadata, 40 bytes with a 64-bit size at offset 32. */
    unsigned long info[5];
    Transfer r=file_call(f,34,info,sizeof(info));
    if(r.status || (info[0]&16)) return -1;
    return (long)info[4];
}
FILE *fopen(const char *name,const char *mode) {
    if(!name || !*name || !mode) return 0;
    char m=*mode++;
    if(m!='r' && m!='w' && m!='a') return 0;
    int plus=0,exclusive=0,binary=0;
    for(;*mode;mode++) {
        if(*mode=='+' && !plus) plus=1;
        else if(*mode=='b' && !binary) binary=1;
        else if(*mode=='x' && m=='w' && !exclusive) exclusive=1;
        else return 0;
    }
    char cwd[4096];
    size_t prefix=0,n=strlen(name);
    if(*name!='/') {
        if(k64_call(10,75,(long)cwd,sizeof(cwd),0)<0) return 0;
        prefix=strlen(cwd);
        if(!prefix || prefix>=sizeof(cwd)) return 0;
        if(cwd[prefix-1]!='/') cwd[prefix++]='/';
    }
    if(n>=4096-prefix) return 0;
    FILE *f=malloc(sizeof(FILE)+prefix+n+1);
    if(!f) return 0;
    memcpy(f->path,cwd,prefix);
    memcpy(f->path+prefix,name,n+1);
    f->generation=k64_generation();
    f->flags=plus?(RD|WR):(m=='r'?RD:WR);
    f->error=f->eof=f->pushed=0;
    f->pos=0;
    if(m=='w') {
        if(file_call(f,exclusive?5:36,"",0).status) goto failed;
    } else {
        long size=file_size(f);
        if(size<0) {
            /* Exclusive creation cannot truncate an inaccessible file. */
            if(m!='a' || file_call(f,5,"",0).status) goto failed;
            size=0;
        }
        if(m=='a') {
            f->flags|=APP;
            if(!plus) f->pos=size;
        }
    }
    return f;
failed:
    free(f);
    return 0;
}
int fclose(FILE *f) {
    if(!f || (f->flags&CON)) return -1;
    free(f);
    return 0;
}
int fflush(FILE *f) { return 0; }
int feof(FILE *f) { return f->eof; }
int ferror(FILE *f) { return f->error; }
void clearerr(FILE *f) { f->error=f->eof=0; }
long ftell(FILE *f) { return f->flags&CON?-1:f->pos; }
int fgetpos(FILE *f,fpos_t *pos) {
    if(!f || !pos || (f->flags&CON)) return -1;
    *pos=f->pos;
    return 0;
}
int fseek(FILE *f,long delta,int whence) {
    if((f->flags&CON) || whence<0 || whence>2) return -1;
    long base=whence==0?0:whence==1?f->pos:file_size(f);
    if(base<0 || delta < -base || delta>0x7fffffffffffffffL-base) return -1;
    f->pos=base+delta;
    f->eof=f->pushed=0;
    return 0;
}
int fsetpos(FILE *f,const fpos_t *pos) {
    return f && pos ? fseek(f,*pos,0) : -1;
}
void rewind(FILE *f) { fseek(f,0,0); clearerr(f); }

/* Like KTCC libc.obj, keep one virtual byte. The position always names
   the next logical byte, including for ftell and SEEK_CUR. */
int ungetc(int c,FILE *f) {
    if(!f || !(f->flags&RD) || c==-1 || f->pushed) return -1;
    if(!(f->flags&CON)) {
        if(!f->pos) return -1;
        --f->pos;
    }
    f->pushed=(unsigned char)c+1;
    f->eof=0;
    return (unsigned char)c;
}

static size_t transfer(FILE *f,void *buf,size_t size,size_t count,int writing) {
    if(!size || !count) return 0;
    if(!(f->flags&(writing?WR:RD)) || !buf || count>(size_t)-1/size) {
        f->error=1;
        return 0;
    }
    if(!writing && f->eof) return 0;
    size_t done=0,bytes=size*count;
    if(f->pushed) {
        if(!writing) {
            *(unsigned char *)buf=f->pushed-1;
            if(!(f->flags&CON)) ++f->pos;
            ++done;
        }
        f->pushed=0;
    }
    while(done<bytes) {
        char *p=(char *)buf+done;
        size_t want=bytes-done;
        if(f->flags&CON) {
            if(want>512) want=512;
            long n=k64_call(14,writing,(long)p,want,0);
            if(n<=0) {
                if(!n && !writing) f->eof=1;
                else f->error=1;
                break;
            }
            done+=n;
            continue;
        }
        if(want>65536) want=65536;
        if(writing && (f->flags&APP)) {
            /* Append under one filesystem operation even after a seek. */
            Transfer a=file_call(f,14,p,want);
            if(a.status) { f->error=1; break; }
            done+=want;
            long end=file_size(f);
            if(end<0) { f->error=1; break; }
            f->pos=end;
            continue;
        }
        if(want>0x7fffffffffffffffL-f->pos) { f->error=1; break; }
        Transfer r=file_call(f,writing?18:31,p,want);
        if(r.bytes>want) { f->error=1; break; }
        done+=r.bytes;
        f->pos+=r.bytes;
        if(!writing && r.status==1) { f->eof=done<bytes; break; }
        if(r.status || !r.bytes) { f->error=1; break; }
    }
    return done/size;
}
size_t fread(void *p,size_t s,size_t n,FILE *f) { return transfer(f,p,s,n,0); }
size_t fwrite(const void *p,size_t s,size_t n,FILE *f) { return transfer(f,(void *)p,s,n,1); }
int fgetc(FILE *f) {
    unsigned char c;
    return fread(&c,1,1,f)==1?c:-1;
}
int fputc(int c,FILE *f) {
    unsigned char ch=c;
    return fwrite(&ch,1,1,f)==1?ch:-1;
}
int getc(FILE *f) { return fgetc(f); }
int putc(int c,FILE *f) { return fputc(c,f); }
int getchar(void) { return fgetc(stdin); }
char *fgets(char *dst,int limit,FILE *f) {
    if(limit<1) return 0;
    int n=0;
    while(n<limit-1) {
        int c=fgetc(f);
        if(c<0) { if(!n || f->error) return 0; break; }
        dst[n++]=c;
        if(c=='\n') break;
    }
    dst[n]=0;
    return dst;
}
int fputs(const char *s,FILE *f) {
    size_t n=strlen(s);
    return fwrite(s,1,n,f)==n?0:-1;
}
int remove(const char *name) {
    unsigned long info[5];
    if(k64_call(11,34,(long)name,(long)info,sizeof(info))) return -1;
    return k64_call(11,(info[0]&16)?15:2,(long)name,0,0)?-1:0;
}
int rename(const char *from,const char *to) {
    return k64_call(11,3,(long)from,(long)to,0)?-1:0;
}
