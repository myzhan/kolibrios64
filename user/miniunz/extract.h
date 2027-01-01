/* Native I/O for the original MiniUnz member dispatcher. The ZIP64
 * extensions, UTF-8 path policy and FAT32 staging match K64 Unz. */
enum {
    SYS_MUTATE=11, MKDIR=1, BEGIN_WRITE=6, APPEND_WRITE=7,
    COMMIT_WRITE=8, CANCEL_WRITE=9, SET_INFO=12, SET_MODIFIED=8,
    CHUNK=4096, DESCRIPTOR=8, WIDE_SIZE=0xffffffffu
};
extern uint32_t stream_at,stream_end,buffer_at,buffer_end;
extern Byte zip_output[CHUNK];
extern int mini_begin_input(const Member *);
extern int mini_next_byte(const Member *);
extern int inflate_start(void);

static int descriptor_matches(const Byte *p,const Member *m,int wide) {
    if(dword_at(p)!=m->crc) return 0;
    if(wide) return qword_at(p+4)==m->packed && qword_at(p+12)==m->size;
    return dword_at(p+4)==m->packed && dword_at(p+8)==m->size;
}

static int check_descriptor(const Member *m,int wide) {
    Byte record[24];
    unsigned span=wide ? 20 : 12;
    unsigned left=dir_begin-stream_end;
    unsigned count=left<span+4 ? left : span+4;
    if(count<span || zip_read_at(record,stream_end,count)) return -1;
    /* A CRC can equal the optional signature. Try the bare record first. */
    if(descriptor_matches(record,m,wide)) return 0;
    if(count<span+4 || dword_at(record)!=0x08074b50) return -1;
    return descriptor_matches(record+4,m,wide) ? 0 : -1;
}

/* Feed the stock coherence check a separate 30-byte bounded window.
 * unzlocal_CheckCurrentFileCoherencyHeader handles the classic fields.
 * ZIP64 placeholders are resolved here before any input is consumed. */
static int check_local(const Member *m) {
    Header h={.width=LOCAL_SIZE};
    unz_s s;
    s.filestream=&h;
    s.z_filefunc.limit=dir_begin;
    s.byte_before_the_zipfile=0;
    s.cur_file_info_internal.offset_curfile=m->offset;
    s.cur_file_info.compression_method=m->method;
    s.cur_file_info.crc=m->crc;
    s.cur_file_info.compressed_size=m->packed;
    s.cur_file_info.uncompressed_size=m->size;
    s.cur_file_info.size_filename=m->length;
    uInt variable,extra_length;
    uLong extra;
    if(unzlocal_CheckCurrentFileCoherencyHeader(&s,&variable,&extra,&extra_length)!=UNZ_OK ||
       h.at!=LOCAL_SIZE || word_at(header+6)!=m->flags) return -1;
    uint64_t name=(uint64_t)m->offset+LOCAL_SIZE;
    uint64_t start=name+variable,end=start+m->packed;
    if(end>dir_begin || extra!=name+m->length || extra+extra_length!=start) return -1;
    if(zip_read_at(local_name,name,m->length)) return -1;
    for(unsigned i=0;i<m->length;i++) if(local_name[i]!=m->name[i]) return -1;

    int wide=dword_at(header+18)==WIDE_SIZE || dword_at(header+22)==WIDE_SIZE;
    if(wide) {
        /* APPNOTE 4.5.3 requires both local sizes, even for a descriptor. */
        if(!extra_length || zip_read_at(zip_extra,extra,extra_length)) return -1;
        zip_extra_len=extra_length;
        unsigned length;
        const Byte *field=find_extra(1,&length);
        if(!field || length<16) return -1;
        uint64_t original=qword_at(field),packed=qword_at(field+8);
        if(original>UINT32_MAX || packed>UINT32_MAX) return -1;
        if(!(m->flags&DESCRIPTOR) && (original!=m->size || packed!=m->packed)) return -1;
    }
    stream_at=start;
    stream_end=end;
    if(m->flags&DESCRIPTOR) return check_descriptor(m,wide || m->zip64);
    return 0;
}

static int directory_exists(const char *path) {
    uint64_t info[8];
    return !OS(SYS_STAT,path,info,0,0) && (info[1]&16);
}

