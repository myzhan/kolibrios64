#ifndef K64_SYS_TMPDISK_H
#define K64_SYS_TMPDISK_H
#include <sys/ksys.h>

/* drivers/disk/tmpdisk.asm, API version 1. The IOCTL descriptor is
   native LP64, but the wire format still counts 512-byte sectors. */
enum { TMPDISK_GET_VERSION = 0, TMPDISK_ADD_DISK = 1, TMPDISK_DEL_DISK = 2 };
enum {
    TMPDISK_INVALID_IOCTL = 1, TMPDISK_INVALID_ID = 2,
    TMPDISK_TOO_LARGE = 3, TMPDISK_TOO_SMALL = 4,
    TMPDISK_NO_MEMORY = 5, TMPDISK_BUSY = -12
};
#define TMPDISK_SECTORS_PER_MIB 2048U

#pragma pack(push, 1)
typedef struct {
    uint32_t disk_size;
    uint8_t disk_id;
} tmpdisk_add_t;
#pragma pack(pop)

static inline int tmpdisk_version(ksys_drv_hand_t driver, uint32_t *version)
{
    ksys_ioctl_t io = { driver, TMPDISK_GET_VERSION, NULL, 0, version, sizeof(*version) };
    return _ksys_driver_control(&io);
}

static inline int tmpdisk_create(ksys_drv_hand_t driver, unsigned id, uint32_t sectors)
{
    if (id > 9) return TMPDISK_INVALID_ID;
    tmpdisk_add_t add = { sectors, id };
    ksys_ioctl_t io = { driver, TMPDISK_ADD_DISK, &add, sizeof(add), NULL, 0 };
    return _ksys_driver_control(&io);
}

static inline int tmpdisk_remove(ksys_drv_hand_t driver, unsigned id)
{
    if (id > 9) return TMPDISK_INVALID_ID;
    uint8_t slot = id;
    ksys_ioctl_t io = { driver, TMPDISK_DEL_DISK, &slot, sizeof(slot), NULL, 0 };
    return _ksys_driver_control(&io);
}
#endif
