/* K64 adaptation of the MiniZip 1.01e central directory reader. Classic
 * records are decoded by the original unzip.c routines. ZIP64 extensions
 * are resolved here before converting to the shared FAT32 member layout. */
typedef unsigned char Byte;
enum {
    OPEN_FILE=4, CLOSE_FILE=6, SEEK_FILE=7, SYSTEM=13, HEAP_RESIZE=57,
    END_SIZE=22, TAIL_SIZE=65535+END_SIZE, MAX_MEMBERS=2048, CENTRAL_SIZE=46, LOCAL_SIZE=30
};
extern Byte header[CENTRAL_SIZE],tail[TAIL_SIZE],zip_extra[65535];
extern uint32_t dir_begin,zip_extra_len;
extern int zip_read_at(void *,unsigned long,unsigned long);

/* A seek by the original iterator reads one fixed header. All of its
 * little-endian byte reads then come from this bounded window, without
 * per-byte syscalls. The caller reads names and extras after checking the
 * complete variable-length span. The optional comment buffer is unused. */
typedef struct { unsigned at,width; } Header;
typedef Header *voidpf;
typedef struct { uint64_t limit; } zlib_filefunc_def;
typedef struct {
    zlib_filefunc_def z_filefunc;
    Header *filestream;
    unz_global_info gi;
    uLong byte_before_the_zipfile,num_file,pos_in_central_dir,current_file_ok;
    uLong offset_central_dir;
    unz_file_info cur_file_info;
    unz_file_info_internal cur_file_info_internal;
} unz_s;

static int header_seek(Header *h,uint64_t at,uint64_t limit) {
    h->at=h->width;
    if(h->width>sizeof header || at>limit || limit-at<h->width || zip_read_at(header,at,h->width))
        return -1;
    h->at=0;
    return 0;
}

static unsigned header_read(Header *h,void *out,uLong length) {
    if(length>h->width-h->at) return 0;
    for(unsigned i=0;i<length;i++) ((Byte *)out)[i]=header[h->at++];
    return length;
}

/* Keep upstream's cursor distinct from the decoded listing cursor. Only
 * the fixed header fields are read through this interface. */
#define unzFile unz_s *
#define local static
#define OF(args) args
#define ZLIB_FILEFUNC_SEEK_SET 0
#define ZLIB_FILEFUNC_SEEK_CUR 1
#define ZSEEK(f,h,at,mode) ((mode)==ZLIB_FILEFUNC_SEEK_SET ? header_seek(h,at,(f).limit) : -1)
#define ZREAD(f,h,out,n) header_read(h,out,n)
#define ZERROR(f,h) 1
#include "upstream-directory.inc"
#undef ZERROR
#undef ZREAD
#undef ZSEEK
#undef ZLIB_FILEFUNC_SEEK_CUR
#undef ZLIB_FILEFUNC_SEEK_SET
#undef OF
#undef local
#undef unzFile
_Static_assert(SIZEZIPLOCALHEADER==LOCAL_SIZE && SIZECENTRALDIRITEM==CENTRAL_SIZE,"MiniZip fixed header size");

/* Unaligned, little-endian ZIP fields on x86-64. */
static uint16_t word_at(const Byte *p) {
    uint16_t x;
    __builtin_memcpy(&x,p,sizeof(x));
    return x;
}

static uint32_t dword_at(const Byte *p) {
    uint32_t x;
    __builtin_memcpy(&x,p,sizeof(x));
    return x;
}

static uint64_t qword_at(const Byte *p) {
    uint64_t x;
    __builtin_memcpy(&x,p,sizeof(x));
    return x;
}

/* Extra fields are independent TLV records. Truncated optional Unicode
 * names fall back to CP437. A missing mandatory ZIP64 field is an error. */
static const Byte *find_extra(uint16_t id,unsigned *length) {
    unsigned left=zip_extra_len;
    const Byte *p=zip_extra;
    while(left>=4) {
        unsigned size=word_at(p+2);
        if(size>left-4) return NULL;
        if(word_at(p)==id) {
            *length=size;
            return p+4;
        }
        p+=size+4;
        left-=size+4;
    }
    return NULL;
}

extern const uint32_t crc32_table[256];
static uint32_t crc_byte(uint32_t crc,Byte value) {
    return (crc>>8)^crc32_table[(crc^value)&255];
}

