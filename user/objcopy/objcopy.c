// SPDX-License-Identifier: GPL-3.0-or-later
// Native C port of the objcopy/strip operations used by KolibriOS builds.
// Reference: contrib/toolchain/binutils/binutils/objcopy.c. Work directly on
// class-specific ELF records with a bounded snapshot and atomic publication.
#include "coff-tools.h"

typedef uint64_t U64;
typedef uint32_t U32;
typedef uint16_t U16;
// Bound the normalized section and symbol workspaces independently of ELF class.
enum { LIMIT=64*1024*1024, MAXSEC=LIMIT/64, COFF_MAXSEC=0xfeff, MAXOPT=128, MAP_BYTES=64*1024 };
enum { PROGBITS=1, SYMTAB=2, STRTAB=3, RELA=4, NOTE=7, NOBITS=8, REL=9,
       HASH=5, DYNAMIC=6, DYNSYM=11, RELR=19, GNU_HASH=0x6ffffff6,
       VERDEF=0x6ffffffd, VERNEED=0x6ffffffe, VERSYM=0x6fffffff,
       INIT_ARRAY=14, FINI_ARRAY=15, PREINIT_ARRAY=16, GROUP=17, SYMTAB_SHNDX=18,
       LLVM_ADDRSIG=0x6fff4c03, X86_64_UNWIND=0x70000001,
       WRITE=1, ALLOC=2, EXEC=4, MERGE=16, INFO_LINK=64, SHF_GROUP=0x200, SHF_COMPRESSED=0x800,
       GRP_COMDAT=1, LORESERVE=0xff00, ABS=0xfff1, COMMON=0xfff2, XINDEX=0xffff };
enum { AUTO, RAW, ELF, COFF, IHEX, SREC, PE32, ELF32, COFF32 };
static int elf32,binary_arch,linked_image;
static unsigned mapped_end;
static int elf_format(int format) { return format==ELF || format==ELF32; }
static int coff_format(int format) { return format==COFF || format==COFF32; }
static int relocation(U32 type) { return type==RELA || type==REL; }
enum { STB_LOCAL=0, STB_GLOBAL=1, STB_WEAK=2, STT_SECTION=3, STT_FILE=4 };
typedef struct {
    byte ident[16];
    U16 type, machine;
    U32 version;
    U64 entry, programs, sections;
    U32 flags;
    U16 header_size, program_size, program_count, section_size, count, names;
} Header;
typedef struct {
    U32 name, type;
    U64 flags, address, offset, size;
    U32 link, info;
    U64 alignment, entsize;
} Section;
// Objects within a System V archive start on a two-byte boundary.
typedef struct __attribute__((packed)) {
    U32 name; byte info, other; U16 index; U64 value, size;
} Symbol;
typedef struct __attribute__((packed)) { U64 offset, info, addend; } Reloc;
_Static_assert(sizeof(Header)==64 && sizeof(Section)==64 && sizeof(Symbol)==24 && sizeof(Reloc)==24,"ELF64 layout");

// binutils/include/elf/external.h. Widen records only while processing
// them. Keep original section contents for dumps and REL implicit addends.
typedef struct __attribute__((packed)) {
    byte ident[16];
    U16 type,machine;
    U32 version,entry,programs,sections,flags;
    U16 header_size,program_size,program_count,section_size,count,names;
} Header32;
typedef struct __attribute__((packed)) {
    U32 name,type,flags,address,offset,size,link,info,alignment,entsize;
} Section32;
typedef struct __attribute__((packed)) {
    U32 name,value,size; byte info,other; U16 index;
} Symbol32;
_Static_assert(sizeof(Header32)==52 && sizeof(Section32)==40 && sizeof(Symbol32)==16,"ELF32 layout");

static unsigned symbol_size(void) { return elf32?sizeof(Symbol32):sizeof(Symbol); }
static unsigned elf_word(void) { return elf32?4:8; }
static Symbol read_symbol(const byte *table,unsigned index,int small) {
    if(!small) return ((const Symbol *)table)[index];
    const Symbol32 *s=(const Symbol32 *)table+index;
    return (Symbol){s->name,s->info,s->other,s->index,s->value,s->size};
}

extern long object_call(long,long,long,long,long);
#define os(n,a,b,c,d) object_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
static byte *source_bytes,*result_bytes,*section_bytes;
static unsigned input_size,used;

void *memcpy(void *dst,const void *src,unsigned long n) {
    for(unsigned long i=0;i<n;i++) ((byte *)dst)[i]=((const byte *)src)[i];
    return dst;
}
void *memset(void *dst,int c,unsigned long n) {
    for(unsigned long i=0;i<n;i++) ((byte *)dst)[i]=c;
    return dst;
}
static int fits(U64 pos,U64 n) { return pos<=input_size && n<=input_size-pos; }
static int power2(U64 x) { return x && !(x&(x-1)); }
static int starts(const char *word,const char *part) {
    while(*part && *word==*part) { part++; word++; }
    return !*part;
}
static int ends(const char *word,const char *part) {
    unsigned n=length(word),m=length(part);
    return n>=m && same(word+n-m,part);
}
static char *split(char *s,char sep) {
    while(*s && *s!=sep) s++;
    if(!*s) return 0;
    *s++=0;
    return s;
}
// READ checks the full destination range before returning short at EOF.
// Size the syscall to the actual file, so a tiny input cannot fault in
// a 64 MiB reservation. load_bounded also catches concurrent growth.
static long snapshot(const char *path,byte *data,unsigned limit) {
    U64 info[5];
    if(os(11,34,path,info,sizeof info) || (info[0]&16) || info[4]>limit) return -1;
    long size=info[4];
    return load_bounded(path,data,size)==size?size:-1;
}

// PROCESS_BLOCK_RESERVE leaves untouched pages unbacked. The process
// releases all regions together at exit, including on parse failures.
static byte *workspace(unsigned bytes) {
    long base=os(10,92,bytes,0,0);
    return base>0?(byte *)base:0;
}

static int publish(const char *path,const byte *data,unsigned size) {
    if(os(11,6,path,0,0)) return 0;
    for(unsigned i=0;i<size;) {
        unsigned n=size-i;
        if(n>16384) n=16384;
        if(os(11,7,data+i,n,0)) goto fail;
        i+=n;
    }
    if(!os(11,8,0,0,0)) return 1;
fail:
    os(11,9,0,0,0);
    return 0;
}

enum { ONLY, REMOVE, RENAME, FLAGS, DROP, KEEP, REDEFINE,
       LOCALIZE, GLOBALIZE, KEEP_GLOBAL, WEAKEN, DROP_UNUSED, ADD, UPDATE, DUMP };
typedef struct {
    int action;
    char *name,*to;
    int flags;
    U32 coff_flags;
    const byte *dump;
    unsigned size;
    byte matched,occupied,debuglink;
} Rule;
static Rule rules[MAXOPT];
static int rule_count,input_format,output_format,only,all,debug,unused,locals,temporary,verbose,keep;
static char *files[2048],*output_path;
enum { NORMAL_DWARF, STRIP_DWO, EXTRACT_DWO };
static int file_count,editing,dumps,deterministic,debug_only,dwo,extract_symbol;
static int short_coff_sections,coff_names_set;
enum { KEEP_DEBUG, DEBUG_UNPACK, DEBUG_GABI, DEBUG_GNU };
static int preserve_dates,debug_mode;
static int binding_rules,keep_global,weaken_all,localize_hidden,keep_files,wildcard;
static char map_text[MAP_BYTES+MAXOPT],*map_files[MAXOPT];
static unsigned map_count,map_size,prefix_len;
static const char *symbol_prefix,*section_prefix,*alloc_prefix,*option_error;
static char *name_buffer;
static int renaming,name_conflict;
static unsigned reverse_group,stride,lane,lane_width;
static int padding;
static int hex_input,hex_output,gap_set,start_set;
static unsigned srec_chunk,srec_type;
static int srec_force,srec_length_set;
static const char *hex_filename;
static U64 start_address;
static byte gap_byte;
static U64 pad_to;
static int transform(void) { return reverse_group || stride; }
static const char *transform_error;

static int decimal_option(const char *s,unsigned *n) {
    if(*s=='+') s++;
    if(!*s) return 0;
    unsigned value=0;
    while(*s) {
        unsigned digit=*s++-'0';
        if(digit>9 || value>(0x7fffffffu-digit)/10) return 0;
        value=value*10+digit;
    }
    *n=value;
    return 1;
}

// Like BFD's addsym_node, use the original name for the insertion point
// and the final section name for the definition. Re-resolve both in each
// archive member. The new name does not participate in prefix or rename.
typedef struct {
    const char *name,*section,*before;
    U64 value;
    unsigned info,index,anchor,output,negative;
} Addition;
static Addition additions[MAXOPT];
static unsigned add_count;
static const char *add_error;

static int symbol_value(const char *s,U64 *value) {
    int neg=*s=='-';
    if(neg || *s=='+') s++;
    unsigned base=*s=='0'?8:10;
    if(base==8 && (s[1]=='x' || s[1]=='X')) { base=16; s+=2; }
    if(!*s) return 0;
    U64 n=0;
    for(;*s;s++) {
        unsigned digit=*s>='0' && *s<='9'?*s-'0':
            *s>='a' && *s<='f'?*s-'a'+10:*s>='A' && *s<='F'?*s-'A'+10:16;
        if(digit>=base || n>(~(U64)0-digit)/base) return 0;
        n=n*base+digit;
    }
    if(neg && n>(1ull<<63)) return 0;
    *value=neg?0-n:n;
    return 1;
}

// PE optional-header fields. Omitted values retain their input values,
// including a commit or minor version set by an earlier option.
typedef struct { U64 value; int set; } PEField;
static PEField subsystem,major_version,minor_version,pe_memory[4];
static int pe_edits(void) { return subsystem.set || pe_memory[0].set || pe_memory[2].set; }

static int pe_field(char *s,PEField *field,U64 max) {
    if(*s=='-' || !symbol_value(s,&field->value) || field->value>max) return 0;
    field->set=1;
    return 1;
}

static int pe_subsystem(char *s) {
    char *version=split(s,':');
    if(version) {
        char *minor=split(version,'.');
        if(!pe_field(version,&major_version,65535) ||
           (minor && !pe_field(minor,&minor_version,65535))) return 0;
    }
    // Match the numeric and symbolic subsystem set in set_pe_subsystem.
    U64 n;
    if(same(s,"native")) n=1;
    else if(same(s,"windows")) n=2;
    else if(same(s,"console")) n=3;
    else if(same(s,"posix")) n=7;
    else if(same(s,"wince")) n=9;
    else if(same(s,"efi-app")) n=10;
    else if(same(s,"efi-bsd")) n=11;
    else if(same(s,"efi-rtd")) n=12;
    else if(same(s,"sal-rtd")) n=13;
    else if(same(s,"xbox")) n=14;
    else if(!symbol_value(s,&n) || !(n==1 || n==2 || n==3 || n==7 || (n>=9 && n<=14)))
        return 0;
    subsystem=(PEField){n,1};
    return 1;
}

// BFD looks up a rule by the original input name. The output format
// determines whether a section has a virtual or a load address.
enum { VMA=1, LMA=2, BOTH=3 };
typedef struct {
    char *name;
    U64 amount;
    byte op,kind,seen;
} AddressRule;
static AddressRule addresses[MAXOPT];
static int address_count,quiet_address;
static const char *address_error;
typedef struct { U64 amount; byte op; } Adjustment;
static Adjustment start_adjust,section_adjust;
static int section_edits(void) { return address_count || section_adjust.op; }
static int entry_edits(void) { return start_set || start_adjust.op; }

// A separate sign keeps both the full 64-bit magnitude and an explicit
// zero adjustment. Reject wraparound, including an underflow at address 0.
static int adjust(U64 *value,Adjustment delta) {
    if(delta.op=='-') {
        if(*value<delta.amount) return 0;
        *value-=delta.amount;
    } else {
        if(*value>~(U64)0-delta.amount) return 0;
        *value+=delta.amount;
    }
    return 1;
}
static int place_entry(U64 *entry) {
    if(start_set) *entry=start_address;
    return adjust(entry,start_adjust);
}

static int address_rule(char *s,int kind) {
    char *op=0;
    for(char *p=s;*p;p++) {
        if(*p=='=') { op=p; break; }
        if(*p=='+' || *p=='-') op=p;
    }
    U64 amount;
    if(!op || op==s || op[1]=='+' || op[1]=='-' ||
       (*op!='=' && (op[-1]=='+' || op[-1]=='-')) ||
       !symbol_value(op+1,&amount)) return 0;
    char sign=*op;
    *op=0;
    for(int i=0;i<address_count;i++) {
        AddressRule *r=addresses+i;
        if(!same(s,r->name) || !(kind&r->kind)) continue;
        if((sign=='=')!=(r->op=='=')) {
            option_error="cannot both set and adjust a section address";
            return 0;
        }
        if(kind==r->kind) {
            // A repeated pattern must outrank intervening wildcards.
            // Remove its old slot and append the replacement below.
            address_count--;
            for(int j=i;j<address_count;j++) addresses[j]=addresses[j+1];
            break;
        }
    }
    if(address_count==MAXOPT) return 0;
    addresses[address_count++]=(AddressRule){s,amount,sign,kind,0};
    return 1;
}

static int add_symbol(char *name) {
    char *section=split(name,'=');
    if(!section || !*name || !*section || add_count==MAXOPT) return 0;
    for(unsigned i=0;i<add_count;i++) if(same(name,additions[i].name)) {
        option_error="duplicate added symbol";
        return 0;
    }
    char *flag=split(section,','),*number=split(section,':');
    Addition a={.name=name};
    if(number) {
        if(!*section) return 0;
        a.section=section;
    } else number=section;
    if(!symbol_value(number,&a.value)) return 0;
    a.negative=*number=='-';
    // BFD defaults to global only in the complete absence of flags.
    int binding=flag?-1:STB_GLOBAL,type=0;
    while(flag) {
        char *next=split(flag,',');
        int b=-1,t=0;
        if(same(flag,"local")) b=STB_LOCAL;
        else if(same(flag,"global") || same(flag,"export")) b=STB_GLOBAL;
        else if(same(flag,"weak")) b=STB_WEAK;
        else if(same(flag,"function")) t=2;
        else if(same(flag,"object")) t=1;
        else if(starts(flag,"before=") && flag[7] && !a.before) a.before=flag+7;
        else return 0;
        if(b>=0) {
            if(binding>=0 && binding!=b) return 0;
            binding=b;
        }
        if(t) {
            if(type && type!=t) return 0;
            type=t;
        }
        flag=next;
    }
    a.info=((binding<0?STB_LOCAL:binding)<<4)|type;
    additions[add_count++]=a;
    return 1;
}

// BFD coffcode.h maps the same option list differently for PE objects.
// In particular, read-only initialized data still has CNT_INITIALIZED_DATA.
enum { SCN_CODE=0x20, SCN_DATA=0x40, SCN_BSS=0x80, SCN_REMOVE=0x800, SCN_COMDAT=0x1000,
       SCN_DISCARD=0x02000000, SCN_SHARE=0x10000000, SCN_EXEC=0x20000000,
       SCN_READ=0x40000000, SCN_WRITE=0x80000000u,
       SCN_COFF_ONLY=SCN_REMOVE|SCN_DISCARD|SCN_SHARE };
static int flag_list(Rule *r,char *s) {
    int flags=0,load=0;
    U32 coff=SCN_READ|SCN_WRITE;
    do {
        char *next=split(s,',');
        if(same(s,"alloc")) flags|=ALLOC;
        else if(same(s,"load")) load=1;
        else if(same(s,"code")) { flags|=EXEC; coff|=SCN_CODE|SCN_EXEC; }
        else if(same(s,"data")) { flags|=WRITE; coff|=SCN_DATA; }
        else if(same(s,"readonly")) coff&=~SCN_WRITE;
        else if(same(s,"debug")) coff|=SCN_DATA|SCN_DISCARD;
        else if(same(s,"share")) coff|=SCN_SHARE;
        else if(same(s,"noload")) coff|=SCN_REMOVE;
        else if(!same(s,"contents")) return 0;
        s=next;
    } while(s);
    if((flags&ALLOC) && !load) coff|=SCN_BSS;
    r->coff_flags=coff;
    r->flags=coff&SCN_WRITE?flags:flags&~WRITE;
    return 1;
}
// Like redefine_list_append, check the entire set, including pairs loaded
// from other files. Lookups use the original spelling exactly once.
static int rename_pair(char *from,char *to) {
    if(!from || !*from || !to || !*to) return 0;
    if(rule_count==MAXOPT) { option_error="too many symbol rules"; return 0; }
    for(int i=0;i<rule_count;i++) {
        Rule *r=rules+i;
        if(r->action!=REDEFINE) continue;
        if(same(from,r->name)) {
            option_error="multiple redefinitions of one symbol";
            return 0;
        }
        if(same(to,r->to)) {
            option_error="duplicate symbol rename target";
            return 0;
        }
    }
    rules[rule_count++]=(Rule){.action=REDEFINE,.name=from,.to=to};
    renaming=1;
    return 1;
}
static char *map_field(char **line) {
    char *p=*line;
    while(*p && (byte)*p<=32) p++;
    char *start=p;
    while((byte)*p>32) p++;
    if(*p) *p++=0;
    *line=p;
    return start;
}
static int symbol_action(int action) {
    return action==KEEP || action==DROP || (action>=LOCALIZE && action<=DROP_UNUSED);
}
static int rule(int action,char *s) {
    if(!s || !*s) return 0;
    if(action==ONLY || action==REMOVE) {
        for(int i=0;i<rule_count;i++)
            if(rules[i].action==(action==ONLY?REMOVE:ONLY) && same(s,rules[i].name)) {
                option_error="section both copied and removed";
                return 0;
            }
    }
    if(symbol_action(action))
        for(int i=0;i<rule_count;i++)
            if(rules[i].action==action && same(s,rules[i].name)) return 1;
    if(rule_count==MAXOPT) return 0;
    if(action==REDEFINE) return rename_pair(s,split(s,'='));
    Rule *r=rules+rule_count++;
    r->name=s;
    r->action=action;
    r->flags=-1;
    if(action==RENAME || action==FLAGS || action>=ADD) {
        char *v=split(s,'=');
        if(!*s || !v || !*v) return 0;
        r->to=v;
        char *bits=action==FLAGS?v:action==RENAME?split(v,','):0;
        if(!*v || (bits && !flag_list(r,bits))) return 0;
    }
    if(action==DUMP) dumps++;
    if(action==ADD || action==UPDATE) {
        editing=1;
        for(int i=0;i<rule_count-1;i++)
            if((rules[i].action==ADD || rules[i].action==UPDATE) && same(s,rules[i].name)) return 0;
    }
    if(action==ONLY) only=1;
    if(action==KEEP) keep=1;
    if(action==KEEP_GLOBAL) keep_global=1;
    if(action>=LOCALIZE && action<=DROP_UNUSED) binding_rules=1;
    return 1;
}
static int symbol_file(int action,char *path) {
    if(map_count==MAXOPT) return 0;
    char *p=map_text+map_size+map_count;
    long n=load_bounded(path,(byte *)p,MAP_BYTES-map_size);
    if(n<0 || (!n && action!=REDEFINE)) {
        option_error=action==REDEFINE?"cannot read rename file or map too large":
                                      "empty, oversized or unreadable symbol list";
        return 0;
    }
    map_files[map_count++]=path;
    map_size+=n;
    char *end=p+n;
    *end=0;
    option_error=action==REDEFINE?"expected two names per rename line":"invalid symbol list";
    for(char *q=p;q<end;q++) if(!*q) return 0;
    if(n>=3 && starts(p,"\xef\xbb\xbf")) p+=3;
    for(unsigned row=1;p<end;row++) {
        char *line=p;
        while(p<end && *p!='\r' && *p!='\n') p++;
        if(p<end) {
            char eol=*p;
            *p++=0;
            if(p<end && *p==(eol=='\r'?'\n':'\r')) p++;
        }
        split(line,'#');
        char *from=map_field(&line);
        if(!*from) continue;
        char *to=map_field(&line);
        if(action==REDEFINE) {
            if(*map_field(&line) || !rename_pair(from,to)) return 0;
        } else {
            if(*to) {
                char digits[12],*num=digits+sizeof digits;
                unsigned pos=row;
                *--num=0;
                do { *--num='0'+pos%10; } while((pos/=10));
                print("objcopy: "); print(path); print(":"); print(num);
                print(": ignoring extra text in symbol list\r\n");
            }
            if(!rule(action,from)) { option_error="too many symbol rules"; return 0; }
        }
    }
    option_error=0;
    return 1;
}

// libiberty-style fnmatch(pattern, name, 0). Match one byte or bracket
// expression at a time. A star retries from its next input position, so a
// long pattern never consumes recursive stack frames.
static int pattern_byte(const char **pattern,byte c) {
    const char *p=*pattern;
    if(!*p) return 0;
    if(*p!='[') {
        if(*p!='?') {
            if(*p=='\\') p++;
            if((byte)*p!=c) return 0;
        }
        *pattern=p+1;
        return 1;
    }
    p++;
    int invert=*p=='!' || *p=='^',hit=0;
    if(invert) p++;
    do {
        if(*p=='\\') p++;
        if(!*p) return 0;
        byte lo=*p++,hi=lo;
        if(*p=='-' && p[1]!=']') {
            p++;
            if(*p=='\\') p++;
            if(!*p) return 0;
            hi=*p++;
        }
        if(c>=lo && c<=hi) hit=1;
    } while(*p!=']');
    *pattern=p+1;
    return hit!=invert;
}
static int pattern_match(const char *p,const char *s) {
    const char *star=0,*retry=0;
    while(*s) {
        if(*p=='*') {
            do { p++; } while(*p=='*');
            if(!*p) return 1;
            star=p;
            retry=s;
        } else if(pattern_byte(&p,(byte)*s)) s++;
        else if(star) { p=star; s=++retry; }
        else return 0;
    }
    while(*p=='*') p++;
    return !*p;
}

