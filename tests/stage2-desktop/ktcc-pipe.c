#include <sys/ksys.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>
static char data[5000], result[4096];
int main(void) {
    int fd[2]={-1,-1};
    assert(_ksys_posix_pipe2(fd,1)==-1 && fd[0]==-1 && fd[1]==-1);
    assert(_ksys_posix_pipe2(NULL,0)==-1);
    for(int i=0;i<5000;i++) data[i]=i*17;
    for(int i=0;i<32;i++) {
        assert(!_ksys_posix_pipe2(fd,0));
        assert(_ksys_posix_write(fd[0],data,1)==-1);
        assert(_ksys_posix_read(fd[1],result,1)==-1);
        assert(_ksys_posix_write(fd[1],data,5000)==4096);
        assert(_ksys_posix_read(fd[0],result,904)==904);
        assert(!memcmp(data,result,904));
        assert(_ksys_posix_write(fd[1],data+4096,904)==904);
        assert(_ksys_posix_read(fd[0],result,4096)==4096);
        assert(!memcmp(data+904,result,4096));
        assert(!_ksys_posix_close(fd[0]));
        assert(_ksys_posix_close(fd[0])==-1);
        assert(_ksys_posix_write(fd[1],data,1)==-1);
        assert(!_ksys_posix_close(fd[1]));
    }
    puts("pipe limits OK");
    return 0;
}
