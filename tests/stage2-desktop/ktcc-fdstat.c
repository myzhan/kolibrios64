/* The SQLite test uses the original KolibriOS VFS functions and public
   header. The other cases also run in checkouts without the reference tree. */
#include <assert.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ksys.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <unistd.h>

#define CHECK(x) do { if (!(x)) { printf("FAIL %d errno %d: %s\n",__LINE__,errno,#x); return 1; } } while (0)

static int readonly(const char *name,int flag)
{
    ksys_bdfe_t info;
    if (_ksys_file_info(name,&info)) return -1;
    info.attributes=(info.attributes&~1)|flag;
    ksys70_t set={0};
    set.p00=6; set.p21=name; set.bdfe=&info;
    return _ksys70(&set).status;
}

#ifdef USE_VFS
#include "sqlite3.h"
#include "vfs.h"
static int journal(void)
{
    char buffer[SQLITE_DEMOVFS_BUFFERSZ], data[sizeof(buffer)+11], sample[20];
    sqlite_int64 n=-1;
    int answer=-1;
    KosFile journal={0};
    sqlite3_file *file=&journal.base;
    const char *name="/db.jrn";
    CHECK(kosAccess(NULL,name,SQLITE_ACCESS_EXISTS,&answer)==SQLITE_OK && !answer);
    journal.fd=open(name,O_CREAT|O_RDWR|O_EXCL,0600);
    journal.aBuffer=buffer;
    CHECK(journal.fd>2);
    for (int i=0;i<sizeof(data);i++) data[i]=(char)(i*17);
    CHECK(kosWrite(file,data,sizeof(data),0)==SQLITE_OK && journal.nBuffer==11);
    CHECK(kosFileSize(file,&n)==SQLITE_OK && n==sizeof(data) && !journal.nBuffer);
    CHECK(kosAccess(NULL,name,SQLITE_ACCESS_READWRITE,&answer)==SQLITE_OK && answer);
    memset(sample,0xa5,sizeof(sample));
    CHECK(kosRead(file,sample,sizeof(sample),n-9)==SQLITE_IOERR_SHORT_READ);
    CHECK(!memcmp(sample,data+n-9,9));
    for (int i=9;i<sizeof(sample);i++) CHECK(!sample[i]);
    CHECK(kosWrite(file,"K64",3,7)==SQLITE_OK);
    CHECK(kosRead(file,sample,3,7)==SQLITE_OK && !memcmp(sample,"K64",3));
    CHECK(!close(journal.fd));
    CHECK(kosFileSize(file,&n)==SQLITE_IOERR_FSTAT && errno==EBADF);
    CHECK(!readonly(name,1));
    CHECK(kosAccess(NULL,name,SQLITE_ACCESS_READ,&answer)==SQLITE_OK && answer);
    CHECK(kosAccess(NULL,name,SQLITE_ACCESS_READWRITE,&answer)==SQLITE_OK && !answer);
    CHECK(!readonly(name,0) && !rename(name,JOURNAL));
    puts("PASS SQLite Kolibri VFS");
    return 0;
}
#endif

