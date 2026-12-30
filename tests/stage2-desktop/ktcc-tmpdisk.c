/* Run after tmpdisk_work.c. The service and its disk must outlive the client. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <sys/tmpdisk.h>

static long sectors(unsigned id)
{
    return k64_call(13, 73, 5, id, 0);
}

static void check_ioctl(ksys_drv_hand_t driver)
{
    uint32_t version = 0;
    assert(sizeof(tmpdisk_add_t) == 5);
    assert(tmpdisk_version(driver, &version) == 0 && version == 1);

    uint32_t out[2] = { 0, 0xaabbccdd };
    ksys_ioctl_t io = { driver, TMPDISK_GET_VERSION, NULL, 0, out, 3 };
    assert(_ksys_driver_control(&io) == TMPDISK_INVALID_IOCTL);
    assert(out[0] == 0);
    io.out_data_size = sizeof(out);
    assert(_ksys_driver_control(&io) == 0);
    assert(out[0] == 1 && out[1] == 0xaabbccdd);
    io.func_num = 3;
    assert(_ksys_driver_control(&io) == TMPDISK_INVALID_IOCTL);

    /* Bypass the SDK slot guard to exercise validation inside the service. */
    tmpdisk_add_t add = { 67584, 10 };
    io.func_num = TMPDISK_ADD_DISK;
    io.in_data_ptr = &add;
    io.in_data_size = sizeof(add) - 1;
    io.out_data_ptr = NULL;
    io.out_data_size = 0;
    assert(_ksys_driver_control(&io) == TMPDISK_INVALID_IOCTL);
    io.in_data_size = sizeof(add);
    assert(_ksys_driver_control(&io) == TMPDISK_INVALID_ID);
    io.func_num = TMPDISK_DEL_DISK;
    assert(_ksys_driver_control(&io) == TMPDISK_INVALID_IOCTL);
    io.in_data_ptr = &add.disk_id;
    io.in_data_size = 1;
    assert(_ksys_driver_control(&io) == TMPDISK_INVALID_ID);
}

int main(void)
{
    ksys_drv_hand_t driver = _ksys_load_driver("tmpdisk");
    assert(driver != 0);
    assert(!_ksys_load_driver_opt("/sys/drivers/absent.sys", ""));
    assert(_ksys_load_driver_opt("/SYS/DRIVERS/tmpdisk.sys", "check") == driver);
    /* Cross the 1 KiB native debug writer limit. Check the snapshot
       without taking any records away from the shared board reader. */
    static char message[1026];
    static unsigned char board[8192 * 2];
    memset(message, 'K', 1024);
    message[1024]='!';
    _ksys_debug_puts(message);
    long records=k64_call(13,38,(long)board,sizeof board,0);
    assert(records>=1025 && records<=8192);
    for(int i=0;i<1025;i++) {
        unsigned long p=(records-1025+i)*2;
        assert(board[p]==1 && board[p+1]==message[i]);
    }
    check_ioctl(driver);
    assert(sectors(5) == 67584);
    assert(tmpdisk_create(driver, 5, 67585) == TMPDISK_INVALID_ID);
    assert(sectors(5) == 67584);
    assert(tmpdisk_create(driver, 9, 67583) == TMPDISK_TOO_SMALL);
    assert(tmpdisk_create(driver, 9, 2097153) == TMPDISK_TOO_LARGE);
    assert(sectors(9) < 0);
    assert(tmpdisk_create(driver, 9, 67585) == 0);
    assert(sectors(9) == 67585);
    assert(k64_call(13, 73, 1, 9, 0) == 33);

    const char *path = "/tmp9/check.bin";
    unsigned char data[1025], copy[1025];
    for (unsigned i = 0; i < sizeof(data); i++) data[i] = i * 13;
    FILE *f = fopen(path, "wbx");
    assert(f != NULL);
    assert(fwrite(data, 1, sizeof(data), f) == sizeof(data));
    assert(fclose(f) == 0);
    /* KTCC streams use positioned I/O. Keep a kernel fd open to pin the disk. */
    long fd = k64_call(4, (long)path, 0, 0, 0);
    assert(fd >= 0);
    assert(tmpdisk_remove(driver, 9) == TMPDISK_BUSY);
    assert(k64_call(6, fd, 0, 0, 0) == 0);
    f = fopen(path, "rb");
    assert(f != NULL);
    assert(fread(copy, 1, sizeof(copy), f) == sizeof(copy));
    assert(memcmp(data, copy, sizeof(data)) == 0);
    assert(fclose(f) == 0);
    assert(tmpdisk_remove(driver, 9) == 0);
    assert(tmpdisk_remove(driver, 9) == TMPDISK_INVALID_ID);
    assert(sectors(9) < 0);
    assert(tmpdisk_create(driver, 9, 2097152) == 0);
    assert(sectors(9) == 2097152);
    assert(fopen(path, "rb") == NULL);
    assert(tmpdisk_remove(driver, 9) == 0);
    assert(tmpdisk_remove(driver, 5) == 0);
    assert(sectors(5) < 0);
    puts("TmpDisk IOCTL OK");
    return 0;
}