static int place_section(const char *name,Section *s) {
    // In BFD a section-specific rule supersedes the global adjustment,
    // including when the section rule is itself relative.
    Adjustment delta=section_adjust;
    for(int i=address_count-1;i>=0;i--) {
        AddressRule *r=addresses+i;
        if(!pattern_match(r->name,name)) continue;
        r->seen=1;
        if(r->op=='=') s->address=r->amount;
        delta=(Adjustment){r->amount,r->op};
        break;
    }
    if(delta.op && ((delta.op!='=' && !adjust(&s->address,delta)) ||
                    s->size>~(U64)0-s->address)) {
        address_error="section address out of range";
        return 0;
    }
    return 1;
}
static Rule *find_rule(int action,const char *s) {
    int section=action==ONLY || action==REMOVE || action==FLAGS;
    int symbol=wildcard && symbol_action(action);
    Rule *hit=0;
    for(int i=rule_count-1;i>=0;i--) {
        Rule *r=rules+i;
        if(r->action!=action) continue;
        const char *p=r->name;
        if(symbol) {
            // A negation vetoes every inclusion in this option's own list.
            if(*p=='!') {
                if(pattern_match(p+1,s)) return 0;
            } else if(!hit && pattern_match(p,s)) hit=r;
        } else if(section?pattern_match(p,s):same(p,s)) return r;
    }
    return hit;
}
static int format_code(const char *s) {
    if(same(s,"binary")) return RAW;
    if(same(s,"ihex")) return IHEX;
    if(same(s,"srec")) return SREC;
    if(same(s,"elf64-x86-64")) return ELF;
    if(same(s,"elf32-i386")) return ELF32;
    if(same(s,"pe-x86-64") || same(s,"pei-x86-64")) return COFF;
    if(same(s,"pe-i386")) return COFF32;
    if(same(s,"pei-i386")) return PE32;
    return -1;
}
static int options(int count,int strip) {
    enum { OPT_GLOBALIZE=256, OPT_DROP_UNUSED, OPT_PREFIX, OPT_SECTIONS,
           OPT_ALLOC_SECTIONS, OPT_DEBUGLINK, OPT_ADD_SYMBOL, OPT_REVERSE, OPT_WIDTH,
           OPT_GAP, OPT_PAD, OPT_ADDRESS, OPT_VMA, OPT_LMA, OPT_START, OPT_SREC_LEN, OPT_DUMP,
           OPT_CHANGE_START, OPT_CHANGE_ALL, OPT_LONG_NAMES,
           OPT_SUBSYSTEM, OPT_STACK, OPT_HEAP, OPT_LIST };
    int end=0,have_lane=0,have_width=0;
    lane_width=1;
    srec_chunk=16;
    for(int i=0;i<count;i++) {
        char *p=paths[i],*value=0;
        if(end || *p!='-') { files[file_count++]=p; continue; }
        if(same(p,"--")) { end=1; continue; }
        if(same(p,"--help") || same(p,"-h")) return 2;
        if(same(p,"--version") || same(p,"-V")) return 3;
        if(same(p,"--info")) return 4;
        if(same(p,"--wildcard")) { wildcard=1; continue; }
        if(same(p,"--verbose")) { verbose=1; continue; }
        if(same(p,"--preserve-dates")) { preserve_dates=1; continue; }
        if(!strip && same(p,"--decompress-debug-sections")) { debug_mode=DEBUG_UNPACK; continue; }
        if(!strip && starts(p,"--compress-debug-sections")) {
            char *type=split(p,'=');
            if(!same(p,"--compress-debug-sections")) return 0;
            if(type) for(char *q=type;*q;q++) if(*q>='A' && *q<='Z') *q+='a'-'A';
            if(!type || same(type,"zlib") || same(type,"zlib-gabi")) debug_mode=DEBUG_GABI;
            else if(same(type,"zlib-gnu")) debug_mode=DEBUG_GNU;
            else if(same(type,"none")) debug_mode=DEBUG_UNPACK;
            else return 0;
            continue;
        }
        if(!strip && same(p,"--srec-forceS3")) { srec_force=1; continue; }
        if(!strip && (same(p,"--change-warnings") || same(p,"--adjust-warnings"))) {
            quiet_address=0; continue;
        }
        if(!strip && (same(p,"--no-change-warnings") || same(p,"--no-adjust-warnings"))) {
            quiet_address=1; continue;
        }
        if(same(p,"--enable-deterministic-archives")) { deterministic=1; continue; }
        if(same(p,"--disable-deterministic-archives")) { deterministic=0; continue; }
        if(!strip && same(p,"--extract-symbol")) { extract_symbol=1; continue; }
        if(same(p,"--strip-dwo") || (!strip && same(p,"--extract-dwo"))) {
            dwo=same(p,"--strip-dwo")?STRIP_DWO:EXTRACT_DWO;
            debug_only=all=debug=unused=0;
            continue;
        }
        if(same(p,"--only-keep-debug")) { dwo=NORMAL_DWARF; debug_only=1; all=debug=unused=0; continue; }
        if(same(p,"--strip-all")) { all=1; dwo=debug_only=0; continue; }
        if(same(p,"--strip-debug")) { debug=1; dwo=debug_only=0; continue; }
        if(same(p,"--strip-unneeded")) { unused=1; dwo=debug_only=0; continue; }
        if(same(p,"--keep-file-symbols")) { keep_files=keep=1; continue; }
        if(!strip && same(p,"--weaken")) { weaken_all=binding_rules=1; continue; }
        if(!strip && same(p,"--localize-hidden")) { localize_hidden=binding_rules=1; continue; }
        if(same(p,"--discard-all")) { locals=1; continue; }
        if(same(p,"--discard-locals")) { temporary=1; continue; }
        int op=0;
        if(p[1]=='-') {
            value=split(p,'=');
            if(same(p,"--remove-section")) op='R';
            else if(same(p,"--strip-symbol")) op='N';
            else if(same(p,"--keep-symbol")) op='K';
            else if(same(p,"--only-section")) op='j';
            else if(same(p,"--target") || same(p,"--format")) op='F';
            else if(same(p,"--input-target") || same(p,"--input-format")) op='I';
            else if(same(p,"--output-target") || same(p,"--output-format")) op='O';
            else if(strip && same(p,"--output-file")) op='o';
            else if(!strip && same(p,"--long-section-names")) op=OPT_LONG_NAMES;
            else if(!strip && same(p,"--subsystem")) op=OPT_SUBSYSTEM;
            else if(!strip && same(p,"--stack")) op=OPT_STACK;
            else if(!strip && same(p,"--heap")) op=OPT_HEAP;
            else if(same(p,"--binary-architecture")) op='B';
            else if(!strip && same(p,"--gap-fill")) op=OPT_GAP;
            else if(!strip && same(p,"--pad-to")) op=OPT_PAD;
            else if(!strip && same(p,"--set-start")) op=OPT_START;
            else if(!strip && (same(p,"--change-start") || same(p,"--adjust-start"))) op=OPT_CHANGE_START;
            else if(!strip && (same(p,"--change-addresses") || same(p,"--adjust-vma"))) op=OPT_CHANGE_ALL;
            else if(!strip && same(p,"--srec-len")) op=OPT_SREC_LEN;
            else if(!strip && (same(p,"--change-section-address") ||
                               same(p,"--adjust-section-vma"))) op=OPT_ADDRESS;
            else if(!strip && same(p,"--change-section-vma")) op=OPT_VMA;
            else if(!strip && same(p,"--change-section-lma")) op=OPT_LMA;
            else if(!strip && same(p,"--reverse-bytes")) op=OPT_REVERSE;
            else if(!strip && same(p,"--byte")) op='b';
            else if(!strip && same(p,"--interleave-width")) op=OPT_WIDTH;
            else if(!strip && same(p,"--interleave")) {
                op='i';
                if(!value) value="4";
            }
            else if(same(p,"--rename-section")) op='r';
            else if(same(p,"--set-section-flags")) op='f';
            else if(same(p,"--redefine-sym")) op='n';
            else if(!strip && same(p,"--redefine-syms")) op=OPT_LIST+REDEFINE;
            else if(!strip && same(p,"--strip-symbols")) op=OPT_LIST+DROP;
            else if(!strip && same(p,"--keep-symbols")) op=OPT_LIST+KEEP;
            else if(!strip && same(p,"--strip-unneeded-symbols")) op=OPT_LIST+DROP_UNUSED;
            else if(!strip && same(p,"--localize-symbols")) op=OPT_LIST+LOCALIZE;
            else if(!strip && same(p,"--globalize-symbols")) op=OPT_LIST+GLOBALIZE;
            else if(!strip && same(p,"--keep-global-symbols")) op=OPT_LIST+KEEP_GLOBAL;
            else if(!strip && same(p,"--weaken-symbols")) op=OPT_LIST+WEAKEN;
            else if(!strip && same(p,"--prefix-symbols")) op=OPT_PREFIX;
            else if(!strip && same(p,"--prefix-sections")) op=OPT_SECTIONS;
            else if(!strip && same(p,"--prefix-alloc-sections")) op=OPT_ALLOC_SECTIONS;
            else if(!strip && same(p,"--localize-symbol")) op='L';
            else if(!strip && same(p,"--globalize-symbol")) op=OPT_GLOBALIZE;
            else if(!strip && same(p,"--keep-global-symbol")) op='G';
            else if(!strip && same(p,"--weaken-symbol")) op='W';
            else if(!strip && same(p,"--strip-unneeded-symbol")) op=OPT_DROP_UNUSED;
            else if(!strip && same(p,"--add-section")) op='a';
            else if(!strip && same(p,"--add-symbol")) op=OPT_ADD_SYMBOL;
            else if(!strip && same(p,"--add-gnu-debuglink")) op=OPT_DEBUGLINK;
            else if(!strip && same(p,"--update-section")) op='u';
            else if(!strip && same(p,"--dump-section")) op=OPT_DUMP;
            else return 0;
        } else {
            if(!p[1]) return 0;
            for(p++;*p;p++) {
                if(*p=='v') verbose=1;
                else if(*p=='p') preserve_dates=1;
                else if(*p=='w') wildcard=1;
                else if(*p=='D') deterministic=1;
                else if(*p=='U') deterministic=0;
                else if(*p=='x') locals=1;
                else if(*p=='X') temporary=1;
                else if(*p=='S') { dwo=debug_only=0; if(strip) debug=1; else all=1; }
                else if(*p=='s' && strip) { all=1; dwo=debug_only=0; }
                else if(*p=='g' || *p=='d') { debug=1; dwo=debug_only=0; }
                else if(*p=='I'||*p=='O'||*p=='F'||*p=='B'||*p=='j'||*p=='R'||*p=='K'||*p=='N'||*p=='o'||
                        (!strip && (*p=='L'||*p=='G'||*p=='W'||*p=='i'||*p=='b'))) {
                    op=*p;
                    if(p[1]) value=p+1;
                    break;
                } else return 0;
            }
            if(!op) continue;
        }
        if(!value && ++i<count) value=paths[i];
        if(!value || (!*value && op!=OPT_SECTIONS && op!=OPT_ALLOC_SECTIONS)) return 0;
        if(op=='F') input_format=output_format=format_code(value);
        else if(op=='I') input_format=format_code(value);
        else if(op=='O') output_format=format_code(value);
        else if(op==OPT_SUBSYSTEM) {
            if(!pe_subsystem(value)) { option_error="invalid PE subsystem or version"; return 0; }
        }
        else if(op==OPT_STACK || op==OPT_HEAP) {
            PEField *pair=pe_memory+(op==OPT_STACK?0:2);
            char *commit=split(value,',');
            if(!pe_field(value,pair,~(U64)0) || (commit && !pe_field(commit,pair+1,~(U64)0))) {
                option_error="invalid PE reserve or commit size";
                return 0;
            }
        }
        else if(op==OPT_LONG_NAMES) {
            // Relocatable PE/COFF enables long section names by default,
            // even when every spelling in this particular object is short.
            coff_names_set=1;
            if(same(value,"disable")) short_coff_sections=1;
            else if(same(value,"enable") || same(value,"keep")) short_coff_sections=0;
            else { option_error="unknown long section names option"; return 0; }
        }
        else if(op==OPT_START) {
            if(*value=='-' || !symbol_value(value,&start_address)) return 0;
            start_set=1;
        }
        else if(op==OPT_CHANGE_START || op==OPT_CHANGE_ALL) {
            start_adjust.op=*value=='-'?'-':'+';
            if(*value=='+' || *value=='-') value++;
            if(*value=='+' || *value=='-' || !symbol_value(value,&start_adjust.amount)) return 0;
            if(op==OPT_CHANGE_ALL) section_adjust=start_adjust;
        }
        else if(op==OPT_SREC_LEN) {
            U64 n;
            if(*value=='-' || !symbol_value(value,&n) || n>0xffffffffu) return 0;
            srec_chunk=n?n:1;
            srec_length_set=1;
        }
        else if(op==OPT_ADDRESS || op==OPT_VMA || op==OPT_LMA) {
            if(!address_rule(value,op==OPT_VMA?VMA:op==OPT_LMA?LMA:BOTH)) {
                if(!option_error) option_error="expected section{=|+|-}address";
                return 0;
            }
        }
        else if(op==OPT_GAP || op==OPT_PAD) {
            U64 n;
            if((op==OPT_PAD && *value=='-') || !symbol_value(value,&n)) {
                option_error="invalid fill value or padding address";
                return 0;
            }
            padding=1;
            if(op==OPT_PAD) pad_to=n;
            else {
                if(n>255) print("objcopy: warning: truncating --gap-fill to one byte\r\n");
                gap_set=1;
                gap_byte=n;
            }
        }
        else if(op==OPT_REVERSE || op==OPT_WIDTH || op=='b' || op=='i') {
            unsigned n;
            if(!decimal_option(value,&n) || (!n && op!='b') || (op==OPT_REVERSE && (n&1))) {
                option_error=op==OPT_REVERSE?"--reverse-bytes requires a positive even number":
                                             "invalid interleave parameter";
                return 0;
            }
            if(op==OPT_REVERSE) reverse_group=n;
            else if(op=='i') stride=n;
            else if(op=='b') { lane=n; have_lane=1; }
            else { lane_width=n; have_width=1; }
        }
        else if(op>=OPT_LIST) { if(!symbol_file(op-OPT_LIST,value)) return 0; }
        else if(op==OPT_PREFIX) { symbol_prefix=value; prefix_len=length(value); }
        else if(op==OPT_SECTIONS) section_prefix=value;
        else if(op==OPT_ALLOC_SECTIONS) alloc_prefix=value;
        else if(op==OPT_ADD_SYMBOL) {
            if(!add_symbol(value)) {
                if(!option_error) option_error="bad --add-symbol name=[section:]value[,flags]";
                return 0;
            }
        }
        else if(op==OPT_DEBUGLINK) {
            if(rule_count==MAXOPT || find_rule(ADD,".gnu_debuglink") ||
               find_rule(UPDATE,".gnu_debuglink")) return 0;
            rules[rule_count++]=(Rule){.action=ADD,.name=".gnu_debuglink",.to=value,
                                       .flags=-1,.debuglink=1};
            editing=1;
        }
        else if(op=='B') {
            if(same(value,"i386")) binary_arch=ELF32;
            else if(same(value,"i386:x86-64") || same(value,"x86-64")) binary_arch=ELF;
            else return 0;
        } else if(op=='o') {
            if(!strip || output_path) return 0;
            output_path=value;
        } else {
            int action;
            switch(op) {
            case 'R': action=REMOVE; break;
            case 'K': action=KEEP; break;
            case 'N': action=DROP; break;
            case 'j': action=ONLY; break;
            case 'r': action=RENAME; break;
            case 'f': action=FLAGS; break;
            case 'n': action=REDEFINE; break;
            case 'L': action=LOCALIZE; break;
            case OPT_GLOBALIZE: action=GLOBALIZE; break;
            case 'G': action=KEEP_GLOBAL; break;
            case 'W': action=WEAKEN; break;
            case OPT_DROP_UNUSED: action=DROP_UNUSED; break;
            case 'a': action=ADD; break;
            case 'u': action=UPDATE; break;
            case OPT_DUMP: action=DUMP; break;
            default: return 0;
            }
            if(!rule(action,value)) return 0;
        }
        if(input_format<0 || output_format<0) return 0;
    }
    // Both text formats use the binary section selection and load-address rules.
    if(output_format==IHEX || output_format==SREC) hex_output=output_format;
    if(input_format==IHEX || input_format==SREC) hex_input=input_format;
    if((hex_input || hex_output) && strip) return 0;
    if(hex_output!=SREC && (srec_force || srec_length_set)) {
        option_error="--srec-len and --srec-forceS3 require S-record output";
        return 0;
    }
    if(!hex_output && output_format==RAW && (start_set || (start_adjust.op && !section_adjust.op))) {
        option_error="entry address requires ELF, Intel HEX or S-record output";
        return 0;
    }
    if(hex_input && ((!hex_output && output_format!=RAW) || rule_count || address_count ||
                     transform() || add_count || binding_rules || debug_only || dwo)) {
        option_error="firmware input requires binary, ihex or srec output without section edits";
        return 0;
    }
    if(hex_output) output_format=RAW;
    if(hex_input) input_format=RAW;
    if(input_format==RAW && binary_arch) {
        if(output_format==AUTO) output_format=binary_arch;
        if(elf_format(output_format) && output_format!=binary_arch) {
            option_error="binary architecture does not match output target";
            return 0;
        }
    }
    if(pe_edits() && (input_format==RAW || output_format==RAW ||
                      elf_format(input_format) || elf_format(output_format))) {
        option_error="PE header options require PE image input and output";
        return 0;
    }
    if(extract_symbol) {
        if(output_format==RAW || transform() || padding || debug_mode || debug_only || dwo==EXTRACT_DWO) {
            option_error="--extract-symbol requires object output without content transforms or debug splitting";
            return 0;
        }
        for(int j=0;j<rule_count;j++) if(rules[j].action==UPDATE) {
            option_error="cannot update a section cleared by --extract-symbol";
            return 0;
        }
    }
    if(debug_mode>=DEBUG_GABI && section_prefix && *section_prefix) {
        option_error="compress debug sections before adding a section prefix";
        return 0;
    }
    if(debug_mode && (input_format==RAW || output_format==RAW || coff_format(output_format) ||
                      transform() || editing)) {
        option_error="debug compression options require ELF objects without byte or section file edits";
        return 0;
    }
    for(int j=0;j<address_count;j++) {
        if(!(addresses[j].kind&(output_format==RAW?LMA:VMA))) {
            option_error="use --change-section-lma for binary or --change-section-vma for ELF";
            return 0;
        }
    }
    if(padding && output_format!=RAW &&
       (input_format!=RAW || coff_format(output_format) || editing || dwo || debug_only)) {
        option_error="padding requires binary output or a binary resource";
        return 0;
    }
    if((stride || have_lane || have_width) &&
       (!have_lane || lane>=stride || lane_width>stride-lane)) {
        option_error="--interleave requires --byte and a range within the stride";
        return 0;
    }
    if(!file_count || (strip && output_path && file_count>1)) return 0;
    if(strip) {
        // As in strip_main, only a specific -N removal, a discard mode
        // or an explicit strip policy suppresses the strip-all default.
        int specific=0;
        for(int j=0;j<rule_count;j++) if(rules[j].action==DROP) specific=1;
        if(!dwo && !debug_only && !debug && !unused && !locals && !temporary && !specific) all=1;
    } else if(file_count==2) output_path=files[--file_count];
    else if(file_count>2) return 0;
    if(all || unused) debug=1;
    return 1;
}

static Header hdr;
static Section *sections,*new_sections,*section_storage;
static const char **names;
static const byte **payload;
static U32 *new_index,*group_of;
static unsigned sec_count,shstrings,symtab,strtab,shndx;
static unsigned symcount;
static Symbol *new_symbols;
static U32 *sym_index;
static byte *required;
static unsigned original_count;
static U64 *prior_size;
static byte *updated;

// Pack the active columns of one object into a demand-paged reservation.
// Keep 8-byte columns first. Repartition for each archive member, including
// any room needed for --add-section before remapping the output indices.
enum { SECTION_BYTES=2*sizeof(Section)+sizeof(*names)+sizeof(*payload)+
                     sizeof(*prior_size)+2*sizeof(U32)+sizeof(byte),
       COFF_SLOT=sizeof(Section)+sizeof(*names)+sizeof(*payload)+
                 sizeof(*names)+sizeof(U32)+9,
       ORDINARY_STORAGE=LORESERVE*SECTION_BYTES,
       WIDE_STORAGE=(LIMIT/40+1)*COFF_SLOT };
_Static_assert(MAXSEC*SECTION_BYTES<=WIDE_STORAGE,"shared section workspace");

// Reuse the same wide reservation across mixed ELF and BigObj members.
// Only the pages touched by the active rows consume physical memory.
static int section_workspace(unsigned bytes) {
    static Section *large;
    sections=section_storage;
    if(bytes>ORDINARY_STORAGE) {
        if(bytes>WIDE_STORAGE) return 0;
        if(!large) large=(Section *)workspace(WIDE_STORAGE);
        if(!large) return 0;
        sections=large;
    }
    return 1;
}

static int section_tables(void) {
    unsigned n=sec_count;
    if(editing || add_count) {
        n+=rule_count+(add_count?3:0);
        if(n>MAXSEC) n=MAXSEC;
    }
    if(!section_workspace(n*SECTION_BYTES)) return 0;
    new_sections=sections+n;
    names=(const char **)(new_sections+n);
    payload=(const byte **)(names+n);
    prior_size=(U64 *)(payload+n);
    new_index=(U32 *)(prior_size+n);
    group_of=new_index+n;
    updated=(byte *)(group_of+n);
    // Another member may have used these bytes for a different column.
    // Only the null header and the selection/ownership flags need clearing.
    memset(new_sections,0,sizeof(*new_sections));
    memset(new_index,0,n*(2*sizeof(U32)+sizeof(byte)));
    payload[0]=0;
    return 1;
}

static int dump_only(void) {
    return dumps && dumps==rule_count && !extract_symbol && !add_count && !binding_rules && !symbol_prefix && !section_prefix && !alloc_prefix &&
           !all && !debug && !unused && !locals &&
           !temporary && !dwo && !debug_only && !debug_mode && !transform() && !padding && !section_edits() && !entry_edits() &&
           output_format!=RAW && !coff_format(output_format);
}

static int strings(unsigned idx) {
    if(idx>=sec_count) return 0;
    Section *s=sections+idx;
    return s->type==STRTAB && s->size && !payload[idx][0] && !payload[idx][s->size-1];
}
static unsigned reloc_width(U32 type);
// Clang records address-significant symbols as ULEB128 symbol indices.
// A 64 MiB object may have more than 2^21 ELF64 symbol records.
static unsigned addrsig_next(const byte **cursor,const byte *end) {
    unsigned value=0;
    for(unsigned shift=0;shift<=21 && *cursor<end;shift+=7) {
        unsigned b=*(*cursor)++;
        value|=(b&127)<<shift;
        if(!(b&128)) return value;
    }
    return ~0u;  // COFF allows a reference to symbol zero.
}
static int pointer_array(unsigned type) {
    return type==INIT_ARRAY || type==FINI_ARRAY || type==PREINIT_ARRAY;
}

// Return only actual sections. SHN_ABS and SHN_COMMON are special
// only in the 16-bit symbol field, never in the parallel 32-bit array.
static Symbol object_symbol(unsigned i) {
    return read_symbol(payload[symtab],i,elf32 && input_format!=RAW);
}
static unsigned symbol_section(unsigned i) {
    unsigned k=object_symbol(i).index;
    if(k==XINDEX) return u32(payload[shndx]+4*i);
    return k<LORESERVE?k:0;
}

// A group describes sections by index, never by name. Clang frequently
// emits several .group headers and several members with identical names.
// Check ownership before any removal, including --strip-all.
static int read_groups(void) {
    for(unsigned i=1;i<sec_count;i++) {
        const Section *s=sections+i;
        if(s->type!=GROUP) continue;
        if(!symtab || s->link!=symtab || !s->info || s->info>=symcount ||
           s->size<8 || s->size>4u*sec_count || s->size%4 || s->entsize!=4 ||
           s->alignment!=4 || (s->offset&3) || s->flags ||
           (u32(payload[i]) & ~GRP_COMDAT)) return 0;
        Symbol signature=object_symbol(s->info);
        unsigned k=symbol_section(s->info);
        if((signature.info&15)==STT_FILE ||
           (k<sec_count && k!=i && sections[k].type==GROUP)) return 0;
        if(!payload[strtab][signature.name] &&
           ((signature.info&15)!=STT_SECTION || !k || k>=sec_count || !*names[k])) return 0;
        for(unsigned j=4;j<s->size;j+=4) {
            unsigned member=u32(payload[i]+j);
            if(member<=i || member>=sec_count || group_of[member]) return 0;
            unsigned type=sections[member].type;
            if(type==GROUP || type==SYMTAB || type==STRTAB || type==SYMTAB_SHNDX || type==LLVM_ADDRSIG) return 0;
            group_of[member]=i;
        }
    }
    for(unsigned i=1;i<sec_count;i++) {
        const Section *s=sections+i;
        if(!!(s->flags&SHF_GROUP)!=!!group_of[i]) return 0;
        if(relocation(s->type) && group_of[i]!=group_of[s->info]) return 0;
    }
    return 1;
}

// ELF relocations address uncompressed bytes even when the output keeps
// the encoded section. Retain the logical size for both validation passes.
// Each member starts with an empty arena. It is separate from symbol and
// output workspaces because relocation processing still needs the data.
static byte *debug_space;
static unsigned debug_used;
static const byte *zlib_pos,*zlib_end;
extern int inflate_start(void);
extern int inflate_next(void);

int object_zlib_byte(void) {
    return zlib_pos==zlib_end?-1:*zlib_pos++;
}

static int debug_contents(unsigned i) {
    Section *s=sections+i;
    const char *name=names[i];
    // A symbol-only object can retain a .zdebug name with no ZLIB stream.
    int gnu=s->size && starts(name,".zdebug");
    prior_size[i]=s->size;
    if(!gnu && (!(s->flags&SHF_COMPRESSED) || !starts(name,".debug"))) return 1;
    if(s->type!=PROGBITS || (s->flags&ALLOC)) return 0;
    const byte *p=payload[i];
    U64 n=0,alignment=s->alignment;
    unsigned header=gnu || elf32?12:24;
    if(s->size<header+6) return 0;
    if(gnu) {
        // GNU's ZLIB marker is followed by a big-endian 64-bit size.
        if((s->flags&SHF_COMPRESSED) || u32(p)!=0x42494c5a) return 0;
        for(unsigned k=4;k<12;k++) n=n*256+p[k];
    } else {
        // Elf32_Chdr contains three words, Elf64_Chdr has a reserved
        // word followed by two 64-bit fields. Only decode zlib streams.
        if(debug_mode && u32(p)!=1) return 0;
        if(elf32) {
            n=u32(p+4);
            alignment=u32(p+8);
        } else {
            if(u32(p+4)) return 0;
            n=u32(p+8)|((U64)u32(p+12)<<32);
            alignment=u32(p+16)|((U64)u32(p+20)<<32);
        }
        if(alignment && !power2(alignment)) return 0;
    }
    prior_size[i]=n;
    if(!debug_mode) return 1;
    if(!debug_space) debug_space=workspace(LIMIT);
    if(!debug_space || n>LIMIT-debug_used) return 0;
    byte *out=debug_space+debug_used;
    zlib_pos=p+header;
    zlib_end=p+s->size;
    if(inflate_start()) return 0;
    for(unsigned k=0;k<n;k++) {
        int b=inflate_next();
        if(b<0) return 0;
        out[k]=b;
    }
    // Require a validated Adler-32 trailer at exactly the advertised end.
    if(inflate_next()!=-2 || zlib_pos!=zlib_end) return 0;
    payload[i]=out;
    debug_used+=n;
    s->size=n;
    s->flags&=~(U64)SHF_COMPRESSED;
    s->alignment=alignment;
    if(gnu) {
        unsigned bytes=length(name);
        if(bytes>LIMIT-debug_used) return 0;
        char *plain=(char *)debug_space+debug_used;
        plain[0]='.';
        memcpy(plain+1,name+2,bytes-1);
        names[i]=plain;
        debug_used+=bytes;
    }
    return 1;
}

static int load_addresses(void);
static void elf_section(Section *out,unsigned i) {
    const byte *table=source_bytes+hdr.sections;
    if(!elf32) { memcpy(out,table+i*sizeof(Section),sizeof(Section)); return; }
    const Section32 *s=(const Section32 *)table+i;
    *out=(Section){s->name,s->type,s->flags,s->address,s->offset,s->size,
                   s->link,s->info,s->alignment,s->entsize};
}

// Use the ELF64 symbol/type split internally. Implicit addends remain in
// the target section. Explicit addends are copied with the original record.
static Reloc elf_reloc(unsigned i,unsigned j) {
    if(!elf32) return ((const Reloc *)payload[i])[j];
    const byte *p=payload[i]+j*sections[i].entsize;
    unsigned info=u32(p+4);
    return (Reloc){u32(p),((U64)(info>>8)<<32)|(info&255),0};
}

// Runtime images keep their complete load layout. Debug compression
// changes only non-allocated sections beyond the mapped prefix. The sole
// addition allowed here is the debuglink on a separate release.
static int strip_image_options(void) {
    if(section_edits() || entry_edits() || transform() || padding || only ||
       dwo==EXTRACT_DWO || add_count ||
       symbol_prefix || section_prefix || alloc_prefix || binding_rules) return 0;
    for(int i=0;i<rule_count;i++) {
        if(!debug_only && rules[i].debuglink) continue;
        if(rules[i].action!=DUMP && rules[i].action!=KEEP && rules[i].action!=DROP) return 0;
    }
    return 1;
}

static int image_section(unsigned i) {
    const Section *s=sections+i,*link=sections+s->link;
    unsigned word=elf_word(),width=symbol_size();
    if(i==shstrings || (s->flags&(SHF_GROUP|SHF_COMPRESSED))) return 0;
    // A PT_LOAD may span the ELF header, but the section directory fields
    // in that header cannot double as a section's runtime data.
    if(s->type!=NOBITS && s->size && s->offset<hdr.header_size) return 0;
    if(s->link && !(link->flags&ALLOC)) return 0;
    if((s->flags&INFO_LINK) && s->info>=sec_count) return 0;
    switch(s->type) {
    case PROGBITS: case NOBITS: case NOTE: case STRTAB: return 1;
    case X86_64_UNWIND:
        return !elf32 && ends(names[i],".eh_frame") && !s->link && !s->info &&
               !(s->flags&(WRITE|EXEC));
    case INIT_ARRAY: case FINI_ARRAY: case PREINIT_ARRAY:
        return !(s->size%word) && (!s->entsize || s->entsize==word);
    case HASH: case GNU_HASH: case VERSYM: return link->type==DYNSYM;
    case VERDEF: case VERNEED: return link->type==STRTAB;
    case DYNAMIC: return strings(s->link) && s->entsize==2*word && !(s->size%s->entsize);
    case DYNSYM:
        return strings(s->link) && s->entsize==width && s->size &&
               !(s->size%s->entsize) && s->info<=s->size/s->entsize;
    case RELR: return s->entsize==word && !(s->size%word);
    case REL: case RELA:
        if((!elf32 && s->type==REL) || s->info>=sec_count ||
           (s->info && !(sections[s->info].flags&ALLOC)) || link->type!=DYNSYM ||
           s->entsize!=word*(s->type==REL?2:3) || s->size%s->entsize) return 0;
        for(unsigned j=0;j<s->size/s->entsize;j++)
            if(elf_reloc(i,j).info>>32>=link->size/width) return 0;
        return 1;
    default: return 0;
    }
}

// Static --emit-relocs records in an executable contain virtual addresses.
// Convert only for range checks, never for the bytes written to the file.
static U64 relocation_offset(Reloc r,unsigned target) {
    return hdr.type==1?r.offset:r.offset-sections[target].address;
}

static int elf_read(int standalone) {
    unsigned header=elf32?sizeof(Header32):sizeof(Header);
    unsigned entry=elf32?sizeof(Section32):sizeof(Section);
    unsigned width=symbol_size(),word=elf_word();
    if(input_size<header) return 0;
    if(elf32) {
        const Header32 *e=(const Header32 *)source_bytes;
        if(!starts((const char *)e->ident,"\177ELF\1\1\1") || e->machine!=3) return 0;
        hdr=(Header){{0},e->type,e->machine,e->version,e->entry,e->programs,e->sections,e->flags,
                     e->header_size,e->program_size,e->program_count,e->section_size,e->count,e->names};
        memcpy(hdr.ident,e->ident,sizeof hdr.ident);
    } else {
        memcpy(&hdr,source_bytes,sizeof hdr);
        if(!starts((char*)hdr.ident,"\177ELF\2\1\1") || hdr.machine!=62) return 0;
    }
    linked_image=(hdr.type==2 || hdr.type==3) && !extract_symbol &&
                 output_format!=RAW && !dump_only();
    if(linked_image && (!standalone || coff_format(output_format) || !strip_image_options())) return 0;
    if(hdr.version!=1 || hdr.header_size!=header || hdr.section_size!=entry || hdr.count>=LORESERVE ||
       hdr.sections<header || (hdr.sections&(word-1)) || !fits(hdr.sections,entry) ||
       (hdr.type!=1 && !extract_symbol && !linked_image && ((!dump_only() && output_format!=RAW) ||
                        (hdr.type!=2 && hdr.type!=3)))) return 0;
    // Static executables have absolute st_value fields. Do not change
    // section VMAs independently or pretend to rewrite a dynamic image.
    if(extract_symbol && hdr.type!=1 && (hdr.type!=2 || section_edits())) return 0;
    Section zero;
    elf_section(&zero,0);
    if(zero.type) return 0;
    sec_count=hdr.count;
    if(!sec_count) {
        if(zero.size<LORESERVE || zero.size>MAXSEC) return 0;
        sec_count=zero.size;
    } else if(zero.size) return 0;
    shstrings=hdr.names;
    if(shstrings==XINDEX) {
        if(zero.link<LORESERVE) return 0;
        shstrings=zero.link;
    } else if(shstrings>=LORESERVE || zero.link) return 0;
    if(sec_count<2 || !shstrings || shstrings>=sec_count ||
       !fits(hdr.sections,(U64)entry*sec_count) || !section_tables()) return 0;
    if(elf32) for(unsigned i=0;i<sec_count;i++) elf_section(sections+i,i);
    else memcpy(sections,source_bytes+hdr.sections,sec_count*sizeof(Section));
    for(unsigned i=1;i<sec_count;i++) {
        Section *s=sections+i;
        if(s->link>=sec_count || (s->alignment && !power2(s->alignment))) return 0;
        if(s->type!=NOBITS && !fits(s->offset,s->size)) return 0;
        if(elf32 && hdr.type!=1 && (s->flags&ALLOC) && s->address+s->size>1ull<<32) return 0;
        payload[i]=s->type==NOBITS?0:source_bytes+s->offset;
    }
    if(!strings(shstrings)) return 0;
    debug_used=0;
    for(unsigned i=1;i<sec_count;i++) {
        Section *s=sections+i;
        if(s->name>=sections[shstrings].size) return 0;
        names[i]=(const char *)payload[shstrings]+s->name;
        if(hdr.type!=1 && !extract_symbol && !linked_image) continue;
        if(linked_image && (s->flags&ALLOC)) {
            if(!image_section(i)) return 0;
            prior_size[i]=s->size;
            continue;
        }
        if(linked_image && (((s->flags&INFO_LINK) && !relocation(s->type)) || s->type==GROUP)) return 0;
        if(!debug_contents(i)) {
            transform_error="invalid or unsupported compressed debug section";
            return 0;
        }
        if(s->type==SYMTAB_SHNDX) {
            if(shndx || s->flags || s->info || s->entsize!=4 || (s->offset&3)) return 0;
            shndx=i;
            continue;
        }
        if(output_format==RAW && s->type!=SYMTAB) continue;
        if((s->flags&MERGE) && (!s->entsize || prior_size[i]%s->entsize)) return 0;
        if(s->type==SYMTAB) {
            if(symtab || !strings(s->link) || !s->size ||
               s->entsize!=width || s->size%width || s->info>s->size/width ||
               (s->offset&(word-1)) || s->size/width>LIMIT/sizeof(Symbol)) return 0;
            symtab=i;
            symcount=s->size/width;
            strtab=s->link;
        } else if(relocation(s->type)) {
            unsigned stride=word*(s->type==REL?2:3);
            if((!elf32 && s->type==REL) || !s->info || s->info>=sec_count ||
               s->entsize!=stride || s->size%stride || (s->offset&(word-1))) return 0;
        } else if(s->type==X86_64_UNWIND) {
            if(elf32 || !ends(names[i],".eh_frame") || s->link || s->info || (s->flags&(WRITE|EXEC))) return 0;
        } else if(s->type==LLVM_ADDRSIG) {
            if(!ends(names[i],".llvm_addrsig") || s->info || s->entsize ||
               (s->flags&(ALLOC|WRITE|EXEC))) return 0;
        } else if(pointer_array(s->type)) {
            if(s->size%word || (s->entsize && s->entsize!=word)) return 0;
        } else if(s->type!=PROGBITS && s->type!=NOBITS && s->type!=NOTE &&
                  s->type!=STRTAB && s->type!=GROUP) return 0;
    }
    if(hdr.type!=1 && !extract_symbol && !linked_image) return 1;
    if(linked_image) {
        if((strtab && (sections[strtab].flags&ALLOC)) || !load_addresses()) return 0;
    } else if(hdr.type==2) {
        if((!hdr.program_count && hdr.programs) || !load_addresses()) return 0;
        hdr.program_count=hdr.program_size=hdr.programs=0;
    }
    if(!linked_image && (hdr.program_count || hdr.programs)) return 0;
    if(shndx && (!symtab || sections[shndx].link!=symtab ||
                 sections[shndx].size!=4ull*symcount)) return 0;
    if(symtab) {
        for(unsigned i=0;i<symcount;i++) {
            Symbol symbol=object_symbol(i);
            unsigned k=symbol.index;
            unsigned extra=shndx?u32(payload[shndx]+4*i):0;
            if(symbol.name>=sections[strtab].size || (!i && k)) return 0;
            if(k==XINDEX) {
                if(extra<LORESERVE || extra>=sec_count) return 0;
            } else if(extra || (k!=ABS && k!=COMMON &&
                               (k>=LORESERVE || k>=sec_count))) return 0;
        }
    }
    if(output_format==RAW) return 1;
    if(!read_groups()) return 0;
    // Validate references even when stripping the entire relocation table.
    for(unsigned i=1;i<sec_count;i++) {
        Section *s=sections+i;
        if(s->type==LLVM_ADDRSIG) {
            if(!symtab || s->link!=symtab) return 0;
            const byte *p=payload[i],*end=p+s->size;
            while(p<end) {
                unsigned k=addrsig_next(&p,end);
                if(!k || k>=symcount) return 0;
            }
        }
        if(!relocation(s->type) || (linked_image && (s->flags&ALLOC))) continue;
        unsigned type=sections[s->info].type;
        if(!symtab || s->link!=symtab ||
           (type!=PROGBITS && type!=X86_64_UNWIND && type!=NOBITS && !pointer_array(type))) return 0;
        U64 size=prior_size[s->info];
        for(unsigned j=0;j<s->size/s->entsize;j++) {
            Reloc r=elf_reloc(i,j);
            unsigned bytes=reloc_width((U32)r.info);
            U64 offset=relocation_offset(r,s->info);
            if(r.info>>32>=symcount || offset>size ||
               (bytes<=LIMIT && bytes>size-offset)) return 0;
        }
    }
    return 1;
}

