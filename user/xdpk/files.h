/* SPDX-License-Identifier: BSD-2-Clause
 * System.pas uses byte positions and byte counts for untyped files,
 * including when callers supply the optional BlockSize argument. */
#ifndef XDPK_FILES_H
#define XDPK_FILES_H
extern void *fopen(const char *,const char *);
extern int fclose(void *),fseek(void *,long,int),ferror(void *);
extern long ftell(void *);
extern int fgetc(void *),ungetc(int,void *),fflush(void *);
extern unsigned long fread(void *,unsigned long,unsigned long,void *);
extern unsigned long fwrite(const void *,unsigned long,unsigned long,void *);

struct xp_file {
    xp_string name;
    void *stream;
};

static int xp_io_error;
static void xp_filewrite(const char *src,int count) {
    if(!xp_output->stream || fwrite(src,1,count,xp_output->stream)!=(unsigned)count)
        xp_io_error=-2;
}
/* The native transfer ABI returns status in RAX and the actual byte
 * count in RDX, including on a short read or a partially committed write.
 * Translate to the original function 70 status numbers at this boundary. */
typedef struct { long status; unsigned long count; } xp_transfer;
extern long k64_generation(void);
extern xp_transfer k64_call6(long,long,long,long,long,long,long);
static int xp_fs_error(long status,int writing) {
    switch(status) {
    case 0: return 0;
    case 1: return 6;
    case -2: return writing?8:12;
    case -3: return 5;
    case -4: case -5: case -12: return 10;
    case -6: return 2;
    case -7: return 3;
    case -9: return 11;
    case -11: return 7;
    default: return 9;
    }
}
static xp_transfer xp_fs(long operation,char *path,void *p,long n,long generation,long offset) {
    return k64_call6(11,operation|(1UL<<32),(long)path,(long)p,n,generation,offset);
}
static int xp_k64replacefile(char *path,void *data,int bytes) {
    if(bytes<0) return 9;
    return xp_fs_error(xp_fs(0,path,data,bytes,k64_generation(),0).status,1);
}
static int xp_k64deletefile(char *path) {
    return xp_fs_error(xp_fs(2,path,0,0,k64_generation(),0).status,1);
}
static int xp_createfile(char *path) {
    xp_transfer r=xp_fs(36,path,"",0,k64_generation(),0);
    return xp_fs_error(r.status,1);
}
static int xp_getfileattributes(char *path,xp_tfileattributes *info) {
    memset(info,0,sizeof(*info));
    xp_transfer r=xp_fs(34,path,info,sizeof(*info),k64_generation(),0);
    return xp_fs_error(r.status,0);
}
static int xp_file_transfer(int writing,char *path,void *buf,int bytes,int low,int high,int *count) {
    *count=0;
    if(bytes<0) return 9;
    unsigned long pos=((unsigned long)(unsigned)high<<32)|(unsigned)low;
    if(pos+(unsigned)bytes<pos) return 9;
    long generation=k64_generation();
    do {
        unsigned n=bytes-*count;
        if(n>65536) n=65536;
        xp_transfer r=xp_fs(writing?18:31,path,(char *)buf+*count,n,generation,pos+*count);
        if(r.count>n) return 9;
        *count+=(int)r.count;
        if(r.status) return xp_fs_error(r.status,writing);
        if(r.count<n) return writing?8:6;
    } while(*count<bytes);
    return 0;
}
static int xp_readfile(char *path,void *buf,int bytes,int low,int high,int *count) {
    return xp_file_transfer(0,path,buf,bytes,low,high,count);
}
static int xp_writefile(char *path,void *buf,int bytes,int low,int high,int *count) {
    return xp_file_transfer(1,path,buf,bytes,low,high,count);
}

