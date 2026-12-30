// SPDX-License-Identifier: GPL-3.0-or-later
// Adapted from KolibriOS contrib/toolchain/avra/src/coff.c and coff.h.
// Jon Anders Haugum, Tobias Weber and Bob Harris (AVR Studio COFF).
// Keep offsets into growing tables. No C structures or host pointers go
// into the output. AVR program labels count words, COFF counts bytes.

enum {
    AVR_MAGIC=0x0a12, COFF_RAW=20+2*40, SYMESZ=18, LINESZ=6,
    T_STRUCT=8, T_UNION=9, T_ENUM=10,
    C_AUTO=1, C_EXT=2, C_STAT=3, C_MOS=8, C_ARG=9, C_STRTAG=10, C_MOU=11,
    C_UNTAG=12, C_ENTAG=15, C_MOE=16, C_REGPARM=17, C_FIELD=18, C_BLOCK=100,
    C_FCN=101, C_EOS=102, C_FILE=103, N_ABS=-1, N_DEBUG=-2,
    N_GSYM=0x20, N_FUN=0x24, N_STSYM=0x26, N_LCSYM=0x28, N_OPT=0x3c,
    N_RSYM=0x40, N_SLINE=0x44, N_SO=0x64, N_LSYM=0x80, N_SOL=0x84,
    N_PSYM=0xa0, N_LBRAC=0xc0, N_RBRAC=0xe0
};
typedef struct {
    uint16_t code, bytes, dim[4];
    unsigned tag; // one-based record index within globals, also for derived types
} CoffType;
typedef struct {
    byte *data;
    unsigned size, capacity;
} CoffTable;
typedef struct CoffTagRef {
    struct CoffTagRef *next;
    CoffTable *table;
    unsigned offset, tag;
} CoffTagRef;
typedef struct {
    unsigned level, offset;
} CoffBlock;
typedef struct {
    FILE *out;
    CoffTable symbols, globals, lines, strings, split;
    CoffTagRef *references;
    CoffType *types;
    unsigned flash, bss, file_index, function, start, first_line, last_line, last_pc;
    char *function_label;
    CoffBlock blocks[64];
    unsigned nesting, last_line_pc;
} Coff;
static Coff *ci;

