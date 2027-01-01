#ifndef K64_ERRNO_H
#define K64_ERRNO_H
extern int errno;
extern int __errno;
#define EINVAL 22
#define ENOTTY 25
#define ERANGE 34
#define ENOTSUP   2  // Function is not supported
#define EUNKNFS   3  // Unknown file system
#define ENOTFOUND 5  // File not found
#define EEOF      6  // End of file
#define EFAULT    7  // Pointer lies outside of application memory
#define EDQUOT    8  // Disk is full
#define EFS       9  // File system error
#define EACCES    10 // Access denied
#define EDEV      11 // Device error
#define ENOMEMFS  12 // File system requires more memory

#define ENOMEM   30 // Not enough memory
#define ENOEXEC  31 // Is not executable
#define EPROCLIM 32 // Too many processes

#define EDOM   50 // Numerical argument out of domain
#define EILSEQ 52 // Illegal byte sequence

#define ENOBUFS      60 // Broken buffer
#define EINPROGRESS  61 // Operation now in progress
#define EOPNOTSUPP   62 // Operation not supported on transport endpoint
#define EWOULDBLOCK  63 // Operation would block
#define ENOTCONN     64 // Transport endpoint is not connected
#define EALREADY     65 // Operation already in progress
#define EMSGSIZE     66 // Message too long
#define EADDRINUSE   67 // Address already in use
#define ECONNREFUSED 68 // Connection refused
#define ECONNRESET   69 // Connection reset by peer
#define EISCONN      70 // Transport endpoint is already connected
#define ETIMEDOUT    71 // Connection timed out
#define ECONNABORTED 72 // Software caused connection abort
#define EEXIST 17
#define EBUSY 16
#define ENOENT ENOTFOUND
#define EIO EFS
#define EISDIR 83
#define ENOTDIR 84
#define EOVERFLOW 85
#define EBADF 86
#define ESPIPE 87
#define EPIPE 88
#define ENAMETOOLONG 89
#endif
