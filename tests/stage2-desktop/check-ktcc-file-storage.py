#!/usr/bin/env python3
"""Exercise libc.obj caller-owned FILE streams in both KTCC link modes."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
LIB = '/KOLIBRIOS/DEVELOP/TCC/LIB/'

SOURCE = r'''
#pragma pack(push,1)
#include <stdio.h>
struct packed_record { char c; long data; };
_Static_assert(sizeof(struct packed_record) == 9, "stdio changed caller packing");
_Static_assert(sizeof(va_list) == 24 && __alignof__(va_list) == 8, "bad SysV va_list");
#pragma pack(pop)
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#define CHECK(e) do { if(!(e)) {printf("FAIL line %d errno %d\n",__LINE__,errno); _Exit(1);} } while(0)
static FILE final;
int main(void) {
    struct { unsigned long left; FILE stream; unsigned long right; } guard;
    FILE *a=&guard.stream, b;
    char local[16];
    memset(&guard,0xa5,sizeof(guard));
    guard.left=123;
    guard.right=321;
    CHECK(!fopen_r(NULL,"w",a) && errno==EINVAL);
    CHECK(!fopen_r("/first",NULL,a) && errno==EINVAL);
    CHECK(!fopen_r("/first","r",NULL) && errno==EINVAL);
    CHECK(!fopen_r("/first","r",stdin) && errno==EBUSY);
    CHECK(!fopen_r("/absent","r",a) && errno==ENOENT);
    CHECK(!fopen_r("/folder","rb",a) && errno==EISDIR);
    CHECK(!fopen_r("/folder","a+",a) && errno==EISDIR);
    CHECK(!fopen("/folder","wb") && errno==EISDIR);
    CHECK(!fopen_r("/folder","wx",a) && errno==EISDIR);
#ifndef ARCHIVE
    CHECK(!strcmp(strerror(EISDIR),"Is a directory"));
#endif
    CHECK(fclose_r(NULL)==EOF && errno==EINVAL);
    CHECK(fclose_r(a)==EOF && errno==EINVAL);
    CHECK(fopen_r("/first","w+b",a)==a);
    CHECK(fopen_r("/second","w",&b)==&b);
    CHECK(!setvbuf(a,local,_IOFBF,sizeof(local)));
    CHECK(!setvbuf(&b,NULL,_IOFBF,16));
    CHECK(fwrite("A\0B",1,3,a)==3 && !fputs("second",&b));
    CHECK(!fopen_r("/second","w",a) && errno==EBUSY);
    CHECK(!fflush(NULL) && ftell(a)==3 && ftell(&b)==6);
    CHECK(fgetc(a)==EOF && feof(a));
    CHECK(freopen(NULL,"rb",a)==a && !feof(a) && ftell(a)==0);
    CHECK(fgetc(a)=='A' && fgetc(a)==0 && fgetc(a)=='B');
    CHECK(!fclose(a) && fclose_r(a)==EOF && errno==EINVAL);
    CHECK(!freopen("/folder","w",&b) && errno==EISDIR);
    CHECK(!freopen("/first","w",&b) && errno==EINVAL);
    CHECK(fopen_r("/first","a",&b)==&b && ftell(&b)==3);
    CHECK(fputc('C',&b)=='C' && !fclose_r(&b));
    CHECK(fopen_r("/failed","w",a)==a);
    CHECK(!setvbuf(a,NULL,_IOFBF,8) && !fseek(a,0x100000000L,SEEK_SET));
    CHECK(fputc('X',a)=='X');
    CHECK(fclose_r(a)==EOF && errno==EOVERFLOW);
    CHECK(fopen_r("/failed","w",a)==a && !ferror(a));
    CHECK(!fputs("clean",a) && !fclose_r(a));
    CHECK(guard.left==123 && guard.right==321);
    FILE *heap=fopen("/first","r");
    CHECK(heap && !fclose_r(heap));
    CHECK(fopen_r("/first","r",heap)==heap && fgetc(heap)=='A');
    CHECK(!fclose_r(heap));
    free(heap);
    CHECK(fopen_r("/final","a",&final)==&final);
    CHECK(!setvbuf(&final,NULL,_IOFBF,32) && !fputs("exit",&final));
    puts("caller storage OK");
    return 0;
}
'''


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    apps = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN', LIB+'LIBC.A')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or p in apps}
    (work / 'probe.c').write_text(SOURCE)
    manifest.update({'/P.C': work / 'probe.c', '/FOLDER/KEEP': work / 'probe.c',
                     '/CRT.O': files[LIB+'CRT0.O']})
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)
        for n, flags in enumerate(('/p.c', '-nostdlib /crt.o -DARCHIVE /p.c -lc'), 1):
            run(f'tcc -Werror {flags} -o /p.bin')
            line('TCC: /p.bin')
            line('[Program exited] Status 0')
            ui.key('esc')
            run('term --exec /p.bin')
            line('caller storage OK')
            line('[Program exited] Status 0')
            ui.key('esc')
            read = ktcc['Fat32'](disk.read_bytes(), long_names=True).read
            assert read('/FIRST') == b'A\0BC'
            assert read('/SECOND') == b'second'
            assert read('/FAILED') == b'clean'
            assert read('/FINAL') == b'exit' * n
            assert read('/FOLDER/KEEP') == SOURCE.encode()
            print('PASS', flags, 'fopen_r, fclose_r, EISDIR, reopen, flush errors and exit')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-file-storage.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
