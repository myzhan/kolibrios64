#include <unistd.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/ksys.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ST_FUNC static
#define tcc_malloc malloc
#define tcc_free free
typedef struct BufferedFile {
    struct BufferedFile *prev;
    int line_num,fd;
} BufferedFile;
typedef struct { int verbose,include_stack_ptr,include_stack; } TCCState;
static BufferedFile *file;
static int total_lines;
static void tcc_open_bf(TCCState *s1,const char *filename,int initlen) {
    BufferedFile *bf=calloc(1,sizeof(*bf));
    bf->prev=file;
    file=bf;
}
#include "original.h"

static void object(void) {
    TCCState t={0};
    int fd=tcc_open(&t,"/d.o");
    assert(fd>2 && file->fd==fd);
    assert(lseek(fd,0,SEEK_END)>64);
    unsigned char *p=load_data(fd,0,64);
    assert(!memcmp(p,"\177ELF\002\001",6) && p[16]==1 && p[18]==62);
    free(p);
    assert(lseek(fd,0,SEEK_CUR)==64);
    assert(lseek(fd,0x100000001L,SEEK_SET)==0x100000001L);
    assert(lseek(fd,-0x100000000L,SEEK_CUR)==1);
    assert(lseek(fd,-2,SEEK_CUR)==-1 && errno==EINVAL);
    assert(lseek(fd,0,SEEK_CUR)==1);
    char b;
    assert(write(fd,"X",1)==-1 && errno==EBADF);
    assert(ftruncate(fd,0)==-1 && errno==EBADF);
    tcc_close();
    assert(!file && read(fd,&b,1)==-1 && errno==EBADF);
    assert(tcc_open(&t,"/badmissing")==-1 && errno==ENOENT);
}

static const char path[]="/tree/Long Ж file.bin";
static void regular(void) {
    assert(!chdir("/tree"));
    int fd=open("Long Ж file.bin",O_WRONLY|O_CREAT|O_TRUNC|O_BINARY,0644);
    assert(fd>2 && write(fd,"ABCDEFGH",8)==8);
    assert(!fdopen(fd,"r") && errno==EINVAL);
    FILE *f=fdopen(fd,"wb");
    assert(f && fileno(f)==fd && !fdopen(fd,"w") && errno==EBUSY);
    assert(!setvbuf(f,NULL,_IOFBF,32) && fprintf(f,"%d",9)==1);
    assert(!chdir("/") && dprintf(fd,"-%s","end")==4);
    assert(lseek(fd,0,SEEK_END)==13 && !fclose(f));
    assert(close(fd)==-1 && errno==EBADF);
    assert(open(path,O_CREAT|O_EXCL|O_RDWR,0644)==-1 && errno==EEXIST);
    assert(open(path,O_RDONLY|O_TRUNC)==-1 && errno==EINVAL);
    assert(open(path,O_WRONLY|O_TRUNC|0x01000000)==-1 && errno==EINVAL);
    assert(creat("/tree/Long Ж file.bin/",0644)==-1);
    fd=open(path,O_RDWR|O_CREAT,0644);
    char b[32];
    assert(fd>2 && read(fd,b,sizeof b)==13 && !memcmp(b,"ABCDEFGH9-end",13));
    assert(read(fd,b,1)==0);
    int a=open(path,O_WRONLY|O_APPEND);
    assert(a!=fd && a>2 && lseek(a,1,SEEK_SET)==1);
    assert(write(a,"+",1)==1 && lseek(a,0,SEEK_CUR)==14 && !close(a));
    assert(read(fd,b,1)==1 && b[0]=='+');
    assert(!lseek(fd,0,SEEK_SET));
    f=fdopen(fd,"r");
    assert(f && !setvbuf(f,NULL,_IOFBF,16) && fgetc(f)=='A');
    assert(read(fd,b,2)==2 && !memcmp(b,"BC",2) && fgetc(f)=='D');
    assert(!ftruncate(fd,3) && ftell(f)==4 && !ftruncate(fd,6));
    assert(write(fd,"!",1)==1 && !fclose(f));
    assert(!truncate(path,5));
    FILE local;
    f=fopen_r(path,"rb",&local);
    assert(f && (fd=fileno(f))>2 && read(fd,b,sizeof b)==5 && !memcmp(b,"ABC\0!",5));
    assert(freopen(NULL,"rb",f)==f && fileno(f)==fd && read(fd,b,1)==1 && b[0]=='A');
    assert(!close(fd) && !local.flags && fileno(&local)==-1 && errno==EBADF);
    assert(open("/missing.txt",O_WRONLY|O_TRUNC)==-1 && errno==ENOENT);
    assert(open("/tree",O_RDONLY)==-1 && errno==EISDIR);
    assert(unlink("/tree")==-1 && errno==EISDIR);
    assert(!mkdir("/gone") && unlink("/gone")==-1 && errno==EISDIR && !rmdir("/gone"));
    fd=open("/scratch",O_CREAT|O_RDONLY,0644);
    assert(fd>2 && !read(fd,b,1) && write(fd,b,1)==-1 && errno==EBADF);
    assert(!close(fd) && !unlink("/scratch"));
    fd=open("/scratch",O_CREAT|O_EXCL|O_RDWR,0644);
    assert(fd>2 && write(fd,"test",4)==4);
    assert(ftruncate(fd,-1)==-1 && errno==EINVAL);
    f=fdopen(fd,"a+");
    assert(f && !fseek(f,1,SEEK_SET) && fputc('!',f)=='!' && ftell(f)==5);
    assert(!lseek(fd,0,SEEK_SET) && read(fd,b,sizeof b)==5 && !memcmp(b,"test!",5));
    assert(!freopen("/badmissing","r",f) && read(fd,b,1)==-1 && errno==EBADF);
    fd=creat("/scratch",0644);
    assert(fd>2 && write(fd,"a",1)==1 && !close(fd));
    fd=open("/scratch",O_RDWR|O_TRUNC);
    assert(fd>2 && !lseek(fd,0,SEEK_END) && !close(fd) && !unlink("/scratch"));
    assert(unlink("/scratch")==-1 && errno==ENOENT);
}

static void endpoints(void) {
    int a,b,p[2];
    char buf[16];
    int fd=open(path,O_RDONLY);
    assert(fd>2 && socketpair(&a,&b)==a && !_ksys_posix_pipe2(p,0));
    assert(fd!=a && fd!=p[0] && a!=p[0] && b!=p[1]);
    assert(write(a,"x",1)==1 && read(b,buf,16)==1 && *buf=='x');
    assert(lseek(b,0,SEEK_SET)==-1 && errno==ESPIPE);
    assert(write(p[1],"pipe",4)==4 && read(p[0],buf,16)==4 && !memcmp(buf,"pipe",4));
    assert(lseek(p[0],0,SEEK_SET)==-1 && errno==ESPIPE);
    assert(!close(p[1]) && !read(p[0],buf,1) && !close(p[0]));
    assert(!close(a) && !read(b,buf,1) && !close(b));
    assert(read(fd,buf,16)==5 && !memcmp(buf,"ABC\0!",5) && !close(fd));
    assert(fileno(stdin)==STDIN_FILENO && fileno(stdout)==STDOUT_FILENO);
    assert(write(STDOUT_FILENO,"descriptors OK\n",15)==15);
}
int main(void) {
    object();
    regular();
    endpoints();
    return 0;
}