static _Noreturn void coff_error(struct prog_info *pi, const char *reason) {
    print_msg(pi, MSGTYPE_ERROR, "AVR COFF: %s", reason);
    avra_abort();
}
static void put16(byte *p,unsigned v) {
    p[0]=v; p[1]=v>>8;
}
static void put32(byte *p,unsigned v) {
    put16(p,v); put16(p+2,v>>16);
}
static byte *append_record(CoffTable *table,unsigned bytes) {
    if (bytes>ARENA-table->size) fatal("COFF table too large");
    unsigned end=table->size+bytes;
    if (end>table->capacity) {
        unsigned cap=table->capacity ?: 256;
        while (cap<end) cap*=2;
        byte *data=malloc(cap);
        if (table->size) memcpy(data,table->data,table->size);
        table->data=data;
        table->capacity=cap;
    }
    byte *record=table->data+table->size;
    table->size=end;
    return record; // allocated from demand-zero memory
}
static void coff_name(byte *record,const char *name,unsigned limit) {
    unsigned n=length(name);
    if (n<=limit) memcpy(record,name,n);
    else {
        put32(record+4,ci->strings.size);
        memcpy(append_record(&ci->strings,n+1),name,n+1);
    }
}
static unsigned coff_symbol(CoffTable *table,const char *name,unsigned value,
                            int section,unsigned type,unsigned storage,int aux) {
    unsigned off=table->size;
    byte *p=append_record(table,SYMESZ*(1+aux));
    coff_name(p,name,8);
    put32(p+8,value);
    put16(p+12,section);
    put16(p+14,type);
    p[16]=storage;
    p[17]=aux;
    return off;
}
// Locals and functions precede globals in the file, even when their
// directives follow a tag. Resolve tag indices once both tables are final.
static void coff_reference(CoffTable *table,unsigned off,unsigned tag) {
    CoffTagRef *ref=malloc(sizeof(*ref));
    *ref=(CoffTagRef){ci->references,table,off+SYMESZ,tag};
    ci->references=ref;
}
static void coff_aux(CoffTable *table,unsigned off,unsigned tag,unsigned size,CoffType t) {
    if (tag) coff_reference(table,off,tag);
    byte *aux=table->data+off+SYMESZ;
    put16(aux+6,size);
    for (unsigned i=0;i<4;i++) put16(aux+8+2*i,t.dim[i]);
}
static void coff_line(struct prog_info *pi,unsigned value,unsigned line) {
    if (ci->lines.size/LINESZ==65535) coff_error(pi,"too many line records");
    byte *p=append_record(&ci->lines,LINESZ);
    put32(p,value);
    put16(p+4,line);
}
static void open_coff_file(struct prog_info *pi,const char *path) {
    ci=calloc(1,sizeof(Coff));
    ci->out=fopen(path,"wb");
    if (!ci->out) coff_error(pi,"missing output path");
    ci->types=calloc(65536,sizeof(CoffType));
    ci->types[15]=(CoffType){1,0}; // AVRA's predefined void
    ci->bss=ci->file_index=ci->function=UINT32_MAX;
    append_record(&ci->strings,4);
    // The first pass has validated all segment bounds. Reserve exactly
    // enough space for the load image, including gaps between .orgs.
    for (struct orglist *o=pi->first_orglist;o;o=o->next) {
        if (o->segment==SEGMENT_CODE && o->length) {
            unsigned end=2u*(o->start+o->length);
            if (end>ci->flash) ci->flash=end;
        }
    }
    if (ci->flash>2u*pi->device->flash_size) coff_error(pi,"program exceeds device");
    ci->out->size=COFF_RAW+ci->flash;
    ci->out->capacity=ci->out->size;
    ci->out->data=malloc(ci->out->capacity);
    memset(ci->out->data+COFF_RAW,255,ci->flash);
}
static void write_coff_program(struct prog_info *pi,int address,int data) {
    if (address<0 || (unsigned)address+2>ci->flash)
        coff_error(pi,"program address changed in pass two");
    put16((byte *)ci->out->data+COFF_RAW+address,data);
}