static int xp_ioresult(void) {
    int code=xp_io_error;
    xp_io_error=0;
    return code;
}
static void xp_close(xp_file *f) {
    if(!f->stream || fclose(f->stream)) xp_io_error=-2;
    f->stream=0;
}
static void xp_assign(xp_file *f,xp_string name) {
    if(f->stream) xp_close(f);
    f->name=name;
    f->name.data[255]=0;
}
static void xp_open_file(xp_file *f,const char *mode) {
    if(f->stream) xp_close(f);
    f->stream=fopen((char *)f->name.data,mode);
    /* Reset permits positioned writes to writable files, but also opens
     * read-only sources. In that case a later BlockWrite reports the error. */
    if(!f->stream && mode[0]=='r') f->stream=fopen((char *)f->name.data,"rb");
    if(!f->stream) xp_io_error=-2;
}
static void xp_rewrite(xp_file *f,int blocksize) {
    xp_open_file(f,"wb+");
}
static void xp_reset(xp_file *f,int blocksize) {
    xp_open_file(f,"rb+");
}
static void xp_seek(xp_file *f,int pos) {
    if(!f->stream || pos<0 || fseek(f->stream,pos,0)) xp_io_error=-2;
}
static int xp_filepos(xp_file *f) {
    long pos=f->stream?ftell(f->stream):-1;
    if(pos<0 || pos>2147483647) { xp_io_error=-2; return -1; }
    return (int)pos;
}
static int xp_filesize(xp_file *f) {
    int old=xp_filepos(f);
    if(old<0 || fseek(f->stream,0,2)) { xp_io_error=-2; return -1; }
    int size=xp_filepos(f);
    xp_seek(f,old);
    return size;
}
static int xp_eof(xp_file *f) {
    int pos=xp_filepos(f);
    return pos<0 || pos>=xp_filesize(f);
}
static void xp_blockread(xp_file *f,void *buf,int n,int *count) {
    *count=0;
    if(!f->stream || n<0) { xp_io_error=-2; return; }
    *count=fread(buf,1,n,f->stream);
    if(ferror(f->stream)) xp_io_error=-2;
}
static void xp_blockwrite(xp_file *f,void *buf,int n) {
    if(!f->stream || n<0 || fwrite(buf,1,n,f->stream)!=(unsigned)n || fflush(f->stream))
        xp_io_error=-2;
}
static void xp_flush_text(void) {
    if(!xp_output->stream || fflush(xp_output->stream)) xp_io_error=-2;
}

/* Text I/O shares the stream with Seek and BlockRead. Keep the delimiter
 * pending until ReadLn; consume CRLF, CR or LF as exactly one line ending. */
static int xp_file_get(xp_file *f) {
    if(!f->stream) { xp_io_error=-2; return -1; }
    int c=fgetc(f->stream);
    if(c<0 && ferror(f->stream)) xp_io_error=-2;
    return c;
}
static void xp_file_back(xp_file *f,int c) {
    if(c>=0 && ungetc(c,f->stream)<0) xp_io_error=-2;
}
static void xp_file_readln(xp_file *f) {
    int c;
    while((c=xp_file_get(f))>=0 && c!='\n' && c!='\r') {}
    if(c=='\r') {
        c=xp_file_get(f);
        if(c!='\n') xp_file_back(f,c);
    }
}
static int xp_file_readchar(xp_file *f) {
    int c=xp_file_get(f);
    if(c<0) { xp_io_error=-2; return 0; }
    return c;
}
static xp_string xp_file_readstr(xp_file *f) {
    xp_string s={{0}};
    int n=0,c;
    while(n<255) {
        c=xp_file_get(f);
        if(c<0) { if(!n) xp_io_error=-2; break; }
        if(c=='\n' || c=='\r') { xp_file_back(f,c); break; }
        s.data[n++]=c;
    }
    return s;
}
static xp_string xp_file_token(xp_file *f) {
    xp_string s={{0}};
    int c,n=0;
    do c=xp_file_get(f); while(c>=0 && c<=' ');
    while(c>' ') {
        if(n<255) s.data[n++]=c;
        else xp_io_error=-2;
        c=xp_file_get(f);
    }
    xp_file_back(f,c);
    if(!n) xp_io_error=-2;
    return s;
}
static int xp_file_readint(xp_file *f) {
    int number,error;
    xp_ival(xp_file_token(f),&number,&error);
    if(error) xp_io_error=-2;
    return number;
}
static double xp_file_readreal(xp_file *f) {
    int error;
    double number;
    xp_val(xp_file_token(f),&number,&error);
    if(error) xp_io_error=-2;
    return number;
}
static int xp_file_readbool(xp_file *f) {
    xp_string s=xp_file_token(f);
    for(int i=0;s.data[i];i++) s.data[i]=xp_upcase(s.data[i]);
    if(!xp_cmp(s,xp_str("TRUE"))) return 1;
    if(!xp_cmp(s,xp_str("FALSE"))) return 0;
    int number,error;
    xp_ival(s,&number,&error);
    if(error) xp_io_error=-2;
    return number!=0;
}
#endif