// Build an ELF object containing a resource with the GNU binary symbols.
static const char *resource_name[4];
static Symbol resource_sym[4];
static char resource_keys[3][4120];
static int raw_read(const char *path) {
    memset(&hdr,0,sizeof hdr);
    memcpy(hdr.ident,"\177ELF\2\1\1",7);
    hdr.ident[4]=elf32?1:2;
    hdr.type=1; hdr.machine=elf32?3:62; hdr.version=1;
    hdr.header_size=elf32?sizeof(Header32):sizeof(Header);
    hdr.section_size=elf32?sizeof(Section32):sizeof(Section);
    sec_count=5; shstrings=4;
    if(!section_tables()) return 0;
    symtab=2; strtab=3; symcount=4;
    sections[1]=(Section){.type=PROGBITS,.size=input_size,.alignment=1,.flags=WRITE|ALLOC};
    sections[2]=(Section){.type=SYMTAB,.link=3,.info=1,.alignment=elf_word(),.entsize=symbol_size(),.size=4*symbol_size()};
    sections[3]=sections[4]=(Section){.type=STRTAB,.alignment=1};
    names[1]=".data"; names[2]=".symtab"; names[3]=".strtab"; names[4]=".shstrtab";
    payload[1]=source_bytes;
    payload[2]=(byte *)resource_sym;
    resource_name[0]="";
    for(int i=0;i<3;i++) {
        char *p=resource_keys[i];
        memcpy(p,"_binary_",8);
        p+=8;
        for(const char *s=path;*s;s++)
            *p++=(*s>='0' && *s<='9') || (*s>='A' && *s<='Z') || (*s>='a' && *s<='z') ? *s : '_';
        const char *suffix=i==0?"_start":i==1?"_end":"_size";
        memcpy(p,suffix,length(suffix)+1);
        resource_name[i+1]=resource_keys[i];
        resource_sym[i+1]=(Symbol){.info=16,.index=i==2?ABS:1,.value=i?input_size:0};
    }
    return 1;
}

// Linked PE and relocatable COFF inputs can be flattened without interpreting
// the symbol layout. Use the virtual size for a PE's final padded section.
// COFF reuses the ELF reservation with its own columns. BigObj has
// 32-bit section numbers and 20-byte symbols. For unusually large tables
// reserve extra virtual space once and touch only the populated rows.
static char (*coff_names)[9];
static const char **coff_original;
static U32 *coff_index;
static unsigned coff_width,coff_header;
static int coff_tables(unsigned n) {
    if(!section_workspace(n*COFF_SLOT)) return 0;
    names=(const char **)(sections+n);
    payload=(const byte **)(names+n);
    coff_original=(const char **)(payload+n);
    coff_index=(U32 *)(coff_original+n);
    coff_names=(char (*)[9])(coff_index+n);
    memset(coff_index,0,n*sizeof(*coff_index));
    return 1;
}

// Anonymous short import records share the signature but have version 0.
static int big_object(void) {
    return fits(0,6) && u32(source_bytes)==0xffff0000u && u16(source_bytes+4)>=2;
}

static int coff_target(unsigned cpu) {
    if((input_format==PE32 || output_format==PE32 ||
        input_format==COFF32 || output_format==COFF32) && cpu!=COFF_I386) return 0;
    if((input_format==COFF || output_format==COFF) && cpu!=COFF_AMD64) return 0;
    return cpu==COFF_AMD64 || cpu==COFF_I386;
}

static int coff_read(void) {
    static const byte uuid[]={0xc7,0xa1,0xba,0xd1,0xee,0xba,0xa9,0x4b,
                              0xaf,0x20,0xfa,0xf6,0x6a,0xa4,0xdc,0xb8};
    int pe=fits(0,64) && u16(source_bytes)==0x5a4d;
    int big=big_object();
    unsigned pos=0;
    if(pe) {
        pos=u32(source_bytes+60);
        if(!fits(pos,24) || u32(source_bytes+pos)!=0x4550) return 0;
        pos+=4;
    }
    coff_header=big?56:20;
    coff_width=big?20:18;
    if(!fits(pos,coff_header)) return 0;
    const byte *h=source_bytes+pos;
    unsigned cpu=u16(h+(big?6:0)),n=big?u32(h+44):u16(h+2);
    unsigned optional=big?0:u16(h+16);
    if((cpu!=COFF_AMD64 && cpu!=COFF_I386) || !n) return 0;
    if(pe && (input_format==COFF32 || output_format==COFF32)) return 0;
    if(big) {
        for(unsigned i=0;i<sizeof uuid;i++) if(h[12+i]!=uuid[i]) return 0;
        // Anonymous-object payload, flags and metadata are unsupported.
        if(u32(h+28) || u32(h+32) || u32(h+36) || u32(h+40)) return 0;
    } else if(!pe && n>COFF_MAXSEC) return 0;
    unsigned start=pos+coff_header+optional;
    if(!fits(start,40ull*n)) return 0;
    if(pe && (optional<2 || u16(h+20)!=(cpu==0x8664?0x20b:0x10b))) return 0;
    U64 image_base=0;
    if(pe && (padding || section_edits() || hex_output)) {
        // The end address is absolute. A PE32+ ImageBase can exceed 4 GiB.
        if(optional<32) return 0;
        image_base=u32(h+20+28);
        if(cpu==0x8664) image_base=(image_base<<32)|u32(h+20+24);
    }
    // A synthetic zero slot is useful internally. The PE count can be
    // 65535 and BigObj can exceed that, so never store it in ELF e_shnum.
    original_count=n+1;
    if(!coff_tables(original_count)) return 0;
    hdr=(Header){.type=pe?2:1,.machine=cpu};
    if(pe && hex_output && u32(h+20+16)) {
        hdr.entry=image_base+u32(h+20+16);
        if(hdr.entry<image_base) return 0;
    }
    const byte *directory=h+(big?48:8);
    U64 base=u32(directory)+(U64)coff_width*u32(directory+4);
    for(unsigned i=1;i<=n;i++) {
        const byte *s=source_bytes+start+40*(i-1);
        unsigned size=u32(s+16),off=u32(s+20),flags=u32(s+36);
        if(off && (!fits(off,size) || (size && off<start+40*n))) return 0;
        if(size && !off && !(flags&128)) return 0;
        if(pe && u32(s+8) && u32(s+8)<size) size=u32(s+8);
        memcpy(coff_names[i],s,8);
        coff_names[i][8]=0;
        names[i]=coff_names[i];
        if(*s=='/') {
            unsigned offset=0;
            for(unsigned k=1;k<8 && s[k];k++) {
                if(s[k]<'0'||s[k]>'9') return 0;
                offset=offset*10+s[k]-'0';
            }
            if(!fits(base,4)) return 0;
            unsigned len=u32(source_bytes+base);
            if(offset<4 || offset>=len || !fits(base,len) || source_bytes[base+len-1]) return 0;
            names[i]=(const char *)source_bytes+base+offset;
        }
        unsigned a=(flags>>20)&15;
        coff_original[i]=names[i];
        int alloc=(flags&0x60) && !(flags&0xa00);
        if(alloc_prefix && output_format!=RAW) {
            // PE styp_to_sec_flags also allocates uninitialized data.
            // Initialized debug sections are metadata even with CNT_DATA.
            const char *name=names[i];
            int dbg=starts(name,".debug") || starts(name,".zdebug") || starts(name,".stab") ||
                    starts(name,".gnu.linkonce.wi.") || starts(name,".gnu.linkonce.wt.");
            alloc=(flags&0xa0) || ((flags&0x40) && !dbg);
        }
        U64 address=u32(s+12);
        if(image_base && address) {
            U64 max=cpu==0x8664?~(U64)0:0xffffffffu;
            if(address>max-image_base || size>max-image_base-address) return 0;
            address+=image_base;
        }
        sections[i]=(Section){.type=off?PROGBITS:NOBITS,.size=size,.address=address,
            .flags=alloc?ALLOC:0,.alignment=a?1u<<(a-1):1};
        payload[i]=source_bytes+off;
    }
    return 1;
}

static int selected(const char *s) {
    if(find_rule(REMOVE,s) || (only && !find_rule(ONLY,s))) return 0;
    int debugging=starts(s,".debug") || starts(s,".zdebug") || starts(s,".stab") ||
                  same(s,".gdb_index") || same(s,".line");
    if(dwo) {
        int split=ends(s,".dwo");
        // GNU is_dwo_section tests the suffix. Stripping additionally
        // requires SEC_DEBUGGING, so a custom data.dwo stays intact.
        return dwo==EXTRACT_DWO?split:!(split && debugging);
    }
    return !debug || !debugging;
}

// Compare the paths before opening any output. The boot volume accepts
// relative paths and ASCII case aliases, including an explicit 0: prefix.
static char obj_cwd[4096],path_a[4096],path_b[4096];
static int normalize_mode(const char *name,char *out,int reject_above_root) {
    unsigned n=0;
    if(name[0] && name[1]==':') {
        if(name[0]!='0') { out[n++]=name[0]; out[n++]=':'; }
        name+=2;
    } else if(*name!='/') {
        if(!*obj_cwd && os(10,75,obj_cwd,sizeof obj_cwd,0)<=0) return 0;
        const char *p=starts(obj_cwd,"0:")?obj_cwd+2:obj_cwd;
        n=length(p);
        memcpy(out,p,n);
        while(n && out[n-1]=='/') n--;
    }
    while(*name) {
        if(*name=='/') { name++; continue; }
        const char *p=name;
        while(*name && *name!='/') name++;
        unsigned len=name-p;
        if(len==1 && *p=='.') continue;
        if(len==2 && p[0]=='.' && p[1]=='.') {
            if(reject_above_root && (!n || out[n-1]==':')) return 0;
            while(n && out[n-1]!='/' && out[n-1]!=':') n--;
            if(n && out[n-1]=='/') n--;
            continue;
        }
        if(n+len+1>=4096) return 0;
        out[n++]='/';
        memcpy(out+n,p,len);
        n+=len;
    }
    for(unsigned i=0;i<n;i++) if(out[i]>='a' && out[i]<='z') out[i]-=32;
    out[n]=0;
    return n!=0;
}
static int normalize(const char *name,char *out) {
    return normalize_mode(name,out,0);
}
static int distinct(const char *path) {
    return normalize(path,path_b) && !same(path_a,path_b);
}

// Like libiberty expandargv, expand tokens before parsing either command.
// The arena owns all the writable strings, including those modified by
// options(). A trailing byte per file allows in-place splitting at EOF.
enum { RESPONSE_BYTES=1024*1024, RESPONSE_FILES=1999, RESPONSE_DEPTH=32 };
static const char *response_files[RESPONSE_FILES],*active[RESPONSE_DEPTH];
static unsigned response_hash[RESPONSE_FILES];
static unsigned response_count,response_size,expanded;
static char *response_text;

// Avoid normalizing every included filename again for every strip input.
// Hash matches are always checked against the actual normalized spelling.
static unsigned path_hash(void) {
    unsigned h=0;
    for(const char *p=path_a;*p;p++) h=h*31+(byte)*p;
    return h;
}

static int whitespace(char c) {
    return c==' ' || (c>='\t' && c<='\r');
}

static const char *expand_arg(char *arg,unsigned depth) {
    if(*arg=='@' && arg[1]) {
        const char *name=arg+1;
        if(!normalize(name,path_a)) return "invalid response path";
        for(unsigned i=0;i<depth;i++)
            if(!distinct(active[i])) return "recursive response file";
        U64 info[5];
        const char *file=name;
        long status=os(11,34,file,info,sizeof info);
        // Some native mounts do not resolve embedded /./ components.
        if(status==-3 && !same(name,path_a)) {
            file=path_a;
            status=os(11,34,file,info,sizeof info);
        }
        // An absent file leaves the original @name as a literal operand.
        if(status==-3) goto literal;
        if(status || (info[0]&16) || info[4]>RESPONSE_BYTES-response_size)
            return "unreadable or oversized response file";
        if(depth>=RESPONSE_DEPTH || response_count==RESPONSE_FILES)
            return "too many response files";
        if(!response_text) response_text=(char *)workspace(RESPONSE_BYTES+RESPONSE_FILES);
        if(!response_text) return "not enough memory for response files";
        char *p=response_text+response_size+response_count;
        unsigned n=info[4];
        if(load_bounded(file,(byte *)p,n)!=n) return "cannot read response file";
        for(unsigned i=0;i<n;i++) if(!p[i]) return "NUL in response file";
        p[n]=0;
        response_size+=n;
        response_hash[response_count]=path_hash();
        response_files[response_count++]=active[depth]=name;
        while(*p) {
            while(whitespace(*p)) p++;
            if(!*p) break;
            char *word=p,*out=p,quote=0;
            while(*p && (quote || !whitespace(*p))) {
                char c=*p++;
                if(c=='\\') {
                    if(!*p) return "dangling response escape";
                    *out++=*p++;
                } else if(c==quote) quote=0;
                else if(!quote && (c=='\'' || c=='"')) quote=c;
                else *out++=c;
            }
            if(quote || out-word>=4096) return "invalid response argument";
            if(*p) p++;
            *out=0;
            const char *err=expand_arg(word,depth+1);
            if(err) return err;
        }
        return 0;
    }
literal:
    if(expanded==sizeof(paths)/sizeof(*paths)) return "too many arguments";
    paths[expanded++]=arg;
    return 0;
}

static int expand_args(int count) {
    // files[] is unused until option parsing. Preserve not-yet-expanded
    // operands there while replacing paths[] from left to right.
    memcpy(files,paths,count*sizeof(*paths));
    for(int i=0;i<count;i++) {
        option_error=expand_arg(files[i],0);
        if(option_error) return -1;
    }
    return expanded;
}

static int response_output(const char *name) {
    if(!normalize(name,path_a)) return 1;
    unsigned hash=path_hash();
    for(unsigned i=0;i<response_count;i++)
        if(response_hash[i]==hash && !distinct(response_files[i])) return 1;
    return 0;
}

// Reject a conflict anywhere in a multi-file strip before its first write.
static int protected_response(void) {
    if(output_path) {
        if(response_output(output_path)) return 1;
    } else if(!dump_only()) {
        for(int i=0;i<file_count;i++) if(response_output(files[i])) return 1;
    }
    for(int i=0;i<rule_count;i++)
        if(rules[i].action==DUMP && response_output(rules[i].to)) return 1;
    return 0;
}

static int writable(const char *path) {
    // MUTATE_STAT_PATH. A new file has no attributes yet. The transaction
    // still checks the directory, media and access rights at commit time.
    U64 stat[8];
    long status=os(11,38,path,stat,0);
    return status==-3 || (!status && !(stat[1]&17));
}
static int safe_outputs(const char *src,const char *dst,int write_object) {
    if(write_object && !writable(dst)) return 0;
    if(write_object && map_count) {
        if(!normalize(dst,path_a)) return 0;
        for(unsigned j=0;j<map_count;j++) if(!distinct(map_files[j])) return 0;
    }
    for(int i=0;i<rule_count;i++) {
        const Rule *r=rules+i;
        if(r->action<ADD) continue;
        if(!normalize(r->to,path_a) || (write_object && !distinct(dst))) return 0;
        if(r->action!=DUMP) continue;
        if(!distinct(src) || !writable(r->to)) return 0;
        for(unsigned j=0;j<map_count;j++) if(!distinct(map_files[j])) return 0;
        for(int j=0;j<rule_count;j++)
            if((rules[j].action==ADD || rules[j].action==UPDATE ||
                (rules[j].action==DUMP && j<i)) && !distinct(rules[j].to)) return 0;
    }
    return 1;
}

// BFD's .gnu_debuglink contains only the basename, NUL padding to four
// bytes and a little-endian CRC32 over the complete separate debug file.
static void put32(byte *p,unsigned v);
static long make_debuglink(const char *path,byte *out,unsigned limit) {
    const char *base=path;
    for(const char *p=path;*p;p++)
        if(*p=='/' || *p=='\\' || *p==':') base=p+1;
    unsigned len=length(base),offset=(len+4)&~3u;
    if(!len || offset+4>limit) return -1;
    long n=snapshot(path,result_bytes,LIMIT);
    if(n<0) return -1;
    U32 crc=~0u;
    for(long i=0;i<n;i++) {
        crc^=result_bytes[i];
        for(unsigned j=0;j<8;j++) crc=(crc>>1)^((0u-(crc&1))&0xedb88320u);
    }
    memcpy(out,base,len);
    memset(out+len,0,offset-len);
    put32(out+offset,~crc);
    return offset+4;
}

// Take one snapshot of each payload for the entire archive.
static int load_sections(void) {
    unsigned consumed=0;
    for(int k=0;k<rule_count;k++) {
        Rule *r=rules+k;
        if(r->action!=ADD && r->action!=UPDATE) continue;
        long n=r->debuglink?make_debuglink(r->to,section_bytes+consumed,LIMIT-consumed):
                            snapshot(r->to,section_bytes+consumed,LIMIT-consumed);
        if(n<0) return 0;
        r->dump=section_bytes+consumed;
        r->size=n;
        consumed+=n;
    }
    return 1;
}

// Names for updates and dumps refer to the input. Keep dumped views in
// the immutable snapshot even when the same section is also replaced.
static const char *section_files(int coff) {
    for(int k=0;k<rule_count;k++) {
        Rule *r=rules+k;
        if(r->action<ADD) continue;
        unsigned idx=0;
        if(r->action!=ADD) {
            for(unsigned i=1;i<original_count;i++) if(same(names[i],r->name)) {
                if(idx) return "ambiguous section name";
                idx=i;
            }
            if(!idx) return "section not found";
            if(coff) {
                const byte *h=source_bytes+coff_header+40*(idx-1);
                unsigned flags=u32(h+36);
                if(flags&SCN_BSS) return "COFF section has no file contents";
                if(r->action==DUMP) {
                    r->size=u32(h+16);
                    if(!r->size) return "cannot dump an empty section";
                    r->dump=source_bytes+u32(h+20);
                    continue;
                }
                if(!selected(r->name)) return "cannot update an excluded section";
                if((flags&SCN_COMDAT) || ends(r->name,".llvm_addrsig"))
                    return "cannot replace a COMDAT or address-significance table";
                if(r->size!=u32(h+16) && ((flags&(SCN_CODE|SCN_EXEC)) || u16(h+34)))
                    return "cannot resize COFF code or a section with line numbers";
                sections[idx].size=r->size;
                payload[idx]=r->dump;
                continue;
            }
            if(sections[idx].type!=PROGBITS && sections[idx].type!=NOTE &&
               sections[idx].type!=X86_64_UNWIND)
                return "section has no editable contents";
            if(r->action==DUMP) {
                r->size=updated[idx]?prior_size[idx]:sections[idx].size;
                if(!r->size) return "cannot dump an empty section";
                r->dump=updated[idx]?source_bytes+sections[idx].offset:payload[idx];
                continue;
            }
            if(!selected(r->name)) return "cannot update an excluded section";
            if((sections[idx].flags&SHF_COMPRESSED) || starts(names[idx],".zdebug"))
                return "decompress debug sections before updating them";
            updated[idx]=1;
            prior_size[idx]=sections[idx].size;
        } else {
            // COFF input indices always identify real section headers.
            // Append new sections directly to the output header table.
            if(coff) {
                if(r->debuglink) return "debug links require ELF output";
                if(ends(r->name,".llvm_addrsig")) return "cannot add an address-significance table";
                continue;
            }
            if(sec_count==MAXSEC) return "too many sections";
            idx=sec_count++;
            names[idx]=r->name;
            sections[idx]=(Section){.type=PROGBITS,.alignment=r->debuglink?4:1};
        }
        if(sections[idx].entsize && r->size%sections[idx].entsize) return "partial section entry";
        sections[idx].size=r->size;
        payload[idx]=r->dump;
    }
    return 0;
}
static int raw_part(unsigned i) {
    Section *s=sections+i;
    return s->type!=NOBITS && s->size && (only || (s->flags&ALLOC)) &&
           i!=shstrings && i!=symtab && i!=strtab && i!=shndx && selected(names[i]);
}

// BFD's ELF loader computes the load address from the PT_LOAD physical
// address and the section's file displacement. This matters for data
// stored in ROM and copied to a different virtual address on startup.
typedef struct {
    U32 type,flags;
    U64 offset,vaddr,paddr,filesz,memsz,align;
} Segment;
// ELF32 places p_flags after p_memsz. Neither the field order nor the
// entry stride can be inferred from a truncated ELF64 program header.
typedef struct __attribute__((packed)) {
    U32 type,offset,vaddr,paddr,filesz,memsz,flags,align;
} Segment32;
_Static_assert(sizeof(Segment)==56,"ELF64 program header");
_Static_assert(sizeof(Segment32)==32,"ELF32 program header");

static Segment read_segment(unsigned index) {
    const byte *record=source_bytes+hdr.programs+index*hdr.program_size;
    if(elf32) {
        const Segment32 *s=(const Segment32 *)record;
        return (Segment){s->type,s->flags,s->offset,s->vaddr,s->paddr,s->filesz,s->memsz,s->align};
    }
    Segment p;
    memcpy(&p,record,sizeof p);
    return p;
}

static Segment *mapped_span(Segment *load,unsigned count,U64 address,U64 size) {
    unsigned low=0,high=count;
    while(low<high) {
        unsigned mid=(low+high)/2;
        if(load[mid].vaddr>address) high=mid;
        else low=mid+1;
    }
    if(!low) return 0;
    Segment *p=load+low-1;
    if(size>p->memsz || address-p->vaddr>p->memsz-size) return 0;
    return p;
}

// RELR is a stream of explicit addresses and bitmaps of the following
// word-sized slots. The stream stays in the mapped prefix. Validate sites
// without expanding it into another relocation table.
static int relr_sites(unsigned i,Segment *load,unsigned count) {
    unsigned word=elf_word(),span=(8*word-1)*word;
    U64 next=0,limit=elf32?1ull<<32:~(U64)0;
    for(unsigned j=0;j<sections[i].size;j+=word) {
        const byte *data=payload[i]+j;
        U64 value=u32(data);
        if(!elf32) value|=(U64)u32(data+4)<<32;
        if(!(value&1)) {
            if(value>limit-word || !mapped_span(load,count,value,word)) return 0;
            next=value+word;
        } else {
            if(!next || next>limit-span) return 0;
            if(!mapped_span(load,count,next,span)) {
                // The unused tail of a bitmap can extend beyond a segment.
                U64 site=next;
                for(value>>=1;value;value>>=1,site+=word)
                    if((value&1) && !mapped_span(load,count,site,word)) return 0;
            }
            next+=span;
        }
    }
    return 1;
}

static int load_addresses(void) {
    if(!hdr.program_count) return !linked_image && (!elf32 || (!hdr.programs && extract_symbol));
    unsigned count=hdr.program_count==0xffff?sections[0].info:hdr.program_count;
    unsigned stride=elf32?sizeof(Segment32):sizeof(Segment);
    if(!count || hdr.programs<hdr.header_size || hdr.program_size!=stride ||
       !fits(hdr.programs,(U64)count*stride)) return 0;
    mapped_end=hdr.programs+count*stride;
    // Reuse the binary writer's idle workspace until it initializes its
    // occupancy bitmap. PT_LOAD entries must be in virtual address order.
    Segment *load=(Segment *)new_symbols;
    unsigned n=0;
    int physical=0;
    for(unsigned i=0;i<count;i++) {
        Segment p=read_segment(i);
        if(extract_symbol && (p.type==2 || p.type==3)) return 0; // PT_DYNAMIC or PT_INTERP
        if(linked_image && p.type && p.filesz) {
            if(!fits(p.offset,p.filesz)) return 0;
            if(mapped_end<p.offset+p.filesz) mapped_end=p.offset+p.filesz;
        }
        if(p.type!=1) continue;
        if(p.filesz>p.memsz || !fits(p.offset,p.filesz) ||
           p.vaddr+p.memsz<p.vaddr || p.paddr+p.filesz<p.paddr) return 0;
        if(elf32 && (p.vaddr+p.memsz>1ull<<32 || p.paddr+p.filesz>1ull<<32)) return 0;
        if((elf32 || linked_image) && p.align>1 &&
           (!power2(p.align) || ((p.vaddr^p.offset)&(p.align-1)))) return 0;
        if(!p.memsz) continue;
        // A full table of ELF32 records can exceed the normalized workspace.
        if(n>=LIMIT/sizeof *load || (n && p.vaddr<load[n-1].vaddr+load[n-1].memsz)) return 0;
        load[n++]=p;
        if(p.paddr) physical=1;
    }
    // Some linkers leave every physical address zero. Match bfd/elf.c
    // and keep the VMAs rather than collapsing multiple segments to 0.
    // Symbol extraction validates the load map but retains virtual addresses.
    if(!n) return !linked_image && !elf32;
    if(extract_symbol) return 1;
    if(linked_image) {
        // Keep a single immutable prefix including inter-segment padding,
        // the program headers and any non-LOAD segments (notes, TLS, etc).
        // Reject interleaved metadata rather than leak stripped bytes.
        if(hdr.sections<mapped_end) return 0;
        U64 end=0;
        for(unsigned j=0;physical && j<n;j++) if(load[j].filesz) {
            if(load[j].paddr<end) return 0;
            end=load[j].paddr+load[j].filesz;
        }
    }
    for(unsigned i=1;i<(linked_image?sec_count:original_count);i++) {
        Section *s=sections+i;
        if(linked_image) {
            if(!(s->flags&ALLOC)) {
                // A zlib stream can expand to zero bytes. Its header
                // and compressed payload must still lie outside LOADs.
                if(s->type!=NOBITS && s->offset<mapped_end) {
                    Section raw;
                    elf_section(&raw,i);
                    if(raw.size) return 0;
                }
                continue;
            }
            if(!s->size) continue;
            if(relocation(s->type)) {
                // Dynamic relocation sites may reside in zero-fill RAM
                // and .rel.dyn commonly has no single target section.
                for(unsigned j=0;j<s->size/s->entsize;j++) {
                    Reloc r=elf_reloc(i,j);
                    U64 width=reloc_width((U32)r.info);
                    if(!elf32 && (U32)r.info==5) {
                        // R_X86_64_COPY uses the dynamic symbol's object size.
                        unsigned k=r.info>>32;
                        if(!k) return 0;
                        width=read_symbol(payload[s->link],k,0).size;
                    } else if(width>LIMIT) {
                        if(!elf32) return 0;
                        width=1;
                    }
                    if(width && !mapped_span(load,n,r.offset,width)) return 0;
                }
            }
            if(s->type==RELR && !relr_sites(i,load,n)) return 0;
        } else if(!(s->flags&ALLOC) || !raw_part(i)) continue;
        const Segment *p=mapped_span(load,n,s->address,s->size);
        if(!p) return 0;
        if(linked_image && s->type==NOBITS) {
            if(s->address-p->vaddr<p->filesz) return 0;
            continue;
        }
        if(s->offset<p->offset || s->offset+s->size>p->offset+p->filesz) return 0;
        if((elf32 || linked_image) && s->address-p->vaddr!=s->offset-p->offset) return 0;
        if(!linked_image && (physical || n==1)) s->address=p->paddr+(s->offset-p->offset);
    }
    return 1;
}

// BFD reverses complete groups before selecting bytes. Work from the
// original buffer so --dump-section still sees the unmodified input.
static unsigned byte_size(unsigned size) {
    if(reverse_group && size%reverse_group) {
        transform_error="section length must be divisible by --reverse-bytes";
        return LIMIT+1;
    }
    if(!stride) return size;
    unsigned tail=size%stride;
    tail=tail>lane?tail-lane:0;
    return size/stride*lane_width+(tail<lane_width?tail:lane_width);
}

