/* First run on a disk-only machine, then as the firmware RAM disk's Run app. */
#include <sys/ksys.h>
#include <string.h>

#define CHECK(expr) do { if (!(expr)) return __LINE__; } while (0)

static unsigned char source[32768], exported[32768];
static unsigned self_status = 255, missing_status = 255, save_status = 255;
static const char target[] = "1:/rd.img";

static int export_and_check(void)
{
    k64_file_reply image = k64_file_transfer(13, 44, 0, 0, 0, 0, 0);
    CHECK(image.result > 0);
    CHECK(_ksys_save_ramdisk_fd(0) == 1);
    CHECK(_ksys_save_ramdisk_fd(3) == 1);
    CHECK(_ksys_save_ramdisk_fd(0xffffffffu) == 1);
    CHECK(k64_call(13, 222, 0x100000001L, 0, 0) == 1);
    if (image.result == 1440 * 1024) {
        self_status = _ksys_save_ramdisk_fd(1);
        CHECK(self_status == 1); /* write protected */
        missing_status = _ksys_save_ramdisk_fd(2);
        CHECK(missing_status == 0);
        save_status = _ksys_save_ramdisk_hd("0:/raw.img");
        CHECK(save_status == 0);
        return 0;
    }
    CHECK(_ksys_save_ramdisk_fd(1) == 1);
    CHECK(_ksys_save_ramdisk_fd(2) == 1);
    CHECK(_ksys_save_ramdisk_hd(NULL) == 7);
    self_status = _ksys_save_ramdisk_hd("0:/rd.img");
    CHECK(self_status == 10);
    CHECK(_ksys_save_ramdisk_hd("\003" "0:/rd.img") == 10);
    missing_status = _ksys_save_ramdisk_hd("1:/missing/rd.img");
    CHECK(missing_status == 5);

    /* Both failures must leave the writable pre-existing file intact. */
    long fd = k64_call(4, (long)target, 0, 0, 0);
    CHECK(fd >= 0);
    CHECK(k64_call(5, fd, (long)exported, sizeof(exported), 0) == 7);
    CHECK(!memcmp(exported, "old-img", 7));
    CHECK(!k64_call(6, fd, 0, 0, 0));

    save_status = _ksys_save_ramdisk_hd(target);
    CHECK(save_status == 0);
    fd = k64_call(4, (long)target, 0, 0, 0);
    CHECK(fd >= 0);
    /* Use the source generation from BEFORE any save attempt. A write
     * to the RAM disk would invalidate these independent native reads. */
    for (long off = 0; off < image.result;) {
        long n = image.result - off;
        if (n > 32768) n = 32768;
        CHECK(k64_call6(13, 44, (long)source, off, n, image.count, 0) == n);
        CHECK(k64_call(5, fd, (long)exported, n, 0) == n);
        CHECK(!memcmp(source, exported, n));
        off += n;
    }
    CHECK(!k64_call(5, fd, (long)exported, 1, 0));
    CHECK(!k64_call(6, fd, 0, 0, 0));
    return 0;
}

int main(int argc, char **argv)
{
    if (argc == 2 && !strcmp(argv[1], "nodisk")) {
        CHECK(k64_call(13, 44, 0, 0, 0) < 0);
        CHECK(_ksys_save_ramdisk_hd("0:/rd.img") == 11);
        CHECK(_ksys_save_ramdisk_fd(1) == 1);
        return 0;
    }

    /* Report through the display to keep the entire source image pristine.
     * Pixel 1 carries the failing line and pixel 2 the three return values. */
    int line = export_and_check();
    _ksys_start_draw();
    _ksys_create_window(180, 140, 260, 110, "Checking", 0x315400 | line, 0x34);
    _ksys_draw_bar(30, 10, 32, 32, self_status << 16 | missing_status << 8 | save_status);
    _ksys_end_draw();
    _ksys_set_window_title("RAM disk checked");
    for (;;) {
        unsigned e = _ksys_wait_event();
        if (e == KSYS_EVENT_KEY || e == KSYS_EVENT_BUTTON) return line;
    }
}
