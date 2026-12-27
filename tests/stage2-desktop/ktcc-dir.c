#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <sys/dirent.h>
#define CHECK(x) do { if(!(x)) { printf("failed line %d errno %d\n",__LINE__,errno); return 1; } } while(0)

int main(void) {
    char tiny[1]={42};
    CHECK(!getcwd(tiny,1) && errno==ERANGE && tiny[0]==42);
    CHECK(chdir("/WORK")==0);
    char *path=getcwd(NULL,0);
    CHECK(path && strstr(path,"WORK"));
    free(path);
    CHECK(!opendir("MISSING") && errno==ENOENT);
    CHECK(!strcmp(strerror(errno),"File not found"));
    CHECK(mkdir("NEW")==0);
    CHECK(mkdir("NEW")<0 && errno==EEXIST);
    CHECK(chdir("./NEW")==0);
    FILE *opened=fopen(".././A.TXT","rb");
    CHECK(opened && chdir("/")==0);
    CHECK(fgetc(opened)!=EOF && !fclose(opened));
    CHECK(!fopen("../WORK/A.TXT","rb") && errno==EINVAL);
    CHECK(chdir("/WORK")==0);
    DIR *empty=opendir("NEW");
    CHECK(empty && !readdir(empty) && !closedir(empty));
    for(int pass=0;pass<32;pass++) {
        DIR *d=opendir(".");
        CHECK(d && !telldir(d));
        struct dirent *entry;
        unsigned count=0,found=0;
        while((entry=readdir(d))) {
            CHECK(entry->d_ino==count++);
            if(entry->d_type==IS_FOLDER) found|=1;
            if(!strcmp(entry->d_name,"Long mixed name.txt") && entry->d_type==IS_FILE) found|=2;
            if(!strcmp(entry->d_name,"A.TXT") && entry->d_type==IS_FILE) found|=4;
        }
        CHECK(found==7 && count==7 && telldir(d)==count);
        seekdir(d,count-1);
        CHECK(readdir(d)->d_ino==count-1 && !readdir(d));
        rewinddir(d);
        CHECK(!telldir(d) && readdir(d)->d_ino==0);
        CHECK(!closedir(d));
    }
    CHECK(!rmdir("NEW") && !opendir("NEW"));
    puts("directory OK");
    return 0;
}