static int mini_destination(void) {
    return !(*output_path=='/' || (output_path[1]==':' && output_path[2]=='/')) ||
           !directory_exists(output_path);
}

/* Validate all components before the original -e basename selection.
 * Ignore a final slash only for an explicit directory. */
static int validate_member(const Member *m,const char *key) {
    if(!m->path_length || (m->flags&~0x080f) ||
       (m->mode && m->mode!=0x8000 && m->mode!=0x4000)) return -1;
    if(!m->method && (uint64_t)m->size+((m->flags&1)?12:0)!=m->packed) return -1;
    unsigned prefix=length(output_path);
    if(!prefix || prefix+(output_path[prefix-1]!='/')+m->path_length>=PATH_BYTES) return -1;
    for(unsigned i=0;i<m->path_length;i++) {
        Byte ch=m->path[i];
        if(ch<' ' || ch==127 || ch=='\\' || ch==':') return -1;
        if(ch=='/' && (!i || m->path[i-1]=='/')) return -1;
        if((ch=='.' || ch==' ') && (i+1==m->path_length || m->path[i+1]=='/')) return -1;
    }
    if(check_local(m)) return -1;
    password=(char *)key;
    return (m->flags&1) ? mini_begin_input(m) : 0;
}

static void join_path(char *out,const char *relative) {
    copy(out,output_path);
    int n=length(out);
    if(out[n-1]!='/') out[n++]='/';
    copy(out+n,relative);
}

/* makedir receives a validated relative path. Probe existing parents as
 * directories before attempting a create, including on read-only roots. */
static int mymkdir(const char *name) {
    join_path(local_name,name);
    if(directory_exists(local_name)) return 0;
    return OS(SYS_MUTATE,MKDIR,local_name,0,0) && !directory_exists(local_name) ? -1 : 0;
}

/* Return a positive value for a skipped member and a negative one to stop. */
static int prepare_target(const char *name,int *replace,int *create_only) {
    join_path(target,name);
    if(!strcmpcasenosensitive_internal(target,archive_path)) return -1;
    uint64_t info[8];
    *create_only=1;
    if(OS(SYS_STAT,target,info,0,0)<0) return 0;
    if(info[1]&16) return -1;
    if(!*replace) {
        send_text("Replace ");
        show_path(target);
        send_text("? [y]es, [n]o, [a]ll: ");
        for(;;) {
            unsigned char reply;
            if(OS(SYS_CONSOLE,CON_READ,&reply,1,0)!=1 || reply==27) return -1;
            reply|=32;
            if(reply!='y' && reply!='n' && reply!='a') continue;
            send_text("\n");
            if(reply=='n') return 1;
            if(reply=='a') *replace=1;
            break;
        }
    }
    *create_only=0;
    return 0;
}

/* The kernel keeps data private until the full stream, output count and
 * CRC match. A cancellation discards the current file only. */
static int extract_stream(const Member *m,int create_only) {
    if(OS(SYS_MUTATE,BEGIN_WRITE,target,create_only,0)) return UNZ_ERRNO;
    uint32_t left=m->size,crc=UINT32_MAX;
    unsigned used=0;
    buffer_at=buffer_end=0;
    if(m->method && inflate_start()) goto cancel;
    while(m->method || left) {
        int b=mini_next_byte(m);
        if(m->method && b==-2) break;
        if(b<0 || !left) goto cancel;
        --left;
        crc=crc_byte(crc,b);
        zip_output[used++]=b;
        if(used==CHUNK) {
            if(OS(SYS_MUTATE,APPEND_WRITE,zip_output,used,0)) goto cancel;
            used=0;
        }
    }
    if(left || ~crc!=m->crc ||
       (uint64_t)stream_at+buffer_at!=(uint64_t)stream_end+buffer_end) goto cancel;
    if(used && OS(SYS_MUTATE,APPEND_WRITE,zip_output,used,0)) goto cancel;
    if(OS(SYS_MUTATE,COMMIT_WRITE,0,0,0)) goto cancel;
    uint32_t info[16]={0};
    info[3]=m->dos;
    OS(SYS_MUTATE,SET_INFO,target,info,SET_MODIFIED);
    send_text("Extracting ");
    show_path(target);
    send_text("\n");
    return UNZ_OK;
cancel:
    OS(SYS_MUTATE,CANCEL_WRITE,0,0,0);
    return UNZ_ERRNO;
}