static void copy_bytes(byte *dst,const byte *src,unsigned size) {
    if(!stride) {
        if(!reverse_group) memcpy(dst,src,size);
        else for(unsigned i=0;i<size;i+=reverse_group)
            for(unsigned j=reverse_group;j;j--) *dst++=src[i+j-1];
        return;
    }
    // size <= LIMIT and stride <= INT_MAX. A final incomplete lane
    // contributes only its available bytes.
    for(unsigned i=lane;i<size;i+=stride) {
        unsigned n=lane_width<size-i?lane_width:size-i;
        for(unsigned j=i;j<i+n;j++) {
            unsigned at=j;
            if(reverse_group) {
                unsigned rem=j%reverse_group;
                at=j-rem+(reverse_group-1-rem);
            }
            *dst++=src[at];
        }
    }
}

static int flatten(void) {
    // A linked image uses the divided load addresses. Unlike a plain
    // section copy, two independent lanes can land at the same offset.
    // Use the idle symbol workspace as a bitmap of written bytes.
    unsigned divisor=stride?stride:1;
    byte *occupied=(byte *)new_symbols;
    U64 base=~(U64)0;
    int any=0,positioned=hdr.type!=1;
    int explicit_layout=padding || section_edits();
    for(unsigned i=1;i<original_count;i++) {
        if(!raw_part(i)) continue;
        if(section_edits() && !place_section(names[i],sections+i)) return 0;
        if(explicit_layout && sections[i].address) positioned=1;
        if(explicit_layout && sections[i].address+sections[i].size<sections[i].address) return 0;
        unsigned n=byte_size(sections[i].size);
        if(n>LIMIT) return 0;
        any=1;
        U64 address=sections[i].address/divisor;
        if(n && address<base) base=address;
    }
    // Explicitly assigning address zero still requests placement. Do
    // not silently concatenate two sections assigned the same address.
    for(int i=0;i<address_count;i++) if(addresses[i].seen) positioned=1;
    if(!any) {
        if(!(padding && input_format==RAW && !input_size && selected(".data"))) return 0;
        if(!place_section(names[1],sections+1)) return 0;
        base=sections[1].address/divisor;
        positioned=1;
    }
    if(!positioned) base=0;
    for(unsigned i=1;i<original_count;i++) {
        Section *s=sections+i;
        if(!raw_part(i)) continue;
        unsigned n=byte_size(s->size);
        if(!n) continue;
        U64 pos=s->address/divisor-base;
        if(!positioned) {
            U64 a=s->alignment?s->alignment:1;
            if(a>LIMIT) return 0;
            pos=(used+a-1)&-a;
        }
        if(pos>LIMIT || n>LIMIT-pos) return 0;
        if((stride || explicit_layout || (elf32 && hdr.type!=1)) && positioned) {
            unsigned start=(used+7)/8,end=(pos+n+7)/8;
            if(end>start) memset(occupied+start,0,end-start);
            for(unsigned j=pos;j<pos+n;j++) {
                unsigned bit=1u<<(j%8);
                if(occupied[j/8]&bit) {
                    transform_error="overlapping binary output sections";
                    return 0;
                }
                occupied[j/8]|=bit;
            }
        }
        if(pos>used) memset(result_bytes+used,gap_byte,pos-used);
        copy_bytes(result_bytes+pos,payload[i],s->size);
        if(pos+n>used) used=pos+n;
    }
    if(pad_to>base && pad_to-base>used) {
        U64 size=pad_to-base;
        if(size>LIMIT) {
            transform_error="padded binary exceeds file limit";
            return 0;
        }
        memset(result_bytes+used,gap_byte,size-used);
        used=size;
    }
    return 1;
}

// A relocation must fit in its entirety after an update. For instance,
// an R_X86_64_PC32 still needs four bytes even if its first byte survives.
static unsigned reloc_width(U32 type) {
    if(elf32) {
        // R_386_16/PC16 and R_386_8/PC8 use narrower implicit fields.
        // Reject updates to unknown encodings instead of guessing a size.
        if(type==0 || type==40) return 0;
        if(type==20 || type==21) return 2;
        if(type==22 || type==23) return 1;
        if(type==41) return 8;
        if((type>=1 && type<=4) || (type>=6 && type<=11) ||
           (type>=14 && type<=19) || type==24 || type==28 ||
           (type>=32 && type<=39) || type==42 || type==43) return 4;
        return LIMIT+1;
    }
    switch(type) {
    case 0: case 35: return 0;
    case 14: case 15: return 1;
    case 12: case 13: return 2;
    case 2: case 3: case 4: case 9: case 10: case 11:
    case 19: case 20: case 21: case 22: case 23: case 26:
    case 32: case 34: case 41: case 42: case 43: return 4;
    case 1: case 6: case 7: case 8: case 16: case 17: case 18:
    case 24: case 25: case 27: case 28: case 29: case 30: case 31:
    case 33: case 37: case 38: return 8;
    case 36: return 16;
    default: return LIMIT+1;
    }
}
static int select_groups(void);
static int layout(void) {
    // Select data first, then its relocations. Preserve ordering even if
    // .rela.* precedes its target section in the source table.
    int any=0;
    for(unsigned i=1;i<sec_count;i++) {
        Section *s=sections+i;
        if(linked_image && (s->flags&ALLOC)) {
            new_index[i]=1;
            continue;
        }
        if(i==shndx || relocation(s->type) || s->type==GROUP || (s->type==LLVM_ADDRSIG && all)) continue;
        if(i==shstrings) new_index[i]=1;
        else if(i==symtab || i==strtab) new_index[i]=dwo!=EXTRACT_DWO && (!all || keep || add_count);
        else if(i>=original_count || selected(names[i])) {
            new_index[i]=1;
            any=1;
        }
    }
    if(only && !any) return 0;
    for(unsigned i=1;i<sec_count;i++) {
        Section *s=sections+i;
        if(relocation(s->type) && !extract_symbol && dwo!=EXTRACT_DWO && !all &&
           new_index[s->info] && !find_rule(REMOVE,names[i]))
            new_index[i]=1;
    }
    // Split DWARF is self-contained. As in BFD, do not carry the
    // original relocations, COMDAT signatures or symbols into the DWO.
    if(dwo!=EXTRACT_DWO && !select_groups()) return 0;
    unsigned n=1;
    for(unsigned i=1;i<sec_count;i++) if(new_index[i]) new_index[i]=n++;
    for(unsigned i=1;i<sec_count;i++) {
        if(!new_index[i]) continue;
        Section *out=new_sections+new_index[i];
        *out=sections[i];
        if(out->link && !(out->link=new_index[out->link])) return 0;
        if(linked_image && (out->flags&ALLOC)) {
            // Runtime relocations refer to .dynsym, not the static symbol
            // table. Keep their indices, bytes and loader addresses intact.
            if((relocation(out->type) || (out->flags&INFO_LINK)) && out->info &&
               !(out->info=new_index[out->info])) return 0;
            if(out->type==DYNSYM) {
                const Section *strings=sections+sections[i].link;
                for(unsigned j=0;j<out->size/symbol_size();j++) {
                    Symbol v=read_symbol(payload[i],j,elf32);
                    unsigned k=v.index;
                    if(v.name>=strings->size || (k && k!=ABS && k!=COMMON &&
                       (k>=sec_count || k>=LORESERVE || new_index[k]!=k ||
                        !(sections[k].flags&ALLOC)))) return 0;
                }
            }
            continue;
        }
        if(out->type==GROUP) {
            out->size=4;
            for(unsigned j=4;j<sections[i].size;j+=4)
                if(new_index[u32(payload[i]+j)]) out->size+=4;
        }
        if(relocation(out->type)) {
            if(transform() && out->size) {
                transform_error="cannot transform bytes with retained relocations";
                return 0;
            }
            unsigned target=out->info;
            U64 size=updated[target]?sections[target].size:prior_size[target];
            out->info=new_index[target];
            for(unsigned j=0;j<out->size/out->entsize;j++) {
                Reloc r=elf_reloc(i,j);
                U64 index=r.info>>32;
                U64 offset=relocation_offset(r,target);
                if(index>=symcount || offset>=size) return 0;
                if(updated[target]) {
                    unsigned width=reloc_width((U32)r.info);
                    if(offset>=prior_size[target] || width>size-offset ||
                       width>prior_size[target]-offset) return 0;
                }
                required[index]=1;
            }
        }
        const Rule *rename=i<original_count?find_rule(RENAME,names[i]):0;
        const Rule *flags=find_rule(FLAGS,names[i]);
        if(((out->flags&SHF_COMPRESSED) || starts(names[i],".zdebug")) &&
           (transform() || flags || (rename && rename->flags>=0))) return 0;
        if(rename || flags) {
            const Rule *attr=flags?flags:rename;
            if(attr->coff_flags&SCN_COFF_ONLY) {
                transform_error="debug, share and noload flags require COFF output";
                return 0;
            }
            if(out->type!=PROGBITS && out->type!=NOBITS &&
               (out->type!=GROUP || flags || rename->flags>=0)) return 0;
            if(rename) {
                names[i]=rename->to;
                if(rename->flags>=0) out->flags=rename->flags;
            }
            if(flags) out->flags=flags->flags;
        }
        // Match BFD's group fixup. Removing a group keeps its live members
        // as ordinary sections. Flag edits cannot invent or lose ownership.
        if(group_of[i]) {
            if(new_index[group_of[i]]) out->flags|=SHF_GROUP;
            else out->flags&=~(U64)SHF_GROUP;
        }
        // A separate debug object retains all section identities, sizes,
        // symbols and relocation records, but does not duplicate loadable
        // bytes. Allocated notes (including build IDs) retain contents.
        if(debug_only && !flags && (out->flags&ALLOC) &&
           (out->type==PROGBITS || out->type==X86_64_UNWIND || pointer_array(out->type)))
            out->type=NOBITS;
        // Keep ELF relocations and symbol values section-relative.
        // Address rules refer to the input name even after renaming.
        if(section_edits() && i<original_count && i!=symtab && i!=strtab && i!=shstrings &&
           out->type!=GROUP && !relocation(out->type) && out->type!=LLVM_ADDRSIG &&
           !place_section(rename?rename->name:names[i],out)) return 0;
        // Keep the sections that give each symbol its identity and rebuild
        // their structural tables. Only input contents disappear. An added
        // section still carries its own bytes, as in BFD's setup_section.
        if(extract_symbol && i<original_count && i!=symtab && i!=strtab && i!=shstrings &&
           i!=shndx && out->type!=GROUP) {
            out->size=0;
            out->flags&=~(U64)SHF_COMPRESSED;
        }
        if((transform() || padding) && out->type==PROGBITS && i<original_count) {
            out->size=byte_size(out->size);
            if(pad_to>out->address && pad_to-out->address>out->size)
                out->size=pad_to-out->address;
            if(out->size>LIMIT || (out->entsize && out->size%out->entsize)) return 0;
            if(input_format==RAW)
                resource_sym[2].value=resource_sym[3].value=out->size;
        }
    }
    return n;
}

static int reserve(U64 n,U64 align) {
    if(!align) align=1;
    if(align>LIMIT) return -1;
    unsigned pos=(used+align-1)&-align;
    if(pos>LIMIT || n>LIMIT-pos) return -1;
    memset(result_bytes+used,0,pos-used);
    used=pos+n;
    return pos;
}
static int add_string(const char *s) {
    unsigned n=length(s)+1;
    int p=reserve(n,1);
    if(p>=0) memcpy(result_bytes+p,s,n);
    return p;
}
// BFD setup_section tests input allocation, even if the user changes
// flags or renames the output. The specific prefix replaces the general
// one, including an explicitly empty --prefix-alloc-sections=.
static const char *prefix_for(unsigned i) {
    if(i>=original_count || i==shstrings || i==symtab || i==strtab || i==shndx) return 0;
    return alloc_prefix && (sections[i].flags&ALLOC)?alloc_prefix:section_prefix;
}
static int add_prefixed(const char *prefix,const char *name) {
    if(!prefix || !*prefix) return add_string(name);
    unsigned n=length(prefix);
    int pos=reserve(n,1);
    if(pos<0 || add_string(name)<0) return -1;
    memcpy(result_bytes+pos,prefix,n);
    return pos;
}
// GNU filter_symbols applies the prefix after renaming, then compares
// selection and binding rules with the resulting name. A null spelling
// belongs to a nameless record and must keep string index zero.
static const char *output_name(const char *name) {
    if(!name || !*name) return name;
    const Rule *change=find_rule(REDEFINE,name);
    if(change) name=change->to;
    if(!symbol_prefix) return name;
    unsigned n=length(name)+1;
    if(n>LIMIT-prefix_len) return 0;
    memcpy(name_buffer+prefix_len,name,n);
    return name_buffer;
}

// Reject a new collision with a retained, unchanged name. A simultaneous
// swap is valid because neither original name remains occupied. A common
// prefix preserves equality, so compare spellings before adding it.
static int reserve_name(const char *original) {
    if(!renaming || !*original) return 1;
    Rule *r=find_rule(REDEFINE,original);
    if(r) {
        r->matched=1;
        name_conflict=r->occupied;
    } else for(int i=0;i<rule_count;i++) {
        r=rules+i;
        if(r->action==REDEFINE && same(r->to,original)) {
            r->occupied=1;
            name_conflict=r->matched;
            break;
        }
    }
    return !name_conflict;
}
static const char *symbol_name(unsigned i) {
    return input_format==RAW ? resource_name[i] :
           (const char *)payload[strtab]+object_symbol(i).name;
}

// GNU objcopy drops empty groups and groups whose signature is explicitly
// stripped. Otherwise the signature is needed even for a local symbol with
// no relocation references. A local signature can be defined in .group.
static int select_groups(void) {
    for(unsigned i=1;i<original_count;i++) {
        const Section *s=sections+i;
        if(s->type!=GROUP || !selected(names[i])) continue;
        unsigned k=symbol_section(s->info);
        if(k && k<sec_count && k!=i && !new_index[k]) continue;
        const char *name=output_name(symbol_name(s->info));
        if(!name) return 0;
        if(find_rule(DROP,name) || (all && !find_rule(KEEP,name))) continue;
        for(unsigned j=4;j<s->size;j+=4) {
            if(!new_index[u32(payload[i]+j)]) continue;
            new_index[i]=1;
            required[s->info]=1;
            break;
        }
    }
    return 1;
}

static unsigned symbol_binding(const Symbol *s,const char *name) {
    unsigned binding=s->info>>4,type=s->info&15,visibility=s->other&3;
    // The BFD ELF reader does not mark undefined or COMMON references
    // as BSF_GLOBAL. File and section entries stay local.
    if(!s->index || s->index==COMMON || type==STT_FILE || type==STT_SECTION)
        return binding;
    if(binding==STB_LOCAL)
        return find_rule(GLOBALIZE,name)?STB_GLOBAL:STB_LOCAL;
    if(binding==STB_GLOBAL || binding==STB_WEAK) {
        if(find_rule(LOCALIZE,name) || (keep_global && !find_rule(KEEP_GLOBAL,name)) ||
           (localize_hidden && (visibility==1 || visibility==2))) return STB_LOCAL;
        if(weaken_all || find_rule(WEAKEN,name)) return STB_WEAK;
    }
    return binding;
}

// A stripped input can have no symbol table at all. A previously unused
// high section can acquire its first symbol, so also reserve a SHNDX slot
// when the output may cross SHN_LORESERVE. Emit it only when needed.
static int prepare_additions(void) {
    static const Symbol zero;
    if(!symtab) {
        // A stripped fasm2 file can still use .strtab as its shstrtab.
        // Restore that shared layout instead of adding a duplicate name.
        int shared=same(names[shstrings],".strtab");
        if(sec_count>MAXSEC-(shared?1:2)) return 0;
        symtab=sec_count++;
        strtab=shared?shstrings:sec_count++;
        symcount=1;
        sections[symtab]=(Section){.type=SYMTAB,.size=symbol_size(),.info=1,.link=strtab,.alignment=elf_word(),.entsize=symbol_size()};
        names[symtab]=".symtab";
        payload[symtab]=(const byte *)&zero;
        if(!shared) {
            sections[strtab]=(Section){.type=STRTAB,.alignment=1};
            names[strtab]=".strtab";
            payload[strtab]=(const byte *)"";
        }
    }
    if(!shndx && sec_count>LORESERVE) {
        if(sec_count==MAXSEC) return 0;
        shndx=sec_count++;
        names[shndx]=".symtab_shndx";
        sections[shndx]=(Section){.type=SYMTAB_SHNDX,.link=symtab,.alignment=4,.entsize=4};
        payload[shndx]=0;
    }
    return symcount+add_count<=LIMIT/sizeof(Symbol);
}

static int resolve_additions(void) {
    for(unsigned j=0;j<add_count;j++) {
        Addition *a=additions+j;
        a->anchor=a->before?0:symcount;
        a->index=0;
        if(!a->section) continue;
        for(unsigned i=1;i<sec_count;i++) {
            if(!new_index[i]) continue;
            const char *prefix=prefix_for(i);
            const char *name=a->section;
            if(prefix) {
                if(!starts(name,prefix)) continue;
                name+=length(prefix);
            }
            if(!same(names[i],name)) continue;
            const Section *s=new_sections+new_index[i];
            if(a->index || (s->type!=PROGBITS && s->type!=NOBITS && s->type!=NOTE &&
               s->type!=X86_64_UNWIND && !pointer_array(s->type)) || a->value>s->size) {
                add_error="ambiguous or invalid added symbol section or offset";
                return 0;
            }
            a->index=new_index[i];
        }
        if(!a->index) { add_error="added symbol section not found"; return 0; }
    }
    return 1;
}

static int assign_symbols(unsigned *count) {
    if(!symtab || !new_index[symtab]) return 1;
    if(add_count && !resolve_additions()) return 0;
    Section *syms=new_sections+new_index[symtab],*str=new_sections+new_index[strtab];
    unsigned first=1;
    sym_index[0]=0;
    memset(new_symbols,0,sizeof(Symbol));
    str->offset=used;
    if(add_string("")<0) return 0;

    // First filter by original binding and section liveness. Use the index
    // vector to remember the requested binding plus one, or zero if dropped.
    for(unsigned i=1;i<symcount;i++) {
        Symbol symbol=object_symbol(i);
        const Symbol *s=&symbol;
        const char *original=symbol_name(i);
        const char *name=output_name(original);
        if(!name) return 0;
        int local=(s->info>>4)==STB_LOCAL,file=(s->info&15)==STT_FILE;
        int discard=all || (local && locals) || (unused && (local || !s->index)) ||
            (local && temporary && (starts(name,".L") || starts(name,"L$"))) ||
            (debug && (file || (local && starts(name,".k64.line.")))) ||
            find_rule(DROP_UNUSED,name);
        if(required[i]) discard=0;
        if(find_rule(DROP,name)) {
            if(required[i]) return 0;
            discard=1;
        }
        if((keep_files && file) || find_rule(KEEP,name)) discard=0;
        unsigned section=symbol_section(i);
        if(section && !new_index[section]) discard=1;
        if(discard && required[i]) return 0;
        if(!discard && !reserve_name(original)) return 0;
        for(unsigned j=0;j<add_count;j++) {
            Addition *a=additions+j;
            if(!discard && same(name,a->name)) {
                add_error="added symbol already defined";
                return 0;
            }
            if(!a->anchor && same(original,a->before)) a->anchor=i;
        }
        sym_index[i]=discard?0:1+symbol_binding(s,name);
        if(sym_index[i]==1+STB_LOCAL) first++;
    }
    for(unsigned j=0;j<add_count;j++) {
        if(!additions[j].anchor) { add_error="before symbol not found"; return 0; }
        if((additions[j].info>>4)==STB_LOCAL) first++;
    }

    // Stable partition. sh_info is the index of the first non-local symbol,
    // even when every retained definition has become local. Only after this
    // pass may emit_elf use sym_index to rewrite the high half of r_info.
    unsigned local=1,external=first,extended=0;
    for(unsigned i=1;i<=symcount;i++) {
        for(unsigned j=0;j<add_count;j++) {
            Addition *a=additions+j;
            if(a->anchor!=i) continue;
            int off=add_string(a->name);
            if(off<0) return 0;
            unsigned k=a->index;
            if(k>=LORESERVE) { k=XINDEX; extended=1; }
            a->output=(a->info>>4)==STB_LOCAL?local++:external++;
            new_symbols[a->output]=(Symbol){.name=off-str->offset,.info=a->info,
                .index=k?k:ABS,.value=a->value};
        }
        if(i==symcount || !sym_index[i]) continue;
        Symbol v=object_symbol(i);
        unsigned binding=sym_index[i]-1;
        v.info=(binding<<4)|(v.info&15);
        unsigned section=symbol_section(i);
        if(section) {
            unsigned k=new_index[section];
            if(k>=LORESERVE) { v.index=XINDEX; extended=1; }
            else v.index=k;
        }
        const char *name=output_name(symbol_name(i));
        if(!name) return 0;
        int off=*name?add_string(name):(int)str->offset;
        if(off<0) return 0;
        v.name=off-str->offset;
        unsigned pos=binding==STB_LOCAL?local++:external++;
        new_symbols[pos]=v;
        sym_index[i]=pos;
    }
    str->size=used-str->offset;
    syms->size=external*symbol_size();
    syms->info=first;
    // Rebuild SHNDX last, omitting it when no symbol needs the escape.
    if(extended) {
        if(!shndx || *count>=sec_count) return 0;
        new_index[shndx]=(*count)++;
        new_sections[new_index[shndx]]=(Section){.type=SYMTAB_SHNDX,
            .link=new_index[symtab],.size=4ull*external,.alignment=4,.entsize=4};
    }
    return 1;
}

// RFC 1950/1951. One fixed-Huffman block with a bounded 32 KiB LZ77
// window. Stop as soon as the encoded bytes would cease saving space.
typedef struct { byte *pos,*end; unsigned bits,count; } BitWriter;

static int send_bits(BitWriter *w,unsigned bits,unsigned n) {
    w->bits|=bits<<w->count;
    w->count+=n;
    while(w->count>=8) {
        if(w->pos==w->end) return 0;
        *w->pos++=w->bits;
        w->bits>>=8;
        w->count-=8;
    }
    return 1;
}

// Only Huffman codes travel most-significant bit first.
static int send_code(BitWriter *w,unsigned bits,unsigned n) {
    unsigned reverse=0;
    for(unsigned i=0;i<n;i++,bits>>=1) reverse=reverse*2+(bits&1);
    return send_bits(w,reverse,n);
}

static int send_literal(BitWriter *w,unsigned c) {
    if(c<144) return send_code(w,48+c,8);
    if(c<256) return send_code(w,400+c-144,9);
    if(c<280) return send_code(w,c-256,7);
    return send_code(w,192+c-280,8);
}

static int send_match(BitWriter *w,unsigned length,unsigned distance) {
    static const U16 lengths[]={3,4,5,6,7,8,9,10,11,13,15,17,19,23,27,
        31,35,43,51,59,67,83,99,115,131,163,195,227,258};
    static const U16 distances[]={1,2,3,4,5,7,9,13,17,25,33,49,65,97,
        129,193,257,385,513,769,1025,1537,2049,3073,4097,6145,8193,
        12289,16385,24577};
    unsigned l=0,d=0;
    while(l<28 && lengths[l+1]<=length) l++;
    while(d<29 && distances[d+1]<=distance) d++;
    return send_literal(w,257+l) &&
           send_bits(w,length-lengths[l],l<8 || l==28?0:l/4-1) &&
           send_code(w,d,5) && send_bits(w,distance-distances[d],d<4?0:d/2-1);
}

static unsigned encode_zlib(byte *out,unsigned capacity,const byte *in,unsigned n) {
    static unsigned latest[16384];
    if(capacity<8) return 0;
    unsigned slots=256;
    while(slots<16384 && slots<n) slots*=2;
    memset(latest,0,slots*sizeof(unsigned));
    out[0]=0x78;
    out[1]=1;
    BitWriter w={out+2,out+capacity-4,0,0};
    if(!send_bits(&w,3,3)) return 0;
    for(unsigned i=0;i<n;) {
        unsigned match=0,distance=0;
        if(n-i>=3) {
            unsigned key=in[i] | in[i+1]<<8 | in[i+2]<<16;
            unsigned hash=((key*0x9e3779b1u)>>8)&(slots-1);
            unsigned prev=latest[hash];
            latest[hash]=i+1;
            if(prev && i+1-prev<=32768) {
                distance=i+1-prev;
                while(match<258 && match<n-i && in[i+match]==in[i-distance+match]) match++;
            }
        }
        if(match>=3) {
            if(!send_match(&w,match,distance)) return 0;
            i+=match;
        } else if(!send_literal(&w,in[i++])) return 0;
    }
    if(!send_literal(&w,256) || !send_bits(&w,0,(-w.count)&7)) return 0;
    unsigned a=1,b=0;
    for(unsigned i=0;i<n;i++) {
        a+=in[i];
        if(a>=65521) a-=65521;
        b+=a;
        if(b>=65521) b-=65521;
    }
    *w.pos++=b>>8;
    *w.pos++=b;
    *w.pos++=a>>8;
    *w.pos++=a;
    return w.pos-out;
}

static int pack_debug_sections(void) {
    static byte *packed;
    int gnu=debug_mode==DEBUG_GNU;
    unsigned header=gnu || elf32?12:24,pos=0;
    for(unsigned i=1;i<original_count;i++) {
        if(!new_index[i]) continue;
        Section *s=new_sections+new_index[i];
        if(s->type!=PROGBITS || (s->flags&ALLOC) || !starts(names[i],".debug") ||
           s->size<=header+8) continue;
        if(!packed) packed=workspace(LIMIT);
        if(!packed || LIMIT-pos<header+8) return 0;
        byte *p=packed+pos;
        unsigned n=s->size,z;
        Section orig;
        elf_section(&orig,i);
        // debug_contents already validated this stream. BFD reuses it
        // across header conversions unless the new framing would grow it
        // beyond the logical section size.
        const char *name=(const char *)payload[shstrings]+orig.name;
        if((orig.flags&SHF_COMPRESSED) || starts(name,".zdebug")) {
            unsigned old=(orig.flags&SHF_COMPRESSED) && !elf32?24:12;
            if(orig.size<old || payload[i]==source_bytes+orig.offset) return 0;
            z=orig.size-old;
            if(header+z>n) continue;
            if(z>LIMIT-pos-header) return 0;
            memcpy(p+header,source_bytes+orig.offset+old,z);
        } else {
            unsigned cap=n-1<LIMIT-pos?n-1:LIMIT-pos;
            z=encode_zlib(p+header,cap-header,payload[i],n);
            if(!z) continue;
        }
        s->size=header+z;
        payload[i]=p;
        pos+=header+z;
        if(gnu) {
            memcpy(p,"ZLIB",4);
            for(unsigned j=0;j<8;j++) p[11-j]=(U64)n>>(8*j);
            unsigned size=length(names[i])+2;
            if(size>LIMIT-pos) return 0;
            char *tag=(char *)packed+pos;
            tag[0]='.';
            tag[1]='z';
            memcpy(tag+2,names[i]+1,size-2);
            names[i]=tag;
            pos+=size;
        } else {
            put32(p,1);
            if(elf32) {
                put32(p+4,n);
                put32(p+8,s->alignment);
            } else {
                put32(p+4,0);
                put32(p+8,n);
                put32(p+12,0);
                put32(p+16,s->alignment);
                put32(p+20,s->alignment>>32);
            }
            s->flags|=SHF_COMPRESSED;
            s->alignment=elf_word();
        }
    }
    return 1;
}

// Return false before publication when an address adjustment or a
// newly added absolute symbol would silently wrap in an i386 object.
static int write_elf32(unsigned count) {
    if(hdr.entry>>32) return 0;
    Header32 e={{0},hdr.type,hdr.machine,hdr.version,hdr.entry,hdr.programs,hdr.sections,
                hdr.flags,hdr.header_size,hdr.program_size,hdr.program_count,
                hdr.section_size,hdr.count,hdr.names};
    memcpy(e.ident,hdr.ident,sizeof e.ident);
    memcpy(result_bytes,&e,sizeof e);
    Section32 *table=(Section32 *)(result_bytes+hdr.sections);
    for(unsigned i=0;i<count;i++) {
        const Section *s=new_sections+i;
        if((s->flags|s->address|s->offset|s->size|s->alignment|s->entsize)>>32) return 0;
        table[i]=(Section32){s->name,s->type,s->flags,s->address,s->offset,s->size,
                            s->link,s->info,s->alignment,s->entsize};
    }
    return 1;
}

// Only p_offset and p_filesz change. In particular, the i386 p_flags is
// near the end of the record, in a different position than in ELF64.
static int debug_extent(unsigned index,const Segment *p) {
    byte *record=result_bytes+hdr.programs+index*hdr.program_size;
    U64 offset=p->offset;
    if(!p->filesz) {
        // Keep load alignment without duplicating the holes between the
        // original code and data segments.
        offset=p->type==1 && p->align>1?p->vaddr&(p->align-1):0;
        if(offset>used) {
            unsigned start=used;
            if(reserve(offset-start,1)<0) return 0;
            memset(result_bytes+start,0,used-start);
        }
    }
    if(elf32) {
        if((offset|p->filesz)>>32) return 0;
        Segment32 *s=(Segment32 *)record;
        s->offset=offset;
        s->filesz=p->filesz;
    } else {
        Segment *s=(Segment *)record;
        s->offset=offset;
        s->filesz=p->filesz;
    }
    return 1;
}

