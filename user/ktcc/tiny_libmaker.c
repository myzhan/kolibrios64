/*
 * This program is for making libtcc1.a without ar
 * tiny_libmaker - tiny elf lib maker
 * usage: tiny_libmaker [lib] files...
 * Copyright (c) 2007 Timppa
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA 02110-1301, USA.
 *
 * KolibriOS64 port of ktcc/source/win32/tools/tiny_libmaker.c.
 * Keep the input snapshots until the SYS_MUTATE transaction commits.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef struct {
    unsigned char ident[16];
    uint16_t type, machine;
    uint32_t version;
    uint64_t entry, phoff, shoff;
    uint32_t flags;
    uint16_t ehsize, phentsize, phnum, shentsize, shnum, shstrndx;
} Ehdr;
typedef struct {
    uint32_t name, type;
    uint64_t flags, addr, offset, size;
    uint32_t link, info;
    uint64_t align, entsize;
} Shdr;
typedef struct {
    uint32_t name;
    unsigned char info, other;
    uint16_t shndx;
    uint64_t value, size;
} Sym;
typedef struct {
    char name[16], date[12], uid[6], gid[6], mode[8], size[10], magic[2];
} ArHdr;
typedef struct {
    const char *name;
    char *data;
    size_t size;
    Sym *symbols;
    size_t count;
    char *strings;
} Member;

enum { LIMIT = 4*1024*1024-32 };

static int exported(Sym *s) {
    int bind=s->info>>4;
    return s->name && s->shndx && (bind==1 || bind==2) && (s->info&15)<=2;
}

static int read_object(Member *m, const char *path, size_t *count, size_t *names) {
    const char *base=path+strlen(path);
    while(base>path && base[-1]!='/' && base[-1]!='\\') base--;
    m->name=base;
    FILE *f=fopen(path,"rb");
    if(!f) return 0;
    long n=fseek(f,0,SEEK_END) ? -1 : ftell(f);
    if(n<(long)sizeof(Ehdr) || n>LIMIT || fseek(f,0,SEEK_SET) ||
       !(m->data=malloc(n)) || fread(m->data,1,n,f)!=(size_t)n) {
        fclose(f);
        return 0;
    }
    fclose(f);
    m->size=n;
    Ehdr *e=(Ehdr *)m->data;
    if(memcmp(e->ident,"\177ELF\2\1\1",7) || e->type!=1 || e->machine!=62 ||
       e->version!=1 || e->ehsize!=sizeof(Ehdr) || e->shentsize!=sizeof(Shdr) ||
       !e->shnum || e->shstrndx>=e->shnum || (e->shoff&7) ||
       e->shoff>m->size || e->shnum*sizeof(Shdr)>m->size-e->shoff) return 0;
    Shdr *table=(Shdr *)(m->data+e->shoff), *tab=NULL;
    for(unsigned i=1;i<e->shnum;i++) {
        Shdr *s=table+i;
        if(s->type!=8 && (s->offset>m->size || s->size>m->size-s->offset)) return 0;
        if(s->type==2) {
            if(tab || s->link>=e->shnum || !s->size || s->entsize!=sizeof(Sym) ||
               (s->offset&7) || s->size%sizeof(Sym)) return 0;
            tab=s;
        }
    }
    if(!tab) return 0;
    Shdr *str=table+tab->link;
    if(str->type!=3 || !str->size || !tab->link) return 0;
    m->strings=m->data+str->offset;
    if(m->strings[str->size-1]) return 0;
    m->symbols=(Sym *)(m->data+tab->offset);
    m->count=tab->size/sizeof(Sym);
    for(size_t i=1;i<m->count;i++) {
        Sym *s=m->symbols+i;
        if(s->name>=str->size || (s->shndx>=e->shnum && s->shndx!=0xfff1)) return 0;
        if(!exported(s)) continue;
        *names+=strlen(m->strings+s->name)+1;
        (*count)++;
        if(*names+4*(*count)>LIMIT) return 0;
    }
    return 1;
}

static void put_be32(char *p, uint32_t value) {
    p[0]=value>>24;
    p[1]=value>>16;
    p[2]=value>>8;
    p[3]=value;
}

static void header(char *dst, const char *name, unsigned bytes) {
    ArHdr *h=(ArHdr *)dst;
    char decimal[16];
    size_t n=strlen(name);
    if(n>15) n=15;
    memset(h,' ',sizeof(*h));
    memcpy(h->name,name,n);
    h->name[n]='/';
    h->date[0]=h->uid[0]=h->gid[0]='0';
    memcpy(h->mode,"100666",6);
    sprintf(decimal,"%u",bytes);
    memcpy(h->size,decimal,strlen(decimal));
    memcpy(h->magic,"`\n",2);
}

#ifdef K64_HOST
/* The SDK generator builds archives in a private temporary directory. */
static int save(const char *path, char *data, size_t bytes) {
    FILE *out=fopen(path,"wb");
    if(!out) return 0;
    size_t written=fwrite(data,1,bytes,out);
    return !fclose(out) && written==bytes;
}
#else
long k64_call(long,long,long,long,long);
static int save(const char *path, char *data, size_t bytes) {
    if(k64_call(11,6,(long)path,0,0)) return 0;
    while(bytes) {
        size_t n=bytes>16384 ? 16384 : bytes;
        if(k64_call(11,7,(long)data,n,0)) break;
        data+=n;
        bytes-=n;
    }
    if(!bytes && !k64_call(11,8,0,0,0)) return 1;
    k64_call(11,9,0,0,0);
    return 0;
}
#endif

