/* Stream single-volume ZIP archives through the native staged file API. */
extern long native_call(long,long,long,long,long);
extern unsigned zip_seed(void);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))

#include "deflate.c"

enum { SYS_OPEN=4, SYS_READ, SYS_CLOSE, SYS_SEEK, SYS_STAT, SYS_PROCESS=10,
       SYS_MUTATE=11, SYS_CONSOLE=14 };
enum { STAGE_BEGIN=6, STAGE_APPEND, STAGE_COMMIT, STAGE_ABORT, FILE_INFO=13,
       CON_READ=0, CON_WRITE, CON_INFO, CON_ATTACHED=1, SPAWN_CHECKED=26 };
enum { PATH_BYTES=4096, ARGS=256, TAIL_BYTES=65535+22, WRITE_NEW=0, WRITE_OVER=1,
       WRITE_APPEND=2, FLAG_ENCRYPTED=1, FLAG_DESCRIPTOR=8, FLAG_UTF8=0x800 };
#define ZIP_LIMIT 0xffffffffu
#define LOCAL_MAGIC 0x04034b50
#define DIRECTORY_MAGIC 0x02014b50
#define END_MAGIC 0x06054b50

struct member {
    const char *name;
    unsigned size, packed, crc, offset, modified;
    unsigned short flags, method;
};

static struct member members[ARGS];
static char text[PATH_BYTES], archive[PATH_BYTES], input_path[PATH_BYTES];
static char *args[ARGS], *password;
static unsigned char input[BLOCK_BYTES], tail[TAIL_BYTES], header[46];
static unsigned crc_table[256], keys[3], random_state, position;
static unsigned old_offset, old_bytes, old_count, comment_at, comment_bytes;
static int mode, level, count;

static int length(const char *str)
{
    int n=0;
    while(str[n]) ++n;
    return n;
}

static void copy(char *out, const char *in)
{
    while((*out++=*in++)) {}
}

static int space(char c) { return c==' ' || c=='\t'; }

static void console(const char *message)
{
    int bytes=length(message);
    while(bytes) {
        long n=OS(SYS_CONSOLE,CON_WRITE,message,bytes,0);
        if(n<=0) return;
        message+=n;
        bytes-=n;
    }
}

static int launch(const char *command)
{
    const char *prefix="--exec /PROGRAMS/MINIZIP.BIN ";
    int head=length(prefix);
    if(length(command)>=PATH_BYTES-head) return 1;
    copy(text,prefix);
    copy(text+head,command);
    return OS(SYS_PROCESS,SPAWN_CHECKED,"/PROGRAMS/TERM.BIN",text,0)<0;
}

static void native_path(char *out, const char *in)
{
    if(in[0]!='/' && !(in[0] && in[1]==':' && in[2]=='/')) *out++='/';
    copy(out,in);
}

static int parameters(const char *command)
{
    int argc=0, used=0;
    while(*command) {
        while(space(*command)) ++command;
        if(!*command) break;
        if(argc==ARGS) return 0;
        int quoted=*command=='"';
        if(quoted) ++command;
        args[argc++]=text+used;
        while(*command && (quoted ? *command!='"' : !space(*command)))
            text[used++]=*command++;
        if(quoted) {
            if(*command++!='"') return 0;
            if(*command && !space(*command)) return 0;
        }
        text[used++]=0;
    }
    level=6;
    for(int i=0;i<argc;++i) {
        char *p=args[i];
        if(p[0]=='-' && p[1]) {
            while(*++p) {
                if(*p=='a' || *p=='A') mode=WRITE_APPEND;
                else if(*p=='o' || *p=='O') mode=WRITE_OVER;
                else if(*p>='0' && *p<='9') level=*p-'0';
                else if(*p=='p' || *p=='P') {
                    if(p[1] || ++i==argc || !*args[i]) return 0;
                    password=args[i];
                    break;
                } else return 0;
            }
        } else if(!*archive) {
            if(!*p || length(p)>PATH_BYTES-6) return 0;
            native_path(archive,p);
            int suffix=0;
            for(const char *s=p;*s;++s) {
                if(*s=='/') suffix=0;
                else if(*s=='.') suffix=1;
            }
            if(!suffix) copy(archive+length(archive),".zip");
        } else {
            if(!*p || length(p)>PATH_BYTES-2) return 0;
            members[count++].name=p;
        }
    }
    return *archive!=0;
}

static unsigned little(const unsigned char *s, int n)
{
    unsigned value=0;
    for(int i=0;i<n;++i) value|=(unsigned)s[i]<<(i*8);
    return value;
}

static void put(int off, unsigned value, int n)
{
    for(int i=0;i<n;++i) header[off+i]=value>>(i*8);
}

static void clean_header(void)
{
    for(unsigned i=0;i<sizeof(header);++i) header[i]=0;
}

static int write(const void *data, unsigned size)
{
    if(!size) return 1;
    if(size>=ZIP_LIMIT-position || OS(SYS_MUTATE,STAGE_APPEND,data,size,0)!=0) return 0;
    position+=size;
    return 1;
}