// BFD setup_section turns every allocated non-note section into a
// placeholder for --only-keep-debug. Keep the virtual layout for address
// lookups but build a fresh prefix: copying the original prefix would
// leave all the code and data present even after changing sh_type.
static int debug_image(void) {
    enum { LOAD=1, PHDR=6, PT_NOTE=4, GNU_PROPERTY=0x6474e553 };
    unsigned count=hdr.program_count==XINDEX?sections[0].info:hdr.program_count;
    // The class-specific stride and the complete input range have already
    // been checked by load_addresses, including an extended e_phnum.
    unsigned bytes=count*hdr.program_size,headers=hdr.programs+bytes,end=headers;
    if(hdr.programs&(elf_word()-1)) return 0;
    for(unsigned i=1;i<sec_count;i++) {
        const Section *s=sections+i;
        if(!(s->flags&ALLOC) || s->type!=NOTE || !s->size) continue;
        if(s->offset<headers && s->offset+s->size>hdr.programs) return 0;
        if(s->offset+s->size>end) end=s->offset+s->size;
    }
    if(end>mapped_end || reserve(end,1)<0) return 0;
    memset(result_bytes,0,end);
    memcpy(result_bytes+hdr.programs,source_bytes+hdr.programs,bytes);
    // Reuse the idle symbol buffer as a sorted index of nonempty LOADs.
    // Only the scratch records use flags as a program-header index.
    Segment *load=(Segment *)new_symbols;
    unsigned n=0;
    for(unsigned j=0;j<count;j++) {
        Segment p=read_segment(j);
        if(p.type==LOAD) {
            if(p.offset>=headers) p.filesz=0;
            else if(p.filesz>headers-p.offset) p.filesz=headers-p.offset;
            if(p.memsz) {
                if(n>=LIMIT/sizeof *load) return 0;
                load[n]=p;
                load[n++].flags=j;
                continue; // include any allocated notes before writing
            }
        } else if(p.type==PHDR) {
            if(p.offset<hdr.programs || p.offset>headers || p.filesz>headers-p.offset) return 0;
        } else if(p.type==PT_NOTE || p.type==GNU_PROPERTY) {
            if(p.filesz && (p.offset>end || p.filesz>end-p.offset)) return 0;
        } else p.filesz=0;
        if(!debug_extent(j,&p)) return 0;
    }
    for(unsigned i=1;i<sec_count;i++) {
        if(!(sections[i].flags&ALLOC)) continue;
        Section *out=new_sections+new_index[i];
        if(out->type!=NOTE) {
            out->type=NOBITS;
            out->offset=out->alignment?end&-out->alignment:end;
        } else if(out->size) {
            Segment *owner=mapped_span(load,n,out->address,out->size);
            if(!owner) return 0;
            U64 span=out->offset-owner->offset+out->size;
            if(span>owner->filesz) owner->filesz=span;
            memcpy(result_bytes+out->offset,payload[i],out->size);
        }
    }
    for(unsigned j=0;j<n;j++) if(!debug_extent(load[j].flags,load+j)) return 0;
    return 1;
}

static int emit_elf(void) {
    unsigned n=layout();
    if(!n) return 0;
    if(linked_image && debug_only) {
        if(!debug_image()) return 0;
    } else {
        if(reserve(linked_image?mapped_end:hdr.header_size,1)<0) return 0;
        if(linked_image) memcpy(result_bytes,source_bytes,mapped_end);
    }
    if(linked_image && hdr.program_count==XINDEX) new_sections[0].info=sections[0].info;
    if(!assign_symbols(&n)) return 0;
    if(debug_mode>=DEBUG_GABI && !pack_debug_sections()) return 0;
    // Interleaving changes offsets, unlike a fixed-size byte reversal.
    // Only binary input has a known start/end/size symbol convention.
    if(stride && input_format!=RAW && new_index[symtab] && new_sections[new_index[symtab]].size>symbol_size()) {
        transform_error="cannot interleave with retained symbols";
        return 0;
    }
    Section *shstr=new_sections+new_index[shstrings];
    // fasm2 shares a single string table between the symbols and the
    // section names. Append to its existing strings before writing data.
    if(shstrings!=strtab || !new_index[symtab]) {
        shstr->offset=used;
        if(add_string("")<0) return 0;
    }
    for(unsigned i=1;i<sec_count;i++) {
        unsigned k=new_index[i];
        if(!k) continue;
        // BFD synthesizes relocation names from the final target name. The
        // relocation table itself usually lacks the target's ALLOC bit.
        unsigned target=relocation(sections[i].type) && !(linked_image && (sections[i].flags&ALLOC))?
                        sections[i].info:i;
        const char *prefix=prefix_for(target);
        int p;
        if(target!=i && ((prefix && *prefix) ||
           (debug_mode && (starts(names[target],".zdebug") ||
                           starts((const char *)payload[shstrings]+sections[target].name,".zdebug"))) ||
           find_rule(RENAME,(const char *)payload[shstrings]+sections[target].name))) {
            unsigned len=sections[i].type==REL?4:5;
            p=reserve(len,1);
            if(p<0) return 0;
            memcpy(result_bytes+p,".rela",len);
            if(add_prefixed(prefix,names[target])<0) return 0;
        } else p=add_prefixed(prefix,names[i]);
        if(p<0) return 0;
        // Additions follow input sections. Compare their final names,
        // including rebuilt .rela.* labels and prior additions.
        if(i>=original_count) {
            if(i!=shndx && new_index[shndx] && same(names[i],names[shndx])) return 0;
            for(unsigned j=1;j<k;j++)
                if(same(names[i],(char *)result_bytes+shstr->offset+new_sections[j].name))
                    return 0;
        }
        new_sections[k].name=p-shstr->offset;
    }
    shstr->size=used-shstr->offset;
    for(unsigned i=1;i<sec_count;i++) {
        unsigned k=new_index[i];
        if(!k || i==strtab || i==shstrings) continue;
        Section *s=new_sections+k;
        if(linked_image && (s->flags&ALLOC)) continue;
        int pos=reserve(s->type==NOBITS || s->type==LLVM_ADDRSIG?0:s->size,s->alignment);
        if(pos<0) return 0;
        s->offset=pos;
        byte *data=result_bytes+pos;
        if(i==symtab) {
            if(!elf32) memcpy(data,new_symbols,s->size);
            else {
                Symbol32 *table=(Symbol32 *)data;
                for(unsigned j=0;j<s->size/sizeof(Symbol32);j++) {
                    const Symbol *v=new_symbols+j;
                    if((v->value|v->size)>>32) return 0;
                    table[j]=(Symbol32){v->name,v->value,v->size,v->info,v->other,v->index};
                }
            }
        } else if(i==shndx) {
            // Apply both permutations. The parallel table has one word
            // per output symbol, zero for every ordinary or special index.
            memset(data,0,s->size);
            for(unsigned j=1;j<symcount;j++) {
                unsigned pos=sym_index[j];
                if(pos && new_symbols[pos].index==XINDEX)
                    put32(data+4*pos,new_index[symbol_section(j)]);
            }
            for(unsigned j=0;j<add_count;j++)
                if(additions[j].index>=LORESERVE)
                    put32(data+4*additions[j].output,additions[j].index);
        } else if(relocation(s->type)) {
            memcpy(data,payload[i],s->size);
            for(unsigned j=0;j<s->size/s->entsize;j++) {
                Reloc r=elf_reloc(i,j);
                unsigned index=sym_index[r.info>>32];
                byte *p=data+j*s->entsize;
                if(elf32) put32(p+4,(index<<8)|(r.info&255));
                else put32(p+12,index);
            }
        } else if(s->type==GROUP) {
            // sh_link follows the section map. sh_info instead names the
            // signature in the reordered symbol table.
            s->info=sym_index[s->info];
            if(!s->info) return 0;
            memcpy(data,payload[i],4);
            unsigned offset=4;
            for(unsigned j=4;j<sections[i].size;j+=4) {
                unsigned member=new_index[u32(payload[i]+j)];
                if(!member) continue;
                put32(data+offset,member);
                offset+=4;
            }
            if(offset!=s->size) return 0;
        } else if(s->type==LLVM_ADDRSIG) {
            // Local/global reordering and stripping can change both the
            // index and its encoded length. Omit discarded symbols.
            const byte *p=payload[i],*end=p+s->size;
            while(p<end) {
                unsigned k=sym_index[addrsig_next(&p,end)];
                while(k) {
                    int at=reserve(1,1);
                    if(at<0) return 0;
                    result_bytes[at]=(k&127)|(k>=128?128:0);
                    k>>=7;
                }
            }
            s->size=used-pos;
        } else if((transform() || padding) && s->type==PROGBITS && i<original_count) {
            copy_bytes(data,payload[i],sections[i].size);
            unsigned n=byte_size(sections[i].size);
            if(n<s->size) memset(data+n,gap_byte,s->size-n);
        } else if(s->type!=NOBITS) memcpy(data,payload[i],s->size);
    }
    int pos=reserve(n*hdr.section_size,elf_word());
    if(pos<0) return 0;
    hdr.sections=pos;
    unsigned strings_index=new_index[shstrings];
    hdr.names=strings_index>=LORESERVE?XINDEX:strings_index;
    if(hdr.names==XINDEX) new_sections[0].link=strings_index;
    hdr.count=n>=LORESERVE?0:n;
    if(!hdr.count) new_sections[0].size=n;
    if(elf32) return write_elf32(n);
    memcpy(result_bytes,&hdr,64);
    memcpy(result_bytes+pos,new_sections,n*64);
    return 1;
}

// Rebuild x86 COFF records instead of copying obsolete file offsets.
// Keep section symbols used by relocations, including their auxiliary
// section definitions. Reject unsupported auxiliary records before commit.
static void put16(byte *p,unsigned v) { p[0]=v; p[1]=v>>8; }
static void put32(byte *p,unsigned v) { put16(p,v); put16(p+2,v>>16); }
static byte *coff_section(unsigned i) { return result_bytes+coff_header+40*(coff_index[i]-1); }
static const char *coff_symbol(const byte *sym,const byte *strings,unsigned size,char *short_name) {
    if(u32(sym)) {
        memcpy(short_name,sym,8);
        short_name[8]=0;
        return short_name;
    }
    unsigned off=u32(sym+4);
    if(off<4 || off>=size) return 0;
    return (const char *)strings+off;
}
static int coff_put_name(byte *field,const char *prefix,const char *name,unsigned base,int sec) {
    unsigned pre=prefix?length(prefix):0,n=length(name);
    memset(field,0,8);
    if(sec && short_coff_sections) {
        // BFD copies up to SCNNMLEN bytes of the final section spelling.
        // A literal slash would instead be parsed as a /decimal reference.
        if((pre?*prefix:*name)=='/') {
            transform_error="cannot encode a leading slash in a short COFF section name";
            return 0;
        }
        if(pre>8) pre=8;
        if(n>8-pre) n=8-pre;
        if(pre) memcpy(field,prefix,pre);
        if(n) memcpy(field+pre,name,n);
        return 1;
    }
    // A leading slash in a section header denotes a string table offset.
    if(pre+n<=8 && (!sec || (pre?*prefix:*name)!='/')) {
        if(pre) memcpy(field,prefix,pre);
        memcpy(field+pre,name,n);
    } else {
        int p=add_prefixed(prefix,name);
        if(p<0) return 0;
        unsigned offset=p-base;
        if(sec) {
            unsigned digits=1;
            for(unsigned i=offset;i>=10;i/=10) digits++;
            if(digits>7) return 0;
            *field='/';
            while(digits) { field[digits--]='0'+offset%10; offset/=10; }
        } else put32(field+4,offset);
    }
    return 1;
}
static unsigned coff_sec(const byte *s,unsigned width) {
    return width==20?u32(s+12):u16(s+12);
}

// The SDK's libsound Makefile.tcc archives MS COFF objects and then uses
// objcopy -O elf32-i386 --redefine-syms=symbols on the entire archive.
// Normalize one member at a time. The existing ELF reader/writer handles
// option processing, local/global ordering and all final index changes.
static int coff32_image(void) {
    unsigned width=coff_width,dir=width==20?48:8;
    if(hdr.machine!=COFF_I386 || hdr.type!=1 || original_count>=LORESERVE-3 ||
       (width==18 && (u16(source_bytes+16) || (u16(source_bytes+18)&0x2002)))) return 0;
    unsigned head=coff_header+40*(original_count-1);
    unsigned off=u32(source_bytes+dir),count=u32(source_bytes+dir+4),len=0;
    if(count>=LIMIT/sizeof(Symbol) || (!off && count) || !fits(off,width*count)) return 0;
    const byte *table=source_bytes+off,*strings=table+width*count;
    if(off) {
        if(off<head || !fits(off,width*count+4)) return 0;
        len=u32(strings);
        if(len<4 || !fits(off+width*count,len) || (len>4 && strings[len-1])) return 0;
    }
    unsigned n=original_count;
    for(unsigned i=1;i<original_count;i++) {
        const byte *s=source_bytes+coff_header+40*(i-1);
        if(u16(s+32)) coff_index[i]=n++;
    }
    unsigned syms=n++,str=n++,shstr=n++;
    if(n>=LORESERVE || reserve(sizeof(Header32)+n*sizeof(Section32),1)<0) return 0;
    memset(result_bytes,0,used);
    Header32 *e=(Header32 *)result_bytes;
    memcpy(e->ident,"\177ELF\1\1\1",7);
    e->type=1; e->machine=3; e->version=1;
    e->sections=e->header_size=sizeof(Header32);
    e->section_size=sizeof(Section32);
    e->count=n; e->names=shstr;
    Section32 *out=(Section32 *)(result_bytes+e->sections);
    unsigned base=used;
    if(add_string("")<0) return 0;
    for(unsigned i=1;i<original_count;i++) {
        const byte *s=source_bytes+coff_header+40*(i-1);
        unsigned flags=u32(s+36);
        int bss=!!(flags&SCN_BSS);
        // Section-relative addresses only. Do not silently reinterpret
        // COMDATs, linker directives, TLS templates or CodeView as data.
        if(!*names[i] || sections[i].address || u32(s+8) || u32(s+28) || u16(s+34) ||
           (flags&~(SCN_CODE|SCN_DATA|SCN_BSS|SCN_EXEC|SCN_READ|SCN_WRITE|
                    RELOC_OVERFLOW|0xf00000u)) || ((flags>>20)&15)==15 ||
           !(flags&(SCN_CODE|SCN_DATA|SCN_BSS)) || (bss && u32(s+20)) ||
           starts(names[i],".tls") || starts(names[i],".debug") || starts(names[i],".zdebug"))
            return 0;
        int p=add_string(names[i]);
        if(p<0) return 0;
        out[i]=(Section32){.name=p-base,.type=bss?NOBITS:PROGBITS,.size=sections[i].size,
            .flags=ALLOC | (flags&SCN_WRITE?WRITE:0) | (flags&(SCN_EXEC|SCN_CODE)?EXEC:0),
            .alignment=sections[i].alignment};
        if(coff_index[i]) {
            int label=add_prefixed(".rel",names[i]);
            if(label<0) return 0;
            out[coff_index[i]]=(Section32){.name=label-base,.type=REL,.flags=INFO_LINK,
                .link=syms,.info=i,.alignment=4,.entsize=8};
        }
    }
    int a=add_string(".symtab"),b=add_string(".strtab"),c=add_string(".shstrtab");
    if(a<0 || b<0 || c<0) return 0;
    out[shstr]=(Section32){.name=c-base,.type=STRTAB,.offset=base,.size=used-base,.alignment=1};
    int pos=reserve((count+1)*sizeof(Symbol32),4);
    if(pos<0) return 0;
    out[syms]=(Section32){.name=a-base,.type=SYMTAB,.offset=pos,.alignment=4,
                          .link=str,.info=1,.entsize=sizeof(Symbol32)};
    out[str]=(Section32){.name=b-base,.type=STRTAB,.offset=used,.alignment=1};
    Symbol32 *symbols=(Symbol32 *)(result_bytes+pos);
    symbols[0]=(Symbol32){0};
    unsigned k=1;
    memset(sym_index,0,sizeof(U32)*count);
    if(add_string("")<0) return 0;
    for(unsigned i=0;i<count;) {
        const byte *s=table+i*width;
        unsigned sec=coff_sec(s,width),aux=s[width-1],storage=s[width-2],value=u32(s+8);
        unsigned type=u16(s+width-4);
        char buf[9];
        const char *name=coff_symbol(s,strings,len,buf);
        if(!name || !*name || aux>=count-i || (type && type!=32)) return 0;
        Symbol32 v={.value=value,.info=type?2:0};
        if(storage==103 && aux && sec==(width==20?0xfffffffeu:0xfffe)) {
            unsigned bytes=aux*width;
            int file=reserve(bytes+1,1);
            if(file<0) return 0;
            memcpy(result_bytes+file,s+width,bytes);
            result_bytes[file+bytes]=0;
            v=(Symbol32){.name=file-out[str].offset,.info=STT_FILE,.index=ABS};
        } else {
            if(storage!=2 && storage!=3) return 0;
            if(storage==2) v.info|=STB_GLOBAL<<4;
            if(sec==(width==20?0xffffffffu:0xffff)) v.index=ABS;
            else if(sec>=original_count) return 0;
            else if(sec) {
                if(value>out[sec].size) return 0;
                v.index=sec;
            } else if(storage!=2 || value) return 0;
            if(storage==3 && sec && sec<original_count && !value && !type && same(name,names[sec])) {
                // fasm2 omits the section auxiliary. Other producers may
                // include one, but an associative section requires a group.
                if(aux && (aux!=1 || s[width+14])) return 0;
                v.info=STT_SECTION;
            } else {
                if(aux) return 0;
                int p=add_string(name);
                if(p<0) return 0;
                v.name=p-out[str].offset;
            }
        }
        symbols[k]=v;
        sym_index[i]=k++;
        i+=1+aux;
    }
    out[syms].size=k*sizeof(Symbol32);
    out[str].size=used-out[str].offset;
    for(unsigned i=1;i<original_count;i++) {
        const byte *s=source_bytes+coff_header+40*(i-1);
        unsigned rel,nrel;
        if(!relocation_table(source_bytes,input_size,s,head,&rel,&nrel)) return 0;
        Section32 *data=out+i;
        if(data->type==NOBITS) {
            if(nrel) return 0;
            continue;
        }
        int start=reserve(data->size,data->alignment);
        if(start<0) return 0;
        data->offset=start;
        byte *bytes=result_bytes+start;
        memcpy(bytes,payload[i],data->size);
        if(!nrel) continue;
        Section32 *fixups=out+coff_index[i];
        int rpos=reserve(8ull*nrel,4);
        if(rpos<0) return 0;
        fixups->offset=rpos;
        // new_symbols is idle until ELF selection. Each nibble covers
        // one relocated dword, including unaligned and overlapping sites.
        byte *busy=(byte *)new_symbols;
        memset(busy,0,(data->size+7)/8);
        for(unsigned j=0;j<nrel;j++) {
            const byte *r=source_bytes+rel+j*10;
            unsigned at=u32(r),index=u32(r+4),kind=u16(r+8);
            if(!kind) continue;
            if((kind!=6 && kind!=20) || index>=count || !sym_index[index] ||
               (U64)at+4>data->size) return 0;
            for(unsigned z=at;z<at+4;z++) {
                unsigned bit=1u<<(z&7);
                if(busy[z>>3]&bit) return 0;
                busy[z>>3]|=bit;
            }
            // IMAGE_REL_I386_REL32 is relative to the end of the field,
            // R_386_PC32 to its start. Both store addends in the bytes.
            if(kind==20) put32(bytes+at,u32(bytes+at)-4);
            byte *record=result_bytes+rpos+fixups->size;
            put32(record,at);
            put32(record+4,(sym_index[index]<<8)|(kind==6?1:2));
            fixups->size+=8;
        }
    }
    return 1;
}

static int normalize_coff32(void) {
    static byte *image;
    if(editing || dumps || debug_mode || coff_names_set || extract_symbol || debug_only ||
       dwo || transform() || padding || section_edits() || entry_edits()) return 0;
    if(!image) image=workspace(LIMIT);
    if(!image) return 0;
    byte *input=source_bytes,*output=result_bytes;
    unsigned bytes=input_size;
    result_bytes=image;
    int ok=coff32_image();
    result_bytes=output;
    if(!ok) return 0;
    elf32=1;
    source_bytes=image;
    input_size=used;
    used=0;
    ok=elf_read(0);
    source_bytes=input;
    input_size=bytes;
    return ok;
}

// Original Clink objects from Clang carry .llvm_addrsig. Each ULEB128
// entry indexes the COFF symbol table including its auxiliary slots.
// Adding or weakening definitions can grow a ULEB128 reference (127 ->
// 128). Rebuild after other payloads in these cases. Filtering alone
// can only shrink it, so keep the old raw offset.
static int coff_addrsig(unsigned i,byte *section,unsigned count,int grow) {
    const byte *p=payload[i],*end=p+sections[i].size;
    int pos=grow?reserve(0,4):(int)u32(section+20);
    if(pos<0) return 0;
    byte *out=result_bytes+pos;
    unsigned n=0;
    while(p<end) {
        unsigned index=addrsig_next(&p,end);
        if(index>=count || sym_index[index]==~1u) return 0;
        unsigned k=sym_index[index];
        if(k==~0u) continue;
        do {
            if(grow && n>=LIMIT-(unsigned)pos) return 0;
            out[n++]=(k&127)|(k>=128?128:0);
            k>>=7;
        } while(k);
    }
    if(grow) used+=n;
    else if(n<sections[i].size) memset(out+n,0,sections[i].size-n);
    put32(section+16,n);
    put32(section+20,n?pos:0);
    return 1;
}

// Resolve against the actual output spelling, including truncation in
// short-name mode. All header fields here were emitted by coff_put_name.
static const char *coff_final_section(const byte *s,unsigned base,char *buf) {
    if(*s!='/') {
        memcpy(buf,s,8);
        buf[8]=0;
        return buf;
    }
    unsigned index=0;
    for(unsigned i=1;i<8 && s[i];i++) index=index*10+s[i]-'0';
    return (const char *)result_bytes+base+index;
}

static int coff_added_name(const char *name) {
    for(unsigned j=0;j<add_count;j++) {
        Addition *a=additions+j;
        if(same(name,a->name) || ((a->info>>4)==STB_WEAK &&
           starts(name,".weak.") && same(name+6,a->name))) {
            add_error="added symbol already defined";
            return 1;
        }
    }
    return 0;
}

// Index positions count auxiliary records. A weak definition is a COFF
// weak external, SEARCH_ALIAS auxiliary and private static fallback.
static void coff_write_alias(byte *out,unsigned index,unsigned type) {
    unsigned w=coff_width;
    put16(out+w-4,type);
    out[w-2]=105;
    out[w-1]=1;
    put32(out+w,index+2);
    put32(out+w+4,3);
}
static unsigned coff_slots(const Addition *a) {
    return (a->info>>4)==STB_WEAK?3:1;
}
static int coff_additions(unsigned pos,unsigned base,unsigned nsections) {
    unsigned width=coff_width;
    for(unsigned j=0;j<add_count;j++) {
        const Addition *a=additions+j;
        byte *out=result_bytes+pos+width*a->output;
        memset(out,0,width*coff_slots(a));
        unsigned sec=~0u;
        if(a->section) {
            sec=0;
            for(unsigned i=1;i<=nsections;i++) {
                byte *s=result_bytes+coff_header+40*(i-1);
                char buf[9];
                if(!same(a->section,coff_final_section(s,base,buf))) continue;
                if(sec || a->value>u32(s+16)) {
                    add_error="ambiguous or invalid added symbol section or offset";
                    return 0;
                }
                sec=i;
            }
            if(!sec) { add_error="added symbol section not found"; return 0; }
        } else if(a->value>0xffffffffu && (!a->negative || a->value<(U64)-2147483648ll)) {
            add_error="COFF symbol value exceeds 32 bits";
            return 0;
        }
        if(!coff_put_name(out,0,a->name,base,0)) return 0;
        unsigned type=(a->info&15)==2?0x20:0;
        if((a->info>>4)==STB_WEAK) {
            coff_write_alias(out,a->output,type);
            out+=2*width;
            if(!coff_put_name(out,".weak.",a->name,base,0)) return 0;
        }
        put32(out+8,a->value);
        if(width==20) put32(out+12,sec);
        else put16(out+12,sec);
        put16(out+width-4,type);
        out[width-2]=(a->info>>4)==STB_GLOBAL?2:3;
    }
    return 1;
}

// PE/COFF legacy line records. Follow BFD coff_write_native_symbol:
// the zero-line marker is a symbol index, while the auxiliary pointer
// names the marker's file position. Neither is a section address.
// owner is a one-based symbol index. Functions and .bf markers point
// at each other. The other C_FCN markers point at their opening .bf.
typedef struct { unsigned line,owner,next; } CoffDebug;
static int coff_function(const byte *s) {
    unsigned kind=s[coff_width-2];
    return hdr.machine==COFF_AMD64 && (kind==2 || kind==3) &&
           (u16(s+coff_width-4)&0x30)==0x20;
}
static int coff_mark(const byte *s,const byte *strings,unsigned len) {
    if(hdr.machine!=COFF_AMD64 || s[coff_width-2]!=101) return 0;
    // C_FCN names can also be stored by offset. The terminating NUL
    // must be part of the string table, even for a three-byte name.
    if(!u32(s)) {
        unsigned off=u32(s+4);
        if(off<4 || off>=len || len-off<4) return 0;
        s=strings+off;
    }
    if(s[0]!='.' || s[2]!='f' || s[3]) return 0;
    return s[1]=='b' || s[1]=='e' || s[1]=='l'?s[1]:0;
}
static int coff_claim(byte *seen,unsigned off,unsigned n) {
    if(!n) return 1;
    if(!fits(off,n)) return 0;
    while(n) {
        unsigned bits=8-(off&7);
        if(bits>n) bits=n;
        byte mask=((1u<<bits)-1)<<(off&7);
        if(seen[off/8]&mask) return 0;
        seen[off/8]|=mask;
        off+=bits;
        n-=bits;
    }
    return 1;
}
static int coff_scan_lines(CoffDebug *d,const byte *table,unsigned count,unsigned len) {
    unsigned w=coff_width,head=coff_header+40*(original_count-1);
    // The ELF symbol workspace is free during COFF output. It holds
    // one entry per symbol plus one bit per input byte, including when
    // an entire archive is processed member by member.
    byte *seen=(byte *)(d+count);
    _Static_assert((LIMIT/18)*sizeof(CoffDebug)+LIMIT/8<=LIMIT,"COFF line workspace");
    memset(seen,0,(input_size+7)/8);
    if(!coff_claim(seen,0,head) ||
       !coff_claim(seen,table-source_bytes,count*w+len)) return 0;
    for(unsigned i=1;i<original_count;i++) {
        const byte *h=source_bytes+coff_header+40*(i-1);
        unsigned size=u32(h+16),raw=u32(h+20),pos=u32(h+28),n=u16(h+34);
        unsigned rel,nr,flags=u32(h+36);
        if((raw && !coff_claim(seen,raw,size)) ||
           !relocation_table(source_bytes,input_size,h,head,&rel,&nr) ||
           !coff_claim(seen,u32(h+24),10*(nr+!!(flags&RELOC_OVERFLOW)))) return 0;
        if(!n) continue;
        if(!raw || !size || (flags&SCN_BSS) || ends(coff_original[i],".llvm_addrsig") ||
           !coff_claim(seen,pos,6*n)) return 0;
        unsigned first=0,limit=0;
        for(unsigned j=0;j<n;j++) {
            const byte *r=source_bytes+pos+6*j;
            unsigned x=u32(r);
            if(u16(r+4)) {
                if(x<first || x>=limit) return 0;
                continue;
            }
            if(x>=count || sym_index[x]==~1u || d[x].line) return 0;
            const byte *s=table+w*x;
            if(!coff_function(s) || coff_sec(s,w)!=i) return 0;
            first=u32(s+8);
            limit=size;
            if(first>=size) return 0;
            d[x].line=pos+6*j;
            if(s[w-1]) {
                unsigned total=u32(s+w+4),ptr=u32(s+w+8);
                // GAS may use a table-relative pointer or leave it zero.
                if(total>size-first || (ptr && ptr!=d[x].line && ptr!=6*j)) return 0;
                if(total) limit=first+total;
            }
        }
    }
    return 1;
}
static int coff_scan_debug(CoffDebug *d,const byte *table,unsigned count,unsigned len,int lines) {
    unsigned w=coff_width,begin=0,adjacent=0;
    const byte *strings=table+count*w;
    memset(d,0,count*sizeof(*d));
    if(lines && !coff_scan_lines(d,table,count,len)) return 0;
    for(unsigned i=0;i<count;) {
        const byte *s=table+i*w,*a=s+w;
        unsigned aux=s[w-1],sec=coff_sec(s,w);
        int mark=coff_mark(s,strings,len),fn=coff_function(s);
        if(fn && sec && (aux || d[i].line)) begin=0;
        if(mark || (fn && aux)) {
            if(!sec || sec>=original_count || aux>1 || (mark=='l' && aux)) return 0;
            if(fn) {
                unsigned tag=u32(a);
                if(u32(a+8) && !d[i].line) return 0;
                if(tag) {
                    if(tag<=i || tag>=count || sym_index[tag]==~1u || d[tag].owner ||
                       coff_mark(table+w*tag,strings,len)!='b' || coff_sec(table+w*tag,w)!=sec) return 0;
                    d[tag].owner=i+1;
                    d[i].owner=tag+1;
                }
            } else if(mark=='b') {
                // BFD's line lookup also recognizes a .bf immediately
                // following a function with no explicit TagIndex. Record
                // the pair before --add-symbol can separate the records.
                if(!d[i].owner && adjacent && coff_sec(table+w*(adjacent-1),w)==sec) {
                    d[i].owner=adjacent;
                    d[adjacent-1].owner=i+1;
                }
                begin=i+1;
            } else if(begin) {
                // Make .lf and .ef depend on .bf itself. Dropping the
                // marker must not leave these attached to another block.
                if(coff_sec(table+w*(begin-1),w)!=sec) return 0;
                d[i].owner=begin;
                if(mark=='e') begin=0;
            }
            if(aux && (fn || mark=='b')) {
                unsigned k=u32(a+12);
                if(k && (k<=i || k>=count || sym_index[k]==~1u ||
                   (fn?!coff_function(table+w*k):coff_mark(table+w*k,strings,len)!='b'))) return 0;
                d[i].next=k;
            }
        }
        adjacent=fn && sec && (!aux || !u32(a))?i+1:0;
        i+=1+aux;
    }
    return 1;
}
// Relocations and address-significance entries name the public alias.
// Debug records describe the body in the private definition two slots later.
enum { COFF_FALLBACK=4, COFF_WEAKENED=8 };
static unsigned coff_body(unsigned i) {
    return sym_index[i]+(required[i]==COFF_WEAKENED?2:0);
}
static int coff_write_lines(CoffDebug *d,unsigned count,unsigned kept) {
    // Forward links can cross removed functions. Walk backward once to
    // find the next surviving symbol without repeatedly scanning chains.
    for(unsigned i=count;i--;) {
        unsigned next=d[i].next;
        if(next) d[i].next=sym_index[next]<kept?coff_body(next):d[next].next;
    }
    unsigned total=0;
    if(!debug && !extract_symbol) for(unsigned i=1;i<original_count;i++) {
        if(!coff_index[i]) continue;
        const byte *h=source_bytes+coff_header+40*(i-1);
        unsigned n=u16(h+34),written=0;
        if(!n) continue;
        const byte *lines=source_bytes+u32(h+28);
        byte *out=coff_section(i);
        for(unsigned j=0;j<n;) {
            unsigned first=j++,key=u32(lines+6*first);
            while(j<n && u16(lines+6*j+4)) j++;
            if(sym_index[key]>=kept) continue;
            if(transform()) {
                transform_error="cannot transform bytes with retained COFF line records";
                return 0;
            }
            unsigned size=6*(j-first);
            int p=reserve(size,2);
            if(p<0) return 0;
            if(!written) put32(out+28,p);
            d[key].line=p;
            put32(result_bytes+p,coff_body(key));
            memcpy(result_bytes+p+4,lines+6*first+4,size-4);
            written+=j-first;
        }
        put16(out+34,written);
        total+=written;
    }
    if(coff_width==18) {
        unsigned flags=u16(result_bytes+18);
        put16(result_bytes+18,total?flags&~0x204u:flags|4u|(debug?0x200u:0));
    }
    return 1;
}

