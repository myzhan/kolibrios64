// Exercise Files' catalog, operation callbacks and event-loop contract together.
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../../user/files/files.c"

static unsigned long heap[64*(sizeof(Entry)+8)/8],workspace[FT_CAP/8];
static Entry catalog[3],page[12];
static unsigned read_once,writes,staged,aborts,closed,offset,conflict,stale,locked;
static const unsigned length=sizeof read_buffer+37;
static unsigned long revision=4;

long od_heap(unsigned size) {assert(size<=sizeof heap);return (long)heap;}
long od_open_dir(const char *dir) {assert(!strcmp(dir,"/src"));read_once=0;return 0;}
void od_close_dir(int fd) {assert(fd==0);}
long od_read(int fd,Entry *rows,unsigned count) {
    assert(!fd && count>=3);
    if(read_once++) return 0;
    memcpy(rows,catalog,sizeof catalog);
    return sizeof catalog;
}
long od_stat(const char *path,unsigned long *info) {
    memset(info,0,8*sizeof(*info));
    if(!strcmp(path,"/out")) {info[1]=DIRECTORY;return 0;}
    if(!strncmp(path,"/out/",5)) return conflict && !strcmp(path,"/out/z")?0:-3;
    assert(!strncmp(path,"/src/",5));
    if(!strcmp(path,"/src/z")) info[0]=length+stale;
    return 0;
}
long ft_stat(const char *path,unsigned long *info) {return od_stat(path,info);}
unsigned long ft_revision(void) {return revision;}
long ft_pop_at(unsigned long rev) {(void)rev;assert(0);return -1;}
long ft_workspace(unsigned cap) {assert(cap==FT_CAP);return (long)workspace;}
long ft_read(void *dst,unsigned cap,unsigned long *seen) {
    assert(dst==workspace && cap==FT_CAP);
    *seen=revision;
    return ft_used;
}
long clock_ticks(void) {return 0;}
long native_call(long n,long a,long b,long c,long d) {
    (void)d;
    if(n==SYS_OPEN) {assert(!strcmp((const char *)a,"/src/z"));offset=0;return 0;}
    if(n==SYS_READ) {
        assert(!a && b==(long)read_buffer && c>0);
        if(offset==length) return 0;
        assert(offset+c<=length);
        offset+=c;
        return c;
    }
    if(n==SYS_CLOSE) {assert(!a);closed++;return 0;}
    assert(n==SYS_MUTATE && a==STREAM_ABORT && staged);
    staged=0;aborts++;
    return 0;
}
long kfm_move_stream(const char *src,unsigned long stamp,long fd,unsigned long gen) {
    (void)src;(void)stamp;(void)fd;(void)gen;assert(0);return -1;
}
long kfm_stream(unsigned op,const void *ptr,unsigned long n,unsigned long gen) {
    assert(gen==7);
    if(op==STREAM_BEGIN) {
        assert(!staged && n==1 && (!strcmp(ptr,"/out/z") || !strcmp(ptr,"/out/new")));
        staged=1;
    } else if(op==STREAM_APPEND) {
        assert(staged && ptr==read_buffer);
        staged+=n;
    } else {
        assert(op==STREAM_COPY && !strcmp(ptr,"/src/z") && staged==length+1);
        staged=0;writes++;
    }
    return 0;
}
long kfm_mutate(unsigned op,const char *src,const char *dst,unsigned long gen) {
    assert(gen==7);
    if(op==DELETE_FILE) {
        assert(!dst);
        if(locked && !strcmp(src,"/src/z")) return -12;
    } else assert(op==COPY && !strcmp(src,"/src/a") && !strcmp(dst,"/out/a"));
    writes++;
    return 0;
}
static const char *finish(void) {
    for(int i=0;i<20;i++) if(od_step(0)==3) {
        assert(!od_running);
        return od_result();
    }
    assert(0);return 0;
}
static void check_order(void) {
    Entry a={0},b={0};
    strcpy((char *)a.name,"ЯБЛОКО.ЁЖ");
    strcpy((char *)b.name,"яблоко.ёж");
    assert(!sort_utf8(a.name,b.name,0,0,0));
    assert(!sort_utf8(a.name,b.name,0,0,2));
    assert(sort_utf8((const Byte *)"文件甲",(const Byte *)"文件乙",0,0,0)>0);
    a.size=1ul<<35;b.size=1;
    a.modified=1;b.modified=2;
    a.created=4;b.created=3;
    a.accessed=4;b.accessed=5;
    for(od_order=3;od_order<=6;od_order++) {
        reverse_order=0;
        int first=od_order==4 || od_order==5;
        assert(!!before(&a,&b)==first);
        reverse_order=1;
        assert(!!before(&a,&b)==!first);
        a.attr=16;
        assert(before(&a,&b) && !before(&b,&a));
        a.attr=0;
    }
    reverse_order=0;
}
int main(void) {
    check_order();
    Entry folders[3]={{0}};
    folders[0].attr=folders[2].attr=16;
    memcpy(folders[0].alias,"DIR        ",11);
    strcpy((char *)folders[1].name,"目录");
    strcpy((char *)folders[2].name,"目录");
    strcpy((char *)od_focus,"目录");
    assert(od_find_page(folders,3) && od_focus_row==2);
    assert(!od_find_page(folders,2)); // A file with that name is not the child.
    strcpy((char *)od_focus,"DIR");
    assert(od_find_page(folders,3) && od_focus_row==0);
    od_focus[0]=0;
    media_generation=7;
    strcpy((char *)catalog[0].name,"z");catalog[0].size=length;
    strcpy((char *)catalog[1].name,"b");
    strcpy((char *)catalog[2].name,"a");
    od_order=1;
    unsigned page_no=0;
    assert(od_sorted(0,page,&page_no)==3);
    assert(!od_mark(0,"/src",page,0,3,0));
    assert(!od_mark(0,"/src",page,0,3,2));
    assert(od_marked==2 && !strcmp((char *)item(0)->name,"a"));
    conflict=1;
    assert(!od_batch(COPY,"/src","/out"));
    assert(strstr(finish(),"already exists") && !writes && !od_completed);
    conflict=0;
    assert(!od_batch(COPY,"/src","/out"));
    assert(!strcmp(finish(),"Copied 2 marked items.") && writes==2 && closed==1);
    locked=1;
    assert(!od_batch(DELETE,"/src",0));
    assert(!strcmp(finish(),"Stopped after 1 of 2 at z") && od_completed==1 && writes==3);

    od_reset();
    stale=1;
    od_single(COPY,page+2,"/src/z","/out/new");
    assert(strstr(finish(),"Source changed") && !od_completed);
    stale=0;
    od_single(COPY,page+2,"/src/z","/out/new");
    assert(od_step(0)==1 && !staged);
    assert(od_step(0)==0 && staged==1+sizeof read_buffer);
    assert(od_step(1)==3 && !strcmp(od_result(),"Cancelled."));
    assert(!staged && aborts==1 && closed==2 && !od_completed);
    od_single(COPY,page+2,"/src/z","/out/new");
    od_step(0);od_step(0);
    od_abort_job();
    assert(!od_running && !staged && aborts==2 && closed==3);
    od_single(COPY,page+2,"/src/z","/out/new");
    assert(!finish() && od_completed==1 && writes==4);

    assert(ft_begin("/src",FT_COPY,7) && !ft_add("z",length,0,0));
    assert(!od_prepare_paste("/out") && od_step(0)==2 && !od_running);
    od_execute_paste();
    od_step(0);od_step(0);
    revision++;
    assert(strstr(finish(),"Clipboard changed") && !staged && aborts==3 && !od_completed);
    assert(!od_prepare_paste("/out") && od_step(0)==2);
    od_execute_paste();
    assert(!strcmp(finish(),"Copied 1 item.") && writes==5 && closed==6);
    puts("PASS Files marked jobs, preflight, single-file streams, abort and clipboard revision");
}