static int read(long fd, void *data, unsigned size)
{
    unsigned char *out=data;
    while(size) {
        long n=OS(SYS_READ,fd,out,size,0);
        if(n<=0) return 0;
        out+=n;
        size-=n;
    }
    return 1;
}

static int seek(long fd, unsigned offset)
{
    return OS(SYS_SEEK,fd,offset,0,0)==offset;
}

static int transfer(long fd, unsigned offset, unsigned size)
{
    if(!seek(fd,offset)) return 0;
    while(size) {
        unsigned n=size<sizeof(input) ? size : sizeof(input);
        if(!read(fd,input,n) || !write(input,n)) return 0;
        size-=n;
    }
    return 1;
}

static int previous_directory(long fd)
{
    long size=OS(SYS_SEEK,fd,0,2,0);
    if(size<22 || size>=ZIP_LIMIT) return 0;
    unsigned bytes=size<TAIL_BYTES ? size : TAIL_BYTES;
    if(!seek(fd,size-bytes) || !read(fd,tail,bytes)) return 0;
    int marker=bytes-22;
    for(;marker>=0;--marker) {
        if(little(tail+marker,4)==END_MAGIC &&
           little(tail+marker+20,2)==bytes-marker-22) break;
    }
    if(marker<0) return 0;
    const unsigned char *end=tail+marker;
    unsigned records=little(end+10,2), offset=little(end+16,4), length=little(end+12,4);
    unsigned end_at=size-bytes+marker;
    if(little(end+4,4) || little(end+8,2)!=records || records+count>=65535 ||
       offset>end_at || length!=end_at-offset) return 0;
    unsigned cursor=offset;
    for(unsigned i=0;i<records;++i) {
        if(end_at-cursor<46 || !seek(fd,cursor) || !read(fd,header,46) ||
           little(header,4)!=DIRECTORY_MAGIC || little(header+34,2) ||
           little(header+42,4)>=offset) return 0;
        unsigned bytes=46+little(header+28,2)+little(header+30,2)+little(header+32,2);
        if(bytes>end_at-cursor) return 0;
        cursor+=bytes;
    }
    if(cursor!=end_at) return 0;
    old_bytes=length;
    old_offset=offset;
    old_count=records;
    comment_at=marker+22;
    comment_bytes=bytes-comment_at;
    return 1;
}

static void prepare_crc(void)
{
    for(unsigned i=0;i<256;++i) {
        unsigned crc=i;
        for(int j=0;j<8;++j) crc=(crc>>1)^((crc&1) ? 0xedb88320u : 0);
        crc_table[i]=crc;
    }
}

static unsigned crc_step(unsigned crc, unsigned char byte)
{
    return (crc>>8)^crc_table[(crc^byte)&255];
}

static void key_step(unsigned char byte)
{
    keys[0]=crc_step(keys[0],byte);
    keys[1]=(keys[1]+(keys[0]&255))*134775813u+1;
    keys[2]=crc_step(keys[2],keys[1]>>24);
}

static int payload(unsigned char *data, unsigned bytes)
{
    if(password) {
        for(unsigned i=0;i<bytes;++i) {
            unsigned temp=(keys[2]&65535)|2;
            unsigned char plain=data[i];
            data[i]=plain^((temp*(temp^1))>>8);
            key_step(plain);
        }
    }
    return write(data,bytes);
}

static int encryption_header(unsigned modified)
{
    unsigned char cipher[12];
    keys[0]=0x12345678;
    keys[1]=0x23456789;
    keys[2]=0x34567890;
    for(const char *p=password;*p;++p) key_step(*p);
    for(int i=0;i<11;++i) {
        random_state^=random_state<<13;
        random_state^=random_state>>17;
        random_state^=random_state<<5;
        cipher[i]=random_state>>24;
    }
    cipher[11]=modified>>8;
    return payload(cipher,sizeof(cipher));
}

static const char *member_name(const char *source)
{
    if(source[0] && source[1]==':') source+=2;
    while(*source=='/') ++source;
    while(source[0]=='.' && source[1]=='/') source+=2;
    const char *part=source;
    for(const char *p=source;;++p) {
        if(*p=='\\' || *p==':') return 0;
        if(*p=='/' || !*p) {
            int n=p-part;
            if(!n || (n==1 && part[0]=='.') || (n==2 && part[0]=='.' && part[1]=='.')) return 0;
            if(!*p) return source;
            part=p+1;
        }
    }
}