// BFD coffgen.c writes C_STAT for a localized symbol and C_EXT for a
// globalized definition. Keep the existing table order and auxiliary slots.
// A section definition can have no auxiliary when emitted by fasm2.
static int coff_section_symbol(const byte *s,unsigned sec,const char *name) {
    return s[coff_width-2]==3 && sec && sec<original_count && !coff_function(s) &&
           (s[coff_width-1] || (!u32(s+8) && same(name,coff_original[sec])));
}
static int coff_comdat(unsigned sec) {
    return sec && sec<original_count && (u32(source_bytes+coff_header+40*(sec-1)+36)&SCN_COMDAT);
}

// Local names can repeat. Before publishing a promoted definition, check
// external definitions in this member only. The line workspace is free
// once both the auxiliary slots and --add-symbol records have been written.
static int coff_unique_exports(const byte *table,unsigned count,unsigned len,int weakened) {
    unsigned w=coff_width,slots=16;
    while(slots<2*count) slots*=2;
    if(slots>LIMIT/sizeof(U32)) return 0;
    U32 *index=(U32 *)new_symbols;
    memset(index,0,slots*sizeof(U32));
    const byte *strings=table+w*count;
    for(unsigned i=0;i<count;) {
        const byte *s=table+w*i;
        int external=s[w-2]==2 && coff_sec(s,w);
        if(external || weakened) {
            char first[9],other[9];
            const char *name=coff_symbol(s,strings,len,first);
            if(!name) return 0;
            if(!external && s[w-2]!=105 && !starts(name,".weak.")) {
                i+=1+s[w-1];
                continue;
            }
            unsigned h=0;
            for(const char *p=name;*p;p++) h=h*33+(byte)*p;
            h&=slots-1;
            while(index[h]) {
                const byte *prior=table+w*(index[h]-1);
                if(same(name,coff_symbol(prior,strings,len,other))) {
                    transform_error="duplicate COFF definition after binding changes";
                    return 0;
                }
                h=(h+1)&(slots-1);
            }
            index[h]=i+1;
        }
        i+=1+s[w-1];
    }
    return 1;
}

static int coff_replaced(unsigned sec) {
    return editing && sec && sec<original_count &&
           payload[sec]!=source_bytes+u32(source_bytes+coff_header+40*(sec-1)+20);
}

// Resource sections have no input section number, relocations or symbols.
// Their final names can still be referenced by --add-symbol. Resolve name
// collisions after rename, prefixing and eight-byte truncation.
static int coff_append(unsigned first) {
    for(int k=0;k<rule_count;k++) {
        const Rule *r=rules+k;
        if(r->action!=ADD) continue;
        const Rule *attr=find_rule(FLAGS,r->name);
        unsigned flags=attr?attr->coff_flags:SCN_READ;
        if(flags&SCN_BSS) {
            transform_error="cannot attach COFF file contents as BSS";
            return 0;
        }
        if(!(flags&SCN_CODE)) flags|=SCN_DATA;
        byte *s=result_bytes+coff_header+40*first++;
        memset(s,0,40);
        put32(s+36,flags|0x00100000); // IMAGE_SCN_ALIGN_1BYTES
        if(r->size) {
            int p=reserve(r->size,4);
            if(p<0) return 0;
            put32(s+16,r->size);
            put32(s+20,p);
            memcpy(result_bytes+p,r->dump,r->size);
        }
    }
    return 1;
}
static int coff_append_names(unsigned first,unsigned base) {
    for(int k=0;k<rule_count;k++) {
        const Rule *r=rules+k;
        if(r->action!=ADD) continue;
        byte *s=result_bytes+coff_header+40*first++;
        if(!coff_put_name(s,0,r->name,base,1)) return 0;
        char buf[9],other[9];
        const char *name=coff_final_section(s,base,buf);
        for(const byte *p=result_bytes+coff_header;p<s;p+=40) {
            if(!same(name,coff_final_section(p,base,other))) continue;
            transform_error="duplicate COFF section name";
            return 0;
        }
    }
    return 1;
}

static int emit_coff(void) {
    unsigned width=coff_width;
    int big=width==20;
    int i386=hdr.machine==COFF_I386;
    if(hdr.type!=1 || (!big && (u16(source_bytes+16) || (u16(source_bytes+18)&0x2002)))) return 0;
    unsigned head=coff_header+40*(original_count-1),directory=big?48:8;
    unsigned off=u32(source_bytes+directory),count=u32(source_bytes+directory+4),len=0;
    if(count>LIMIT/width || (!off && count) || !fits(off,width*count)) return 0;
    const byte *table=source_bytes+off,*strings=table+width*count;
    if(off) {
        if(off<head || !fits(off,width*count+4)) return 0;
        len=u32(strings);
        if(len<4 || !fits(off+width*count,len) || (len>4 && strings[len-1])) return 0;
    }
    memset(required,0,count);
    memset(sym_index,255,4*count);
    unsigned selected_count=0;
    int has_lines=0,has_functions=0,promoted=0,weakened=0;
    int grow=add_count || weaken_all;
    for(int i=0;i<rule_count;i++) if(rules[i].action==WEAKEN) grow=1;
    for(unsigned i=1;i<original_count;i++) {
        if(!i386 && u16(source_bytes+coff_header+40*(i-1)+34)) has_lines=1;
        if(!selected(names[i])) continue;
        coff_index[i]=++selected_count;
    }
    unsigned retained=selected_count;
    for(int k=0;k<rule_count;k++) if(rules[k].action==ADD) selected_count++;
    if(!selected_count || (!big && selected_count>COFF_MAXSEC) ||
       reserve(coff_header+40*selected_count,1)<0) return 0;
    memcpy(result_bytes,source_bytes,coff_header);
    if(big) put32(result_bytes+44,selected_count);
    else put16(result_bytes+2,selected_count);
    for(unsigned i=1;i<original_count;i++) {
        if(!coff_index[i]) continue;
        const byte *s=source_bytes+coff_header+40*(i-1);
        unsigned flags=u32(s+36),nr,rel;
        if((i386 && u16(s+34)) || !relocation_table(source_bytes,input_size,s,head,&rel,&nr)) return 0;
        if(ends(names[i],".llvm_addrsig") && (nr || (flags&SCN_BSS) || transform())) return 0;
        const Rule *rename=find_rule(RENAME,names[i]);
        const Rule *attr=find_rule(FLAGS,names[i]);
        if(!attr && rename && rename->flags>=0) attr=rename;
        if(rename) names[i]=rename->to;
        byte *out=coff_section(i);
        memcpy(out,s,40);
        memset(out+20,0,16);
        if(coff_replaced(i)) put32(out+16,sections[i].size);
        if(attr) {
            U32 bits=attr->coff_flags;
            // Do not discard raw bytes or invent storage for a BSS symbol.
            if(((bits&SCN_BSS) && (bits&(SCN_CODE|SCN_DATA))) ||
               (sections[i].size && ((bits^flags)&SCN_BSS))) {
                transform_error="incompatible COFF section storage flags";
                return 0;
            }
            // Keep alignment, COMDAT membership and relocation overflow.
            flags&=~(SCN_CODE|SCN_DATA|SCN_BSS|SCN_COFF_ONLY|SCN_EXEC|SCN_READ|SCN_WRITE);
            flags|=bits;
            put32(out+36,flags);
        }
        if(extract_symbol) {
            // Physical size, raw size, relocation and line table fields.
            put32(out+8,0);
            put32(out+16,0);
            put32(out+36,flags&~RELOC_OVERFLOW);
        } else if(!(flags&128) && sections[i].size) {
            // An empty initialized section can have a null file offset.
            if(u32(s+16) && u32(s+20)<head) return 0;
            // Address-significance sections have no relocations and are
            // emitted after assigning indices to all newly added symbols.
            if(grow && ends(coff_original[i],".llvm_addrsig")) continue;
            unsigned n=byte_size(sections[i].size);
            int p=reserve(n,4);
            if(p<0) return 0;
            put32(out+16,n);
            if(n) put32(out+20,p);
            copy_bytes(result_bytes+p,payload[i],sections[i].size);
        }
        int drop=extract_symbol || all;
        if(drop || !nr) put32(out+36,flags&~RELOC_OVERFLOW);
        if(!nr || (!i386 && all && !extract_symbol)) continue;
        if(!drop && transform()) {
            transform_error="cannot transform bytes with retained relocations";
            return 0;
        }
        if(flags&128) return 0;
        if(!drop) {
            unsigned extra=!!(flags&RELOC_OVERFLOW);
            int p=reserve(10ull*(nr+extra),2);
            if(p<0) return 0;
            memcpy(result_bytes+p,source_bytes+rel-10*extra,10*(nr+extra));
            put32(out+24,p);
            put16(out+32,u16(s+32));
        }
        for(unsigned j=0;j<nr;j++) {
            const byte *r=source_bytes+rel+10*j;
            unsigned k=u32(r+4),type=u16(r+8);
            if(!type) continue; // ABSOLUTE pads relocation records.
            if(!i386 && type==15) { // AMD64 PAIR contains a displacement, not an index.
                if(!j || u16(r-2)!=14) return 0;
                continue;
            }
            unsigned bytes=i386?i386_width(type):type>16?0:type==1?8:type==10?2:type==12?1:4;
            if(!bytes || (U64)u32(r)+bytes>sections[i].size ||
               (U64)u32(r)+bytes>u32(s+16)) return 0;
            // Absolute i386 R_PCRLONG has no symbol table reference.
            if(i386 && type==20 && k==~0u) continue;
            if(k>=count) return 0;
            // Validate even discarded relocations, but let -N remove their
            // targets. A relocation cannot address an auxiliary record.
            required[k]=drop?2:1;
        }
    }
    if(selected_count!=retained && !coff_append(retained)) return 0;
    unsigned dbg=big?0xfffffffeu:0xfffe;
    // Weak undefined symbols may refer to an earlier fallback. Mark it
    // before filtering and apply the final symbol map in the copy pass.
    for(unsigned i=0;i<count;) {
        const byte *s=table+width*i;
        unsigned sec=coff_sec(s,width),aux=s[width-1];
        if(aux>=count-i || (sec>=original_count && sec<dbg)) return 0;
        if((aux && coff_function(s)) || coff_mark(s,strings,len)) has_functions=1;
        if(required[i]==2) required[i]=0;
        for(unsigned j=1;j<=aux;j++) {
            if(required[i+j]) return 0;
            sym_index[i+j]=~1u; // distinguish an auxiliary from a removed symbol
        }
        if(s[width-2]==105 && !sec && !u32(s+8)) {
            const byte *a=s+width;
            if(aux!=1 || u32(a)>=count || u32(a)==i || !u32(a+4) || u32(a+4)>4) return 0;
            // A static fallback must stay private even after another
            // tool has renamed its conventional .weak.* spelling.
            if(!all) required[u32(a)]=COFF_FALLBACK;
        }
        i+=1+aux;
    }
    CoffDebug *records=has_lines || has_functions?(CoffDebug *)new_symbols:0;
    if(records && !coff_scan_debug(records,table,count,len,has_lines)) return 0;
    // Each archive member has a different table and different anchors.
    for(unsigned j=0;j<add_count;j++) {
        Addition *a=additions+j;
        a->anchor=~0u;
        if(starts(a->name,".weak.")) {
            for(unsigned k=0;k<add_count;k++)
                if((additions[k].info>>4)==STB_WEAK && same(a->name+6,additions[k].name)) {
                    add_error="added symbol conflicts with weak fallback";
                    return 0;
                }
        }
    }
    unsigned kept=0;
    for(unsigned i=0;i<count;) {
        const byte *s=table+width*i;
        unsigned sec=coff_sec(s,width),storage=s[width-2],aux=s[width-1];
        char buf[9];
        const char *original=coff_symbol(s,strings,len,buf);
        if(!original) return 0;
        int mark=coff_mark(s,strings,len),function=coff_function(s);
        const char *name=mark?original:output_name(original);
        if(!name) return 0;
        for(unsigned j=0;j<add_count;j++) {
            Addition *a=additions+j;
            if(a->before && a->anchor==~0u && same(a->before,original)) {
                a->anchor=i;
                a->output=kept;
                kept+=coff_slots(a);
            }
        }
        // BFD classifies C_FCN as BSF_DEBUGGING, not a local. -x
        // removes a static function's group only if its owner is gone.
        int local=storage!=2 && storage!=105 && !mark;
        int discard=all || (debug && (storage==103 || sec==dbg)) ||
                    (local && (locals || unused || (temporary && starts(name,".L")))) ||
                    (unused && !sec && !u32(s+8));
        if(binding_rules && find_rule(DROP_UNUSED,name) && !coff_section_symbol(s,sec,original) &&
           !coff_comdat(sec)) discard=1;
        if(required[i]) discard=0;
        if(find_rule(DROP,name)) {
            if(required[i]) return 0;
            discard=1;
        }
        if((keep_files && storage==103) || find_rule(KEEP,name)) discard=0;
        if(mark && (debug || extract_symbol ||
           (records[i].owner && sym_index[records[i].owner-1]==~0u))) discard=1;
        if(sec && sec<original_count && !coff_index[sec]) discard=1;
        if(discard && required[i]) return 0;
        if(!discard) {
            if(!mark && coff_replaced(sec) &&
               (u32(s+8)>sections[sec].size ||
                (function && aux && (U64)u32(s+8)+u32(s+width+4)>sections[sec].size))) {
                transform_error="replacement does not cover retained COFF symbol";
                return 0;
            }
            if((mark && find_rule(REDEFINE,original)) || !reserve_name(original)) return 0;
            if(aux && storage!=103 && !(storage==3 && aux==1 && sec && sec<original_count) &&
               !mark && !function && !(storage==105 && !sec && !u32(s+8))) return 0;
            sym_index[i]=kept;
            if(storage==2 && sec && sec!=dbg && (weaken_all || find_rule(WEAKEN,name)) &&
               !find_rule(LOCALIZE,name) && (!keep_global || find_rule(KEEP_GLOBAL,name))) {
                if(coff_comdat(sec)) {
                    transform_error="cannot weaken a COFF COMDAT definition";
                    return 0;
                }
                // Filtering is complete for this index. Retain its expansion
                // in the per-symbol workspace for the line and copy passes.
                required[i]=COFF_WEAKENED;
                weakened=1;
                kept+=2;
            }
            kept+=1+(function && (debug || extract_symbol)?0:aux);
        }
        i+=1+aux;
    }
    for(unsigned j=0;j<add_count;j++) {
        Addition *a=additions+j;
        if(!a->before) {
            a->output=kept;
            kept+=coff_slots(a);
        } else if(a->anchor==~0u) {
            add_error="before symbol not found";
            return 0;
        }
    }
    if(stride && kept) {
        transform_error="cannot interleave with retained symbols";
        return 0;
    }
    if(!extract_symbol) for(unsigned i=1;i<original_count;i++) {
        if(coff_index[i] && ends(coff_original[i],".llvm_addrsig") &&
           !coff_addrsig(i,coff_section(i),count,grow)) return 0;
    }
    if(records && !coff_write_lines(records,count,kept)) return 0;
    int pos=reserve(width*kept+4,4);
    if(pos<0) return 0;
    put32(result_bytes+directory,pos);
    put32(result_bytes+directory+4,kept);
    unsigned base=pos+width*kept;
    for(unsigned i=1;i<original_count;i++) {
        if(!coff_index[i]) continue;
        byte *s=coff_section(i);
        if(!coff_put_name(s,prefix_for(i),names[i],base,1)) return 0;
        unsigned rel,nr;
        if(!relocation_table(result_bytes,used,s,coff_header+40*selected_count,&rel,&nr)) return 0;
        for(unsigned j=0;j<nr;j++) {
            byte *k=result_bytes+rel+j*10+4;
            unsigned type=u16(k+4);
            if(!type || (!i386 && type==15) || (i386 && type==20 && u32(k)==~0u)) continue;
            unsigned id=sym_index[u32(k)];
            if(id>=kept) return 0;
            put32(k,id);
        }
    }
    for(unsigned i=0;i<count;) {
        const byte *s=table+width*i;
        unsigned sec=coff_sec(s,width),aux=s[width-1],storage=s[width-2];
        if(sym_index[i]<kept) {
            byte *out=result_bytes+pos+width*sym_index[i];
            int function=coff_function(s),mark=coff_mark(s,strings,len);
            unsigned keep_aux=function && (debug || extract_symbol)?0:aux;
            char buf[9];
            const char *original=coff_symbol(s,strings,len,buf);
            const char *name=mark?original:output_name(original),*prefix=0;
            if(required[i]==COFF_WEAKENED) {
                memset(out,0,2*width);
                if(coff_added_name(name) || !coff_put_name(out,0,name,base,0)) return 0;
                coff_write_alias(out,sym_index[i],u16(s+width-4));
                out+=2*width;
                prefix=".weak.";
            }
            memcpy(out,s,width*(1+keep_aux));
            out[width-1]=keep_aux;
            // Keep the static section definition with its header. External
            // symbols with the same spelling stay independent. Explicit
            // symbol name rules override the implicit section spelling.
            int section_def=aux && storage==3 && !function && !symbol_prefix && !find_rule(REDEFINE,original) &&
                            same(original,coff_original[sec]);
            if(section_def) {
                name=names[sec];
                prefix=prefix_for(sec);
            }
            if(required[i]==COFF_WEAKENED) out[width-2]=3;
            else if(binding_rules && sec && sec!=dbg) {
                // Undefined symbols, COMMON and weak aliases are references.
                // File, section, function markers and compiler metadata do
                // not become exports under a wildcard.
                unsigned target=storage;
                if(storage==2 && (find_rule(LOCALIZE,name) ||
                   (keep_global && !find_rule(KEEP_GLOBAL,name)))) target=3;
                if(storage==3 && required[i]!=COFF_FALLBACK && !coff_section_symbol(s,sec,original) &&
                   !starts(original,".weak.") && !starts(original,"@feat.") &&
                   !starts(original,"@comp.") && find_rule(GLOBALIZE,name)) target=2;
                if(target!=storage) {
                    if(coff_comdat(sec)) {
                        transform_error="cannot change binding in a COFF COMDAT";
                        return 0;
                    }
                    if(target==2) promoted=1;
                    out[width-2]=target;
                }
            }
            if(section_def && short_coff_sections) memcpy(out,coff_section(sec),8);
            else if(!name || !coff_put_name(out,prefix,name,base,0)) return 0;
            if(add_count) {
                const char *final=coff_symbol(out,result_bytes+base,used-base,buf);
                if(!final || coff_added_name(final)) return 0;
            }
            byte *a=out+width;
            if(aux && storage==105) {
                unsigned fallback=sym_index[u32(a)];
                if(fallback>=kept) return 0;
                put32(a,fallback);
            }
            if(sec && sec<original_count) {
                if(big) put32(out+12,coff_index[sec]);
                else put16(out+12,coff_index[sec]);
                if(keep_aux && function) {
                    unsigned tag=records[i].owner;
                    put32(a,tag && sym_index[tag-1]<kept?sym_index[tag-1]:0);
                    put32(a+8,records[i].line);
                    put32(a+12,records[i].next);
                } else if(keep_aux && mark=='b') {
                    put32(a+12,records[i].next);
                } else if(aux && storage==3 && !function) {
                    // Reset length, relocations, lines and checksum. Keep
                    // the COMDAT parent and selection immediately following.
                    if(extract_symbol) memset(a,0,12);
                    else {
                        put16(a+4,u16(coff_section(sec)+32));
                        if(!i386) put16(a+6,u16(coff_section(sec)+34));
                        if(coff_replaced(sec) || ends(coff_original[sec],".llvm_addrsig")) {
                            put32(a,u32(coff_section(sec)+16));
                            put32(a+8,0);  // checksum covered the original bytes
                        }
                    }
                    unsigned parent=u16(a+12);
                    if(big) parent|=u16(a+16)<<16;
                    // Associative COMDATs refer to their parent. LLVM
                    // also writes a section's own number on other records.
                    if(a[14]==5 || parent==sec) {
                        if(!parent || parent>=original_count || !coff_index[parent] ||
                           (a[14]==5 && parent==sec)) return 0;
                        put16(a+12,coff_index[parent]);
                        if(big) put16(a+16,coff_index[parent]>>16);
                    }
                }
            }
        }
        i+=1+aux;
    }
    if(selected_count!=retained && !coff_append_names(retained,base)) return 0;
    if(!coff_additions(pos,base,selected_count)) return 0;
    put32(result_bytes+base,used-base);
    return (!promoted && !weakened) || coff_unique_exports(result_bytes+pos,kept,used-base,weakened);
}

// Intel HEX, following bfd/ihex.c. Keep sparse sections independent:
// allocating an image spanning two distant 32-bit addresses is unnecessary.
static void ihex_byte(byte *p,unsigned v) {
    static const char digits[]="0123456789ABCDEF";
    p[0]=digits[(v>>4)&15];
    p[1]=digits[v&15];
}
static int ihex_record(unsigned type,unsigned offset,const byte *data,unsigned n) {
    int pos=reserve(13+2*n,1);
    if(pos<0) return 0;
    byte *p=result_bytes+pos;
    *p=':';
    ihex_byte(p+1,n);
    ihex_byte(p+3,offset>>8);
    ihex_byte(p+5,offset);
    ihex_byte(p+7,type);
    unsigned sum=n+(offset>>8)+offset+type;
    p+=9;
    for(unsigned i=0;i<n;i++,p+=2) {
        sum+=data[i];
        ihex_byte(p,data[i]);
    }
    ihex_byte(p,-sum);
    p[2]='\r'; p[3]='\n';
    return 1;
}
static unsigned hex_window;
static int ihex_range(U64 at,const byte *data,U64 size) {
    if(at>0xffffffffu || size>0x100000000ull-at || size>(LIMIT-used)/2) return 0;
    byte fill[16];
    if(!data) memset(fill,gap_byte,16);
    while(size) {
        unsigned window=at>>16,offset=at&65535;
        if(window!=hex_window) {
            // Switch from segment to linear addressing with an explicit
            // zero segment, as readers can add the two bases together.
            byte arg[2]={0,0};
            if(window<16) {
                arg[0]=window<<4;
                if(!ihex_record(2,0,arg,2)) return 0;
            } else {
                if(hex_window && hex_window<16 && !ihex_record(2,0,arg,2)) return 0;
                arg[0]=window>>8; arg[1]=window;
                if(!ihex_record(4,0,arg,2)) return 0;
            }
            hex_window=window;
        }
        unsigned n=size<16?size:16;
        if(n>65536-offset) n=65536-offset;
        if(!ihex_record(0,offset,data?data:fill,n)) return 0;
        at+=n; size-=n;
        if(data) data+=n;
    }
    return 1;
}
// bfd/srec.c counts the address, data and checksum in one byte.
// The address is big endian and the sum including the checksum is FF.
static int srec_record(unsigned type,unsigned address,unsigned width,const byte *data,unsigned n) {
    unsigned length=width+n+1,sum=length;
    if(length>255) return 0;
    int pos=reserve(6+2*length,1);
    if(pos<0) return 0;
    byte *p=result_bytes+pos;
    *p++='S'; *p++='0'+type;
    ihex_byte(p,length); p+=2;
    while(width) {
        byte b=address>>(8*--width);
        ihex_byte(p,b); p+=2;
        sum+=b;
    }
    for(unsigned i=0;i<n;i++,p+=2) {
        ihex_byte(p,data[i]);
        sum+=data[i];
    }
    ihex_byte(p,~sum);
    p[2]='\r'; p[3]='\n';
    return 1;
}

static int firmware_range(U64 at,const byte *data,U64 size) {
    if(hex_output==IHEX) return ihex_range(at,data,size);
    if(at>0xffffffffu || size>0x100000000ull-at || size>(LIMIT-used)/2) return 0;
    byte fill[252];
    if(!data) memset(fill,gap_byte,sizeof fill);
    while(size) {
        unsigned n=size<srec_chunk?size:srec_chunk;
        if(!srec_record(srec_type,at,srec_type+1,data?data:fill,n)) return 0;
        at+=n; size-=n;
        if(data) data+=n;
    }
    return 1;
}

// Use the idle symbol workspace for a sparse sorted list. A transformed
// range is materialized after that list, one section at a time.
typedef struct { U32 address,size; const byte *data; } FlashBlock;
static void firmware_sift(FlashBlock *v,unsigned k,unsigned n) {
    FlashBlock x=v[k];
    while(2*k+1<n) {
        unsigned j=2*k+1;
        if(j+1<n && v[j].address<v[j+1].address) j++;
        if(x.address>=v[j].address) break;
        v[k]=v[j];
        k=j;
    }
    v[k]=x;
}
static int firmware_write(unsigned count,U64 entry,U64 end) {
    if(!place_entry(&entry)) return 0;
    if(entry>0xffffffffu || pad_to>0x100000000ull) return 0;
    FlashBlock *v=(FlashBlock *)new_symbols;
    for(unsigned i=count/2;i;i--) firmware_sift(v,i-1,count);
    for(unsigned i=count;i>1;) {
        FlashBlock tmp=v[0];
        v[0]=v[--i]; v[i]=tmp;
        firmware_sift(v,0,i);
    }
    hex_window=0;
    if(hex_output==SREC) {
        // Select a single address width. Also cover an entry point above
        // the data so the terminator cannot silently truncate it.
        U64 limit=entry+1;
        if(pad_to>limit) limit=pad_to;
        if(count) {
            FlashBlock b=v[count-1];
            U64 last=(U64)b.address+byte_size(b.size);
            if(last>limit) limit=last;
        }
        srec_type=srec_force || limit>0x1000000?3:limit>0x10000?2:1;
        if(srec_chunk>253-srec_type) srec_chunk=253-srec_type;
        unsigned n=length(hex_filename);
        if(!srec_record(0,0,2,(const byte *)hex_filename,n>40?40:n)) return 0;
    }
    for(unsigned k=0;k<count;k++) {
        FlashBlock b=v[k];
        if(b.address<end) return 0;
        if(k && gap_set && b.address>end && !firmware_range(end,0,b.address-end)) return 0;
        unsigned n=byte_size(b.size);
        const byte *data=b.data;
        if(transform()) {
            byte *work=(byte *)(v+count);
            copy_bytes(work,data,b.size);
            data=work;
        }
        if(!firmware_range(b.address,data,n)) return 0;
        end=(U64)b.address+n;
    }
    if(pad_to>end && !firmware_range(end,0,pad_to-end)) return 0;
    if(hex_output==SREC) return srec_record(10-srec_type,entry,srec_type+1,0,0);
    if(entry) {
        byte addr[4]={entry>>24,entry>>16,entry>>8,entry};
        if(entry<0x100000) { addr[0]=(entry>>12)&0xf0; addr[1]=0; }
        if(!ihex_record(entry<0x100000?3:5,0,addr,4)) return 0;
    }
    return ihex_record(1,0,0,0);
}

static int firmware_encode(void) {
    FlashBlock *v=(FlashBlock *)new_symbols;
    unsigned count=0;
    for(unsigned i=1;i<original_count;i++) {
        if(!raw_part(i)) continue;
        Section *s=sections+i;
        if(!place_section(names[i],s)) return 0;
        if(stride) s->address/=stride;
        unsigned n=byte_size(s->size);
        if(s->address>0xffffffffu || n>LIMIT/2 || count>=LIMIT/2/sizeof *v) return 0;
        if(n) v[count++]=(FlashBlock){s->address,s->size,payload[i]};
    }
    if(count) return firmware_write(count,hdr.entry,0);
    if(input_format!=RAW || input_size || !selected(".data") ||
       !place_section(names[1],sections+1)) return 0;
    return firmware_write(0,hdr.entry,sections[1].address);
}

