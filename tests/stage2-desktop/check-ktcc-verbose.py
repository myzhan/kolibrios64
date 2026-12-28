#!/usr/bin/env python3
"""Check TinyCC include and native linker diagnostics at each verbosity level."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']

EMBED = br'''#include <libtcc.h>
int main(void){
    TCCState *s=tcc_new();
    if(!s || tcc_set_options(s,"-v -vv -I/miss -I/inc -L/miss -L/lib -lvalue") ||
       tcc_set_output_type(s,TCC_OUTPUT_EXE) ||
       tcc_add_file(s,"/main.c",TCC_FILETYPE_C) || tcc_output_file(s,"/app.bin")) return 1;
    tcc_delete(s);
    return 0;
}
'''


def check(work, kernel):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {p: files[p] for p in ('/PROGRAMS/AR.BIN', SDK+'LIB/LIBTCC.A')}
    sources = {
        '/main.c': b'#include <first.h>\nint value(void); int main(void){return value()+N;}\n',
        '/inc/first.h': b'#include <next.h>\n', '/inc/next.h': b'#define N 2\n',
        '/value.c': b'int value(void){return 40;}\n', '/lib/keep': b'keep',
        '/lib/trace.def': b'LIBRARY sample.k64\nEXPORTS\n  entry\n',
        '/embed.c': EMBED, '/guard': b'untouched',
    }
    for i, (path, data) in enumerate(sources.items()):
        source = work/f'input{i}'
        source.write_bytes(data)
        extra[path] = source
    link = ' -I/miss -I/inc -L/miss -L/lib -run -lvalue /main.c'
    jobs = [
        ('-c /value.c', 0),
        ('!/programs/ar.bin rcs /lib/libvalue.a /value.o', 0),
        ('-v'+link, 42),
        ('-vv'+link, 42),
        ('-vvv'+link, 42),
        ('-v -v -v'+link, 42),
        ('-vvv -L/lib -ltrace -I/inc -run -lvalue /main.c', 42),
        ('-vvv -L/lib -lunknown /value.o -o /guard', 1),
        ('-vvv /missing.o -o /guard', 1),
        ('-vvv -I/miss -I/inc -E -P /main.c -o /main.i', 0),
        ('-vbad /value.c -o /guard', 1),
        ('-vv', 0),
        ('-vvv', 0),
        ('/embed.c -ltcc -o /embed.bin', 0),
        ('!/embed.bin', 0),
        ('!/app.bin', 42),
    ]
    results = suite['run_batch'](work, kernel, extra, [cmd for cmd, _ in jobs], memory=256)
    for (cmd, status), (actual, data) in zip(jobs, results, strict=True):
        assert status == actual, (cmd, actual, data[-500:])

    def log(index):
        return results[index][1].replace(b'\r', b'').splitlines()

    assert b'-> /main.c' in log(2) and not any(b'.h' in s for s in log(2)), log(2)
    assert not any(s.startswith(b'nf ') for s in log(3)), log(3)
    for i in (3, 4, 5, 14):
        lines = log(i)
        for name in (b'/main.c', b'/inc/first.h', b'/inc/next.h', b'/lib/libvalue.a'):
            assert [s[3:].strip() for s in lines if s.startswith(b'-> ')].count(name) == 1, lines
        if i != 3:
            for name in (b'/miss/first.h', b'/miss/next.h', b'/miss/libvalue.a'):
                assert any(s.startswith(b'nf ') and s.endswith(name) for s in lines), lines
    assert log(4) == log(5)
    assert b'nf /lib/libtrace.a' in log(6) and log(6).count(b'-> /lib/trace.def') == 1, log(6)
    assert b'nf /lib/libunknown.so' in log(7) and b'nf /missing.o' in log(8)
    assert b'-> /main.c' in log(9) and b'unsupported option' in results[10][1]
    assert b'install:' in results[11][1] and b'install:' not in results[12][1]
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert read('/guard') == b'untouched'
    preprocessed = read('/main.i')
    assert b'value()+2' in preprocessed and b'-> ' not in preprocessed and b'nf ' not in preprocessed
    print('PASS KTCC and libtcc trace nested includes, library lookup, objects and definitions')
    print('PASS independent verbosity levels, output protection and clean preprocessed file')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-verbose.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
