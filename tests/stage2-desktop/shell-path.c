/* Standalone checks for the freestanding path code in both shells. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../../user/shell/path.c"

static void check(const char *cwd, const char *source, const char *expected)
{
    unsigned char storage[4098];
    memset(storage, 0xa5, sizeof(storage));
    char *out = (char *)storage + 1;
    char *end = shell_path(out, source, cwd);
    assert(storage[0] == 0xa5 && storage[4097] == 0xa5);
    assert(end == (expected ? out + strlen(expected) : NULL));
    if (expected) {
        assert(memchr(out, 0, 4096));
        if (strcmp(out, expected))
            fprintf(stderr, "cwd '%s', source '%s', expected '%s', got '%s'\n",
                    cwd, source, expected, out);
        assert(!strcmp(out, expected));
    }
}

static void boundary(void)
{
    char path[4097], expected[4096];
    memset(path, 'a', sizeof(path));
    path[0] = '/';
    path[4095] = 0;
    check("0:/bin", path, path);
    check("/", path+1, path);
    check("1:/bin", path, NULL);
    check(path, ".", path);
    check(path, "x", NULL);
    check(path, "../leaf", "/leaf");
    path[4095] = 'b';
    path[4096] = 0;
    check("/", path, NULL);
    check(path, "leaf", NULL);
    char unterminated[4096];
    memset(unterminated, 'x', sizeof(unterminated));
    check("/", unterminated, NULL);

    /* 3-byte prefix + 4089 ASCII bytes + 3 bytes for the final scalar. */
    memset(path, 'a', sizeof(path));
    memcpy(path, "7:/", 3);
    memcpy(path+4092, "界", 4);
    check("/", path, path);
    check("7:/", path+3, path);
    check("7:/", path+2, path);
    memset(expected, 'a', sizeof(expected));
    memcpy(expected, "7:/", 3);
    memcpy(expected+4092, "界", 4);
    path[4092] = 0;
    check(path, "界", NULL); /* the additional slash also counts */
    path[4091] = 0;
    expected[4091] = '/';
    check(path, "界", expected);

    memset(path, 'x', sizeof(path));
    memcpy(path, "/kolibrios/", 11);
    path[4095] = 0;
    check("2:/", path, path);
    check("/kolibrios", path+11, path);
    check("/kolibrios", path+10, path);
    check("/kolibrios", path+9, NULL);
}

int main(void)
{
    check("/", "", NULL);
    check("/", NULL, NULL);
    check(NULL, "foo", NULL);
    check("relative", "foo", NULL);
    check("3:", "foo", NULL);
    check("/", "1:", NULL);
    check("/", "k:file", NULL);
    assert(shell_path(NULL, "dir", "/") == NULL);
    check("/", "/", "/");
    check("/", "../../../", "/");
    check("/a/b", "./..//c/./d/../", "/a/c");
    check("/name", "..././..a/.x", "/name/.../..a/.x");
    check("/文件/目录", "../Привет/é/😀.txt", "/文件/Привет/é/😀.txt");
    check("2:/foo", "a b/../文 件", "2:/foo/文 件");
    check("2:/foo", "/bar//baz", "2:/bar/baz");
    check("2:/foo", "3:/bar/../..", "3:/");
    check("0:/tmp", "/test", "/test");
    check("0:/tmp", "test", "0:/tmp/test");

    check("2:/tmp", "/K", "k:/");
    check("2:/tmp", "///K////a/../b", "k:/b");
    check("k:/foo", "/bar", "k:/bar");
    check("/k/bin", "../tool", "k:/tool");
    check("k:/bin", "/KolibriOS/A", "/kolibrios/A");
    check("3:/x", "/KOLIBRIOS/../lib", "/kolibrios/lib");
    check("/kolibrios/bin", "../../", "/kolibrios");
    check("/kolibrios/bin", "/lib", "/kolibrios/lib");
    check("/kolibrios/bin", "/k/file", "k:/file");
    check("/kolibrios/bin", "0:/kolibrios/file", "0:/kolibrios/file");
    check("0:/kolibrios", "file", "0:/kolibrios/file");
    check("2:/foo", "/kolibrios-extra", "2:/kolibrios-extra");
    check("2:/foo", "/kanji", "2:/kanji");

    const char *devices[] = {
        "/rd", "/RD/1", "/hd0/2", "/SD13/1", "/usbHD65535/8",
        "/Nvme0/1", "/mmc3", "/vblk0/1", "/vd3", "/CD1/1", "/sr0", "/tmp9/foo"
    };
    for (unsigned i = 0; i < sizeof(devices)/sizeof(devices[0]); ++i) {
        check("4:/usr", devices[i], devices[i]);
        check("/kolibrios/bin", devices[i], devices[i]);
        assert(!shell_volume_zero(devices[i]));
    }
    check("3:/", "/rd2", "3:/rd2");
    check("3:/", "/hd0backup", "3:/hd0backup");
    check("3:/", "/usbhd65536/1", "3:/usbhd65536/1");
    check("3:/", "/nvme/1", "3:/nvme/1");
    check("3:/", "/tmp10", "3:/tmp10");
    check("3:/", "/vd", "3:/vd");
    check("3:/", "/cd2x", "3:/cd2x");
    assert(shell_volume_zero("/") && shell_volume_zero("/usr"));
    assert(shell_volume_zero("/kolibrios-backup") && shell_volume_zero("/k2"));
    assert(!shell_volume_zero("/kolibrios") && !shell_volume_zero("/KOLIBRIOS/a"));
    assert(!shell_volume_zero("/K") && !shell_volume_zero("k:/lib"));
    assert(!shell_volume_zero("0:/") && !shell_volume_zero("2:/usr"));
    boundary();
    puts("PASS Shell UTF-8 paths, bounded parents, device roots, SearchAP and 4095-byte limit");
    return 0;
}
