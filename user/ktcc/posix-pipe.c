/* Source interfaces from libc.obj/include/sys/ksys.h, functions 77.10,
   77.11 and 77.13. SYS_PROCESS returns both endpoints in RAX and RDX. */
typedef struct { long reader,writer; } PipeResult;
extern PipeResult k64_call(long,long,long,long,long);

int _ksys_posix_pipe2(int fd[2],int flags) {
    if(!fd || flags) return -1;
    PipeResult p=k64_call(10,18,0,0,0);
    if(p.reader<0) return -1;
    /* The original C API exposes int descriptors. Never truncate a
       native handle or leave endpoints owned by a failed caller. */
    if((unsigned long)p.reader>=0x7e000000 || (unsigned long)p.writer>=0x7e000000) {
        k64_call(10,21,p.reader,0,0);
        k64_call(10,21,p.writer,0,0);
        return -1;
    }
    fd[0]=p.reader;
    fd[1]=p.writer;
    return 0;
}
int _ksys_posix_read(int fd,void *buffer,int count) {
    if(count<0 || (!buffer && count)) return -1;
    long n=k64_call(10,19,fd,(long)buffer,count).reader;
    return n<0?-1:n;
}
int _ksys_posix_write(int fd,const void *buffer,int count) {
    if(count<0 || (!buffer && count)) return -1;
    long n=k64_call(10,20,fd,(long)buffer,count).reader;
    return n<0?-1:n;
}
int _ksys_posix_close(int fd) {
    return k64_call(10,21,fd,0,0).reader<0?-1:0;
}
