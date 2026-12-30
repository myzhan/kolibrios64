/* A FILE, a descriptor, the original function 70 and a UTF-8 DIR must
   name the same FAT object, including after the working directory moves. */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ksys.h>
#include <sys/stat.h>
#include <unistd.h>
#include "vectors.h"
#include "loader.h"

#define CHECK(x) do { if (!(x)) { printf("FAIL %d errno %d: %s\n",__LINE__,errno,#x); return 1; } } while (0)

static int verify(char *name,ksys_ufile_t image)
{
    uint32_t bytes=0;
    void *data=load_img(name,&bytes);
    CHECK(data && bytes==image.size && !memcmp(data,image.data,bytes));
    free(data);
    return 0;
}

int main(void)
{
    ksys_ufile_t image=_ksys_load_file("/logo.png");
    ksys_bdfe_t info;
    struct stat a,b;
    FILE f;
    CHECK(image.data && image.size==PNG_SIZE);
    CHECK(!mkdir(folder16) && !chdir(folder8));
    CHECK(fopen_r(relative16,"wb",&f)==&f && !chdir("/"));
    CHECK(fwrite(image.data,1,image.size,&f)==image.size && !fclose_r(&f));
    CHECK(!_ksys_file_info(full866,&info) && info.size==image.size);
    CHECK(!stat(full16,&a) && !stat(native,&b) && a.st_ino==b.st_ino);
    CHECK(S_ISREG(a.st_mode) && a.st_size==image.size);
    CHECK(!verify(full16,image) && !verify(full866,image) && !verify(full8,image));
    CHECK(!chdir(folder16));
    CHECK(!verify(relative866,image) && !verify(relative8,image));
    DIR *d=opendir(folder16);
    CHECK(d);
    int found=0;
    struct dirent *ent;
    while ((ent=readdir(d))) {
        if (!strcmp(ent->d_name,leaf)) {
            CHECK(!verify(ent->d_name,image));
            ++found;
        }
    }
    CHECK(found==1 && !closedir(d));

    char sig[8];
    int fd=open(full16,O_RDONLY);
    CHECK(fd>2 && read(fd,sig,sizeof(sig))==sizeof(sig));
    CHECK(!memcmp(sig,image.data,sizeof(sig)) && !close(fd));
    CHECK(!rename(full866,emoji16));
    CHECK(!verify(emoji8,image) && !verify(emoji16,image));
    CHECK(!stat(emoji16,&b) && b.st_size==a.st_size);
    CHECK(!unlink(emoji16) && stat(emoji8,&b)==-1 && errno==ENOENT);
    CHECK(!chdir("/") && !rmdir(folder16));

    /* Opening a directory spelling for write must not touch its prefix. */
    CHECK(!fopen("/logo.png/","w") && errno==ENOTDIR);
    CHECK(!fopen_r(dot16,"wb",&f) && errno==ENOTDIR);
    CHECK(stat(dot16,&b)==-1 && errno==ENOTDIR);
    CHECK(open(slash16,O_CREAT|O_WRONLY|O_TRUNC)==-1 && errno==ENOTDIR);
    CHECK(unlink(dot16)==-1 && errno==ENOTDIR);
    CHECK(!fopen("/absent/.","w") && errno==ENOTDIR);
    CHECK(stat("/absent",&a)==-1 && errno==ENOENT);
    CHECK(!fopen(bad_high,"w") && errno==EILSEQ);
    CHECK(!fopen(bad_low,"w") && errno==EILSEQ);
    CHECK(!fopen(bad_utf8,"w") && errno==EILSEQ);
    CHECK(!fopen(too_long,"w") && errno==EOVERFLOW);
    CHECK(!verify("/logo.png",image));
    CHECK(_ksys_free(image.data));
    puts("PASS KTCC encoded filenames");
    return 0;
}