static int files(void)
{
    struct stat a,b;
    CHECK(!access("/",F_OK) && !access("/",X_OK));
    CHECK(access(NULL,F_OK)==-1 && errno==EFAULT);
    CHECK(access("/missing",R_OK)==-1 && errno==ENOENT);
    CHECK(access("/",8)==-1 && errno==EINVAL);
    CHECK(!mkdir("/test") && !chdir("/test"));
    FILE *f=fopen("app.dat","wb+");
    CHECK(f && !setvbuf(f,NULL,_IOFBF,64));
    int fd=fileno(f);
    CHECK(fd>2 && !isatty(fd) && errno==ENOTTY);
    CHECK(fwrite("data",1,4,f)==4);
    CHECK(!fstat(fd,&a) && S_ISREG(a.st_mode) && !a.st_size);
    CHECK(!fflush(f) && !stat("./app.dat",&a) && a.st_size==4);
    CHECK(!chdir("/") && !fstat(fd,&b) && !memcmp(&a,&b,sizeof(a)));
    CHECK(fseek(f,1,SEEK_SET)==0 && fgetc(f)=='a');
    CHECK(!fstat(fd,&b) && ftell(f)==2 && fgetc(f)=='t');
    int copy=dup(fd);
    CHECK(copy>2 && !fclose(f) && !fstat(copy,&b) && b.st_ino==a.st_ino);
    CHECK(fstat(copy,NULL)==-1 && errno==EFAULT);
    CHECK(fstat(fd,&b)==-1 && errno==EBADF && !memcmp(&a,&b,sizeof(a)));
    CHECK(!ftruncate(copy,2) && !fstat(copy,&a) && a.st_size==2 && !close(copy));
    CHECK(!readonly("/test/app.dat",1));
    CHECK(!access("/test/app.dat",R_OK) && !access("/test/app.dat",X_OK));
    CHECK(access("/test/app.dat",W_OK|R_OK)==-1 && errno==EACCES);
    CHECK(!readonly("/test/app.dat",0) && !access("/test/app.dat",W_OK));
    CHECK(!unlink("/test/app.dat") && !rmdir("/test"));
    return 0;
}

typedef struct { long left,right; } Pair;
extern Pair local_pair(long,long,long,long,long,long,long) __asm__("k64_call6");

static int devices(void)
{
    struct stat s;
    for (int fd=0;fd<=2;fd++)
        CHECK(isatty(fd) && !fstat(fd,&s) && S_ISCHR(s.st_mode) && !s.st_size);
    int console=dup(2);
    CHECK(console>2 && isatty(console));
    CHECK(freopen("/capture","w",stderr)==stderr && !isatty(2) && errno==ENOTTY);
    CHECK(!fstat(2,&s) && S_ISREG(s.st_mode));
    CHECK(!fstat(console,&s) && S_ISCHR(s.st_mode) && !close(console));
    CHECK(!fclose(stderr) && !isatty(2) && errno==EBADF && !unlink("/capture"));
    CHECK(!isatty(-1) && errno==EBADF);
    int p[2],a,b;
    char c;
    CHECK(!_ksys_posix_pipe2(p,0) && write(p[1],"P",1)==1);
    CHECK(!fstat(p[0],&s) && S_ISFIFO(s.st_mode) && (s.st_mode&S_IREAD) && !(s.st_mode&S_IWRITE));
    CHECK(!fstat(p[1],&s) && S_ISFIFO(s.st_mode) && (s.st_mode&S_IWRITE) && !(s.st_mode&S_IREAD));
    FILE *in=fdopen(p[0],"r");
    CHECK(in && !fstat(fileno(in),&s) && S_ISFIFO(s.st_mode) && fgetc(in)=='P');
    CHECK(!close(p[1]) && !fclose(in) && fstat(p[0],&s)==-1 && errno==EBADF);
    Pair raw=local_pair(10,83,0,0,0,0,0);
    CHECK(raw.left>2 && raw.right>2 && !fstat(raw.left,&s) && S_ISSOCK(s.st_mode));
    FILE *duplex=fdopen(raw.right,"r+");
    CHECK(duplex && !fstat(fileno(duplex),&s) && S_ISSOCK(s.st_mode));
    CHECK((s.st_mode&(S_IREAD|S_IWRITE))==(S_IREAD|S_IWRITE));
    CHECK(!fclose(duplex) && !close(raw.left));
    CHECK(socketpair(&a,&b)==a && write(a,"S",1)==1);
    errno=EDOM;
    CHECK(!fstat(b,&s) && errno==EDOM && S_ISSOCK(s.st_mode));
    CHECK(!isatty(b) && errno==ENOTTY && read(b,&c,1)==1 && c=='S');
    CHECK(!close(a) && !close(b) && fstat(a,&s)==-1 && errno==EBADF);
    return 0;
}

int main(void)
{
#ifdef USE_VFS
    CHECK(!journal());
#endif
    CHECK(!files() && !devices());
    puts("PASS KTCC fstat access isatty");
    return 0;
}
