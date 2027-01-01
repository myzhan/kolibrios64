#include <ftw.h>
#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <assert.h>
#include <stdint.h>

static unsigned seen, directories, files, mode;
static const char *root;
static int nested;

static int count(const char *path, struct stat *st, int flag)
{
    assert(flag==FTW_D || flag==FTW_F);
    if (!seen++) assert(!strcmp(path,root) && flag==FTW_D);
    if (flag==FTW_D) {
        assert(S_ISDIR(st->st_mode));
        ++directories;
    } else {
        assert(S_ISREG(st->st_mode));
        ++files;
        if (strstr(path,"/SUB/")) {
            assert(strstr(path,"Long 文件 name.txt"));
            assert(st->st_size==3);
            nested=1;
        } else {
            assert(st->st_size==5);
        }
    }
    if (mode==1 && nested) return 37;
    if (mode==2 && seen==1) return 18;
    return 0;
}

static void walk(const char *dir)
{
    seen=directories=files=mode=nested=0;
    root=dir;
    errno=EDOM;
    assert(ftw(dir,count,1)==0 && errno==EDOM);
    assert(seen==4 && files==2 && directories==2 && nested);
    for (unsigned i=0;i<32;++i) {
        seen=nested=0;
        mode=1;
        assert(ftw(dir,count,0)==37 && nested);
    }
    mode=2;
    seen=0;
    assert(ftw(dir,count,2)==18 && seen==1);
}

static int check_root(const char *path,struct stat *st,int flag)
{
    assert(path[0]=='/' && path[1]!='/');
    if (!strcmp(path,"/")) {
        assert(flag==FTW_D);
        return 0;
    }
    if (!strchr(path+1,'/') && ++seen==3) return 29;
    return 0;
}

int main(void)
{
    assert(sizeof(off_t)==8 && sizeof(void *)==8);
    DIR *dir=opendir("/TREE");
    assert(dir);
    int n=0;
    struct dirent *ent;
    while ((ent=readdir(dir))) {
        if (!strcmp(ent->d_name,"SUB")) assert(ent->d_type==DT_DIR);
        else assert(!strcmp(ent->d_name,"ROOT.TXT") && ent->d_type==DT_REG);
        ++n;
    }
    assert(!closedir(dir) && n==2);
    walk("/TREE");
    walk("/TREE/");
    seen=0;
    assert(ftw("/",check_root,1)==29 && seen==3);
    assert(ftw(NULL,count,1)==-1 && errno==EFAULT);
    assert(ftw("/TREE",NULL,1)==-1 && errno==EFAULT);
    assert(ftw("",count,1)==-1 && errno==ENOENT);
    assert(ftw("/MISSING",count,1)==-1 && errno==ENOENT);
    assert(ftw("/TREE/ROOT.TXT",count,1)==-1 && errno==ENOTDIR);
    char bad[PATH_MAX+1];
    memset(bad,'x',PATH_MAX);
    bad[PATH_MAX]=0;
    assert(ftw(bad,count,1)==-1 && errno==ENAMETOOLONG);
    puts("MenuetLibC ftw OK");
    return 0;
}