// Parse decimal or hexadecimal STABS fields without wrapping at 32 bits.
static long stab_integer(struct prog_info *pi,char **field) {
    char *s=*field;
    while (IS_HOR_SPACE(*s)) s++;
    int negative=*s=='-';
    s+=negative;
    int base=10;
    if (s[0]=='0' && tolower(s[1])=='x') { s+=2; base=16; }
    char *first=s;
    long v=0;
    while (base==16 ? isxdigit(*s) : isdigit(*s)) {
        v=v*base+(isdigit(*s)?*s-'0':tolower(*s)-'a'+10);
        if (v>(negative?2147483648L:4294967295L)) coff_error(pi,"number too large");
        s++;
    }
    if (s==first) coff_error(pi,"expected numeric field");
    while (IS_HOR_SPACE(*s)) s++;
    *field=s;
    return negative?-v:v;
}
static long stab_number(struct prog_info *pi,char **field,char separator) {
    long n=stab_integer(pi,field);
    if (**field!=separator) coff_error(pi,"malformed numeric field");
    if (separator) (*field)++;
    return n;
}
static unsigned stab_type_id(struct prog_info *pi,char **s,char sep) {
    long n=stab_number(pi,s,sep);
    if (n<1 || n>65535) coff_error(pi,"type number out of range");
    return n;
}
static CoffType stab_type(struct prog_info *pi,char *s) {
    unsigned id=stab_type_id(pi,&s,0);
    if (!ci->types[id].code) coff_error(pi,"undefined type");
    return ci->types[id];
}
static unsigned derived_type(struct prog_info *pi,CoffType t,unsigned kind) {
    if (t.code&0xc000) coff_error(pi,"too many derived types");
    return ((t.code&~15u)<<2)|(kind<<4)|(t.code&15);
}
// GetStabType permits assignments inside a field or array element type.
// Return the first unconsumed delimiter to the caller.
static CoffType stab_reference(struct prog_info *pi,char **field,unsigned depth) {
    if (depth>16) coff_error(pi,"type nesting too deep");
    long id=stab_integer(pi,field);
    if (id<1 || id>65535) coff_error(pi,"type number out of range");
    if (**field!='=') {
        if (!ci->types[id].code) coff_error(pi,"undefined type");
        return ci->types[id];
    }
    if (ci->types[id].tag) coff_error(pi,"tag type already defined");
    char *s=*field+1;
    CoffType t={0};
    if (*s=='r') {
        s++;
        stab_type_id(pi,&s,';');
        long lo=stab_number(pi,&s,';'),hi=stab_number(pi,&s,';');
        if (!lo && !hi) t.code=1;
        else if ((lo==4 || lo==8) && hi==0) {
            t.code=lo==4?6:7;
            t.bytes=lo;
        } else {
            if (lo>hi || (lo<0 && hi>INT32_MAX)) coff_error(pi,"invalid type range");
            if (lo<0) {
                t.bytes=lo>=-128 && hi<=127?1:lo>=-32768 && hi<=32767?2:4;
                t.code=t.bytes==1?2:t.bytes==2?4:5;
            } else {
                t.bytes=hi<=255?1:hi<=65535?2:4;
                t.code=t.bytes==1?12:t.bytes==2?14:15;
            }
        }
    } else if (*s=='*') {
        s++;
        t=stab_reference(pi,&s,depth+1);
        t.code=derived_type(pi,t,1);
        t.bytes=2;
    } else if (s[0]=='a' && s[1]=='r') {
        s+=2;
        stab_type_id(pi,&s,';');
        long lo=stab_number(pi,&s,';'), hi=stab_number(pi,&s,';');
        t=stab_reference(pi,&s,depth+1);
        if (lo>hi || hi-lo>=65535 || !t.bytes || t.bytes*(hi-lo+1)>65535 || t.dim[3])
            coff_error(pi,"array size out of range");
        for (unsigned i=3;i;i--) t.dim[i]=t.dim[i-1];
        t.dim[0]=hi-lo+1;
        t.bytes*=t.dim[0];
        t.code=derived_type(pi,t,3);
    } else if (isdigit(*s)) {
        t=stab_reference(pi,&s,depth+1);
    } else coff_error(pi,"unsupported type definition");
    *field=s;
    ci->types[id]=t;
    return t;
}
// LCC tags from AVRA's stab_add_tag_type. The STABS aggregate size is in
// bytes, but a member's offset and width are in bits. Ordinary COFF
// members use byte offsets. C_FIELD retains sub-byte locations and widths.
static void stab_tag(struct prog_info *pi,char *name,char *s) {
    unsigned id=stab_type_id(pi,&s,'=');
    if (ci->types[id].code) coff_error(pi,"tag type already defined");
    unsigned storage, member;
    CoffType t={0};
    if (*s=='s') {
        t.code=T_STRUCT; storage=C_STRTAG; member=C_MOS;
    } else if (*s=='u') {
        t.code=T_UNION; storage=C_UNTAG; member=C_MOU;
    } else if (*s=='e') {
        t.code=T_ENUM; storage=C_ENTAG; member=C_MOE;
    } else coff_error(pi,"unsupported tag kind");
    s++;
    // The original AVR Studio backend uses FundamentalTypes[T_INT].Size
    // (one byte) for both an enum's size and its member type field.
    long size=t.code==T_ENUM?1:stab_integer(pi,&s);
    if (size<1 || size>65535) coff_error(pi,"tag size out of range");
    t.bytes=size;
    unsigned off=coff_symbol(&ci->globals,*name?name:".anon",0,N_DEBUG,t.code,storage,1);
    t.tag=off/SYMESZ+1;
    ci->types[id]=t; // permit pointers back to the tag being defined
    coff_aux(&ci->globals,off,t.tag,t.bytes,t);
    unsigned end=0;
    if (*s==';') coff_error(pi,"empty tag");
    while (*s!=';') {
        char *field=s;
        while (*s && *s!=':' && *s!=',' && *s!=';') s++;
        if (s==field || *s!=':') coff_error(pi,"invalid member name");
        *s++=0;
        unsigned value, cls=member, bytes=t.bytes;
        CoffType item={0};
        if (t.code==T_ENUM) {
            value=stab_number(pi,&s,',');
            item.code=t.bytes;
        } else {
            item=stab_reference(pi,&s,0);
            if (*s!=',') coff_error(pi,"missing member offset");
            s++;
            long bit=stab_number(pi,&s,','), width=stab_number(pi,&s,';');
            if (bit<end || width<=0 || bit+width>size*8 || width>8*item.bytes ||
                (t.code==T_UNION && bit!=0))
                coff_error(pi,"invalid member bounds");
            if (t.code==T_STRUCT) end=bit+width;
            if (item.tag==t.tag) {
                unsigned d=item.code>>4;
                while (d && (d&3)!=1) d>>=2;
                if (!d) coff_error(pi,"recursive member needs a pointer");
            }
            if (bit%8 || width!=8*item.bytes) {
                if (!((item.code>=2 && item.code<=5) || item.code==T_ENUM ||
                      (item.code>=12 && item.code<=15)))
                    coff_error(pi,"invalid bit-field type");
                cls=C_FIELD;
                value=bit;
                bytes=width;
            } else {
                value=bit/8;
                if (item.tag || item.dim[0]) bytes=item.bytes;
            }
        }
        off=coff_symbol(&ci->globals,field,value,N_ABS,item.code,cls,1);
        coff_aux(&ci->globals,off,item.tag ?: t.tag,bytes,item);
    }
    if (s[1]) coff_error(pi,"trailing tag data");
    off=coff_symbol(&ci->globals,".eos",t.bytes,N_ABS,0,C_EOS,1);
    coff_aux(&ci->globals,off,t.tag,t.bytes,t);
}
static unsigned stab_address(struct prog_info *pi,char *name,int segment) {
    struct label *label=test_label(pi,name,NULL);
    if (!label || label->segment!=segment || label->value<0)
        coff_error(pi,"missing label or incorrect segment");
    if (segment!=SEGMENT_CODE) return label->value;
    if ((unsigned)label->value>ci->flash/2) coff_error(pi,"code label outside image");
    return 2u*label->value;
}
static void stab_end_function(struct prog_info *pi,unsigned address) {
    if (ci->function==UINT32_MAX || ci->nesting || address<ci->last_pc ||
        address<=ci->start || (ci->first_line && address<=ci->last_line_pc))
        coff_error(pi,"invalid function end or unclosed block");
    unsigned end=coff_symbol(&ci->symbols,".ef",address,1,0,C_FCN,1);
    put16(ci->symbols.data+end+SYMESZ+4,ci->last_line);
    byte *aux=ci->symbols.data+ci->function+SYMESZ;
    put32(aux+4,address-ci->start);
    put32(aux+12,ci->symbols.size/SYMESZ);
    put32(aux+2*SYMESZ+12,ci->symbols.size/SYMESZ);
    ci->last_pc=address;
    ci->function=UINT32_MAX;
}
static void stab_function(struct prog_info *pi,char *name,CoffType type,char *label) {
    unsigned address=stab_address(pi,label,SEGMENT_CODE);
    if (ci->function!=UINT32_MAX) stab_end_function(pi,address);
    if (address<ci->last_pc) coff_error(pi,"overlapping functions");
    ci->start=ci->last_pc=address;
    ci->first_line=ci->last_line=0;
    ci->function_label=duplicate(label);
    ci->function=coff_symbol(&ci->symbols,name,address,1,derived_type(pi,type,2),C_EXT,1);
    byte *aux=ci->symbols.data+ci->function+SYMESZ;
    if (type.tag) coff_reference(&ci->symbols,ci->function,type.tag);
    else put32(aux,ci->function/SYMESZ+2);
    put32(aux+8,COFF_RAW+ci->flash+ci->lines.size);
    coff_line(pi,ci->function/SYMESZ,0);
    coff_symbol(&ci->symbols,".bf",address,1,0,C_FCN,1);
}
static unsigned stab_location(struct prog_info *pi,char *operand) {
    if (ci->function==UINT32_MAX) coff_error(pi,"line outside function");
    char *fn=strchr(operand,'-');
    if (fn) {
        *fn++=0;
        if (nocase_strcmp(fn,ci->function_label)) coff_error(pi,"wrong function label");
    }
    return stab_address(pi,operand,SEGMENT_CODE);
}
static void stab_position(struct prog_info *pi,unsigned kind,unsigned number,char *operand) {
    unsigned address=stab_location(pi,operand);
    if (address<ci->last_pc) coff_error(pi,"code labels out of order");
    ci->last_pc=address;
    if (kind==N_SLINE) {
        if (!number || number<ci->first_line || address>=ci->flash)
            coff_error(pi,"invalid source line");
        if (!ci->first_line) {
            ci->first_line=number;
            put16(ci->symbols.data+ci->function+3*SYMESZ+4,number);
        }
        ci->last_line=number;
        ci->last_line_pc=address;
        for (unsigned i=0;i<ci->nesting;i++) {
            byte *p=ci->symbols.data+ci->blocks[i].offset+SYMESZ+4;
            if (!u16(p)) put16(p,number);
        }
        coff_line(pi,address,number-ci->first_line+1);
    } else if (kind==N_LBRAC) {
        if (ci->nesting>=64) coff_error(pi,"block nesting too deep");
        unsigned off=coff_symbol(&ci->symbols,".bb",address,1,0,C_BLOCK,1);
        ci->blocks[ci->nesting++]=(CoffBlock){number,off};
    } else if (kind==N_RBRAC) {
        if (!ci->nesting || ci->blocks[ci->nesting-1].level!=number)
            coff_error(pi,"unmatched block end");
        unsigned off=coff_symbol(&ci->symbols,".eb",address,1,0,C_BLOCK,1);
        put16(ci->symbols.data+off+SYMESZ+4,ci->last_line);
        unsigned begin=ci->blocks[--ci->nesting].offset;
        put32(ci->symbols.data+begin+SYMESZ+12,ci->symbols.size/SYMESZ);
        if (!number) stab_end_function(pi,address);
    } else coff_error(pi,"unsupported .stabn code");
}

