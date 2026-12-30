/* Exercise the legacy KTCC interface from ordinary, separately linked C. */
#include <sys/ksys.h>
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if(!(x)) { printf("failed at %d: %s\n",__LINE__,#x); return 1; } } while(0)
#ifdef CHILD
int main(int argc,char **argv) {
    if(argc!=2 || strcmp(argv[1],"arg64")) return 2;
    if(_ksys_file_create("child.txt")) return 3;
    return _ksys_file_write("child.txt",0,5,argv[1]).status?4:42;
}
#else
#ifdef ORIGINAL
int original_remove(const char *);
int original_rename(const char *,const char *);
int original_mkdir(const char *);
int original_rmdir(const char *);
void original_setcwd(const char *);
char *original_getcwd(char *,unsigned);
#else
#define original_remove _ksys_file_delete
#define original_rename _ksys_file_rename
#define original_mkdir _ksys_mkdir
#define original_rmdir _ksys_file_delete
#define original_setcwd _ksys_setcwd
#endif

static int directories(void) {
    unsigned char data[32+4*560+1];
    ksys_readdir_buff_t *h=(ksys_readdir_buff_t *)data;
    ksys70_status_t r;
    CHECK(sizeof(ksys_bdfe_t)==40 && sizeof(*h)==32);
    r=_ksys_read_dir("/",0,0,0,h);
    CHECK(!r.status && h->version==1 && h->num_of_files && !h->blocks);
    r=_ksys_read_dir(".",0,0,0,h);
    CHECK(!r.status && !r.rw_bytes && !h->blocks && h->num_of_files==3);
    for(unsigned cp=0;cp<=3;cp++) {
        unsigned stride=cp<=1?304:560;
        memset(data,0x55,sizeof(data));
        r=_ksys_read_dir(".",0,cp,4,h);
        CHECK(r.status==KSYS_FS_ERR_EOF && r.rw_bytes==3 && h->blocks==3);
        CHECK(h->num_of_files==3 && data[32+4*stride]==0x55);
        CHECK(h->files[0].attributes&16);
        ksys_bdfe_t *last=(ksys_bdfe_t *)(data+32+2*stride);
        CHECK(last->size==7 && !(last->attributes&16));
        if(cp==2) CHECK((unsigned char)last->name[0]==0x16 && last->name[1]==4);
        if(cp==3) CHECK(!memcmp(last->name,"\xd0\x96",2));
        if(cp<=1) CHECK((unsigned char)last->name[0]==0x86);
        r=_ksys_read_dir(".",2,cp,1,h);
        CHECK(!r.status && r.rw_bytes==1 && h->blocks==1 && h->files[0].size==7);
        CHECK(!memcmp(&h->files[0],last,40));
    }
    return 0;
}
int main(void) {
    char buf[64],shortbuf[4]={42,42,42,42};
    unsigned n=99;
    ksys70_status_t r;
    ksys_bdfe_t info;
    ksys70_t k={0};
    /* Exercise the installed inline entry points alongside the original
       stdio callers. Preserve a nonempty directory across failed deletes. */
    CHECK(!_ksys_mkdir("/move one"));
    CHECK(_ksys_mkdir("/move one")!=0);
    CHECK(!_ksys_file_create("/move one/f"));
    CHECK(_ksys_file_delete("/move one")!=0);
    CHECK(!_ksys_file_rename("/move one","/renamed"));
    CHECK(_ksys_file_rename("/move one/f","/orphan")==5);
    CHECK(!_ksys_file_rename("/renamed/f","/renamed/long file.txt"));
    CHECK(!_ksys_file_delete("/renamed/long file.txt"));
    CHECK(_ksys_file_delete("/renamed/long file.txt")==5);
    CHECK(!_ksys_file_delete("/renamed"));
    CHECK(!original_mkdir("/work"));
    original_setcwd("/work");
    int need=_ksys_getcwd(buf,sizeof(buf));
    CHECK(need==strlen(buf)+1 && strstr(buf,"work"));
    CHECK(_ksys_getcwd(0,0)==0);
    CHECK(_ksys_getcwd(shortbuf,3)==3);
    CHECK(!memcmp(shortbuf,buf,2) && !shortbuf[2] && shortbuf[3]==42);
#ifdef ORIGINAL
    CHECK(original_getcwd(buf,sizeof(buf))==buf && strstr(buf,"work"));
#endif
    CHECK(_ksys_file_info("no.txt",&info)==5);
    CHECK(_ksys_file_read_file("no.txt",0,4,buf,&n)==5 && !n);
    CHECK(_ksys_file_write("no.txt",0,1,"A").status==5);
    CHECK(!_ksys_file_create("a.txt"));
    CHECK(!_ksys_file_write_file("a.txt",0,4,"abcd",&n) && n==4);
    r=_ksys_file_write("a.txt",6,1,"Z");
    CHECK(!r.status && r.rw_bytes==1);
    CHECK(!_ksys_file_get_info("a.txt",&info) && info.size==7);
    memset(buf,42,sizeof(buf));
    r=_ksys_file_read("a.txt",1,8,buf);
    CHECK(r.status==6 && r.rw_bytes==6 && !memcmp(buf,"bcd\0\0Z",6) && buf[6]==42);
    r=_ksys_file_read("a.txt",1ULL<<32,1,buf);
    CHECK(r.status==6 && !r.rw_bytes && buf[0]=='b');
    r=_ksys_file_write("a.txt",1ULL<<32,1,"X");
    CHECK(r.status && !r.rw_bytes);
    CHECK(!_ksys_file_read_file("a.txt",0,1,buf,&n) && n==1 && buf[0]=='a');
    r=_ksys_file_read("a.txt",0,1,(void *)1);
    CHECK(r.status==7 && !r.rw_bytes);
    CHECK(!original_rename("\3/work/a.txt","\x86.txt"));
    CHECK(!_ksys_file_info("\3\xd0\x96.txt",&info) && info.size==7);
    CHECK(!directories());
    CHECK(!original_rename("\x86.txt","\3test.txt"));
    CHECK(!_ksys_file_create("test.txt"));
    CHECK(!_ksys_file_info("test.txt",&info) && info.size==0);
    k.p00=2; k.p21="test.txt"; k.cbuf16="fresh"; k.p12=5;
    r=_ksys70(&k);
    CHECK(!r.status && r.rw_bytes==5);
    k.p00=4; k.p04=2;
    CHECK(!_ksys70(&k).status);
    CHECK(!_ksys_file_info("test.txt",&info) && info.size==2);
    k.p00=6; k.bdfe=&info; info.attributes|=2;
    CHECK(!_ksys70(&k).status);
    CHECK(!_ksys_file_info("test.txt",&info) && (info.attributes&2));
    CHECK(_ksys_exec("/missing.bin",0)==-5);
    CHECK(_ksys_exec("test.txt",0)==-31);
    long pid=_ksys_exec("/child.bin","arg64");
    CHECK(pid>0);
    k64_file_reply done=k64_file_transfer(10,11,pid,0,0,0,0);
    CHECK(!done.result && done.count==42);
    CHECK(!_ksys_file_read_file("child.txt",0,5,buf,&n) && n==5 && !memcmp(buf,"arg64",5));
    CHECK(!original_remove("test.txt"));
    CHECK(!original_rename("child.txt","/output.dat"));
    _ksys_setcwd("/");
    CHECK(!_ksys_dir_rename("/work","other"));
    CHECK(!_ksys_dir_info("/other",&info) && (info.attributes&16));
    CHECK(!original_rmdir("/other"));
    puts("KTCC 30/70 OK");
    return 0;
}
#endif
