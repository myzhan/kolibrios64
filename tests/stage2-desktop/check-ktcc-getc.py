#!/usr/bin/env python3
"""Exercise both KTCC stdio calling forms and the original directory sample."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE / 'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']

PROBE = r'''
#include <stdio.h>
static int (*read_char)(FILE *) = getc;
static int (*write_char)(int,FILE *) = putc;
static unsigned calls;
static FILE *once(FILE *f) { ++calls; return f; }
int main(void) {
    int i='A';
    if (putc(i++)!='A' || i!='B') return 1;
    if (putc(getc())!='B' || getc( /* stdin */ )!='C') return 2;
    if (putc('D',once(stdout))!='D' || calls!=1) return 3;
    FILE *f=fopen("/data","w+b");
    if (!f) return 4;
    if (putc(i++,once(f))!='B' || i!='C' || calls!=2) return 5;
    if ((putc)(0,f)!=0 || write_char(255,f)!=255) return 6;
    rewind(f);
    if (getc(once(f))!='B' || calls!=3 || read_char(f)!=0) return 7;
    if ((getc)(f)!=255 || getc(f)!=EOF || !feof(f) || fclose(f)) return 8;
#undef getc
#undef putc
    if (putc(getc(stdin),stdout)!='E') return 9;
    return 0;
}
'''


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT / 'user/desktop-manifest.json')
    probe = work / 'probe.c'
    probe.write_text(PROBE)
    archive = SDK + 'LIB/LIBC.A'
    extra = {
        archive: files[archive], '/CRT.O': files[SDK + 'LIB/CRT0.O'],
        '/P.C': probe, '/SYS/DEVELOP/README': probe,
        '/D.C': files[SDK + 'DIR_EXAMPLE.C'],
        '/ORIG.C': suite['REFERENCE'] / 'libc.obj/samples/dir_example.c',
    }
    commands, inputs = [], []
    for flags in ('/p.c', '-std=c99 /p.c', '-nostdlib /crt.o /p.c -lc'):
        commands.extend((f'-Werror -o /p.bin {flags}', '!/p.bin'))
        inputs.extend((b'', b'BCE'))
    # The original sample declares its scratch string as char *[], which
    # triggers pointer diagnostics. Keep it intact and check the output.
    commands.extend(('-o /orig.bin /orig.c', '!/orig.bin', '-Werror -o /d.bin /d.c', '!/d.bin'))
    inputs.extend([b''] * 4)
    results = suite['run_batch'](work, bin_dir, extra, commands, stdin=inputs)
    for cmd, (status, out) in zip(commands, results, strict=True):
        assert status == 0, (cmd, status, out[:1000])
        if cmd == '!/p.bin':
            assert out == b'ABDE', out
    print('PASS KTCC default, C99 and libc.a getc/putc streams, side effects and pointers')
    for (status, out), message in zip(results[7::2], (b'Test folder created!', b'Error creating folder!'),
                                      strict=True):
        assert message in out and b'Current directory:' in out, out
        assert b'test  \x1b[32mfolder' in out.lower() and b'\x1b[0mFile' in out, out
        assert b'Move to the directory:' in out and b'/develop' in out.lower(), out
    print('PASS unmodified KTCC dir_example.c and installed sample list the new folder and change cwd')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-getc.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