static void stab_string(struct prog_info *pi,unsigned kind,char *name,char *operand) {
    if (kind==N_OPT || kind==N_SOL || kind==N_LCSYM) return;
    if (kind==N_SO) {
        unsigned n=length(name);
        if (n && (name[n-1]=='/' || name[n-1]=='\\')) return;
        if (ci->function!=UINT32_MAX)
            stab_end_function(pi,stab_address(pi,operand,SEGMENT_CODE));
        if (!n) return;
        if (ci->file_index!=UINT32_MAX)
            put32(ci->symbols.data+ci->file_index+8,ci->symbols.size/SYMESZ);
        ci->file_index=coff_symbol(&ci->symbols,".file",0,N_DEBUG,0,C_FILE,1);
        coff_name(ci->symbols.data+ci->file_index+SYMESZ,name,14);
        return;
    }
    if (kind==N_FUN && !*name) {
        stab_end_function(pi,stab_location(pi,operand));
        return;
    }
    char *desc=strchr(name,':');
    if (!desc) coff_error(pi,"missing symbol descriptor");
    *desc++=0;
    if (kind==N_LSYM && *desc=='T') {
        stab_tag(pi,name,desc+1);
        return;
    }
    if (kind==N_LSYM && *desc=='t') {
        desc++;
        stab_reference(pi,&desc,0);
        if (*desc) coff_error(pi,"trailing type data");
        return;
    }
    if (!*name || !*desc) coff_error(pi,"missing name or type");
    if (kind==N_FUN && (*desc=='F' || *desc=='f')) {
        stab_function(pi,name,stab_type(pi,desc+1),operand);
        return;
    }
    unsigned storage, value;
    int section=N_ABS;
    CoffTable *symbols=&ci->symbols;
    CoffType t;
    if (kind==N_GSYM && *desc=='G') {
        t=stab_type(pi,desc+1);
        char *label=malloc(length(name)+2);
        *label='_';
        strcpy(label+1,name);
        value=stab_address(pi,test_label(pi,label,NULL)?label:name,SEGMENT_DATA);
        section=2;
        symbols=&ci->globals;
        storage=C_STAT;
    } else if (kind==N_STSYM && (*desc=='S' || *desc=='V')) {
        t=stab_type(pi,desc+1);
        value=stab_address(pi,operand,SEGMENT_DATA);
        section=2;
        storage=C_STAT;
    } else if (kind==N_RSYM && (*desc=='r' || *desc=='R' || *desc=='P')) {
        t=stab_type(pi,desc+1);
        long reg=stab_number(pi,&operand,0);
        if ((t.bytes!=1 && t.bytes!=2 && t.bytes!=4) || reg<0 || reg+t.bytes>32)
            coff_error(pi,"invalid AVR register range");
        storage=C_REGPARM;
        value=UINT32_MAX;
        for (unsigned i=0;i<t.bytes;i++)
            value=(value & ~(255u<<(8*i))) | ((unsigned)(reg+i)<<(8*i));
    } else if (kind==N_LSYM || (kind==N_PSYM && *desc=='p')) {
        t=stab_type(pi,desc+(kind==N_PSYM));
        long offset=stab_number(pi,&operand,0)+(kind==N_LSYM);
        if (offset<INT32_MIN || offset>INT32_MAX) coff_error(pi,"frame offset out of range");
        value=offset;
        storage=kind==N_LSYM?C_AUTO:C_ARG;
    } else coff_error(pi,"unsupported .stabs descriptor");
    if (!t.bytes) coff_error(pi,"object has void type");
    if (section==2) {
        unsigned low=pi->device->ram_start, high=low+pi->device->ram_size;
        if (value<low || value>=high || t.bytes>high-value) coff_error(pi,"invalid RAM symbol");
        if (ci->bss>value) ci->bss=value;
    }
    int aux=t.dim[0] || t.tag;
    unsigned offset=coff_symbol(symbols,name,value,section,t.code,storage,aux);
    if (aux) coff_aux(symbols,offset,t.tag,t.bytes,t);
}

