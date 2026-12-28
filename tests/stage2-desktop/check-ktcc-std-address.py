#!/usr/bin/env python3
"""Link static FILE pointers from C with an object using the old pointer ABI."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']
SDK = suite['SDK']

# Deliberately compile this unit without the new declarations. These are
# the symbols referenced by objects built against earlier K64 SDKs.
OLD = r'''
typedef struct K64File FILE;
extern FILE *stdin, *stdout, *stderr;
FILE *old_stream(int n) { return n == 0 ? stdin : n == 1 ? stdout : stderr; }
'''
CLIENT = r'''
#include <stdio.h>
#include <stdint.h>
#include <string.h>
FILE *old_stream(int);
FILE *out = stdout;
static FILE *const streams[] = {stdin, stdout, stderr};
static struct { int fd; FILE *f; } result = {2, stderr};
static char buf[64];
#define CHECK(e) do { if (!(e)) return __LINE__; } while (0)
int main(void) {
    CHECK(out == stdout && result.f == stderr);
    for (int i=0; i<3; ++i) {
        CHECK((uintptr_t)streams[i] > UINT32_MAX);
        CHECK(streams[i] == old_stream(i));
        CHECK(streams[i] == fdopen(i, i ? "w" : "r"));
        CHECK(streams[i] != streams[(i+1)%3]);
    }
    CHECK(freopen("/input","r",stdin) == streams[0]);
    CHECK(freopen("/output","w",out) == streams[1]);
    CHECK(freopen("/err","w",result.f) == streams[2]);
    CHECK(!setvbuf(old_stream(1),buf,_IOFBF,sizeof(buf)));
    CHECK(fgetc(old_stream(0)) == 'k' && getchar() == '6' && fgetc(stdin) == '4');
    CHECK(fgetc(stdin) == EOF && feof(streams[0]));
    CHECK(fprintf(old_stream(1),"old ") == 4 && printf("new") == 3);
    CHECK(fprintf(old_stream(2),"fd=%d",result.fd) == 4);
    CHECK(freopen("/again","w",stdout) == out);
    CHECK(old_stream(1) == out && fprintf(out, "again") == 5);
    return 0;
}
'''


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {SDK+'LIB/LIBC.A': files[SDK+'LIB/LIBC.A'], '/CRT.O': files[SDK+'LIB/CRT0.O']}
    for name, text in [('OLD.C', OLD), ('NEW.C', CLIENT), ('INPUT', 'k64')]:
        path = work/name
        path.write_text(text)
        extra['/'+name] = path
    commands = ['-Werror -c /old.c -o /old.o', '-Werror -c /new.c -o /new.o',
                '/new.o /old.o -o /embed.bin', '!/embed.bin',
                '-nostdlib /crt.o /new.o /old.o -lc -o /archive.bin', '!/archive.bin']
    results = suite['run_batch'](work, bin_dir, extra, commands)
    for cmd, (status, output) in zip(commands, results, strict=True):
        assert status == 0, (cmd, status, output)
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes())
    for name, data in [('INPUT',b'k64'), ('OUTPUT',b'old new'), ('ERR',b'fd=2'), ('AGAIN',b'again')]:
        assert fs.read('/'+name) == data, name
    print('PASS static FILE addresses above 4 GiB, pointer ABI, redirection and both runtime links')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-stdio.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
