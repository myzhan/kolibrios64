#ifndef K64_SYS_KSYS_H
#define K64_SYS_KSYS_H
#include <stddef.h>
#include <stdint.h>
#include <sys/gui.h>
#include <sys/futex.h>
#include <sys/dll.h>

/* Native equivalent of KTCC libc.obj/include/sys/ksys.h driver services.
 * The six fields follow user/common/drivers.inc, including 64-bit sizes. */
typedef unsigned long ksys_drv_hand_t;
typedef struct {
    ksys_drv_hand_t handler;
    unsigned long func_num;
    void *in_data_ptr;
    size_t in_data_size;
    void *out_data_ptr;
    size_t out_data_size;
} ksys_ioctl_t;

typedef union {
    unsigned val;
    struct { unsigned char hour, min, sec, _zero; };
} ksys_time_t;
typedef union {
    unsigned val;
    struct { unsigned char year, month, day, _zero; };
} ksys_date_t;

unsigned _ksys_get_tick_count(void);
unsigned long _ksys_get_ns_count(void);
ksys_time_t _ksys_get_time(void);
ksys_date_t _ksys_get_date(void);
ksys_drv_hand_t _ksys_load_driver(const char *);
ksys_drv_hand_t _ksys_load_driver_opt(const char *,const char *);
int _ksys_driver_control(ksys_ioctl_t *);
int _ksys_work_driver(ksys_ioctl_t *);
int _ksys_posix_read(int,void *,int);
int _ksys_posix_write(int,const void *,int);
int _ksys_posix_pipe2(int [2],int);
int _ksys_posix_close(int);
#define _ksys_load_pe_driver _ksys_load_driver_opt
#endif