// Recognize the directive in the unmodified input. The regular parser
// treats a colon as an assembly label and semicolons as comments.
static int parse_stab(struct prog_info *pi,char *line,int string) {
    if (pi->pass==PASS_1 || !ci) return True;
    char *s=duplicate(line+6), *name=NULL;
    while (IS_HOR_SPACE(*s)) s++;
    if (string) {
        if (*s!='"') coff_error(pi,"missing opening quote");
        name=++s;
        s=strchr(name,'"');
        if (!s) coff_error(pi,"unterminated string");
        *s++=0;
        while (IS_HOR_SPACE(*s)) s++;
        if (*s!=',') coff_error(pi,"expected comma after string");
        s++;
    }
    long kind=stab_number(pi,&s,',');
    long other=stab_number(pi,&s,',');
    long number=stab_number(pi,&s,',');
    if (kind<0 || kind>255 || other<0 || other>255 || number<0 || number>65535)
        coff_error(pi,"STABS field out of range");
    while (IS_HOR_SPACE(*s)) s++;
    if (get_next_token(s,TERM_END)) coff_error(pi,"too many fields");
    if (!*s) coff_error(pi,"missing address or offset");
    // The original linktag example splits an N_LSYM over several .stabs
    // records using two trailing backslashes inside the quotes.
    if (string && kind==N_LSYM) {
        unsigned n=length(name);
        int more=n>=2 && name[n-2]=='\\' && name[n-1]=='\\';
        if (more || ci->split.size) {
            if (more) n-=2;
            if (!n || n>65535-ci->split.size) coff_error(pi,"invalid continuation length");
            memcpy(append_record(&ci->split,n+!more),name,n+!more);
            if (more) return True;
            name=(char *)ci->split.data;
            ci->split.size=0;
        }
    } else if (ci->split.size) coff_error(pi,"interrupted continuation");
    if (string) stab_string(pi,kind,name,s);
    else stab_position(pi,kind,number,s);
    return True;
}

