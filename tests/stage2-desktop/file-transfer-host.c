// Exercise both file managers' shared clipboard logic without a disk image.
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../../user/common/file-transfer.h"

static _Alignas(8) unsigned char workspace[FT_CAP], clipboard[FT_CAP];
static unsigned length, mutations, blocked, source_changed, fail_after, replace_on_move;
static unsigned long revision;

long ft_workspace(unsigned n) { assert(n<=FT_CAP);return (long)workspace; }
long ft_push(void *p,unsigned n) {
    assert(n<=FT_CAP);
    memcpy(clipboard,p,n);length=n;revision++;
    return 0;
}
long ft_read(void *p,unsigned cap,unsigned long *seen) {
    assert(cap>=length);
    memcpy(p,clipboard,length);*seen=revision;
    return length;
}
unsigned long ft_revision(void) {return revision;}
long ft_pop_at(unsigned long seen) {
    if(seen!=revision) return -12;
    length=0;revision++;
    return 0;
}
long ft_stat(const char *path,unsigned long *info) {
    if(!strncmp(path,"/out/",5)) return blocked && !strcmp(path,"/out/z")?0:-3;
    assert(!strncmp(path,"0:/dir/",7));
    info[0]=5;info[1]=0;info[2]=source_changed?8:7;
    return 0;
}
long ft_mutate(unsigned op,const char *src,const char *dst,unsigned long generation) {
    assert(op==FT_MOVE || op==FT_COPY);
    assert(generation==10 && !strcmp(src+7,dst+5));
    if(fail_after && mutations==fail_after) return -9;
    if(replace_on_move) revision++;
    mutations++;
    return 0;
}

static void publish(unsigned op) {
    assert(ft_begin("0:/dir/",op,10));
    assert(!ft_add("first report.txt",5,7,0));
    assert(!ft_add("z",5,7,0));
    ft_publish();
    assert(length);
}

int main(void) {
    publish(FT_COPY);
    unsigned valid=length;
    for(unsigned i=0;i<valid;i++) {
        length=i;
        assert(ft_prepare("/out",10));
    }
    length=valid;
    assert(ft_prepare("/out",11));
    assert(!ft_prepare("/out",10));
    revision++;
    assert(strstr(ft_execute("/out",10),"Clipboard changed"));
    assert(!ft_prepare("/out",10));
    source_changed=1;
    assert(strstr(ft_execute("/out",10),"Source changed"));
    source_changed=0;
    assert(!ft_prepare("/out",10));
    blocked=1;
    assert(strstr(ft_execute("/out",10),"already exists"));
    assert(!mutations);
    blocked=0;
    assert(!ft_prepare("/out",10));
    assert(!strcmp(ft_execute("/out",10),"Copied 2 items."));
    assert(mutations==2 && length);
    publish(FT_MOVE);
    mutations=0;fail_after=1;
    assert(!ft_prepare("/out",10));
    assert(!strcmp(ft_execute("/out",10),"Stopped after 1 of 2 items."));
    assert(mutations==1 && length);
    fail_after=0;replace_on_move=1;
    assert(!ft_prepare("/out",10));
    assert(!strcmp(ft_execute("/out",10),"Moved 2 items."));
    assert(length);
    replace_on_move=0;
    publish(FT_MOVE);
    assert(!ft_prepare("/out",10));
    ft_execute("/out",10);
    assert(!length);
    assert(!ft_begin("/dir/../other",FT_COPY,10));
    assert(ft_begin("/tmp0/",FT_COPY,10));
    assert(ft_add("../file",5,7,0));
    assert(ft_add("..",5,7,0));
    assert(ft_add("dir/file",5,7,0));
    puts("PASS file clipboard validation, stale state, conflicts, partial progress and conditional removal");
}
