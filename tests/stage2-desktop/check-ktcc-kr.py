#!/usr/bin/env python3
"""Verify K&R forward calls, pointer-width implicit returns and the default dialect."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']


def check(work, bin_dir):
    files = {}
    for name, code in {
        'forward.c': '''
int main(void) { return add(20,22) + bias(0); }
add(a,b) int a,b; { return a+b; }
bias(a) int a; { return a; }
''',
        'width.c': '''
static int x;
int typed(void) { return 1; }
int main(void) {
    if (sizeof(typed()) != 4 || sizeof(int) != 4) return 10;
    if (sizeof(word()) != WIDTH || sizeof(value) != WIDTH) return 11;
    if (WIDTH == 8 && (word() != 0x123456789L ||
        pointer() != (long)&x || outside() != 0x10000002aL)) return 12;
    return 42;
}
word() { return 0x123456789L; }
pointer() { return (long)&x; }
''',
        'ext.c': 'outside() { return 0x10000002aL; }',
        'dup.c': 'a(){return b();} b(){return 2;} b(){return 3;}',
        'wrong.c': 'a(){return b();} double b(){return 3.0;}',
    }.items():
        f = work/name
        if name == 'width.c':
            code = 'value;\n'+code
        f.write_text(code)
        files['/'+name] = f

    cases = [
        ('-w -run /forward.c', 42, b''),
        ('-Werror -c /forward.c', 1, b'implicit declaration'),
        ('-w -c /dup.c', 1, b'redefinition'),
        ('-w -fimplicit-long -c /wrong.c', 1, b'incompatible types'),
    ]
    for options, width in (('',4), ('-fimplicit-long',8), ('-fimplicit-long -fno-implicit-long',4)):
        cases.append((f'-w {options} -DWIDTH={width} /width.c /ext.c -o /t.bin', 0, b''))
        cases.append(('!/t.bin', 42, b''))
    results = suite['run_batch'](work, bin_dir, files, [cmd for cmd,_,_ in cases], memory=256)
    for (cmd, expected, marker), (code, log) in zip(cases, results):
        assert code == expected and marker in log, (cmd, code, log[-480:])
    print('PASS K&R forward definitions, diagnostics and separate 32/64-bit implicit returns')


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-kr.') as tmp:
        check(Path(tmp), p.parse_args().bin_dir.resolve())