static unsigned coff_timestamp(time_t t) {
    static const byte days[]={31,28,31,30,31,30,31,31,30,31,30,31};
    if (t.year<1970 || t.year>2106 || t.month<1 || t.month>12) return 0;
    unsigned n=0;
    for (unsigned y=1970;y<=t.year;y++) {
        unsigned leap=y%4==0 && (y%100!=0 || y%400==0);
        if (y<t.year) n+=365+leap;
        else for (unsigned m=1;m<t.month;m++) n+=days[m-1]+(m==2 && leap);
    }
    long seconds=(n+t.day-1)*86400L+t.hour*3600+t.minute*60+t.second;
    return seconds<=UINT32_MAX ? seconds : 0;
}
static void write_coff_file(struct prog_info *pi) {
    if (!ci) return;
    if (ci->split.size) coff_error(pi,"unfinished continuation");
    if (ci->function!=UINT32_MAX) stab_end_function(pi,ci->flash);
    for (CoffTagRef *r=ci->references;r;r=r->next)
        put32(r->table->data+r->offset,ci->symbols.size/SYMESZ+r->tag-1);
    if (ci->file_index!=UINT32_MAX)
        put32(ci->symbols.data+ci->file_index+8,ci->symbols.size/SYMESZ);
    unsigned lines=COFF_RAW+ci->flash, syms=lines+ci->lines.size;
    unsigned count=ci->lines.size/LINESZ;
    if (ci->bss==UINT32_MAX) ci->bss=0x60; // original AVRA default
    CoffTable special={0};
    coff_symbol(&special,".text",0,1,0,C_STAT,1);
    put32(special.data+SYMESZ,ci->flash);
    put16(special.data+SYMESZ+6,count);
    coff_symbol(&special,".bss",ci->bss,2,0,C_STAT,1);
    unsigned n=(ci->symbols.size+ci->globals.size+special.size)/SYMESZ;
    put32(ci->strings.data,ci->strings.size);

    byte *h=(byte *)ci->out->data, *text=h+20, *bss=text+40;
    put16(h,AVR_MAGIC);
    put16(h+2,2);
    put32(h+4,coff_timestamp(pi->time));
    put32(h+8,syms);
    put32(h+12,n);
    put16(h+18,0xff);
    memcpy(text,".text",5);
    put32(text+16,ci->flash);
    put32(text+20,COFF_RAW);
    put32(text+28,lines);
    put16(text+34,count);
    put32(text+36,0x20);
    memcpy(bss,".bss",4);
    put32(bss+8,ci->bss);
    put32(bss+12,ci->bss);
    put32(bss+36,0x40); // STYP_DATA with no file payload in AVR Studio
    CoffTable *tables[]={&ci->lines,&ci->symbols,&ci->globals,&special,&ci->strings};
    for (unsigned i=0;i<5;i++)
        for (unsigned j=0;j<tables[i]->size;j++) fputc(tables[i]->data[j],ci->out);
    fclose(ci->out);
}
