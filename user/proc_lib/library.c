// Port of proc_lib/{opendial,colrdial}.mac, Marat Zakiyanov (Mario79),
// Copyright (c) 2009-2013. See LICENSE.
#include "dialog.h"
typedef struct { long status; unsigned long value; } Reply;
extern Reply native_call(long,long,long,long,long);
extern long read_reply(long,char*);
#define CALL(n,a,b,c) native_call(n,a,(long)(b),(long)(c),0)
#define PROC(op,a,b) CALL(10,op,a,b).status
int lib_init(void) { return 0; }

static long wait_for(long pid,void (*redraw)(void)) {
    for(;;) {
        Reply child=CALL(10,redraw?5:11,pid,0);
        if(!child.status) return child.value;
        if(child.status!=-12 || !redraw) return -1;
        if(CALL(15,2048,8,0).status==2048) redraw();
    }
}

static int copy_field(char *out,const char *s,unsigned limit) {
    if(!s) return 0;
    unsigned n=0;
    while(n<limit && s[n]) {
        if((unsigned char)s[n]<32) return 0;
        n++;
    }
    if(n==limit) return 0;
    for(unsigned i=0;i<=n;i++) out[i]=s[i];
    return 1;
}
int OpenDialog_set_file_name(open_dialog *d,const char *name) {
    if(!name) return 0;
    for(const char *s=name;*s;s++) if(*s=='/' || *s=='\\') return 0;
    return copy_field(d->filename_area,name,sizeof d->filename_area);
}
int OpenDialog_set_file_ext(open_dialog *d,const char *ext) {
    if(!ext) return 0;
    if(*ext=='.') ext++;
    for(const char *s=ext;*s;s++) if(*s=='/' || *s=='\\') return 0;
    unsigned pos=0;
    for(unsigned i=0;i<sizeof d->filename_area;i++) {
        if(!d->filename_area[i])
            return pos && copy_field(d->filename_area+pos,ext,sizeof d->filename_area-pos);
        if(d->filename_area[i]=='.') pos=i+1;
    }
    return 0;
}
static int remember(open_dialog *d,const char *path) {
    unsigned end=0,leaf=0;
    while(end<4096 && path[end]) {
        if(path[end++]=='/') leaf=end;
    }
    if(end==4096) return 0;
    unsigned dir=d->mode==SELECT?end:leaf;
    if(d->mode!=SELECT && !OpenDialog_set_file_name(d,path+leaf)) return 0;
    for(unsigned i=0;i<dir;i++) d->opendir_path[i]=path[i];
    d->opendir_path[dir]=0;
    return 1;
}
void OpenDialog_init(open_dialog *d) {
    d->status=NOT_SUCCESS;
    if(!remember(d,d->openfile_path)) d->status=UNAVAILABLE;
}
static int options(open_dialog *d,char *args,unsigned long writer) {
    const char *prefix=d->mode==SELECT?"@dirp:":d->mode==SAVE?"@save:":"@pipe:";
    unsigned n=0;
    while(*prefix) args[n++]=*prefix++;
    unsigned start=n;
    do { args[n++]='0'+writer%10; writer/=10; } while(writer);
    for(unsigned i=start,j=n-1;i<j;i++,j--) {
        char tmp=args[i]; args[i]=args[j]; args[j]=tmp;
    }
    // The picker accepts UTF-8 paths with spaces. A tab is not a legal
    // FAT filename character and separates the three optional fields.
    const char *dir=*d->opendir_path?d->opendir_path:d->dir_default_path;
    args[n++]='\t';
    if(dir) {
        if(!copy_field(args+n,dir,4096-n)) return 0;
        while(args[n]) n++;
        while(n>start+2 && args[n-1]=='/' && args[n-2]!=':' && args[n-2]!='\t') n--;
    }
    if(n>=4094) return 0;
    args[n++]='\t';
    if(d->mode==SAVE) {
        if(!copy_field(args+n,d->filename_area,4096-n)) return 0;
        while(args[n]) n++;
    }
    if(n>=4095) return 0;
    args[n++]='\t';
    const od_filter *f=d->filter_area;
    if(f && d->mode==OPEN && f->size) {
        if(f->size>256 || f->size>4096-n) return 0;
        unsigned token=0;
        for(unsigned i=0;i<f->size;i++) {
            unsigned c=(unsigned char)f->data[i];
            if(!c) {
                if(!token) return 0;
                token=0;
                if(i+1<f->size) args[n++]=',';
                continue;
            }
            if(c<'!' || c>'~' || c==',' || c=='/' || c=='\\' || c=='.' || c=='*') return 0;
            args[n++]=c;
            token++;
        }
        if(token) return 0;
    }
    args[n]=0;
    return 1;
}
int OpenDialog_start(open_dialog *d) {
    d->status=UNAVAILABLE;
    if(d->mode>SELECT) return d->status;
    long page=PROC(48,4096,0);
    if(page<=0) return d->status;
    char *buffer=(char*)page;
    Reply pipe=CALL(10,18,0,0);
    if(pipe.status<0) goto done;
    long reader=pipe.status,writer=pipe.value;
    if(!options(d,buffer,writer)) goto cleanup;
    long pid=PROC(26,"/SYS/File Managers/OPENDIAL",buffer);
    // Older native volumes only have the Files entry point.
    if(pid==-3) pid=PROC(26,"/PROGRAMS/FILES.BIN",buffer);
    if(pid<=0) goto cleanup;
    if(PROC(22,writer,pid)<0) {
        CALL(13,2,pid,0);
        wait_for(pid,0);
        goto cleanup;
    }
    writer=-1;
    if(wait_for(pid,d->draw_window)<0) goto cleanup;
    long size=read_reply(reader,buffer);
    if(size==0) d->status=NOT_SUCCESS;
    else if(size>=2 && size<=4096 && !buffer[size-1] && *buffer && remember(d,buffer)
            && copy_field(d->openfile_path,buffer,4096)) d->status=SUCCESS;
cleanup:
    if(writer>=0) PROC(21,writer,0);
    PROC(21,reader,0);
done:
    PROC(49,page,0);
    return d->status;
}
void ColorDialog_init(color_dialog *d) {
    d->status=NOT_SUCCESS;
    d->history.count=0;
}
int ColorDialog_start(color_dialog *d) {
    d->status=UNAVAILABLE;
    Reply self=CALL(10,1,0,0);
    if(self.status<=0 || d->color_type) return d->status;
    unsigned long key=COLOR_DIALOG_KEY ^ self.status ^ (self.value<<32);
    long address=PROC(14,key,1);
    if(address<=0) return d->status;
    struct ColorDialogState *shared=(void*)address;
    shared->initial_rgb=d->color&0xffffff;
    shared->count=d->history.count;
    for(unsigned i=0;i<COLOR_DIALOG_HISTORY;i++) shared->recent[i]=d->history.recent[i];
    char argument[18];
    argument[0]='@';
    for(unsigned i=0;i<16;i++) argument[i+1]="0123456789ABCDEF"[(key>>(60-4*i))&15];
    argument[17]=0;
    long pid=PROC(26,COLOR_DIALOG_EXEC,argument);
    if(pid>0) {
        long result=wait_for(pid,d->draw_window);
        if(result==0) d->status=NOT_SUCCESS;
        if(result>=COLOR_DIALOG_ACCEPTED && result<2L*COLOR_DIALOG_ACCEPTED) {
            d->color=result&0xffffff;
            d->status=SUCCESS;
            d->history.count=shared->count;
            for(unsigned i=0;i<COLOR_DIALOG_HISTORY;i++) d->history.recent[i]=shared->recent[i];
        }
    }
    PROC(15,address,0);
    return d->status;
}