extern int mini_utf8(const void *,unsigned);
#include "cp437.inc"

/* Preserve the raw name separately for the local-header comparison.
 * Info-ZIP 0x7075 overrides only a matching legacy name and must retain
 * the final directory separator. Explicit UTF-8 takes priority. */
static void mini_decode(Member *m) {
    const char *name=m->name;
    unsigned n=m->length;
    m->path_length=0;
    for(unsigned i=0;i<n;i++) if(!name[i]) goto unavailable;
    if(m->flags&0x800) {
        if(mini_utf8(name,n)) goto unavailable;
    } else {
        unsigned size;
        const Byte *field=find_extra(0x7075,&size);
        if(field && size>=6 && size-5<PATH_BYTES && field[0]==1 &&
           (name[n-1]=='/')==(field[size-1]=='/') && !mini_utf8(field+5,size-5)) {
            uint32_t crc=UINT32_MAX;
            for(unsigned i=0;i<n;i++) crc=crc_byte(crc,name[i]);
            if(~crc==dword_at(field+1)) {
                name=(const char *)field+5;
                n=size-5;
                goto utf8;
            }
        }
        unsigned pos=0;
        for(unsigned i=0;i<n;i++) {
            unsigned ch=(Byte)name[i];
            if(ch<128) {
                if(pos>=PATH_BYTES-1) goto unavailable;
                m->path[pos++]=ch;
                continue;
            }
            ch=cp437[ch-128];
            if(pos+(ch>=2048 ? 3 : 2)>=PATH_BYTES) goto unavailable;
            if(ch>=2048) {
                m->path[pos++]=0xe0|(ch>>12);
                m->path[pos++]=0x80|((ch>>6)&63);
            } else {
                m->path[pos++]=0xc0|(ch>>6);
            }
            m->path[pos++]=0x80|(ch&63);
        }
        m->path[pos]=0;
        m->path_length=pos;
        return;
    }
utf8:
    for(unsigned i=0;i<n;i++) m->path[i]=name[i];
    m->path[n]=0;
    m->path_length=n;
    return;
unavailable:
    copy(m->path,"[Name unavailable]");
}

typedef struct { uint32_t count,begin,end; } Directory;

/* A classic field accompanying a ZIP64 end record must either be the
 * sentinel or agree with that record. Split archives are unsupported. */
static int end_record(Directory *d,const Byte *end,uint64_t at) {
    unsigned disk=word_at(end+4),start_disk=word_at(end+6);
    unsigned here=word_at(end+8),count=word_at(end+10);
    uint64_t length=dword_at(end+12),begin=dword_at(end+16);
    if(!disk && !start_disk && here==count && count<=MAX_MEMBERS && begin+length==at) {
        d->count=count;
        d->begin=begin;
        d->end=at;
        return 0;
    }
    Byte record[56];
    if(at<20+sizeof(record) || zip_read_at(record,at-20,20)) return -1;
    if(dword_at(record)!=0x07064b50 || dword_at(record+4) || dword_at(record+16)!=1) return -1;
    uint64_t pos=qword_at(record+8);
    if(pos>at-20-sizeof(record) || zip_read_at(record,pos,sizeof(record))) return -1;
    if(dword_at(record)!=0x06064b50 || qword_at(record+4)!=at-20-pos-12 ||
       qword_at(record+16)) return -1;
    uint64_t entries=qword_at(record+32),offset=qword_at(record+48);
    if(entries>MAX_MEMBERS || entries!=qword_at(record+24) ||
       offset>pos || pos-offset!=qword_at(record+40)) return -1;
    if((disk && disk!=UINT16_MAX) || (start_disk && start_disk!=UINT16_MAX) ||
       (here!=UINT16_MAX && here!=entries) || (count!=UINT16_MAX && count!=entries) ||
       (length!=UINT32_MAX && length!=pos-offset) || (begin!=UINT32_MAX && begin!=offset))
        return -1;
    d->count=entries;
    d->begin=offset;
    d->end=pos;
    return 0;
}

