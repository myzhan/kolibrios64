#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../../user/fnav/fnav.c"

static union {
    long double align;
    unsigned char data[sizeof(Storage)+16+18*NAME_BLOCK+688*432*4];
} heap;
static unsigned total,position,fail_position,opened,closed,limit=18;

static unsigned writes,staged,aborted,tree_aborted,busy,stale;
static UL workspace[FT_CAP/8];
static const UL bytes=sizeof read_buffer+31;

long clock_ticks(void) {return 1;}
UL ft_revision(void) {return 9;}
long ft_pop_at(UL rev) {(void)rev;assert(0);return -1;}
long ft_workspace(U cap) {assert(cap==FT_CAP);return (long)workspace;}
long ft_stat(const char *path,UL *info) {
    if(!strcmp(path,"/target/big")) return -3;
    if(!strcmp(path,"/src/big")) {
        info[0]=bytes;info[1]=info[2]=0;
        return 0;
    }
    assert(!strcmp(path,"/target/first") || !strcmp(path,"/target/folder"));
    info[0]=0;
    info[1]=!strcmp(path,"/target/folder")?DIRECTORY:0;
    info[2]=stale && info[1]?1:0;
    return 0;
}
long kfm_move_stream(const char *path,UL stamp,long fd,UL gen) {
    (void)path;(void)stamp;(void)fd;(void)gen;assert(0);return -1;
}
long kfm_stream(U op,const void *data,UL n,UL gen) {
    assert(!gen);
    if(op==STREAM_BEGIN) {
        assert(!strcmp(data,"/target/big") && n==1 && !staged);
        staged=1;
    } else if(op==STREAM_APPEND) {
        assert(data==read_buffer && staged);
        staged+=n;
    } else {
        assert(op==STREAM_COPY && staged==bytes+1 && !strcmp(data,"/src/big"));
        staged=0;
        writes++;
    }
    return 0;
}
long kfm_mutate(U op,const char *src,const char *dest,UL gen) {
    assert(!gen && !dest);
    if(op==DELETE_FILE) {
        assert(!strcmp(src,"/target/first"));
        writes++;
        return 0;
    }
    assert(op==TREE_REMOVE && !strcmp(src,"/target/folder"));
    return busy?TREE_WAIT:1;
}

long native_call(long n,long a,long b,long c,long d) {
    if(n==SYS_MUTATE) {
        if(a==TREE_ABORT) tree_aborted++;
        else {
            assert(a==STREAM_ABORT && staged);
            staged=0;
            aborted++;
        }
        return 0;
    }
    if(n==SYS_READ) {
        assert(!a && b==(long)read_buffer && c>0 && (UL)c<=bytes-position+1);
        if(position==bytes) return 0;
        position+=c;
        return c;
    }
    if(n==13 && a==57) {
        if(b>name_table_size()+limit*NAME_BLOCK+4L*W*H) return -1;
        assert(b>0 && (UL)b<=sizeof heap.data);
        return (long)heap.data;
    }
    if(n==4) {
        assert(opened==closed);
        opened++;
        position=0;
        return 0;
    }
    if(n==6) {
        assert(!a && opened==closed+1);
        closed++;
        return 0;
    }
    assert(n==13 && a==105 && !b && d==16*sizeof(Dirent));
    if(fail_position && position>=fail_position) return -1;
    Dirent *rows=(Dirent *)c;
    unsigned count=0;
    while(count<16 && position<total) {
        Dirent *row=rows+count++;
        row->attr=row->modified=0;
        row->size=position;
        snprintf(row->name,sizeof row->name,"entry%05u.txt",total-position++);
    }
    return count*sizeof(Dirent);
}

