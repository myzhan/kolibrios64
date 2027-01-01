
/* Host-only System services for the generated stage zero compiler.
 * Keep this out of the Pascal runtime installed in guest applications. */
#include <errno.h>
#include <sys/stat.h>
#include <unistd.h>
extern int mkstemp(char *);
extern int rename(const char *,const char *);

long k64_generation(void) { return 0; }
xp_transfer k64_call6(long service,long op,long name,long ptr,long size,long gen,long off) {
    const char *path=(const char *)name;
    xp_transfer result={-2,0};
    if(service!=11) return result;
    switch((unsigned)op) {
    case 34: {
        struct stat st;
        xp_tfileattributes *info=(void *)ptr;
        if(stat(path,&st)) {
            if(errno==ENOENT) result.status=-3;
            return result;
        }
        info->attributes=S_ISREG(st.st_mode)?0:16;
        info->sizelo=(unsigned)st.st_size;
        info->sizehi=st.st_size>>32;
        break;
    }
    case 2:
        if(unlink(path)) return result;
        break;
    case 0: {
        char tmp[sizeof(xp_string)+sizeof(".XXXXXX")];
        unsigned len=0;
        while(len<sizeof(xp_string) && path[len]) {
            tmp[len]=path[len];
            len++;
        }
        if(len==sizeof(xp_string)) return result;
        memmove(tmp+len,".XXXXXX",8);
        int fd=mkstemp(tmp);
        if(fd<0) return result;
        while(size>0) {
            long n=write(fd,(void *)ptr,size);
            if(n<0 && errno==EINTR) continue;
            if(n<=0) break;
            ptr+=n;
            size-=n;
        }
        if(close(fd) || size || rename(tmp,path)) {
            unlink(tmp);
            return result;
        }
        break;
    }
    default: return result;
    }
    result.status=0;
    return result;
}
