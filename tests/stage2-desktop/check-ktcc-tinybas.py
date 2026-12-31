#!/usr/bin/env python3
"""Bootstrap the twelve original Tiny BASIC 1.0.4 units with native KTCC."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']
PROJECT = '/KOLIBRIOS/DEVELOP/TINYBASIC/'
BUILD = '@'+PROJECT.lower()+'build.txt'
# The original -Oexe launches KTCC through _ksys_exec. The launcher returns
# before the compiler finishes, so wait for the atomic output publication.
WAIT = b'''
#include <stdio.h>
#include <string.h>
#include <sys/ksys.h>
int main(void) {
    for (int i=0; i<1500; i++) {
        FILE *f = fopen("/native","rb");
        if (f) {
            char magic[8];
            int ok = fread(magic,1,8,f)==8 && !memcmp(magic,"K64APP01",8);
            fclose(f);
            return ok ? 0 : 1;
        }
        _ksys_delay(2);
    }
    return 2;
}
'''
BSS = b'''
#include <stdio.h>
static volatile unsigned char bytes[3*1024*1024];
int main(void) {
    for (unsigned i=0; i<sizeof bytes; i+=4096) {
        if (bytes[i]) return 1;
        bytes[i]=(unsigned char)(i/4096+1);
    }
    if (bytes[0]!=1 || bytes[4096]!=2 || bytes[sizeof bytes-1]!=0) return 2;
    puts("zero pages OK");
    return 0;
}
'''
SAMPLE = b'''10 LET A=6
20 GOSUB 100
30 PRINT "PRODUCT ",A
40 END
100 LET A=A*7
110 RETURN
'''


def check(work, bin_dir):
    files = {k.upper(): v for k, v in suite['fixture_manifest'](
        suite['builder'], ROOT/'user/desktop-manifest.json').items()}
    extra = {k:v for k,v in files.items() if k.startswith((PROJECT+'SRC/', PROJECT+'INC/'))}
    assert len(extra)==23
    for path in (PROJECT+'BUILD.TXT', suite['SDK']+'TCC', '/PROGRAMS/TERM.BIN'):
        extra[path] = files[path]
    for name, data in [('input.bas',b'10 INPUT A\n20 PRINT "ENTERED ",A\n30 END\n'),
                       ('native.bas',SAMPLE), ('sample.bas',SAMPLE), ('bad.bas',b'10 UNKNOWN\n'),
                       ('wait.c',WAIT), ('bss.c',BSS)]:
        path = work/name
        path.write_bytes(data)
        extra['/'+name.upper()] = path
    cases = [
        (BUILD+' -o /tb.bin', 0, b'TCC: /tb.bin'),
        ('!/tb.bin', 0, b'Usage: tinybas'),
        ('!/tb.bin /sample.bas', 0, b'PRODUCT 42'),
        ('!/tb.bin /input.bas', 0, b'ENTERED 123'),
        ('!/tb.bin /bad.bas', 2, b'Parse error: Unrecognised command'),
        ('!/tb.bin -Olst /sample.bas', 0, b''),
        ('!/tb.bin -Oc /sample.bas', 0, b''),
        ('-Werror /sample.bas.c -o /compiled', 0, b'TCC: /compiled'),
        ('!/compiled', 0, b'PRODUCT 42'),
        ('/bss.c -o /regular', 0, b'TCC: /regular'),
        ('-nobss /bss.c -o /compact', 0, b'TCC: /compact'),
        ('!/compact', 0, b'zero pages OK'),
        ('-nobss-extra /bss.c -o /compact', 1, b'unsupported option'),
        ('/wait.c -o /wait', 0, b'TCC: /wait'),
        ('!/tb.bin -Oexe /native.bas', 0, b''),
        ('!/wait', 0, b''),
        ('!/native', 0, b'PRODUCT 42'),
    ]
    commands = [c[0] for c in cases]
    stdin = [b'123\n' if '/input.bas' in cmd else b'' for cmd in commands]
    results = suite['run_batch'](work, bin_dir, extra, commands, stdin=stdin, memory=256)
    for (cmd, code, needle), (status, log) in zip(cases, results, strict=True):
        if status!=code or needle not in log:
            raise AssertionError((cmd, code, needle, status, log[:2048]))
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)
    assert fs.read('/TB.BIN').startswith(b'K64APP01')
    listing = fs.read('/SAMPLE.BAS.LST')
    assert b'GOSUB 100' in listing and b'PRODUCT' in listing, listing
    source = fs.read('/SAMPLE.BAS.C')
    assert b'bas_exec(100)' in source and source==fs.read('/NATIVE.BAS.C'), source
    assert fs.read('/NATIVE')==fs.read('/COMPILED')
    assert len(fs.read('/COMPACT'))<512*1024 and fs.read('/COMPACT')==fs.read('/REGULAR')
    print('PASS original Tiny BASIC 1.0.4 project, input, diagnostics, listing, C and executable output')
    print('PASS direct and -Oexe builds match, -nobss leaves 3 MiB of zeroed pages out of the file')


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-tinybas.') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
