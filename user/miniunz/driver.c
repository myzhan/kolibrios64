/* Native MiniUnz adapter for Gilles Vollant's MiniUnz 1.01e.
 * gen-miniunz.py includes the original listing and extraction dispatch
 * from programs/fs/minizip/miniunz.c and the directory parser from unzip.c.
 * Reuse K64 name decoding, path checks and staged member extraction. */
#include <stddef.h>
#include <stdint.h>
#include "zip-cli.h"

typedef unsigned long uLong;
typedef unsigned uInt;
typedef struct { unsigned index; int failed; } Cursor;
typedef Cursor *unzFile;
typedef struct unused_file FILE;
enum { Z_DEFLATED=8, SYS_STAT=8, CON_READ=0, CON_WRITE=1 };
#include "archive-info.h"

/* See user/unz/member.inc and the paired assembly assertions in main.inc. */
typedef struct __attribute__((packed,aligned(8))) {
    uint32_t offset,packed,size,crc;
    uint16_t flags,method,length,path_length,mode;
    uint8_t dir,selected,zip64;
    uint32_t dos;
    char name[PATH_BYTES],path[PATH_BYTES];
} Member;
_Static_assert(offsetof(Member,packed)==4 && offsetof(Member,size)==8 &&
               offsetof(Member,crc)==12 && offsetof(Member,flags)==16 &&
               offsetof(Member,method)==18 && offsetof(Member,length)==20 &&
               offsetof(Member,path_length)==22 && offsetof(Member,mode)==24 &&
               offsetof(Member,dir)==26 && offsetof(Member,zip64)==28 &&
               offsetof(Member,selected)==27 && offsetof(Member,dos)==29 &&
               offsetof(Member,name)==33 && offsetof(Member,path)==33+PATH_BYTES &&
               sizeof(Member)==8232,
               "shared Unz member layout");

extern Member *members;
extern unsigned entry_count,filter_count;
extern int archive_fd;
extern char archive_path[PATH_BYTES],target[PATH_BYTES],local_name[PATH_BYTES];
extern char *cli_filters[],*password;
extern unsigned char list_only,flatten,overwrite,replace_this,output_explicit;
extern int miniunz_options(const char *);
extern int mini_destination(void);
extern int mini_extract(const Member *);
#include "directory.h"

const char bad_archive[]="MiniUnz: cannot open ZIP archive.\n";
static const char missing[]="MiniUnz: member not found.\n";
static const char failed_msg[]="MiniUnz: extraction failed. Check member, password and destination.\n";
static const char help[]="Usage: miniunz [-exvlo] [-p password] file.zip [member] [-d directory]\n"
                         "-e flatten paths, -x retain paths, -v/-l list, -o overwrite\n";

static void send_text(const char *s) {
    long n=length(s);
    while(n) {
        long done=OS(SYS_CONSOLE,CON_WRITE,s,n,0);
        if(done<=0) {
            OS(0,1,0,0,0);
            __builtin_unreachable();
        }
        s+=done;
        n-=done;
    }
}

static void show_path(const char *s) {
    unsigned i=0;
    while(i<PATH_BYTES-1 && s[i]) {
        unsigned char ch=s[i];
        local_name[i++]=(ch<32 || ch==127)?'?':ch;
    }
    local_name[i]=0;
    send_text(local_name);
}

/* zip_target has already checked the full decoded name, including every
 * discarded component in -e mode. Negative aborts, positive skips. */
int mini_prepare_target(const Member *m,char *name,char *end) {
    replace_this=0;
    if(flatten) {
        if(m->dir) return 1;
        char *start=end;
        while(start>name && start[-1]!='/') --start;
        if(start>name)
            while(start<=end) *name++=*start++;
    }
    if(m->dir) return 0;
    if(!strcmpcasenosensitive_internal(target,archive_path)) return -1;
    uint64_t info[8];
    if(OS(SYS_STAT,target,info,0,0)<0) return 0;
    if(info[1]&16) return -1;
    if(!overwrite) {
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
            if(reply=='a') overwrite=1;
            break;
        }
    }
    replace_this=1;
    return 0;
}

/* Tail-called from zip_extract only after the stream has been committed. */
int mini_committed(void) {
    send_text("Extracting ");
    show_path(target);
    send_text("\n");
    return 0;
}

static int unzGetGlobalInfo(unzFile file,unz_global_info *info) {
    info->number_entry=entry_count;
    return UNZ_OK;
}

static int unzGoToNextFile(unzFile file) {
    if(++file->index<entry_count) return UNZ_OK;
    file->failed=1;
    return UNZ_END_OF_LIST_OF_FILE;
}

