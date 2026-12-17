// Native port of programs/fs/unimg by Magomed Kostoev and Kiril Lipatov.
// FAT12 decoding is local to this application. No image is mounted.
typedef unsigned char Byte;
typedef unsigned short Word;
extern long native_call(long,long,long,long,long);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
enum { PATH_CAP=4096, MAX_DEPTH=64 };
static char args[PATH_CAP],path[PATH_CAP], *input,*destination;
static Byte *disk,*fat,*data,seen[4086];
static unsigned disk_size,cluster_bytes,clusters,root_offset,root_entries;
static int writing;
static const char *error;

static unsigned len(const char *s) {
    unsigned n=0;
    while(s[n]) n++;
    return n;
}
static void print_text(const char *s) {
    unsigned n=len(s);
    while(n) {
        long k=OS(14,1,s,n>512?512:n,0);
        if(k<=0) return;
        s+=k;n-=k;
    }
}
static void field(const char *s,unsigned value) {
    char digits[12], *p=digits+10;
    p[1]=0;*p='\n';
    do {*--p='0'+value%10;value/=10;} while(value);
    print_text(s);print_text(p);
}
static int fail(const char *message) {error=message;return 0;}

static int parse(const char *s) {
    char *av[3],*p=args;
    int n=0;
    while(s && *s) {
        if(*s==' '||*s=='\t') {s++;continue;}
        if(n==3) return -1;
        av[n++]=p;
        int quoted=0;
        while(*s && (quoted || (*s!=' ' && *s!='\t'))) {
            if(*s=='"') quoted=!quoted;
            else *p++=*s;
            s++;
        }
        if(quoted || p==av[n-1]) return -1;
        *p++=0;
    }
    int close=n>=2 && av[n-1][0]=='-' && av[n-1][1]=='e' && !av[n-1][2];
    n-=close;
    if(n<1 || n>2) return -1;
    input=av[0];destination=n==2?av[1]:0;
    return close;
}
int close_requested(const char *s) {return parse(s)==1;}

static unsigned le16(const Byte *p) {return p[0]+256u*p[1];}
static unsigned le32(const Byte *p) {return le16(p)+(le16(p+2)<<16);}
static int load_image(void) {
    unsigned long info[16];
    if(OS(8,input,info,0,0)<0 || (info[1]&16)) return fail("Cannot open image");
    if(info[0]<512 || info[0]>64UL<<20) return fail("Invalid image size");
    disk_size=info[0];
    long base=OS(13,57,(disk_size+4095)&~4095u,0,0);
    if(base<0) return fail("Out of memory");
    disk=(Byte*)base;
    long fd=OS(4,input,0,0,0);
    if(fd<0) return fail("Cannot open image");
    unsigned pos=0;
    while(pos<disk_size) {
        unsigned n=disk_size-pos;
        long k=OS(5,fd,disk+pos,n>32768?32768:n,0);
        if(k<=0) break;
        pos+=k;
    }
    OS(6,fd,0,0,0);
    if(pos!=disk_size) return fail("Short image read");
    unsigned bps=le16(disk+11),spc=disk[13],reserved=le16(disk+14);
    unsigned fats=disk[16],total=le16(disk+19),spf=le16(disk+22);
    root_entries=le16(disk+17);
    if(!total) total=le32(disk+32);
    if(bps<512 || bps>4096 || (bps&(bps-1)) || !spc || spc>128 ||
       (spc&(spc-1)) || !reserved || !fats || !spf || !root_entries ||
       total>disk_size/bps) return fail("Invalid boot sector");
    unsigned root=reserved+fats*spf,first=root+(root_entries*32+bps-1)/bps;
    if(first>=total) return fail("Invalid data region");
    clusters=(total-first)/spc;
    if(!clusters || clusters>=4085 || (clusters+1)*3/2+2>spf*bps)
        return fail("Invalid FAT12 geometry");
    fat=disk+reserved*bps;root_offset=root*bps;data=disk+first*bps;
    cluster_bytes=bps*spc;
    field("Bytes per sector: ",bps);field("Sectors per cluster: ",spc);
    field("Reserved sector count: ",reserved);field("Number of FATs: ",fats);
    field("Max root entries: ",root_entries);field("Total sectors: ",total);
    field("Sectors per FAT: ",spf);field("First FAT: ",reserved*bps);
    field("Root directory: ",root_offset);field("Data region: ",first*bps);
    return 1;
}

