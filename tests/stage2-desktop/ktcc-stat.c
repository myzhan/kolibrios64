#include <sys/stat.h>
#include <sys/ksys.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include "info.h"

#define CHECK(expr) do { if(!(expr)) { printf("stat line %d errno %d\n", __LINE__, errno); return 1; } } while(0)

/* 70.6 takes binary seconds/minutes/hours and day/month/full year. */
static int metadata(const char *path,unsigned attributes) {
    unsigned info[8]={
        attributes,0,
        57+(34u<<8)+(12u<<16),29+(2u<<8)+(2040u<<16),
        0,1+(3u<<8)+(2040u<<16),
        58+(59u<<8)+(23u<<16),31+(12u<<8)+(2099u<<16)
    };
    ksys70_t set={0};
    set.p00=6;
    set.p21=path;
    set.bdfe=info;
    return _ksys70(&set).status;
}

int main(void) {
    struct stat s,other;
    CHECK(sizeof(s.st_size)==8 && sizeof(s.st_mtime)==8);
    CHECK(!stat("/",&s) && S_ISDIR(s.st_mode));
    CHECK(!get_file_info("/Tree",&s) && is_dir(&s) && (s.st_mode&S_IXUSR));
    CHECK(!chdir("/Tree"));
    CHECK(!get_file_info("./sub/..",&other) && is_same_file(&s,&other));
    CHECK(!get_file_info("0:/TREE/",&other) && is_same_file(&s,&other));
    CHECK(!get_file_info("sub",&other) && !is_same_file(&s,&other));

    /* Follow the mbedTLS directory loader: stat each entry before
       opening ordinary files, including mixed-case long UTF-8 names. */
    DIR *d=opendir(".");
    CHECK(d);
    struct dirent *entry;
    int dirs=0,regular=0;
    while((entry=readdir(d))) {
        CHECK(!stat(entry->d_name,&s));
        if(S_ISDIR(s.st_mode)) {
            dirs++;
            continue;
        }
        CHECK(S_ISREG(s.st_mode) && s.st_size==9 && (s.st_mode&S_IRUSR));
        regular++;
    }
    CHECK(!closedir(d) && dirs==1 && regular==2);
    CHECK(!stat("Long \xd0\x96 name.txt",&s));
    CHECK(!stat("sub/../stamp.bin",&other) && !is_same_file(&s,&other));
    CHECK(!metadata("STAMP.BIN",1|2|32));
    CHECK(!get_file_info("stamp.bin",&s) && !is_dir(&s) && S_ISREG(s.st_mode));
    CHECK(s.st_attr==(1|2|32) && !(s.st_mode&(S_IWUSR|S_IWGRP|S_IWOTH)));
    CHECK(s.st_ctime==2214131697L && s.st_atime==2214172800L && s.st_mtime==4102444798L);
    CHECK(!metadata("STAMP.BIN",32));
    CHECK(!stat("stamp.bin",&other) && (other.st_mode&S_IWUSR) && is_same_file(&s,&other));

    other=s;
    CHECK(stat("missing",&other)==-1 && errno==ENOENT);
    CHECK(stat("stamp.bin/",&other)==-1 && errno==ENOTDIR);
    CHECK(!strcmp(strerror(errno),"Not a directory"));
    CHECK(stat("stamp.bin/.",&other)==-1 && errno==ENOTDIR);
    CHECK(stat("",&other)==-1 && errno==ENOENT);
    CHECK(stat(NULL,&other)==-1 && errno==EFAULT);
    CHECK(stat(".",NULL)==-1 && errno==EFAULT);
    char huge[PATH_MAX+2];
    memset(huge,'a',sizeof huge);
    huge[sizeof huge-1]=0;
    CHECK(stat(huge,&other)==-1 && errno==EOVERFLOW);
    CHECK(!memcmp(&s,&other,sizeof s));
    CHECK(!chdir("/"));
    puts("stat OK");
    return 0;
}
