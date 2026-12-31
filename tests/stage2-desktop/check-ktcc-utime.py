#!/usr/bin/env python3
"""Test the native KTCC time and file type ABI and masked FAT timestamp writes."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
SDK = suite['SDK']
ROOT = suite['ROOT']

SOURCE = r'''
#include <sys/types.h>
#include <utime.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdio.h>
#include <errno.h>

_Static_assert(sizeof(time_t)==8 && sizeof(off_t)==8 && sizeof(ssize_t)==8, "LP64");
_Static_assert(sizeof(ino_t)==4 && sizeof(dev_t)==4 && sizeof(mode_t)==4, "file ABI");
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)

int main(int argc, char **argv) {
    const char *name = "时间.bin";
    struct stat before, after;
    struct utimbuf times = {2214086400L,4354819199L};
    CHECK(!chdir("/files"));
    CHECK(!stat(name, &before));
    CHECK(!utime(name, &times));
    CHECK(!stat(name, &after));
    CHECK(after.st_atime==2214086400L && after.st_mtime==4354819198L);
    CHECK(after.st_ctime==before.st_ctime && after.st_attr==before.st_attr);
    CHECK(after.st_size==before.st_size && after.st_ino==before.st_ino);
    times.actime=315532800L;
    times.modtime=4354819200L;
    CHECK(utime(name,&times)==-1 && errno==EOVERFLOW);
    times.modtime=315532800L;
    times.actime=315532799L;
    CHECK(utime(name,&times)==-1 && errno==EOVERFLOW);
    CHECK(!stat(name,&after) && after.st_atime==2214086400L && after.st_mtime==4354819198L);
    CHECK(utime("missing", NULL)==-1 && errno==ENOENT);
    CHECK(utime("时间.bin/", NULL)==-1 && errno==ENOTDIR);
    CHECK(utime(NULL, NULL)==-1 && errno==EFAULT);
    CHECK(utime("", NULL)==-1 && errno==ENOENT);
    time_t start=time(NULL);
    CHECK(!utime(name, NULL));
    CHECK(!stat(name,&after) && after.st_mtime>=start-1 && after.st_mtime<=time(NULL));
    CHECK(!chdir("/"));
    puts("utime OK");
    return 0;
}
'''


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    (work/'test.c').write_text(SOURCE)
    data = bytes(range(256))*7
    (work/'data').write_bytes(data)
    lib = SDK+'LIB/LIBC.A'
    extra = {'/test.c':work/'test.c', '/files/时间.bin':work/'data', lib:files[lib]}
    commands = ['-Werror -run /test.c', '-Werror /test.c -lc -o /linked.bin','!/linked.bin']
    results = suite['run_batch'](work, bin_dir, extra, commands)
    for cmd, (rc, log) in zip(commands, results, strict=True):
        assert rc == 0 and (cmd == commands[1] or b'utime OK' in log), (cmd,rc,log)
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    assert fs.read('/FILES/时间.BIN') == data
    print('PASS utime, embedded and archive libc, UTC 2040/2107, invalid dates and UTF-8')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-utime.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
