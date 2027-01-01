#pragma once
// A single snapshot and a staged flat file. The caller validates the PE
// before entering upstream main and only publishes after a complete header.
struct FILE {
    unsigned pos, size;
};
static FILE in, out;
enum { SEEK_SET, SEEK_CUR, SEEK_END };
#define NULL nullptr

static FILE *fopen(const char *,const char *mode) {
    return *mode=='r' ? &in : &out;
}
static void fclose(FILE *) {}
static void fflush(FILE *) {}
static long ftell(FILE *f) { return f->pos; }
static void fseek(FILE *f,long off,int origin) {
    long pos=off+(origin==SEEK_END?f->size:origin==SEEK_CUR?f->pos:0);
    if(pos<0 || pos>limit) {
        bad=true;
        return;
    }
    f->pos=pos;
}
static void fread(void *p,long size,int count,FILE *f) {
    if(f!=&in || f->pos || size!=in.size || count!=1) {
        bad=true;
        return;
    }
    memcpy(p,source,size);
    f->pos=size;
}
static void fwrite(const void *p,unsigned size,int count,FILE *f) {
    unsigned pos=f->pos;
    if(f!=&out || count!=1 || pos>capacity || size>capacity-pos) {
        bad=true;
        return;
    }
    if(!pos) {
        if(size!=36) { bad=true; return; }
        memcpy(output,p,size);
    } else {
        // load_section asks for max(VirtualSize, SizeOfRawData). Only
        // SizeOfRawData bytes exist on disk. Keep the virtual tail zero
        // even when another PE section immediately follows the raw bytes.
        const Section *s=sections;
        while(s!=sections+nsections && s->rva!=pos) ++s;
        if(s==sections+nsections || s->span!=size || p!=scratch+s->offset) {
            bad=true;
            return;
        }
        memcpy(output+pos,p,s->raw);
    }
    f->pos+=size;
    if(f->pos>f->size) f->size=f->pos;
}
static int fgetc(FILE *f) {
    // Bound the original backwards trim loop even for an all-zero image.
    if(f->pos<36 || f->pos>=f->size || bad) {
        bad=true;
        return -1;
    }
    return output[f->pos++];
}