static void jobs(void) {
    copy_path(nav_list->path,"/target");
    nav_list->count=2;
    nav_list->item[0]=(Entry){0,0,0,"first"};
    nav_list->item[1]=(Entry){DIRECTORY,0,0,"folder"};
    choose(0,0,0);
    choose(1,1,0);
    stale=1;
    erase_marked();
    assert(batch.count==2 && dialog==PROGRESS);
    advance_batch();
    advance_batch();
    assert(dialog==BROWSE && !writes && strstr(status,"Source changed"));
    stale=0;
    busy=1;
    choose(1,0,0);
    erase_marked();
    advance_batch();
    advance_batch();
    assert(batch.waiting && !batch.tree && !writes);
    busy=0;
    advance_batch();
    assert(!batch.waiting && batch.tree);
    end_batch("Cancelled.");
    assert(tree_aborted && !writes && dialog==BROWSE);

    assert(ft_begin("/src",FT_COPY,0));
    assert(!ft_add("big",bytes,0,0));
    ft_seen=ft_revision();
    paste_pass(1);
    advance_batch();
    assert(dialog==PASTE_ITEMS && !staged);
    paste_pass(0);
    advance_batch();
    advance_batch();
    assert(dialog==PROGRESS && batch.handle && batch.copied==sizeof read_buffer);
    end_batch("Cancelled.");
    assert(!batch.handle && aborted==1 && opened==closed && !staged && !writes);
    total=1;
    paste_pass(0);
    advance_batch();
    advance_batch();
    advance_batch();
    assert(dialog==BROWSE && !strcmp(status,"Copied 1 item."));
    assert(writes==1 && opened==closed && !staged);
}

int main(void) {
    client_width=688;
    client_height=432;
    nav_pages=1;
    nav_store=(Storage *)heap.data;
    total=12000;
    assert(nav_visit("/large",0));
    assert(name_blocks==3 && nav_list->count==12000 && !nav_list->partial);
    assert(nav_find("entry08889.txt")==8888);
    choose(8888,0,0);
    nav_order(SIZE);
    List *saved=nav_list;
    const char *name=saved->item[saved->at].name;
    assert(saved->at==3111 && saved->mark[3111] && !strcmp(name,"entry08889.txt"));
    fail_position=16;
    assert(!nav_visit("/broken",1));
    assert(nav_list==saved && nav_page==0 && nav_pages==1 && name_blocks==3);
    assert(!strcmp(name,"entry08889.txt") && opened==closed);
    fail_position=0;
    total=2;
    assert(nav_visit("/small",1));
    assert(nav_page==1);
    total=12000;
    history_move(-1);
    assert(nav_page==0 && nav_list->at==3111 && !strcmp(nav_list->path,"/large"));
    assert(!strcmp(nav_list->item[3111].name,"entry08889.txt"));
    assert(nav_visit(nav_list->path,0) && nav_list->at==3111 && name_blocks==3);
    total=2;
    history_move(1);
    assert(nav_page==1 && !strcmp(nav_list->path,"/small"));
    total=CAP+1;
    assert(nav_visit("/overflow",1));
    assert(nav_list->partial && nav_list->count==CAP);
    total=1;
    assert(nav_visit("/tiny",1));
    assert(name_blocks==1 && !strcmp(nav_list->item[0].name,"entry00001.txt"));
    limit=1;
    assert(!nav_visit("/no-space",1));
    assert(!strcmp(nav_list->path,"/tiny") && name_blocks==1);
    total=12000;
    limit=2;
    assert(nav_visit("/limited",1));
    assert(nav_list->partial && nav_list->count==NAME_BLOCK/15 && opened==closed);

    nav_list->count=3;
    nav_list->item[0].name="中文.txt";
    nav_list->item[1].name="Ёж";
    nav_list->item[2].name="ёлка";
    choose(0,0,0);
    nav_cycle(0x451,0);
    assert(nav_list->at==1);
    nav_cycle(0x401,1);
    assert(nav_list->at==2);
    nav_cycle(0x4e2d,0);
    assert(nav_list->at==0);
    assert(nav_fold(nav_initial("É"))==0xe9 && nav_initial("😀")==0x1f600);
    nav_start_edit(RENAME);
    assert(caret_column()==8);
    place_caret(2);
    edit_name(45,'x');
    assert(!strcmp(prompt,"中x文.txt"));
    edit_name(14,0);
    assert(!strcmp(prompt,"中文.txt"));
    nav_start_edit(ADDRESS);
    edit_name(53,'/');
    assert(!strcmp(prompt,"/"));
    jobs();
    puts("fNav directory, UTF-8 and cooperative job model passed");
}
