/* Port of programs/develop/ktcc/libc.obj/samples/tmpdisk_work.c.
   The original 10 MiB disk used FAT16. Native volumes start at 33 MiB. */
#include <stdio.h>
#include <sys/tmpdisk.h>

#define TMPDISK_SIZE 33

static const char *const tmpdisk_res_text[] = {
    "TmpDisk operation completed successfully",
    "Unknown IOCTL code or wrong input/output size",
    "DiskId must be from 0 to 9 and unused",
    "DiskSize is too large",
    "DiskSize is too small",
    "Memory allocation failed"
};

int main(void)
{
    ksys_drv_hand_t tmpdisk_drv = _ksys_load_driver("tmpdisk");
    if (!tmpdisk_drv) {
        puts("Cannot load tmpdisk.sys");
        return 1;
    }
    puts("tmpdisk.sys loaded");

    tmpdisk_add_t tmpdisk_add;
    tmpdisk_add.disk_size = TMPDISK_SIZE * TMPDISK_SECTORS_PER_MIB;
    tmpdisk_add.disk_id = 5;

    ksys_ioctl_t ioctl;
    ioctl.func_num = TMPDISK_ADD_DISK;
    ioctl.handler = tmpdisk_drv;
    ioctl.in_data_ptr = &tmpdisk_add;
    ioctl.in_data_size = sizeof(tmpdisk_add);
    ioctl.out_data_ptr = NULL;
    ioctl.out_data_size = 0;

    printf("Creating /tmp%u/ (%u MiB)...\n", (unsigned)tmpdisk_add.disk_id, TMPDISK_SIZE);
    int status = _ksys_driver_control(&ioctl);
    if ((unsigned)status < sizeof(tmpdisk_res_text) / sizeof(tmpdisk_res_text[0]))
        puts(tmpdisk_res_text[status]);
    else
        printf("TmpDisk error %d\n", status);
    return status != 0;
}