static int ihex_digit(unsigned c) {
    if(c>='0' && c<='9') return c-'0';
    c|=32;
    return c>='a' && c<='f'?c-'a'+10:-1;
}
static int firmware_decode(void) {
    // Binary output needs two passes to discover the lowest address.
    // For text-to-text only the actual data occupies memory. Coalesce
    // adjacent records while parsing and check for overlap after sorting.
    U64 base=0x100000000ull,end=0;
    byte *seen=(byte *)new_symbols;
    FlashBlock *blocks=(FlashBlock *)new_symbols;
    byte *decoded=hex_output?workspace(input_size/2+1):0;
    if(hex_output && !decoded) return 0;
    unsigned count=0,bytes=0;
    int srec=hex_input==SREC;
    for(int pass=0;pass<2;pass++) {
        U64 segment=0,linear=0,entry=0;
        unsigned eof=0,start=0,pos=0,header=0,records=0,counted=0;
        while(pos<input_size) {
            byte c=source_bytes[pos++];
            if(c=='\n' || c=='\r') continue;
            if(eof || c!=(srec?'S':':')) return 0;
            unsigned type=0;
            if(srec) {
                if(pos>=input_size) return 0;
                type=source_bytes[pos++]-'0';
                if(type>9 || type==4) return 0;
            }
            unsigned sum=0,len=srec?1:5;
            byte r[260];
            for(unsigned j=0;j<len;j++) {
                if(pos+2>input_size) return 0;
                int hi=ihex_digit(source_bytes[pos++]),lo=ihex_digit(source_bytes[pos++]);
                if(hi<0 || lo<0) return 0;
                r[j]=(hi<<4)|lo;
                if(!j) len+=r[0];
                sum+=r[j];
            }
            if((sum&255)!=(srec?255:0) || (pos<input_size && source_bytes[pos]!='\r' &&
                                           source_bytes[pos]!='\n')) return 0;
            U64 at=0;
            unsigned n=r[0];
            const byte *data;
            if(srec) {
                unsigned width=type==3 || type==7?4:type==2 || type==6 || type==8?3:2;
                if(n<width+1) return 0;
                n-=width+1;
                for(unsigned j=1;j<=width;j++) at=(at<<8)|r[j];
                data=r+1+width;
                if(!type) {
                    if(header || records || counted || at) return 0;
                    header=1;
                    continue;
                }
                if(type==5 || type==6) {
                    if(n || counted || at!=records) return 0;
                    counted=1;
                    continue;
                }
                if(type>=7) {
                    if(n) return 0;
                    entry=at; eof=1;
                    continue;
                }
                if(counted || at+n>(1ull<<(8*width))) return 0;
                records++;
            } else {
                unsigned offset=(r[1]<<8)|r[2];
                type=r[3];
                data=r+4;
                if(type) {
                    if(offset) return 0;
                    if(type==1 && !n) eof=1;
                    else if((type==2 || type==4) && n==2) {
                        unsigned addr=(r[4]<<8)|r[5];
                        if(type==2) segment=addr<<4;
                        else linear=addr<<16;
                    } else if((type==3 || type==5) && n==4 && !start) {
                        start=1;
                        entry=((U64)r[4]<<8)|r[5];
                        entry=(entry<<(type==3?4:16))+((r[6]<<8)|r[7]);
                    } else return 0;
                    continue;
                }
                at=linear+segment+offset;
                if(offset+n>65536 || at+n>0x100000000ull) return 0;
            }
            if(!n || !adjust(&at,section_adjust) || at>0x100000000ull-n) return 0;
            if(hex_output) {
                if(bytes+n>input_size/2) return 0;
                memcpy(decoded+bytes,data,n);
                if(count && (U64)blocks[count-1].address+blocks[count-1].size==at)
                    blocks[count-1].size+=n;
                else {
                    if(count>=LIMIT/sizeof *blocks) return 0;
                    blocks[count++]=(FlashBlock){at,n,decoded+bytes};
                }
                bytes+=n;
            } else if(!pass) {
                if(base>at) base=at;
                if(end<at+n) end=at+n;
            } else {
                unsigned p=at-base;
                for(unsigned i=0;i<n;i++,p++) {
                    unsigned bit=1u<<(p%8);
                    if(seen[p/8]&bit) return 0;
                    seen[p/8]|=bit;
                    result_bytes[p]=data[i];
                }
            }
        }
        if(!eof) return 0;
        if(hex_output) return firmware_write(count,entry,0);
        if(!pass) {
            if(!end) base=0;
            if(pad_to>end) end=pad_to;
            if(end>0x100000000ull || end-base>LIMIT) return 0;
            used=end-base;
            memset(result_bytes,gap_byte,used);
            memset(seen,0,(used+7)/8);
        }
    }
    return 1;
}

// Strip the final PE image before the SDK's objcopy -O binary step.
// Keep all live section RVAs and raw file offsets. Holes from interior
// debug sections are cleared. A trailing debug span can be reclaimed.
static int strip_pe(unsigned field,unsigned dirs) {
    const byte *opt=source_bytes+field;
    byte *out=result_bytes+field;
    unsigned n=original_count-1,table=field+u16(opt-4),nd=u32(opt+dirs-4);
    unsigned hdr_size=u32(opt+60),align=u32(opt+32);
    unsigned off=u32(opt-12),count=u32(opt-8);
    unsigned last=hdr_size,trim=0,kept=0,init=0,removed=0;
    int long_names=0;
    U64 image=hdr_size,top=hdr_size;
    if(!align || (align&(align-1)) || (count && !off) || count>LIMIT/18) return 0;
    // A mapped CodeView directory may reference external debug data by
    // file offset. Do not move an overlay or leave a stale reference.
    if(nd>6 && (u32(opt+dirs+48) || u32(opt+dirs+52))) return 0;
    for(unsigned i=1;i<=n;i++) {
        const byte *s=source_bytes+table+40*(i-1);
        unsigned rva=u32(s+12),size=u32(s+16),pos=u32(s+20),flags=u32(s+36);
        unsigned span=u32(s+8)?u32(s+8):size;
        U64 end=(U64)rva+span;
        // These are fully linked images. PE base relocations live in a
        // data directory and remain intact, unlike COFF link fixups.
        if(u32(s+24) || u32(s+28) || u32(s+32) || end>0xffffffffu ||
           (s[0]=='/' && !off)) return 0;
        if(size) {
            if(pos<last || !fits(pos,size)) return 0;
            last=pos+size;
        }
        if(end>image) image=end;
        if(flags&SCN_DATA) init+=size;
        if(!selected(names[i]) || same(names[i],".gnu_debuglink")) {
            if(flags&(SCN_CODE|SCN_EXEC|SCN_WRITE|SCN_BSS)) return 0;
            unsigned entry=u32(opt+16);
            if(entry && entry>=rva && entry<end) return 0;
            for(unsigned j=0;j<nd;j++) {
                const byte *dir=opt+dirs+8*j;
                unsigned addr=u32(dir),length=u32(dir+4);
                if((addr || length) && addr<end && (U64)addr+(length?length:1)>rva) return 0;
            }
            if(size) {
                if(!trim) trim=pos;
                memset(result_bytes+pos,0,size);
            }
            if(flags&SCN_DATA) removed+=size;
            continue;
        }
        if(size) trim=0;
        if(s[0]=='/') long_names=1;
        if(end>top) top=end;
        memcpy(result_bytes+table+40*kept,s,40);
        coff_index[i]=++kept;
    }
    if(!kept || (off && off<last)) return 0;
    memset(result_bytes+table+40*kept,0,40*(n-kept));
    put16(out-18,kept);
    put16(out-2,u16(opt-2)|0x204|((all || unused)?8:0));
    // Some GNU linkers already exclude debug sections from initialized
    // data. Adjust totals only when they describe the original layout.
    if(init==u32(opt+8)) put32(out+8,init-removed);
    if(((image+align-1)&-(U64)align)==u32(opt+56))
        put32(out+56,(top+align-1)&-(U64)align);

    unsigned tail=off?off:last,len=0;
    const byte *symbols=source_bytes+tail;
    if(off) {
        if(!fits(off,18*count+4)) return 0;
        tail+=18*count;
        len=u32(source_bytes+tail);
        if(len<4 || !fits(tail,len) || (len>4 && source_bytes[tail+len-1])) return 0;
        tail+=len;
    }
    const byte *strings=symbols+18*count;
    // Keep padding between the raw data and the COFF table, as well as
    // standalone overlays. Long live names can require a string table
    // even after the last symbol has gone (e.g. the SDK's .eh_frame).
    used=trim?trim:last;
    if(off && off>last) {
        memcpy(result_bytes+used,source_bytes+last,off-last);
        used+=off-last;
    }
    unsigned start=used;
    for(unsigned i=0;i<count;) {
        const byte *s=symbols+18*i;
        unsigned sec=u16(s+12),type=u16(s+14),storage=s[16],aux=s[17];
        char buf[9];
        if(aux>=count-i || (sec>n && sec<0xfffe) || !coff_symbol(s,strings,len,buf)) return 0;
        i+=1+aux;
        if(all || unused || sec==0xfffe || (storage>=100 && storage<=103) ||
           (sec && sec<=n && !coff_index[sec])) continue;
        // Function auxiliary records point at debug symbols and line
        // numbers. Drop them while keeping the live function definition.
        int definition=storage==3 && !type && aux==1 && sec && sec<=n;
        if(aux && !definition && !(aux==1 && (storage==2 || storage==3) && (type&0x30)==0x20))
            return 0;
        unsigned bytes=definition?36:18;
        int p=reserve(bytes,1);
        if(p<0) return 0;
        byte *dest=result_bytes+p;
        memcpy(dest,s,bytes);
        dest[17]=definition;
        if(sec && sec<=n) put16(dest+12,coff_index[sec]);
        if(definition) {
            byte *a=dest+18;
            if(a[14] || (u16(a+12) && u16(a+12)!=sec)) return 0;
            if(u16(a+12)) put16(a+12,coff_index[sec]);
            put16(a+6,0);
        }
    }
    unsigned base=used;
    int need_strings=base!=start || long_names;
    if(need_strings) {
        if(reserve(4,1)<0) return 0;
        for(unsigned i=1;i<=n;i++) if(coff_index[i]) {
            byte *s=result_bytes+table+40*(coff_index[i]-1);
            if(!coff_put_name(s,0,names[i],base,1)) return 0;
        }
        for(unsigned p=start;p<base;) {
            byte *s=result_bytes+p;
            if(!u32(s) && !coff_put_name(s,0,(const char *)strings+u32(s+4),base,0)) return 0;
            p+=18*(1+s[17]);
        }
        put32(result_bytes+base,used-base);
    }
    put32(out-12,need_strings?start:0);
    put32(out-8,(base-start)/18);
    int p=reserve(input_size-tail,1);
    if(p<0) return 0;
    memcpy(result_bytes+p,source_bytes+tail,input_size-tail);
    return 1;
}

// PE32/PE32+ is a linked image, so never repack its sections as an
// unlinked COFF object. Preserve the DOS stub, directories and overlay.
static const char *rewrite_pe(void) {
    if(rule_count || extract_symbol || add_count || binding_rules || symbol_prefix || section_prefix || alloc_prefix ||
       (debug && pe_edits()) || temporary || locals || keep || dwo || debug_only || debug_mode ||
       transform() || padding || coff_names_set || section_edits() || entry_edits())
        return "use a plain PE copy, header edits or stripping separately";

    // coff_read has already bounded the header, section table and raw data.
    unsigned pos=u32(source_bytes+60),field=pos+24;
    const byte *header=source_bytes+field;
    unsigned bytes=u16(header-4),width=hdr.machine==0x8664?8:4;
    unsigned directories=width==8?112:96;
    if(pos<64 || pos%4 || bytes<directories || !(u16(header-2)&2) ||
       u32(header+60)>input_size || u32(header+60)<field+bytes+40*(original_count-1) ||
       u32(header+directories-4)>(bytes-directories)/8)
        return "invalid PE optional header";
    if(u32(header+directories-4)>4) {
        // Unlike other directory entries, the certificate table uses a
        // file offset. A header edit would invalidate the image signature.
        unsigned off=u32(header+directories+32),size=u32(header+directories+36);
        if(off || size) {
            if(!size || off<u32(header+60) || !fits(off,size)) return "invalid PE certificate table";
            if(pe_edits() || debug) return "cannot edit a signed PE image";
        }
    }
    memcpy(result_bytes,source_bytes,input_size);
    used=input_size;
    if(!pe_edits() && !debug) return 0;
    if(debug && !strip_pe(field,directories)) return "invalid or unsupported PE strip layout";
    byte *out=result_bytes+field;
    if(subsystem.set) put16(out+68,subsystem.value);
    if(major_version.set) put16(out+48,major_version.value);
    if(minor_version.set) put16(out+50,minor_version.value);
    U64 reserve=0;
    for(unsigned i=0;i<4;i++) {
        byte *p=out+72+width*i;
        U64 n=u32(p);
        if(width==8) n|=(U64)u32(p+4)<<32;
        if(pe_memory[i].set) {
            n=pe_memory[i].value;
            if(width==4 && n>0xffffffffu) return "PE32 memory size out of range";
            put32(p,n);
            if(width==8) put32(p+4,n>>32);
        }
        if(!(i&1)) reserve=n;
        else if(pe_memory[i-1].set && n>reserve) return "PE commit exceeds reserve";
    }

    // Sum the complete file as little-endian words with end-around carry,
    // zeroing CheckSum and padding only the sum of an odd-length overlay.
    put32(out+64,0);
    U64 sum=0;
    for(unsigned i=0;i+1<used;i+=2) sum+=u16(result_bytes+i);
    if(used&1) sum+=result_bytes[used-1];
    while(sum>>16) sum=(sum&65535)+(sum>>16);
    put32(out+64,sum+used);
    return 0;
}

static const char *rewrite_object(const char *src) {
    for(int i=0;i<rule_count;i++) rules[i].matched=rules[i].occupied=0;
    if(transform() && (debug_only || editing || dwo))
        return "cannot combine byte transforms with section files or debug splitting";
    used=symcount=symtab=strtab=shndx=shstrings=sec_count=0;
    if(hex_input) return firmware_decode()?0:"invalid, overlapping or oversized firmware input";
    int is_elf=fits(0,4) && u32(source_bytes)==0x464c457f;
    int coff=0;
    elf32=linked_image=0;
    if(input_format==RAW) {
        elf32=output_format==ELF32;
        if(!raw_read(src)) return "not enough memory";
    }
    else if(elf_format(input_format) || (input_format==AUTO && is_elf)) {
        elf32=fits(0,5) && source_bytes[4]==1;
        int target=elf32?ELF32:ELF;
        if((elf_format(input_format) && input_format!=target) ||
           (elf_format(output_format) && output_format!=target)) return "ELF class does not match target";
        if(!elf_read(src!=0)) return elf32?"invalid or unsupported ELF32 input":"invalid or unsupported ELF64 input";
    } else {
        if(!coff_read()) return "unsupported input format";
        if(!coff_target(hdr.machine)) return "PE machine does not match target";
        if(output_format==ELF32) {
            if(!normalize_coff32()) return "unsupported i386 COFF to ELF32 conversion";
        } else coff=1;
    }
    if(add_count && output_format==RAW) return "adding symbols requires object output";
    if(binding_rules && (coff || output_format==RAW || coff_format(output_format))) {
        if(!coff || hdr.machine!=COFF_AMD64 || hdr.type!=1 || output_format==RAW)
            return "symbol binding requires ELF or AMD64 COFF object output";
        if(localize_hidden) return "hidden visibility requires ELF output";
    }
    if(dwo && (coff || input_format==RAW || output_format==RAW || coff_format(output_format)))
        return "split DWARF requires ELF input and output";
    if(debug_only && (coff || output_format==RAW || coff_format(output_format)))
        return "separate debug information requires ELF output";
    if(debug_mode && coff) return "debug compression options require ELF input";
    if(!coff) original_count=sec_count;
    if(only) {
        for(unsigned i=1;i<original_count;i++)
            if(find_rule(ONLY,names[i]) && find_rule(REMOVE,names[i]))
                return "section matches both remove and copy options";
    }
    if(editing || dumps) {
        if((coff && (hdr.machine!=COFF_AMD64 || hdr.type!=1 || elf_format(output_format))) ||
           (!coff && coff_format(output_format)) || (editing && output_format==RAW))
            return "section files require ELF or AMD64 COFF objects";
        const char *error=section_files(coff);
        if(error) return error;
    }
    if(dump_only() && input_format!=RAW) {
        used=input_size;
    } else if(linked_image && !debug_mode && !debug_only && !debug &&
              !locals && !temporary && !dwo && !rule_count) {
        memcpy(result_bytes,source_bytes,input_size);
        used=input_size;
    } else if(output_format==RAW) {
        if((elf32 || padding || section_edits() || hex_output) && !coff && hdr.type!=1 && !load_addresses())
            return "invalid or ambiguous ELF load segments";
        if(hex_output) return firmware_encode()?0:"invalid or oversized firmware layout";
        if(!flatten()) return "cannot extract selected sections";
    } else if(coff) {
        if(section_edits() || entry_edits()) return "cannot edit addresses in COFF output";
        if(elf_format(output_format)) return "use objconv for COFF to ELF conversion";
        if(hdr.type==2) return rewrite_pe();
        if(!emit_coff()) return add_error?add_error:"invalid or unsupported COFF object";
    } else {
        if(coff_format(output_format)) return "use objconv for ELF to COFF conversion";
        if(extract_symbol) hdr.entry=0;
        else if(!place_entry(&hdr.entry)) return "entry address out of range";
        if(add_count && (dwo==EXTRACT_DWO || !prepare_additions()))
            return "cannot add symbols to this object";
        memset(required,0,symcount);
        if(!emit_elf()) return add_error?add_error:"invalid section, required symbol or output too large";
    }
    return 0;
}

// GNU/System V, Windows and BSD archives. Headers and long-name references stay in
// physical order, including duplicate names. Never extract to the filesystem.
enum { AR_HEADER=60, AR_MEMBERS=4096 };
typedef struct {
    unsigned input,size,output,extra,name_len,path_ref;
    unsigned symbols,count,strings;
    byte coff_stride,indexed,import,small;
    const byte *name;
    byte *external;
    unsigned origin,next;
} ArMember;
typedef struct {
    const byte *directory,*second,*longs;
    unsigned directory_size,second_size,long_bytes,long_end,count;
    unsigned word,map_extra,gnu_word;
    int sorted,bsd,darwin,little,windows_names,imports,thin;
    ArMember members[AR_MEMBERS];
} Archive;
static Archive archive;
static byte *ar_stage;
typedef struct { unsigned name,member; } ArExport;
static void ar_sort(ArExport *v,unsigned n,const byte *names);

static unsigned ar_even(unsigned n) { return n+(n&1); }
static U32 ar_word(const byte *p) {
    return (U32)p[0]<<24 | p[1]<<16 | p[2]<<8 | p[3];
}
static void ar_put(byte *p,U32 n) {
    p[0]=n>>24; p[1]=n>>16; p[2]=n>>8; p[3]=n;
}
// GNU maps always use big-endian words. BSD ranlib uses target order.
// A nonzero high half cannot address a member in the bounded archive.
static unsigned ar_read(const byte *p,unsigned w,int little) {
    if(little) return w==8 && u32(p+4)?~0u:u32(p);
    return w==8 && ar_word(p)?~0u:ar_word(p+w-4);
}
static void ar_store(byte *p,unsigned w,int little,unsigned n) {
    if(little) {
        put32(p,n);
        if(w==8) put32(p+4,0);
    } else {
        if(w==8) ar_put(p,0);
        ar_put(p+w-4,n);
    }
}
static int ar_number(const byte *s,unsigned n,unsigned radix,unsigned *out) {
    // Special members can have blank metadata, but the size is mandatory.
    unsigned i=0;
    U64 v=0;
    while(i<n && (unsigned)(s[i]-'0')<radix) v=v*radix+s[i++]-'0';
    if(out) {
        if(!i || v>LIMIT) return 0;
        *out=v;
    }
    while(i<n) if(s[i++]!=' ') return 0;
    return 1;
}
static void ar_decimal(byte *p,unsigned n) {
    unsigned digits=1;
    for(unsigned k=n;k>=10;k/=10) digits++;
    while(digits) { p[--digits]='0'+n%10; n/=10; }
}
static void ar_header(byte *h,const byte *original,unsigned n) {
    if(!original) { memset(h,' ',48); h[0]='/'; }
    else if(h!=original) memcpy(h,original,48);
    if(!original || deterministic) {
        memset(h+16,' ',32);
        h[16]=h[28]=h[34]='0';
        memcpy(h+40,"100644",6);
    }
    memset(h+48,' ',10);
    h[58]=96; h[59]='\n';
    if(n&1) h[AR_HEADER+n]='\n';
    ar_decimal(h+48,n);
}
static int ar_name(const byte *s,unsigned n,int thin) {
    // Only references in the input thin archive may use absolute paths
    // or parent components. Regular archive labels stay relative.
    if(!n || n>255 || s[n-1]=='/') return 0;
    for(unsigned i=thin && s[0]=='/';i<n;) {
        unsigned begin=i;
        while(i<n && s[i]!='/') {
            if(s[i]<32 || s[i]==127 || s[i]=='\\' || s[i]==':') return 0;
            i++;
        }
        if(i==begin || s[i-1]==' ') return 0;
        if(s[i-1]=='.' && !(i<n && (i==begin+1 ||
           (thin && i==begin+2 && s[begin]=='.')))) return 0;
        i++;
    }
    return 1;
}

static ArMember *ar_find(Archive *a,unsigned pos) {
    unsigned lo=0,hi=a->count;
    while(lo<hi) {
        unsigned mid=(lo+hi)/2;
        if(a->members[mid].input<pos) lo=mid+1;
        else hi=mid;
    }
    return lo<a->count && a->members[lo].input==pos?a->members+lo:0;
}
static int ar_target(Archive *a,unsigned pos) {
    ArMember *m=ar_find(a,pos);
    if(!m) return 0;
    m->indexed=1;
    return 1;
}

static int bsd_check_map(Archive *a,int little) {
    const byte *p=a->directory;
    unsigned n=a->directory_size,w=a->word;
    if(n<2*w) return 0;
    unsigned bytes=ar_read(p,w,little);
    if(bytes>n-2*w || bytes%(2*w)) return 0;
    unsigned len=ar_read(p+w+bytes,w,little);
    const byte *strings=p+2*w+bytes;
    unsigned space=n-2*w-bytes;
    if(len>space || space-len>7 || (len && strings[len-1])) return 0;
    for(unsigned i=len;i<space;i++) if(strings[i]) return 0;
    for(unsigned i=0;i<bytes;i+=2*w) {
        unsigned at=ar_read(p+w+i,w,little);
        if(at>=len || !strings[at] || (at && strings[at-1]) ||
           !ar_target(a,ar_read(p+2*w+i,w,little))) return 0;
    }
    return 1;
}
// The COFF second linker member uses little-endian offsets for every
// physical member, then 1-based 16-bit owners sorted by symbol name.
// Require agreement with the big-endian first member before rewriting.
static int ar_check_second(Archive *a,unsigned count) {
    const byte *data=a->second;
    unsigned size=a->second_size,num=a->count;
    if(size<8+4*num || u32(data)!=num || u32(data+4+4*num)!=count ||
       count>(size-8-4*num)/2 || count>LIMIT/sizeof(ArExport)) return 0;
    for(unsigned i=0;i<num;i++) if(u32(data+4+4*i)!=a->members[i].input) return 0;
    ArExport *items=(ArExport *)new_symbols;
    unsigned pos=4+4*count;
    for(unsigned i=0;i<count;i++) {
        items[i]=(ArExport){pos,ar_word(a->directory+4+4*i)};
        pos+=length((const char *)a->directory+pos)+1;
    }
    ar_sort(items,count,a->directory);
    unsigned off=8+4*num+2*count;
    for(unsigned i=0;i<count;i++) {
        unsigned owner=u16(data+8+4*num+2*i);
        const char *name=(const char *)a->directory+items[i].name;
        unsigned len=length(name)+1;
        if(!owner || owner>num || a->members[owner-1].input!=items[i].member ||
           len>size-off || !same(name,(const char *)data+off)) return 0;
        off+=len;
    }
    return off==size || (off+1==size && !data[off]);
}

static int ar_check_map(Archive *a) {
    const byte *data=a->directory;
    if(!data) return 1;
    if(a->word) {
        // BSD has no endian tag. A plausible length is insufficient:
        // validate every pair, preferring native order as KTCC does.
        if(bsd_check_map(a,1)) { a->little=1; return 1; }
        // The failed interpretation may have marked a plain data member.
        for(unsigned i=0;i<a->count;i++) a->members[i].indexed=0;
        return bsd_check_map(a,0);
    }
    unsigned n=a->directory_size,w=a->gnu_word;
    if(n<w) return 0;
    unsigned count=ar_read(data,w,0);
    if(count>(n-w)/w) return 0;
    unsigned p=w+w*count;
    for(unsigned i=0;i<count;i++) {
        if(p>=n || !data[p] || !ar_target(a,ar_read(data+w+w*i,w,0))) return 0;
        while(p<n && data[p]) p++;
        if(p==n) return 0;
        p++;
    }
    // GNU ar may count a final NUL alignment byte in the member size.
    if(p!=n && (p+1!=n || data[p])) return 0;
    return !a->second || ar_check_second(a,count);
}

static int ar_label(const byte *s,unsigned n,const char *text) {
    return n==length(text) && starts((const char *)s,text);
}

// #1/len includes the entire name field in the member size. BSD may
// store exactly len name bytes. LLVM and Darwin pad them with NULs.
static int ar_member(Archive *a,const byte *h,unsigned pos,unsigned len,unsigned n) {
    const byte *name=h;
    unsigned extra=0,origin=0;
    if(len>=3 && starts((const char *)h,"#1/")) {
        if(a->longs || (a->directory && !a->word) ||
           !ar_number(h+3,len-3,10,&extra) || !extra || extra>n || extra>272) return 0;
        name=h+AR_HEADER;
        len=extra;
        while(len && !name[len-1]) len--;
        a->bsd=1;
        if(((pos+AR_HEADER+extra)|(pos+AR_HEADER+n))&7) a->darwin=0;
    } else {
        a->darwin=0;
        if(!a->thin && h[len-1]=='/') len--;
    }
    if(h[0]=='/') {
        unsigned at;
        byte end=a->windows_names?0:'\n';
        unsigned sep=1;
        while(sep<len && (unsigned)(h[sep]-'0')<10) sep++;
        if(sep<len && (!a->thin || h[sep]!=':' ||
           !ar_number(h+sep+1,len-sep-1,10,&origin) || origin<8 || (origin&1))) return 0;
        if(!ar_number(h+1,sep-1,10,&at) || at>=a->long_end ||
           (at && a->longs[at-1]!=end) || a->longs[at]<32) return 0;
        // Every string and its delimiter was checked in ar_parse.
        name=a->longs+at;
        len=0;
        while(name[len]!=end) len++;
        if(!a->windows_names) len--;
    } else {
        if(!ar_name(name,len,0)) return 0;
        int sorted=ar_label(name,len,"__.SYMDEF SORTED");
        int wide_sorted=ar_label(name,len,"__.SYMDEF_64 SORTED");
        int wide=wide_sorted || ar_label(name,len,"__.SYMDEF_64");
        if(wide || sorted || ar_label(name,len,"__.SYMDEF")) {
            if(pos!=8) return 0;
            a->directory=h+AR_HEADER+extra;
            a->directory_size=n-extra;
            a->word=wide?8:4;
            a->bsd=1;
            a->map_extra=extra;
            a->sorted=sorted || wide_sorted;
            return 1;
        }
    }
    if(a->count==AR_MEMBERS) return 0;
    ArMember *m=a->members+a->count++;
    *m=(ArMember){.input=pos,.size=n-extra,.extra=extra,.name_len=len,.name=name,.origin=origin};
    return 1;
}

static int ar_parse(Archive *a,const byte *file,unsigned size) {
    if(size<8) return 0;
    a->thin=starts((const char *)file,"!<thin>\n");
    if(!a->thin && !starts((const char *)file,"!<arch>\n")) return 0;
    a->directory=a->second=a->longs=0;
    a->count=a->long_bytes=a->long_end=0;
    a->word=a->map_extra=a->sorted=0;
    a->gnu_word=4;
    a->bsd=a->little=a->windows_names=a->imports=0;
    a->darwin=1;
    for(unsigned pos=8;pos<size;) {
        const byte *h=file+pos;
        if(size-pos<AR_HEADER) return 0;
        // Only GNU directory and string-table members have payloads in
        // a thin archive. Object sizes can be stale, including parity.
        int proxy=a->thin && h[0]=='/' && (unsigned)(h[1]-'0')<10;
        unsigned n=0;
        if(h[58]!=96 || h[59]!='\n' ||
           !ar_number(h+16,12,10,0) || !ar_number(h+28,6,10,0) ||
           !ar_number(h+34,6,10,0) || !ar_number(h+40,8,8,0) ||
           (unsigned)(h[48]-'0')>=10 || !ar_number(h+48,10,10,proxy?0:&n) ||
           ar_even(n)>size-pos-AR_HEADER) return 0;
        const byte *data=h+AR_HEADER;
        if((n&1) && data[n]!='\n') return 0;
        unsigned len=16;
        while(len && h[len-1]==' ') len--;
        if(!len) return 0;
        if((len==1 && h[0]=='/') || ar_label(h,len,"/SYM64/")) {
            if(pos==8) {
                if(len>1) a->gnu_word=8;
                a->directory=data;
                a->directory_size=n;
            } else {
                if(a->thin || !a->directory || a->word || a->gnu_word!=4 || a->second ||
                   len!=1 || pos!=8+AR_HEADER+ar_even(a->directory_size)) return 0;
                a->second=data;
                a->second_size=n;
            }
        } else if(len==2 && h[0]=='/' && h[1]=='/') {
            if(a->longs || a->count || a->word) return 0;
            a->longs=data;
            a->long_bytes=a->long_end=n;
            // Windows uses NUL-terminated entries and GNU uses "/\n".
            for(unsigned i=0;i<n && data[i]!='\n';i++)
                if(!data[i]) { a->windows_names=1; break; }
            if(a->thin && a->windows_names) return 0;
            byte end=a->windows_names?0:'\n';
            for(unsigned i=0;i<n;) {
                // llvm-lib counts the final LF after a Windows NUL.
                if(i+1==n && (data[i]==end || data[i]=='\n')) { a->long_end=i; break; }
                unsigned start=i;
                while(i<n && data[i]!=end) i++;
                if(i==n || i==start || (!a->windows_names && data[i-1]!='/') ||
                   !ar_name(data+start,i-start-(a->windows_names?0:1),a->thin)) return 0;
                i++;
            }
        } else if((a->thin && !proxy) || !ar_member(a,h,pos,len,n)) return 0;
        pos+=AR_HEADER+ar_even(n);
    }
    return ar_check_map(a);
}

