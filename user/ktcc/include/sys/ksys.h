#ifndef K64_SYS_KSYS_H
#define K64_SYS_KSYS_H
#include <stddef.h>
#include <stdint.h>
#include <sys/gui.h>
#include <sys/futex.h>
#include <sys/dll.h>

#if defined(__TINYC__) && !defined(asm_inline)
#define asm_inline __asm__ __volatile__
#endif

/* Original 18.13. The version record identifies the native executable ABI. */
typedef struct {
    uint8_t a,b,c,d,debug_label,ABI_low;
    uint16_t ABI_high;
    uint32_t commit_id;
    uint16_t reserved,commit_count;
} ksys_kernel_version_t;
static inline int _ksys_get_kernel_version(ksys_kernel_version_t *info) {
    return k64_call(13,173,(long)info,sizeof(*info),0)<0?-1:0;
}

/* Function 18.20 in the original field order. Keep the full native
 * counters so the fault count and heap sizes cannot wrap at 4 GiB. */
typedef struct {
    uint64_t total_ram_pages,free_ram_pages,page_faults;
    uint64_t kernel_heap_size,kernel_heap_free;
    uint64_t kernel_heap_total_blocks,kernel_heap_free_blocks;
    uint64_t kernel_heap_largest_free_block,kernel_heap_largest_alloc_block;
} ksys_memory_info_t;
static inline long _ksys_get_memory_info(ksys_memory_info_t *info) {
    long n=k64_call(13,142,(long)info,sizeof(*info),0);
    return n<0?-1:n;
}

/* Function 63.1 also accepts a literal NUL byte. */
static inline void _ksys_debug_putc(char c) {
    k64_call(13,176,1,(unsigned char)c,0);
}

/* Original 18.4/5 expose low 32 bits of the last complete one-second
 * idle sample and boot-calibrated TSC rate, respectively. */
static inline uint32_t _ksys_get_idle(void) {
    return (uint32_t)k64_call(13,174,0,0,0);
}
static inline uint32_t _ksys_get_cpu_clock(void) {
    return (uint32_t)k64_call(13,118,0,0,0);
}

/* Original 18.16/17 return KiB. K64 counts all managed physical pools. */
size_t _ksys_get_ram_size(void);
static inline size_t _ksys_get_full_ram(void) {
    return (size_t)k64_call(13,85,0,0,0) >> 10;
}

/* Private blocks from 68.12/13/20/26. All file loads below return
 * the same kind of block. A successful unmap retains the address. */
static inline void *_ksys_alloc(size_t size) {
    long p=k64_call(10,48,size,0,0);
    return p>0?(void *)p:0;
}
static inline int _ksys_free(void *mem) {
    return mem && !k64_call(10,49,(long)mem,0,0);
}
static inline void *_ksys_realloc(void *mem,size_t size) {
    long p=k64_call(10,50,(long)mem,size,0);
    return p>0?(void *)p:0;
}
static inline int *_ksys_unmap(void *base,size_t offset,size_t size) {
    return k64_discard(base,offset,size)?0:(int *)base;
}

/* Original services 68.22/23. Each successful open is owned by the
 * calling thread. A new area returns zero, an existing area returns
 * its page-rounded size. Errors leave *area null. */
enum KSYS_SHM_MODE {
    KSYS_SHM_OPEN = 0, KSYS_SHM_OPEN_ALWAYS = 4, KSYS_SHM_CREATE = 8,
    KSYS_SHM_READ = 0, KSYS_SHM_WRITE = 1
};
int _ksys_shm_open(const char *name, int mode, int size, char **area);
void _ksys_shm_close(const char *name);

enum KSYS_CONTROL_KEYS {
    KSYS_CONTROL_LSHIFT=1, KSYS_CONTROL_RSHIFT=2,
    KSYS_CONTROL_LCTRL=4, KSYS_CONTROL_RCTRL=8,
    KSYS_CONTROL_LALT=16, KSYS_CONTROL_RALT=32,
    KSYS_CONTROL_CAPS=64, KSYS_CONTROL_NUM_LOCK=128, KSYS_CONTROL_SCROLL_LOCK=256
};
static inline unsigned _ksys_get_control_key_state(void) {
    return k64_call(13,209,0,0,0);
}

typedef union {
    uint8_t raw_data[24];
    struct { uint32_t id; uint8_t data[20]; };
} ksys_signal_info_t;
static inline int _ksys_wait_signal_timeout(ksys_signal_info_t *signal,int ticks) {
    return k64_call(10,57,(long)signal,ticks,0);
}
static inline void _ksys_wait_signal(ksys_signal_info_t *signal) {
    _ksys_wait_signal_timeout(signal,-1);
}

/* Native equivalent of KTCC libc.obj/include/sys/ksys.h driver services.
 * The six fields follow user/common/drivers.inc, including 64-bit sizes. */
typedef unsigned long ksys_drv_hand_t;
typedef struct { void *data; size_t size; } ksys_ufile_t;
ksys_ufile_t _ksys_load_file(const char *path);
ksys_ufile_t _ksys_load_file_enc(const char *path,unsigned file_encoding);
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
/* Native system service 197. The caller owns the input route until
   STOP or process exit. READ returns zero until a whole period is ready.
   A non-negative gain pair stores left in bits 0..7 and right in 8..15. */
enum {
    KSYS_CAPTURE_MIC=0, KSYS_CAPTURE_LINE=4, KSYS_PCM_CAPTURE_BYTES=4096,
    KSYS_CAPTURE_MUTE=128, KSYS_CAPTURE_CAN_MUTE=1<<24
};
static inline int _ksys_capture_start(unsigned input) {
    return k64_call(13,197,0,input,0);
}
static inline int _ksys_capture_read(void *pcm,size_t capacity) {
    return k64_call(13,197,1,(long)pcm,capacity);
}
static inline int _ksys_capture_stop(void) {
    return k64_call(13,197,2,0,0);
}
static inline int _ksys_capture_gain_get(void) {
    return k64_call(13,197,3,0,0);
}
static inline int _ksys_capture_gain_set(unsigned left,unsigned right) {
    return k64_call(13,197,4,left,right);
}
static inline int _ksys_capture_gain_caps(void) {
    return k64_call(13,197,5,0,0);
}
/* Original functions 65 and 7. The high half of R9 carries the signed
   row adjustment. Reject values that would wrap in the packed fields. */
static inline void ksys_draw_bitmap_palette(void *pixels,int x,int y,int w,int h,
                                            int depth,void *palette,int offset) {
    if(!pixels || (unsigned)x>65535 || (unsigned)y>65535 ||
       w<=0 || w>65535 || h<=0 || h>65535) return;
    k64_call6(13,154,(long)pixels,((unsigned)w<<16)|h,((unsigned)x<<16)|y,
              (long)palette,((unsigned long)(unsigned)offset<<32)|(unsigned)depth);
}
static inline void _ksys_draw_bitmap(void *pixels,int x,int y,int w,int h) {
    ksys_draw_bitmap_palette(pixels,x,y,w,h,24,NULL,0);
}
#include <sys/window.h>
#include <sys/clipboard.h>
#include <sys/file.h>
#include <sys/background.h>
#include <sys/keyboard.h>
#include <sys/mouse.h>
#include <sys/rtc.h>
#include <sys/terminate.h>
#include <sys/power.h>
#include <sys/access.h>
#include <sys/drawlimits.h>
#include <sys/blitter.h>
#include <sys/dirkey.h>
#include <sys/ramdisk.h>
#define _ksys_load_pe_driver _ksys_load_driver_opt
#endif