static int find_directory(Directory *d) {
    long size=OS(SEEK_FILE,archive_fd,0,2,0);
    if(size<END_SIZE || size>UINT32_MAX) return -1;
    unsigned bytes=size<TAIL_SIZE ? size : TAIL_SIZE;
    if(zip_read_at(tail,size-bytes,bytes)) return -1;
    /* A signature may occur in the comment. Validate the entire candidate
     * before accepting it. Empty archives have an end record at offset 0. */
    for(unsigned after=0;after<=bytes-END_SIZE;after++) {
        const Byte *end=tail+bytes-END_SIZE-after;
        if(dword_at(end)==0x06054b50 && word_at(end+20)==after &&
           !end_record(d,end,size-END_SIZE-after)) return 0;
    }
    return -1;
}

/* APPNOTE 4.5.3: only fields with a sentinel consume a value in the
 * ZIP64 extra record. Reject values outside K64's FAT32 range. */
enum { ORIGINAL_SIZE, PACKED_SIZE, LOCAL_OFFSET };
static int resolve_wide(uLong values[3],uLong *disk) {
    unsigned left;
    const Byte *p=find_extra(1,&left);
    if(!p) return -1;
    for(unsigned i=0;i<3;i++) {
        if(values[i]!=UINT32_MAX) continue;
        if(left<8 || qword_at(p)>UINT32_MAX) return -1;
        values[i]=qword_at(p);
        p+=8;
        left-=8;
    }
    if(*disk==UINT16_MAX) {
        if(left<4) return -1;
        *disk=dword_at(p);
    }
    return 0;
}

static int load_members(const Directory *d) {
    long base=OS(SYSTEM,HEAP_RESIZE,d->count*sizeof(Member),0,0);
    if(base<0) return -1;
    members=(Member *)base;
    dir_begin=d->begin;
    Header h={.width=CENTRAL_SIZE};
    unz_s s;
    s.z_filefunc.limit=d->end;
    s.filestream=&h;
    s.gi.number_entry=d->count;
    s.byte_before_the_zipfile=0;
    s.offset_central_dir=d->begin;
    uint64_t next=d->begin;
    for(unsigned i=0;i<d->count;i++) {
        if((i ? central_next(&s) : central_first(&s))!=UNZ_OK ||
           s.pos_in_central_dir!=next || h.at!=CENTRAL_SIZE) return -1;
        const unz_file_info *info=&s.cur_file_info;
        uint64_t name=next+CENTRAL_SIZE,extra=name+info->size_filename;
        next=extra+info->size_file_extra+info->size_file_comment;
        if(!info->size_filename || info->size_filename>=PATH_BYTES || next>d->end) return -1;
        zip_extra_len=info->size_file_extra;
        if(zip_extra_len && zip_read_at(zip_extra,extra,zip_extra_len)) return -1;
        uLong disk=info->disk_num_start;
        uLong values[]={info->uncompressed_size,info->compressed_size,
                        s.cur_file_info_internal.offset_curfile};
        int wide=values[ORIGINAL_SIZE]==UINT32_MAX || values[PACKED_SIZE]==UINT32_MAX ||
                 values[LOCAL_OFFSET]==UINT32_MAX || disk==UINT16_MAX;
        if(wide && resolve_wide(values,&disk)) return -1;
        if(disk || values[LOCAL_OFFSET]>=d->begin) return -1;

        Member *m=members+i;
        m->zip64=wide;
        m->length=info->size_filename;
        m->selected=0;
        m->packed=values[PACKED_SIZE];
        m->size=values[ORIGINAL_SIZE];
        m->offset=values[LOCAL_OFFSET];
        if(zip_read_at(m->name,name,m->length)) return -1;
        m->name[m->length]=0;
        m->dos=info->dosDate;
        m->crc=info->crc;
        m->flags=info->flag;
        m->method=info->compression_method;
        m->mode=(info->external_fa>>16)&0xf000;
        m->dir=m->name[m->length-1]=='/' ? 0x10 : info->external_fa&0x10;
        mini_decode(m);
    }
    if(next!=d->end) return -1;
    entry_count=d->count;
    return 0;
}

static int mini_open(void) {
    Directory d;
    entry_count=0;
    archive_fd=OS(OPEN_FILE,archive_path,0,0,0);
    if(archive_fd<0) return -1;
    if(!find_directory(&d) && !load_members(&d)) return 0;
    OS(CLOSE_FILE,archive_fd,0,0,0);
    archive_fd=-1;
    return -1;
}