int main(int argc, char **argv) {
    const char *output="ar_test.a";
    int first=1;
    if(first<argc && !strcmp(argv[first],"rcs")) first++;
    if(first<argc) {
        char *ext=strrchr(argv[first],'.');
        if(ext && (!strcmp(ext,".a") || !strcmp(ext,".A"))) output=argv[first++];
    }
    if(first==argc) {
        puts("usage: tiny_libmaker [rcs] [lib.a] file.o ...");
        return 1;
    }
    int total=argc-first, status=2;
    size_t count=0, names=0, bytes=0;
    Member *members=calloc(total,sizeof(Member));
    if(!members) return 2;
    for(int i=0;i<total;i++) {
        const char *path=argv[first+i];
        Member *m=members+i;
        if(!strcmp(path,output) || !read_object(m,path,&count,&names)) {
            fprintf(stderr,"Invalid object: %s\n",path);
            goto done;
        }
        bytes+=sizeof(ArHdr)+m->size+(m->size&1);
        if(bytes>LIMIT) goto done;
    }
    size_t index=4*(count+1)+names;
    size_t pos=8+sizeof(ArHdr)+index+(index&1);
    bytes+=pos;
    if(bytes>LIMIT) goto done;
    char *archive=malloc(bytes);
    if(!archive) goto done;
    memcpy(archive,"!<arch>\n",8);
    header(archive+8,"",index);
    char *offsets=archive+8+sizeof(ArHdr);
    put_be32(offsets,count);
    offsets+=4;
    char *strings=offsets+4*count;
    if(index&1) archive[pos-1]='\n';
    for(int i=0;i<total;i++) {
        Member *m=members+i;
        for(size_t j=1;j<m->count;j++) {
            Sym *s=m->symbols+j;
            if(!exported(s)) continue;
            char *name=m->strings+s->name;
            put_be32(offsets,pos);
            offsets+=4;
            strcpy(strings,name);
            strings+=strlen(name)+1;
        }
        header(archive+pos,m->name,m->size);
        pos+=sizeof(ArHdr);
        memcpy(archive+pos,m->data,m->size);
        pos+=m->size;
        if(pos&1) archive[pos++]='\n';
    }
    if(save(output,archive,bytes)) status=0;
    else fprintf(stderr,"Cannot save %s\n",output);
    free(archive);
done:
    for(int i=0;i<total;i++) free(members[i].data);
    free(members);
    return status;
}
