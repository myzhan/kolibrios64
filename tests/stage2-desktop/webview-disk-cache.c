// Separate transactions always get fresh memory. Only the mock tmp0 survives.
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "disk-cache.h"

static struct File { char path[128]; byte *data; unsigned size; } files[260];
static int busy,fail_publish;
static unsigned held,writes;
long wvd_lock(unsigned size) {
    if (busy) return 0;
    assert(!held++);
    return (long)malloc(size);
}
void wvd_unlock(Index *p) {
    assert(held--==1);
    free(p);
}
static struct File *file(const char *path) {
    for (unsigned i=0;i<260;i++) if (!strcmp(files[i].path,path)) return &files[i];
    return NULL;
}
long wvd_list(const char *path,void *dest,unsigned first,unsigned count) {
    assert(!strcmp(path,DIR));
    unsigned total=0, copied=0;
    for (unsigned i=0;i<260;i++) {
        if (!files[i].data) continue;
        if (total++<first || copied==count) continue;
        char *record=(char *)dest+1024*copied++;
        memset(record,0,1024);
        strcpy(record+32,files[i].path+sizeof(DIR));
    }
    return count?copied:total;
}
long wvd_read(const char *path,void *dest,unsigned limit) {
    struct File *f=file(path);
    if (!f) return -3;
    if (f->size>limit) return -10;
    memcpy(dest,f->data,f->size);
    return f->size;
}
long wvd_change(unsigned op,const char *path,const void *data,unsigned size) {
    assert(held);
    if (op==MKDIR) return 0;
    assert(!strcmp(path,DB) || !strncmp(path,PREFIX,sizeof(PREFIX)-1));
    writes++;
    struct File *f=file(path);
    if (op==REMOVE) {
        if (!f) return -3;
        free(f->data);
        memset(f,0,sizeof *f);
        return 0;
    }
    if (op==REPLACE && fail_publish) return -2;
    if (op==CREATE && f) return -4;
    if (!f) f=file("");
    assert(f && strlen(path)<sizeof f->path);
    strcpy(f->path,path);
    free(f->data);
    f->data=malloc(size+1);
    memcpy(f->data,data,size);
    f->data[size]=0;
    f->size=size;
    return 0;
}
static byte body[1048576];
static const char url[]="http://site/a?x=1&y=2";
static Request r={1UL<<34,(1UL<<34)+20,sizeof(url)-1,SHEET};
static unsigned run(unsigned op,unsigned size) {
    return disk_cache(op,&r,url,body,size);
}
int main(void) {
    assert(!run(GET,0));
    memset(body,'a',sizeof body);
    assert(run(PUT,100));
    assert(strstr((char *)file(DB)->data,".bin=http://site/a?x=1&y=2\n"));
    // The old URL still owns the same size/deadline/suffix after a lost
    // data file. A replacement must neither alias it nor be swept with it.
    char old_path[PATH_LEN+1]={0};
    memcpy(old_path,file(DB)->data+6,PATH_LEN);
    held=1;
    assert(!wvd_change(REMOVE,old_path,NULL,0));
    held=0;
    const char other[]="http://site/b?x=1&y=2";
    memset(body,'z',100);
    fail_publish=1;
    assert(!disk_cache(PUT,&r,other,body,100) && !file(old_path));
    fail_publish=0;
    assert(disk_cache(PUT,&r,other,body,100) && !file(old_path));
    assert(!run(GET,0));
    assert(disk_cache(GET,&r,other,body,0)==100 && body[99]=='z');
    disk_cache(DROP,&r,other,NULL,0);
    memset(body,'a',100);
    assert(run(PUT,100));
    const char orphan[]=PREFIX "0000000000000001000000010000.bin";
    held=1;
    assert(!wvd_change(CREATE,orphan,body,1));
    held=0;
    disk_cache(SWEEP,NULL,NULL,NULL,0);
    assert(!file(orphan) && run(GET,0)==100);
    r.kind=1;
    assert(!run(GET,0));
    assert(run(PUT,100));
    busy=1;
    assert(!run(GET,0));
    busy=0;
    fail_publish=1;
    memset(body,'b',100);
    assert(!run(PUT,100));
    fail_publish=0;
    assert(run(GET,0)==100 && body[99]=='a');
    run(DROP,0);
    assert(!run(GET,0));
    r.kind=SHEET;
    assert(run(GET,0)==100);
    r.start=r.deadline;
    assert(!run(GET,0));
    r.deadline+=100;
    for (int i=0;i<9;i++) {
        char name[]="http://site/0";
        name[12]+=i;
        r.key=sizeof(name)-1;
        r.kind=i?SHEET:1;
        assert(disk_cache(PUT,&r,name,body,i?1048576:100));
    }
    r.kind=1;
    assert(!disk_cache(GET,&r,"http://site/0",body,0));
    r.kind=SHEET;
    assert(disk_cache(GET,&r,"http://site/1",body,0)==1048576);
    disk_cache(CLEAR,NULL,NULL,NULL,0);
    assert(!strcmp((char *)file(DB)->data,"[css]\n[img]\n"));
    for (unsigned i=0;i<260;i++) assert(!files[i].data || !strcmp(files[i].path,DB));
    // Do not accept two URLs pointing to the same file.
    const char duplicate[]="[css]\n" PREFIX "0000000000000001000000010000.bin=http://site/a\n"
                           "[img]\n" PREFIX "0000000000000001000000010000.bin=http://site/b\n";
    held=1;
    assert(!wvd_change(REPLACE,DB,duplicate,sizeof(duplicate)-1));
    held=0;
    unsigned previous=writes;
    disk_cache(CLEAR,NULL,NULL,NULL,0);
    assert(writes==previous && !held);
    const char spoof[]="[css]\n/tmp0/1/keep.txt=http://site/a\n[img]\n";
    struct File *index=file(DB);
    free(index->data);
    index->data=(byte *)strdup(spoof);
    index->size=sizeof(spoof)-1;
    unsigned before=writes;
    disk_cache(CLEAR,NULL,NULL,NULL,0);
    assert(writes==before && !held);
    free(index->data);
    puts("PASS WebView shared disk index, rollback, invalidation, expiry, CSS priority and path validation");
}