static int unzGetCurrentFileInfo(unzFile file,unz_file_info *out,char *name,
                                 unsigned capacity,void *extra,unsigned extra_len,
                                 void *comment,unsigned comment_len) {
    if(file->index>=entry_count) goto fail;
    const Member *m=members+file->index;
    out->compressed_size=m->packed;
    out->uncompressed_size=m->size;
    out->flag=m->flags;
    out->compression_method=m->method;
    out->crc=m->crc;
    unzlocal_DosDateToTmuDate(m->dos,&out->tmu_date);
    for(unsigned i=0;i<capacity && i<PATH_BYTES;i++) {
        name[i]=m->path[i];
        if(!name[i]) return UNZ_OK;
    }
fail:
    file->failed=1;
    return UNZ_BADZIPFILE;
}

static int unzLocateFile(unzFile file,const char *name,int sensitivity) {
    // The K64 CLI takes one filter. Use the same decoded-name matching
    // as Unz, before checking or creating anything in the destination.
    if(filter_count!=1 || name!=cli_filters[0]) return UNZ_END_OF_LIST_OF_FILE;
    for(unsigned i=0;i<entry_count;i++) {
        if(members[i].path_length && !strcmpcasenosensitive_internal(members[i].path,name)) {
            file->index=i;
            return UNZ_OK;
        }
    }
    return UNZ_END_OF_LIST_OF_FILE;
}

static int do_extract_currentfile(unzFile file,const int *flat,int *replace,
                                  const char *key) {
    // Upstream do_extract returns zero even when its loop breaks on an
    // error. Preserve that error for the process status and script caller.
    flatten=*flat;
    overwrite=*replace;
    password=(char *)key;
    if(file->index>=entry_count || (filter_count && mini_destination()) ||
       mini_extract(members+file->index)) {
        file->failed=1;
        return UNZ_ERRNO;
    }
    *replace=overwrite;
    return UNZ_OK;
}

static char *number(char *p,uLong value,unsigned radix,unsigned width,char pad) {
    char reversed[20];
    unsigned n=0;
    do {
        reversed[n++]="0123456789abcdef"[value%radix];
        value/=radix;
    } while(value);
    while(width>n) { *p++=pad; --width; }
    while(n) *p++=reversed[--n];
    return p;
}

/* The stock C loop chooses the method, encrypted marker, ratio and DOS
 * date. Keep the installed terminal layout and sanitize filenames. */
static void list_row(const char *format,uLong size,const char *method,int mark,
                     uLong packed,uLong ratio,unsigned month,unsigned day,
                     unsigned year,unsigned hour,unsigned minute,uLong crc,const char *path) {
    char line[128];
    char *p=number(line,size,10,7,' ');
    *p++=' '; *p++=' ';
    while(*method) *p++=*method++;
    *p++=mark;
    p=number(p,packed,10,7,' ');
    *p++=' ';
    p=number(p,ratio,10,3,' ');
    *p++='%'; *p++=' ';
    p=number(p,month,10,2,'0'); *p++='-';
    p=number(p,day,10,2,'0'); *p++='-';
    p=number(p,year,10,2,'0'); *p++=' '; *p++=' ';
    p=number(p,hour,10,2,'0'); *p++=':';
    p=number(p,minute,10,2,'0'); *p++=' '; *p++=' ';
    p=number(p,crc,16,8,'0');
    *p++=' '; *p++=' '; *p++=' '; *p=0;
    send_text(line);
    show_path(path);
    send_text("\n");
}

static void status_line(const char *format,...) {
    // Keep the one-line header. Report failures using the K64 messages.
    if(format[0]==' ' && format[1]!='-') send_text(format);
}
#define printf status_line
#include "upstream-flows.inc"
#undef printf

int miniunz_start(const char *command) {
    int options=miniunz_options(command?command:"");
    if(options<0) { send_text(help); return 1; }
    if(options!=2) return options;
    output_explicit=1;
    if(mini_open()) {
        unsigned len=length(archive_path);
        if(len>PATH_BYTES-sizeof ".zip") { send_text(bad_archive); return 1; }
        __builtin_memcpy(archive_path+len,".zip",sizeof ".zip");
        if(mini_open()) { send_text(bad_archive); return 1; }
    }
    Cursor file={0};
    int result;
    if(list_only) result=do_list(&file);
    else if(filter_count)
        result=do_extract_onefile(&file,cli_filters[0],flatten,overwrite,password);
    else if(mini_destination()) result=1;
    else result=do_extract(&file,flatten,overwrite,password);
    if(result || file.failed) {
        send_text(result==2?missing:failed_msg);
        return 1;
    }
    return 0;
}