static int directory(void) {
    unsigned long info[16];
    long status=OS(8,path,info,0,0);
    if(status==-3 && OS(11,1,path,0,0)==0) return 1;
    if(!status && (info[1]&16)) return 1;
    return fail("Cannot create directory");
}
static int output_root(void) {
    const char *name=destination;
    unsigned n=0;
    if(!name) {
        name=input;
        for(const char *p=input;*p;p++) if(*p=='/') name=p+1;
        const char *prefix="/tmp0/1/";
        while(*prefix) path[n++]=*prefix++;
    }
    if(*name!='/' && !n) path[n++]='/';
    if(n+len(name)>=PATH_CAP) return fail("Output path too long");
    while(*name) path[n++]=*name++;
    while(n>1 && path[n-1]=='/') n--;
    path[n]=0;
    if(writing && n>1) {
        // /tmp0 is a volume selector. Never replace an existing RAM disk.
        if(!destination && !(OS(13,73,0,0,0)&1) &&
           OS(13,73,2,0,96)<0 && !(OS(13,73,0,0,0)&1))
            return fail("Cannot create temporary disk");
        for(unsigned i=1;i<=n;i++) if(!path[i] || path[i]=='/') {
            char old=path[i];path[i]=0;
            if(!directory()) return 0;
            path[i]=old;
        }
    }
    return 1;
}

// Decode the optional sequence of VFAT slots immediately preceding an alias.
typedef struct { Word text[260]; unsigned next,sum,count; } LongName;
static int slot(LongName *lf,const Byte *e) {
    unsigned id=e[0]&63;
    if(!id || id>20 || e[0]&128 || e[12] || le16(e+26)) return fail("Invalid long name");
    if(e[0]&64) {lf->next=id;lf->count=id*13;lf->sum=e[13];}
    if(lf->next!=id || lf->sum!=e[13]) return fail("Invalid name sequence");
    lf->next--;
    for(unsigned i=0;i<13;i++)
        lf->text[lf->next*13+i]=le16(e+2*i+(i<5?1:i<11?4:6));
    return 1;
}
static const Word cp866[]={
    0x410,0x411,0x412,0x413,0x414,0x415,0x416,0x417,
    0x418,0x419,0x41a,0x41b,0x41c,0x41d,0x41e,0x41f,
    0x420,0x421,0x422,0x423,0x424,0x425,0x426,0x427,
    0x428,0x429,0x42a,0x42b,0x42c,0x42d,0x42e,0x42f,
    0x430,0x431,0x432,0x433,0x434,0x435,0x436,0x437,
    0x438,0x439,0x43a,0x43b,0x43c,0x43d,0x43e,0x43f,
    0x2591,0x2592,0x2593,0x2502,0x2524,0x2561,0x2562,0x2556,
    0x2555,0x2563,0x2551,0x2557,0x255d,0x255c,0x255b,0x2510,
    0x2514,0x2534,0x252c,0x251c,0x2500,0x253c,0x255e,0x255f,
    0x255a,0x2554,0x2569,0x2566,0x2560,0x2550,0x256c,0x2567,
    0x2568,0x2564,0x2565,0x2559,0x2558,0x2552,0x2553,0x256b,
    0x256a,0x2518,0x250c,0x2588,0x2584,0x258c,0x2590,0x2580,
    0x440,0x441,0x442,0x443,0x444,0x445,0x446,0x447,
    0x448,0x449,0x44a,0x44b,0x44c,0x44d,0x44e,0x44f,
    0x401,0x451,0x404,0x454,0x407,0x457,0x40e,0x45e,
    0xb0,0x2219,0xb7,0x221a,0x2116,0xa4,0x25a0,0xa0,
};
static int put_char(unsigned *n,unsigned u) {
    if(u<32 || u==127 || u=='/' || u=='\\' || u==':' || u=='"' || u=='*' ||
       u=='?' || u=='<' || u=='>' || u=='|' || u==65535 || (u>=0xd800 && u<0xe000))
        return fail("Invalid filename");
    unsigned k=u<128?0:u<2048?1:u<65536?2:3;
    if(*n+k+1>=PATH_CAP) return fail("Output path too long");
    path[(*n)++]=(k==0?0:k==1?192:k==2?224:240)|(u>>(6*k));
    while(k) {k--;path[(*n)++]=128|((u>>(6*k))&63);}
    path[*n]=0;
    return 1;
}
static int append_name(const Byte *e,LongName *lf,unsigned n) {
    if(n>1) {
        if(n+1>=PATH_CAP) return fail("Output path too long");
        path[n++]='/';path[n]=0;
    }
    unsigned start=n;
    if(lf->count) {
        unsigned sum=0;
        for(unsigned i=0;i<11;i++) sum=(((sum&1)<<7)+(sum>>1)+e[i])&255;
        if(lf->next || sum!=lf->sum) return fail("Invalid name checksum");
        for(unsigned i=0;i<lf->count && lf->text[i];i++) {
            unsigned u=lf->text[i];
            if(u>=0xd800 && u<=0xdbff) {
                if(++i>=lf->count || lf->text[i]<0xdc00 || lf->text[i]>0xdfff)
                    return fail("Invalid UTF-16");
                u=65536+(u-0xd800)*1024+lf->text[i]-0xdc00;
            }
            if(i>=255 || !put_char(&n,u)) return fail("Invalid long name");
        }
    } else {
        for(unsigned i=0;i<11;i++) {
            unsigned c=e[i];
            if(c==' ') continue;
            if(i==8 && !put_char(&n,'.')) return 0;
            if(!i && c==5) c=229;
            if((e[12]&(i<8?8:16)) && c>='A' && c<='Z') c+=32;
            if(!put_char(&n,c<128?c:cp866[c-128])) return 0;
        }
    }
    if(n==start || path[n-1]=='.' || path[n-1]==' ') return fail("Invalid path component");
    return 1;
}