// All references to the same external file use a single immutable snapshot.
// Separate source storage leaves the main input available for ar_finish's
// string workspace. Reserve these pages only for thin archives.
typedef struct { char path[4096]; unsigned head; } ThinFile;
typedef struct {
    unsigned count,slots[2*AR_MEMBERS];
    Archive inner;
    byte labels[AR_MEMBERS][256];
    ThinFile files[AR_MEMBERS];
} ThinWork;
static ThinWork *thin_work;
static byte *thin_data;

static unsigned *thin_slot(void) {
    for(unsigned h=path_hash();;h++) {
        unsigned *slot=thin_work->slots+(h&(2*AR_MEMBERS-1));
        if(!*slot || same(thin_work->files[*slot-1].path,path_a)) return slot;
    }
}

static const char *thin_bind(Archive *a,const char *src) {
    static char root[4096],joined[4096];
    if(!normalize(src,root)) return "invalid thin archive path";
    unsigned prefix=length(root);
    while(prefix && root[prefix-1]!='/') prefix--;
    if(!thin_work) thin_work=(ThinWork *)workspace(sizeof *thin_work);
    if(!thin_work) return "not enough memory for thin archive";
    thin_work->count=0;
    memset(thin_work->slots,0,sizeof thin_work->slots);
    for(unsigned i=0;i<a->count;i++) {
        ArMember *m=a->members+i;
        unsigned n=m->name[0]=='/'?(root[1]==':'?2:0):prefix;
        if(n+m->name_len>=sizeof joined) return "thin member path too long";
        memcpy(joined,root,n);
        memcpy(joined+n,m->name,m->name_len);
        joined[n+m->name_len]=0;
        if(!normalize_mode(joined,path_a,1) || same(path_a,root))
            return "invalid thin member path";
        unsigned *slot=thin_slot();
        if(!*slot) {
            ThinFile *f=thin_work->files+thin_work->count;
            *slot=++thin_work->count;
            memcpy(f->path,path_a,length(path_a)+1);
            f->head=0;
        }
        ThinFile *f=thin_work->files+*slot-1;
        m->next=f->head;
        f->head=i+1;
    }
    // In-place strip may receive several paths, including an external
    // object *before* the archive that refers to it.
    for(int i=0;i<file_count;i++) {
        if(!normalize(output_path?output_path:files[i],path_a) || *thin_slot())
            return "would overwrite a thin archive input";
    }
    return 0;
}

static const char *thin_preflight(void) {
    for(int i=0;i<file_count;i++) {
        if(os(11,31,files[i],source_bytes,8) || !starts((char *)source_bytes,"!<thin>\n"))
            continue;
        long size=snapshot(files[i],source_bytes,LIMIT);
        if(size<0 || !ar_parse(&archive,source_bytes,size) || !archive.thin)
            return "invalid thin archive";
        const char *error=thin_bind(&archive,files[i]);
        if(error) return error;
    }
    return 0;
}

// Keep valid local labels byte for byte. For an external path retain
// its directory suffix without a root or escaping parent components.
static void thin_label(ArMember *m,byte *out) {
    const byte *s=m->name;
    if(ar_name(s,m->name_len,0)) return;
    unsigned n=0;
    for(unsigned i=s[0]=='/';i<m->name_len;i++) {
        unsigned begin=i;
        while(i<m->name_len && s[i]!='/') i++;
        unsigned len=i-begin;
        if(len==1 && s[begin]=='.') continue;
        if(len==2 && s[begin]=='.' && s[begin+1]=='.') {
            while(n && out[--n]!='/') {}
        } else {
            if(n) out[n++]='/';
            memcpy(out+n,s+begin,len);
            n+=len;
        }
    }
    m->name=out;
    m->name_len=n;
}

// Reject data and foreign architectures even for unindexed proxies.
// The regular object readers then check all section and symbol records.
static int thin_object(const byte *p,unsigned n) {
    if(n<20) return 0;
    if(u32(p)==0x464c457f) return p[4]==2 && u16(p+16)==1 && u16(p+18)==62;
    if(u32(p)==0xffff0000u) return u16(p+6)==COFF_AMD64;
    return u16(p)==COFF_AMD64 && !u16(p+16) && !(u16(p+18)&2);
}

static const char *thin_load(Archive *a,const char *src,unsigned size) {
    const char *error=thin_bind(a,src);
    if(error) return error;
    if(!thin_data) thin_data=workspace(LIMIT);
    if(!thin_data) return "not enough memory for external members";
    Archive *inner=&thin_work->inner;
    unsigned total=0,expanded=8;
    for(unsigned i=0;i<thin_work->count;i++) {
        ThinFile *f=thin_work->files+i;
        byte *p=thin_data+total;
        long n=snapshot(f->path,p,LIMIT-size-total);
        if(n<8) {
            print(f->path); print(": ");
            return "cannot read external archive input or file too large";
        }
        total+=n;
        int nested=starts((char *)p,"!<arch>\n");
        if(nested && !ar_parse(inner,p,n)) return "invalid thin archive container";
        for(unsigned j=f->head;j;j=a->members[j-1].next) {
            ArMember *m=a->members+j-1;
            if(m->origin) {
                // Check against real object headers, never a directory,
                // a payload or a header-shaped byte sequence inside it.
                ArMember *e=nested?ar_find(inner,m->origin):0;
                if(!e) return "invalid nested archive offset";
                m->name=e->name;
                m->name_len=e->name_len;
                m->external=p+e->input+AR_HEADER+e->extra;
                m->size=e->size;
            } else {
                thin_label(m,thin_work->labels[j-1]);
                m->external=p;
                m->size=n;
            }
            expanded+=AR_HEADER+ar_even(m->size);
            if(expanded>LIMIT) return "expanded thin archive too large";
            if(!thin_object(m->external,m->size)) return "expected an x86-64 thin archive object";
        }
    }
    return 0;
}

// Keep equal names in physical member order. The offset into the string
// table breaks ties even when several definitions share a member.
static int ar_less(ArExport x,ArExport y,const byte *names) {
    const byte *p=names+x.name,*q=names+y.name;
    while(*p && *p==*q) { p++; q++; }
    return *p==*q?x.name<y.name:*p<*q;
}
static void ar_sift(ArExport *v,unsigned k,unsigned n,const byte *names) {
    ArExport x=v[k];
    while(2*k+1<n) {
        unsigned j=2*k+1;
        if(j+1<n && ar_less(v[j],v[j+1],names)) j++;
        if(!ar_less(x,v[j],names)) break;
        v[k]=v[j];
        k=j;
    }
    v[k]=x;
}
static void ar_sort(ArExport *v,unsigned n,const byte *names) {
    for(unsigned k=n/2;k;k--) ar_sift(v,k-1,n,names);
    while(n>1) {
        ArExport x=v[0];
        v[0]=v[--n]; v[n]=x;
        ar_sift(v,0,n,names);
    }
}

// Short COFF imports and BigObj have the same anonymous signature.
// Version zero stores an ordinal or hint and exactly two terminated
// strings, plus an explicit DLL export name for EXPORTAS.
static const char *ar_import(Archive *a,ArMember *m) {
    const byte *p=source_bytes;
    if(input_size<20 || u16(p+4) || !coff_target(u16(p+6)) ||
       u32(p+12)>input_size-20) return "invalid x86 short import header";
    unsigned end=20+u32(p+12);
    if(end!=input_size) {
        if(!a->darwin || input_size-end>7 || (input_size&7)) return "bad import size";
        for(unsigned i=end;i<input_size;i++) if(p[i]!='\n') return "bad import padding";
    }
    unsigned flags=u16(p+18),kind=flags&3,mode=flags>>2;
    if(kind>2 || mode>4 || (!mode && !u16(p+16))) return "bad import type or ordinal";
    unsigned off=20;
    for(unsigned i=0;i<(mode==4?3:2);i++) {
        unsigned first=off;
        while(off<end && p[off]) off++;
        if(off==end || off==first) return "invalid short import name";
        off++;
    }
    if(off!=end) return "unexpected short import data";
    if(section_edits() || entry_edits()) return "cannot change addresses in a COFF import";
    if(extract_symbol) return "cannot extract sections from a COFF import";
    if(transform()) return "cannot transform bytes in a COFF import";
    if(add_count) return "cannot add symbols to a COFF import";
    if(elf_format(input_format) || elf_format(output_format) || binding_rules || debug_only || dwo || editing || debug_mode)
        return "symbol binding or ELF operation on a COFF import";
    // Neither the public thunk nor its IAT slot can be independently
    // removed or renamed without changing the meaning of the record.
    const char *name=(const char *)p+20;
    char *iat=(char *)result_bytes;
    memcpy(iat,"__imp_",6);
    memcpy(iat+6,name,length(name)+1);
    if(prefix_len || find_rule(DROP,name) || find_rule(DROP,iat))
        return "cannot strip a COFF import name";
    for(int i=0;i<rule_count;i++) {
        const Rule *r=rules+i;
        if(r->action==REDEFINE && !same(r->name,r->to) &&
           (same(name,r->name) || same(iat,r->name) || same(name,r->to) || same(iat,r->to)))
            return "cannot rename or shadow a COFF import";
    }
    m->import=kind+1;
    a->imports=1;
    return 0;
}

static int ar_export(ArExport *list,byte *strings,unsigned *n,unsigned *bytes,
                     unsigned owner,const char *name,int iat) {
    unsigned len=length(name)+1,extra=iat?6:0;
    if(len+extra>LIMIT-*bytes || *n==LIMIT/sizeof(*list)) return 0;
    list[(*n)++]=(ArExport){*bytes,owner};
    if(iat) memcpy(strings+*bytes,"__imp_",6);
    memcpy(strings+*bytes+extra,name,len);
    *bytes+=len+extra;
    return 1;
}

// The rewritten data is in ar_stage. The original input snapshot is no
// longer needed, so use it as scratch for the directory strings. Rebase
// header offsets only after the final directory length is known.
static int ar_finish(Archive *a,unsigned body,byte *scratch) {
    unsigned start=8;
    memcpy(result_bytes,"!<arch>\n",8);
    if(a->directory && (!all || add_count || a->imports || a->second) && dwo!=EXTRACT_DWO) {
        unsigned w=a->word,g=a->gnu_word;
        byte *h=result_bytes+8;
        if(w) memcpy(h,scratch+8,AR_HEADER+a->map_extra);
        byte second_header[AR_HEADER];
        if(a->second) {
            memcpy(h,a->directory-AR_HEADER,AR_HEADER);
            memcpy(second_header,a->second-AR_HEADER,AR_HEADER);
        }
        // LLVM treats a classic inline __.SYMDEF header as an ordinary
        // file. Emit the #1/20 form also accepted by GNU BFD's BSD reader.
        if(w && ((AR_HEADER+a->map_extra)&7)) {
            const byte *label=scratch+8+(a->map_extra?AR_HEADER:0);
            unsigned len=a->map_extra?a->map_extra:16;
            while(len && (!label[len-1] || label[len-1]==' ' || label[len-1]=='/')) len--;
            if(len>20) return 0;
            a->map_extra=20;
            memset(h+AR_HEADER,0,20);
            memcpy(h+AR_HEADER,label,len);
            memcpy(h,"#1/20           ",16);
        }
        byte *map=h+AR_HEADER+a->map_extra;
        // Reuse the object symbol workspace after the last object.
        ArExport *exports=(ArExport *)new_symbols;
        unsigned n=0,bytes=0;
        for(unsigned i=0;i<a->count;i++) {
            ArMember *m=a->members+i;
            const byte *data=ar_stage+m->output+AR_HEADER+m->extra;
            if(m->import) {
                const char *name=(const char *)data+20;
                // DATA has no thunk. CODE and CONST publish both names.
                if(!ar_export(exports,scratch,&n,&bytes,i,name,1) ||
                   (m->import!=2 && !ar_export(exports,scratch,&n,&bytes,i,name,0))) return 0;
                continue;
            }
            const byte *table=data+m->symbols,*strings=data+m->strings;
            for(unsigned j=0;j<m->count;) {
                const char *name;
                char buf[9];
                if(m->coff_stride) {
                    unsigned width=m->coff_stride;
                    const byte *s=table+width*j;
                    j+=1+s[width-1];
                    // External definitions, absolute symbols and COMMON.
                    unsigned sec=coff_sec(s,width);
                    if(s[width-2]!=2 || sec==(width==20?0xfffffffeu:0xfffe) ||
                       (!sec && !u32(s+8))) continue;
                    name=coff_symbol(s,strings,u32(strings),buf);
                    if(!name) return 0;
                } else {
                    Symbol s=read_symbol(table,j++,m->small);
                    unsigned binding=s.info>>4,type=s.info&15;
                    if(!s.index || type==STT_SECTION || type==STT_FILE ||
                       (binding!=STB_GLOBAL && binding!=STB_WEAK && binding!=10)) continue;
                    name=(const char *)strings+s.name;
                }
                if(!*name) continue;
                if(!ar_export(exports,scratch,&n,&bytes,i,name,0)) return 0;
            }
        }
        unsigned table=w?2*w*(n+1):g*(n+1);
        unsigned size=a->map_extra+table+bytes;
        if(w) size+=(0u-AR_HEADER-size)&7;
        start+=AR_HEADER+ar_even(size);
        unsigned second_size=8+4*a->count+2*n+bytes;
        if(a->second) start+=AR_HEADER+ar_even(second_size);
        if(start>LIMIT || body>LIMIT-start) return 0;
        ar_header(h,(w || a->second)?h:0,size);
        if(a->sorted) ar_sort(exports,n,scratch);
        if(w) {
            ar_store(map,w,a->little,2*w*n);
            ar_store(map+table-w,w,a->little,bytes);
        } else {
            if(g==8) memcpy(h,"/SYM64/",7);
            ar_store(map,g,0,n);
        }
        unsigned next_name=0;
        for(unsigned i=0;i<n;i++) {
            unsigned pos=a->members[exports[i].member].output+start;
            if(w) {
                byte *p=map+w+2*w*i;
                ar_store(p,w,a->little,next_name);
                ar_store(p+w,w,a->little,pos);
            } else ar_store(map+g+g*i,g,0,pos);
            // Emit names in directory order too. LLVM's Darwin64 reader
            // iterates strings sequentially when enumerating the armap.
            const byte *name=scratch+exports[i].name;
            unsigned len=length((const char *)name)+1;
            memcpy(map+table+next_name,name,len);
            next_name+=len;
        }
        memset(map+table+bytes,0,size-a->map_extra-table-bytes);
        if(a->second) {
            byte *linker=h+AR_HEADER+ar_even(size);
            ar_header(linker,second_header,second_size);
            byte *p=linker+AR_HEADER;
            put32(p,a->count);
            for(unsigned i=0;i<a->count;i++) put32(p+4+4*i,start+a->members[i].output);
            put32(p+4+4*a->count,n);
            p+=8+4*a->count;
            ar_sort(exports,n,scratch);
            byte *text=p+2*n;
            for(unsigned i=0;i<n;i++) {
                put16(p+2*i,exports[i].member+1);
                const byte *name=scratch+exports[i].name;
                unsigned len=length((const char *)name)+1;
                memcpy(text,name,len);
                text+=len;
            }
        }
    }
    if(body>LIMIT-start) return 0;
    memcpy(result_bytes+start,ar_stage,body);
    used=start+body;
    return 1;
}

// A GNU inline name terminates at its first slash in readers such as
// LLVM. Move old inline paths into // without changing any existing
// offsets. Reuse a final table padding byte only when appending a name.
static unsigned ar_names(Archive *a,const byte *file) {
    if(a->bsd) return 0;
    // Thin // contains external references. Rebuild it from local
    // labels and resolved nested names rather than leaking source paths.
    unsigned n=a->thin?0:a->long_bytes;
    int windows=a->windows_names || (a->second && !a->longs);
    if(n) memcpy(ar_stage+AR_HEADER,a->longs,n);
    for(unsigned i=0;i<a->count;i++) {
        ArMember *m=a->members+i;
        const byte *name=a->thin?m->name:file+m->input;
        if(name[0]=='/') continue;
        unsigned k=0;
        while(k<m->name_len && name[k]!='/') k++;
        if(k==m->name_len && (!a->thin || (m->name_len<=15 &&
           !ar_label(name,k,"__.SYMDEF") && !ar_label(name,k,"__.SYMDEF_64")))) continue;
        if(!a->thin && n==a->long_bytes) n=a->long_end;
        unsigned need=m->name_len+(windows?1:2);
        if(need>LIMIT-AR_HEADER-n) return LIMIT+1;
        m->path_ref=n+1; // zero means keep the original name field
        memcpy(ar_stage+AR_HEADER+n,name,m->name_len);
        n+=m->name_len;
        if(!windows) ar_stage[AR_HEADER+n++]='/';
        ar_stage[AR_HEADER+n++]=windows?0:'\n';
    }
    if(!n && (!a->longs || a->thin)) return 0;
    ar_header(ar_stage,a->longs?a->longs-AR_HEADER:0,n);
    ar_stage[1]='/';
    return AR_HEADER+ar_even(n);
}

static const char *rewrite_archive(byte *file,unsigned size,const char *src) {
    if(dumps) return "cannot dump a section from an archive";
    if(output_format==RAW) return "cannot flatten an archive";
    Archive *a=&archive;
    if(!ar_parse(a,file,size)) return a->thin?"invalid GNU thin archive":"invalid System V or BSD archive";
    if(a->thin) {
        const char *error=thin_load(a,src,size);
        if(error) return error;
    }
    if(!ar_stage) ar_stage=workspace(LIMIT);
    if(!ar_stage) return "not enough memory for archive";
    unsigned body=ar_names(a,file);
    if(body>LIMIT-8) return "archive name table too large";
    for(unsigned i=0;i<a->count;i++) {
        ArMember *m=a->members+i;
        const byte *h=file+m->input;
        source_bytes=a->thin?m->external:file+m->input+AR_HEADER+m->extra;
        input_size=m->size;
        int elf=input_size>=4 && u32(source_bytes)==0x464c457f;
        int coff=(input_size>=2 && (u16(source_bytes)==COFF_AMD64 ||
                                    u16(source_bytes)==COFF_I386)) || big_object();
        const byte *content=source_bytes;
        unsigned n=m->size;
        if(!coff && input_size>=4 && u32(source_bytes)==0xffff0000u) {
            const char *error=ar_import(a,m);
            if(error) return error;
        } else if(elf || coff) {
            if((elf && coff_format(input_format)) || (coff && elf_format(input_format)))
                return "unexpected archive member format";
            const char *error=rewrite_object(0);
            if(error) return error;
            content=result_bytes;
            n=used;
            if(coff && !elf32) {
                m->coff_stride=coff_width;
                unsigned directory=coff_width==20?48:8;
                m->symbols=u32(content+directory);
                m->count=u32(content+directory+4);
                m->strings=m->symbols+coff_width*m->count;
            } else if(symtab && new_index[symtab]) {
                Section *s=new_sections+new_index[symtab];
                m->symbols=s->offset;
                m->small=elf32;
                m->count=s->size/symbol_size();
                m->strings=new_sections[s->link].offset;
            }
        } else if(m->indexed) return "unrecognized indexed archive member";
        // LLVM BSD aligns payload starts with NUL name padding. Darwin
        // also counts trailing newline padding in object member sizes.
        // Opaque data already includes any original internal padding.
        unsigned pad=a->darwin && (elf || coff)?(-n&7):0;
        const byte *label=m->extra?h+AR_HEADER:h;
        if(a->bsd)
            m->extra=m->name_len+((0u-body-AR_HEADER-m->name_len)&7);
        unsigned size=m->extra+n+pad;
        if(AR_HEADER+ar_even(size)>LIMIT-body) return "archive too large";
        m->output=body;
        byte *out=ar_stage+body;
        ar_header(out,h,size);
        if(m->path_ref) {
            memset(out,' ',16);
            out[0]='/';
            ar_decimal(out+1,m->path_ref-1);
        } else if(a->thin) {
            memset(out,' ',16);
            memcpy(out,m->name,m->name_len);
            out[m->name_len]='/';
        } else if(m->extra) {
            memcpy(out,"#1/",3);
            memset(out+3,' ',13);
            ar_decimal(out+3,m->extra);
            memcpy(out+AR_HEADER,label,m->name_len);
            memset(out+AR_HEADER+m->name_len,0,m->extra-m->name_len);
        }
        memcpy(out+AR_HEADER+m->extra,content,n);
        memset(out+AR_HEADER+m->extra+n,'\n',pad);
        body+=AR_HEADER+ar_even(size);
    }
    if(!ar_finish(a,body,file)) return "archive or symbol index too large";
    return 0;
}

static const char *convert(const char *src,const char *dst) {
    // SYS_MUTATE native file-info ABI (user/common/file-info.inc). Capture
    // before reading or replacing the input, independently for each file.
    // A dump has no object output unless the caller specified one.
    enum { GET_INFO=13, SET_INFO=12, ACCESSED=4, MODIFIED=8 };
    U32 info[4];
    int write_object=!dump_only() || output_path;
    int dates=preserve_dates && write_object;
    name_conflict=0;
    hex_filename=dst;
    transform_error=0;
    if(dates && os(11,GET_INFO,src,info,0)) return "cannot read input dates";
    long bytes=snapshot(src,source_bytes,LIMIT);
    if(bytes<0) return "cannot read input or file too large";
    input_size=bytes;
    if((pe_edits() || input_format==PE32 || output_format==PE32) &&
       (input_format==RAW || !fits(0,64) || u16(source_bytes)!=0x5a4d))
        return "expected a PE image";
    if((editing || dumps || map_count) && !safe_outputs(src,dst,write_object))
        return "conflicting or protected output path";
    if(editing && !load_sections()) return "cannot read section file or payload too large";
    if(verbose) { print("copy "); print(src); print(" -> "); print(dst); print("\r\n"); }
    const char *error;
    if(input_format!=RAW && input_size>=8 && (starts((const char *)source_bytes,"!<arch>\n") ||
        starts((const char *)source_bytes,"!<thin>\n"))) {
        byte *file=source_bytes;
        error=rewrite_archive(file,input_size,src);
        source_bytes=file;
    } else error=rewrite_object(src);
    if(address_error) return address_error;
    if(transform_error) return transform_error;
    if(error) return error;
    const byte *output=dump_only() && input_format!=RAW?source_bytes:result_bytes;
    for(int i=0;i<rule_count;i++) {
        const Rule *r=rules+i;
        if(r->action==DUMP && !publish(r->to,r->dump,r->size))
            return "cannot save section dump";
    }
    if(write_object && !publish(dst,output,used)) return "cannot save output";
    // Set only the access date and modification timestamp. In particular
    // do not copy the source's read-only attribute to a new destination.
    if(dates && os(11,SET_INFO,dst,info,ACCESSED|MODIFIED)) return "cannot set output dates";
    return 0;
}

int object_main(const char *args,int strip) {
    int count=split_args(args);
    if(count>0) count=expand_args(count);
    int action=count<0?0:options(count,strip);
    const char *tool=strip?"strip":"objcopy";
    if(action==1 && response_count && protected_response())
        option_error="would replace response file";
    if(option_error) {
        print(tool); print(": "); print(option_error); print("\r\n");
        return 1;
    }
    if(action==3) { print(tool); print(" (KolibriOS64 ELF32/ELF64)\r\n"); return 0; }
    if(action==4) {
        print(tool); print(" targets for i386 and i386:x86-64\r\n"
              "  elf32-i386               ELF32 relocatable objects\r\n"
              "  elf64-x86-64             ELF64 relocatable objects\r\n"
              "  elf32-i386, elf64-x86-64 linked image stripping\r\n"
              "  pe-i386                  i386 COFF objects and BigObj\r\n"
              "  pe-x86-64, pei-x86-64    AMD64 COFF objects and BigObj\r\n"
              "  pei-i386, pei-x86-64     PE32 and PE32+ image stripping\r\n"
              "  binary                   raw bytes\r\n");
        if(!strip) print("  pe-i386 to elf32-i386    MS COFF objects and archives\r\n"
                         "  elf32-i386, elf64-x86-64 linked image extraction\r\n"
                         "  pei-i386, pei-x86-64     PE32 and PE32+ images\r\n"
                         "  ihex, srec               firmware records\r\n");
        return 0;
    }
    if(action!=1) {
        print(strip?"strip [-s|-S|--strip-unneeded] [-o file] object...\r\n":
              "objcopy [-I binary] [-O binary|elf32-i386|elf64-x86-64] input [output]\r\n"
              "  -O ihex [--set-start address]   -I ihex -O binary\r\n"
              "  -O srec [--srec-len bytes] [--srec-forceS3] [--set-start address]\r\n"
              "  -I srec -O binary|ihex|srec\r\n"
              "  --reverse-bytes count   -i stride -b byte [--interleave-width width]\r\n"
              "  --gap-fill byte   --pad-to end-address\r\n"
              "  --set-start address   --change-start delta   --change-addresses delta\r\n"
              "  --adjust-start delta   --adjust-vma delta\r\n"
              "  --change-section-address name{=|+|-}value   --no-change-warnings\r\n"
              "  --change-section-vma (ELF)   --change-section-lma (binary)\r\n"
              "  -j section   --rename-section old=new[,flags]   --redefine-sym old=new\r\n"
              "  --redefine-syms file   --prefix-symbols prefix\r\n"
              "  --add-symbol name=[section:]value[,local|global|weak][,function|object][,before=name]\r\n"
              "  --prefix-sections prefix   --prefix-alloc-sections prefix\r\n"
              "  --long-section-names enable|disable|keep  (COFF)\r\n"
              "  --subsystem name[:major[.minor]]  (PE images)\r\n"
              "  --stack reserve[,commit]   --heap reserve[,commit]  (PE images)\r\n"
              "  -L --localize-symbol name   --globalize-symbol name   --localize-hidden\r\n"
              "  -G --keep-global-symbol name   -W --weaken-symbol name   --weaken\r\n"
              "  --strip-unneeded-symbol name\r\n"
              "  --strip-symbols|--keep-symbols|--strip-unneeded-symbols file\r\n"
              "  --localize-symbols|--globalize-symbols|--keep-global-symbols|--weaken-symbols file\r\n"
              "  --add-section name=file   --update-section name=file\r\n"
              "  --extract-symbol  (keep symbols without section data or relocations)\r\n"
              "  --extract-dwo  (retain split DWARF sections only)\r\n"
              "  --compress-debug-sections[=zlib|zlib-gabi|zlib-gnu|none]\r\n"
              "  --decompress-debug-sections  (ELF objects and linked images)\r\n"
              "  --add-gnu-debuglink file\r\n"
              "  --dump-section name=file   --set-section-flags name=flags\r\n");
        if(strip) print("  -o, --output-file file   write one object to file\r\n");
        print("  -F, --target format   set input and output together   --info lists targets\r\n"
              "  @file  read options and operands from a response file\r\n"
              "  -g  -x  -X  -R section  -N symbol  -K symbol  --keep-file-symbols  -v\r\n"
              "  -p  --preserve-dates  (copy access date and modification time)\r\n"
              "  -w  --wildcard  (enable symbol patterns, ! excludes matches)\r\n"
              "  --strip-dwo  (remove split DWARF sections)\r\n"
              "  --only-keep-debug  (write a separate ELF debug object)\r\n"
              "  -D  -U  (enable or disable deterministic archive headers)\r\n");
        return action==2 || count==0?0:1;
    }
    // Keep immutable source bytes separate from the rebuilt symbol table.
    unsigned bytes=(3+editing+!!symbol_prefix)*LIMIT+(LIMIT/18)*5;
    bytes=(bytes+7)&~7u;
    source_bytes=workspace(bytes+ORDINARY_STORAGE);
    if(!source_bytes) { print("Not enough memory\r\n"); return 1; }
    section_storage=(Section *)(source_bytes+bytes);
    result_bytes=source_bytes+LIMIT;
    new_symbols=(Symbol *)(result_bytes+LIMIT);
    sym_index=(U32 *)(source_bytes+3*LIMIT);
    required=(byte *)(sym_index+LIMIT/18);
    section_bytes=required+LIMIT/18;
    if(symbol_prefix) {
        name_buffer=(char *)section_bytes+editing*LIMIT;
        memcpy(name_buffer,symbol_prefix,prefix_len);
    }
    if(file_count>1 && input_format!=RAW) {
        const char *error=thin_preflight();
        if(error) { print(tool); print(": "); print(error); print("\r\n"); return 1; }
    }
    int status=0;
    for(int i=0;i<file_count;i++) {
        const char *error=convert(files[i],output_path?output_path:files[i]);
        if(name_conflict) error="rename target already in use";
        if(error) {
            print(tool); print(": "); print(files[i]); print(": "); print(error); print("\r\n");
            status=1;
        }
    }
    if(!status && !quiet_address) {
        for(int i=0;i<address_count;i++) if(!addresses[i].seen) {
            print("objcopy: section address not applied: ");
            print(addresses[i].name);
            print("\r\n");
        }
    }
    return status;
}