static int local_member(struct member *m, long fd)
{
    long size=OS(SYS_SEEK,fd,0,2,0);
    if(size<0 || size>=ZIP_LIMIT || !seek(fd,0)) return 0;
    const char *name=member_name(m->name);
    if(!name) return 0;
    m->name=name;
    m->offset=position;
    m->size=size;
    m->flags=FLAG_DESCRIPTOR|FLAG_UTF8|(password ? FLAG_ENCRYPTED : 0);
    m->method=level ? 8 : 0;
    unsigned info[4];
    if(OS(SYS_MUTATE,FILE_INFO,input_path,info,0)==0) m->modified=info[3];
    if(!(m->modified>>16)) m->modified=0x00210000;

    unsigned name_bytes=length(name);
    clean_header();
    put(0,LOCAL_MAGIC,4);
    put(4,20,2);
    put(6,m->flags,2);
    put(8,m->method,2);
    put(10,m->modified,4);
    put(26,name_bytes,2);
    if(!write(header,30) || !write(name,name_bytes)) return 0;
    unsigned start=position, crc=~0u, remaining=size;
    if(password && !encryption_header(m->modified)) return 0;
    bits=bit_count=0;
    do {
        unsigned n=remaining<sizeof(input) ? remaining : sizeof(input);
        if(!read(fd,input,n)) return 0;
        remaining-=n;
        for(unsigned i=0;i<n;++i) crc=crc_step(crc,input[i]);
        if(level) {
            unsigned packed=deflate_block(input,n,!remaining,level);
            if(!payload(encoded,packed)) return 0;
        } else if(!payload(input,n)) return 0;
    } while(remaining);
    m->packed=position-start;
    m->crc=~crc;
    put(0,0x08074b50,4);
    put(4,m->crc,4);
    put(8,m->packed,4);
    put(12,m->size,4);
    return write(header,16);
}

static int central_member(const struct member *m)
{
    unsigned bytes=length(m->name);
    clean_header();
    put(0,DIRECTORY_MAGIC,4);
    put(4,20,2);
    put(6,20,2);
    put(8,m->flags,2);
    put(10,m->method,2);
    put(12,m->modified,4);
    put(16,m->crc,4);
    put(20,m->packed,4);
    put(24,m->size,4);
    put(28,bytes,2);
    put(42,m->offset,4);
    return write(header,46) && write(m->name,bytes);
}

static int directory(long old)
{
    unsigned begin=position;
    if(old>=0 && !transfer(old,old_offset,old_bytes)) return 0;
    for(int i=0;i<count;++i) if(!central_member(&members[i])) return 0;
    clean_header();
    put(0,END_MAGIC,4);
    put(8,old_count+count,2);
    put(10,old_count+count,2);
    put(12,position-begin,4);
    put(16,begin,4);
    put(20,comment_bytes,2);
    return write(header,22) && write(tail+comment_at,comment_bytes);
}

static int confirm(void)
{
    console("Archive exists. Overwrite [y], cancel [n], append [a]? ");
    while(1) {
        char c;
        if(OS(SYS_CONSOLE,CON_READ,&c,1,0)!=1) return 0;
        if(c=='y' || c=='Y') { mode=WRITE_OVER; break; }
        if(c=='a' || c=='A') { mode=WRITE_APPEND; break; }
        if(c=='n' || c=='N' || c==27) return 0;
    }
    console("\n");
    return 1;
}

int minizip_main(const char *options)
{
    if(OS(SYS_CONSOLE,CON_INFO,0,0,0)!=CON_ATTACHED) return launch(options);
    if(!parameters(options)) {
        console("Usage: minizip [-o|-a] [-0 to -9] [-p password] file.zip [files...]\n");
        return 1;
    }
    long old=OS(SYS_OPEN,archive,0,0,0);
    int create_only=old<0 && mode!=WRITE_OVER;
    if(old>=0 && mode==WRITE_NEW && !confirm()) {
        OS(SYS_CLOSE,old,0,0,0);
        return 1;
    }
    if(old>=0 && mode!=WRITE_APPEND) {
        OS(SYS_CLOSE,old,0,0,0);
        old=-1;
    }
    if(old>=0 && !previous_directory(old)) {
        OS(SYS_CLOSE,old,0,0,0);
        console("MiniZip: invalid or unsupported archive.\n");
        return 1;
    }
    if(OS(SYS_MUTATE,STAGE_BEGIN,archive,create_only,0)!=0) {
        if(old>=0) OS(SYS_CLOSE,old,0,0,0);
        console("MiniZip: could not create the archive.\n");
        return 1;
    }
    prepare_crc();
    random_state=zip_seed();
    const char *error="MiniZip: could not copy the old archive data.\n";
    int ok=old<0 || transfer(old,0,old_offset);
    for(int i=0;i<count && ok;++i) {
        native_path(input_path,members[i].name);
        long fd=OS(SYS_OPEN,input_path,0,0,0);
        ok=fd>=0;
        if(ok) {
            ok=local_member(&members[i],fd);
            OS(SYS_CLOSE,fd,0,0,0);
        }
        if(!ok) {
            console("MiniZip: could not archive ");
            console(input_path);
            error=".\n";
        }
    }
    if(ok) {
        ok=directory(old);
        error="MiniZip: could not write the central directory.\n";
    }
    if(old>=0) OS(SYS_CLOSE,old,0,0,0);
    if(ok) {
        if(OS(SYS_MUTATE,STAGE_COMMIT,0,0,0)==0) {
            console("MiniZip: archive written.\n");
            return 0;
        }
        error="MiniZip: could not publish the archive.\n";
    }
    OS(SYS_MUTATE,STAGE_ABORT,0,0,0);
    console(error);
    return 1;
}
