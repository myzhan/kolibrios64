#!/usr/bin/env python3
"""Pass TinyCC interpreter option groups and resolve static archives after the script."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']
MAIN = br"""#!/usr/local/bin/tcc -run -I/inc -L/lib -lfoo
#include <string.h>
#include <value.h>
int answer(void);
int main(int n, char **v) {
    if (n!=4 || strcmp(v[0],"/main.c") || strcmp(v[1],"@missing") ||
        strcmp(v[2],"-run -o /unsafe") || *v[3] || v[n]) return 11;
    return answer() + OFFSET + EXTRA;
}
"""


def check(work, kernel):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {'/PROGRAMS/AR.BIN': files['/PROGRAMS/AR.BIN']}
    sources = {
        '/main.c': MAIN, '/value.c': b'int answer(void){return 40;}',
        '/inc/value.h': b'#define OFFSET 1\n', '/inc dir/value.h': b'#define OFFSET 2\n',
        suite['SDK']+'inc/value.h': b'#define OFFSET 1\n', '/lib/keep': b'ok', '/guard': b'untouched',
        '/list': b'-run -I"/inc dir" -D EXTRA=1 -L /lib -l foo\n/main.c\n@missing\n-run -o /unsafe\n',
        '/pref': b'-run\n-iwithprefix\ninc\n-D\nEXTRA=3\n-L/lib\n-lfoo\n/main.c\n@missing\n-run -o /unsafe\n',
    }
    for i, (name, data) in enumerate(sources.items()):
        path = work/f'input{i}'
        path.write_bytes(data)
        extra[name] = path
    tail = ' /main.c @missing "-run -o /unsafe" ""'
    jobs = [
        ('-c /value.c -o /value.o', 0),
        ('!/programs/ar.bin rcs /lib/libfoo.a /value.o', 0),
        ('"-run -I/inc -DEXTRA=1 -L/lib -lfoo"'+tail, 42),
        ('-run -I /inc -D EXTRA=1 -L /lib -l foo'+tail, 42),
        ('-run-I/inc -DEXTRA=1 -L/lib -lfoo'+tail, 42),
        ('@/list ""', 43),
        ('@/pref ""', 44),
        ('"-run -DNUM=99" -', 99),
        ('"-run -o /guard" /main.c', 1),
        ('"-run -L/lib -lmissing" /main.c', 1),
        ('"-run -run" /main.c', 1),
        ('"-run -D"', 1),
    ]
    commands = [cmd for cmd, _ in jobs]
    stdin = [b'int main(void){return NUM;}\x04' if cmd.endswith(' -') else b'' for cmd in commands]
    results = suite['run_batch'](work, kernel, extra, commands, stdin=stdin)
    for (cmd, expected), (status, out) in zip(jobs, results, strict=True):
        assert status == expected, (cmd, expected, status, out[:500])
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    assert fs.read('/guard') == b'untouched'
    assert not any(e.name.upper().endswith('.TMP') for e in fs.root())
    print('PASS grouped -run options, script archives, -iwithprefix, lists, stdin and literal argv')
    print('PASS invalid options, missing libraries, output protection and cleanup')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-rungroup.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