static int claim(unsigned c) {
    if(c<2 || c>=clusters+2 || c>=0xff0 || seen[c])
        return fail("Invalid or shared cluster");
    seen[c]=1;
    return 1;
}
static unsigned next_cluster(unsigned c) {
    unsigned pair=le16(fat+c*3/2);
    return c&1 ? pair>>4 : pair&4095;
}
static int extract(unsigned c,unsigned left) {
    if(writing) {
        print_text("Extracting ");print_text(path);print_text("\n");
        if(OS(11,6,path,0,0)<0) return fail("Cannot create file");
    }
    if(!left && c) return fail("Unexpected cluster on empty file");
    while(left) {
        if(!claim(c)) return 0;
        unsigned n=left<cluster_bytes?left:cluster_bytes;
        const Byte *p=data+(c-2)*cluster_bytes;
        left-=n;
        while(writing && n) {
            unsigned chunk=n>8192?8192:n;
            if(OS(11,7,p,chunk,0)<0) return fail("Write failed");
            n-=chunk;p+=chunk;
        }
        c=next_cluster(c);
        if(!left && c<0xff8) return fail("Excess file clusters");
    }
    if(writing && OS(11,8,0,0,0)<0) return fail("Cannot commit file");
    return 1;
}
static int walk(unsigned c,unsigned depth) {
    if(depth>MAX_DEPTH) return fail("Directory depth exceeded");
    unsigned base=len(path);
    LongName lf;
    lf.count=lf.next=0;
    int done=0;
    do {
        if(depth && !claim(c)) return 0;
        const Byte *e=depth?data+(c-2)*cluster_bytes:disk+root_offset;
        unsigned count=depth?cluster_bytes/32:root_entries;
        for(unsigned i=0;i<count && !done;i++,e+=32) {
            if(!*e) {done=1;break;}
            if(*e==229) {lf.count=lf.next=0;continue;}
            if(e[11]==15) {
                if(!slot(&lf,e)) return 0;
                continue;
            }
            if((e[11]&8) || (*e=='.' && (e[1]==' ' || (e[1]=='.' && e[2]==' ')))) {
                lf.count=lf.next=0;
                continue;
            }
            if(!append_name(e,&lf,base)) return 0;
            lf.count=lf.next=0;
            unsigned head=le16(e+26);
            if(e[11]&16) {
                if((writing && !directory()) || !walk(head,depth+1)) return 0;
            } else if(!extract(head,le32(e+28))) return 0;
            path[base]=0;
        }
        if(!depth) break;
        c=next_cluster(c);
    } while(c<0xff8);
    return 1;
}
int run_unimg(const char *s) {
    if(parse(s)<0) {
        print_text("Usage: unimg image [output/folder] [-e]\n-e: Exit on success\n");
        return 1;
    }
    print_text("File: ");print_text(input);print_text("\n");
    if(!load_image()) goto bad;
    // Validate every reachable entry against the same immutable snapshot first.
    for(writing=0;writing<=1;writing++) {
        for(unsigned i=0;i<sizeof(seen);i++) seen[i]=0;
        if(!output_root() || !walk(0,0)) goto bad;
    }
    print_text("\nDONE!\n");
    return 0;
bad:
    if(writing) OS(11,9,0,0,0);
    print_text("Error in Fat12: ");print_text(error);print_text("\n");
    if(*path) {print_text(path);print_text("\n");}
    return 1;
}
