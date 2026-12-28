#!/usr/bin/env python3
"""Exercise original KTCC -dM/-dD macro reports and -P1 line records."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']
HEADER = b'''#define ADD(a,b) ((a)+(b))
#define DISCARD 123
#undef DISCARD
#if 0
#define HIDDEN 0
#endif
int value(void){return ADD(NUM,2);}
'''
SOURCE = b'''#include "macros.h"
/* keep this */
int main(void){return value();}
'''
EMBED = br'''#include <stdio.h>
#include <libtcc.h>
int main(void) {
    TCCState *s=tcc_new();
    if(!s || tcc_set_options(s,"-dM -C -DNUM=40") ||
       tcc_set_output_type(s,TCC_OUTPUT_PREPROCESS) ||
       tcc_compile_string(s,"#define FIRST 1\n/* silent */\nint ignored;\n") ||
       tcc_add_file(s,"/macros.h",TCC_FILETYPE_C)) return 1;
    tcc_delete(s);
    puts("first done");
    s=tcc_new();
    if(!s || tcc_set_output_type(s,TCC_OUTPUT_PREPROCESS) ||
       tcc_set_options(s,"-P1 -dD") ||
       tcc_compile_string(s,"#define VALUE 77\nint result=VALUE;\n")) return 2;
    tcc_delete(s);
    puts("second done");
    s=tcc_new();
    if(!s || tcc_set_options(s,"-dD") ||
       tcc_set_output_type(s,TCC_OUTPUT_OBJ)>=0) return 3;
    tcc_delete(s);
    puts("caller stdout OK");
    return 0;
}
'''


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    archive = SDK+'LIB/LIBTCC.A'
    extra = {archive: files[archive]}
    long_def = b'LONG "' + b'z'*8301 + b'"'
    for name, data in [('main.c', SOURCE), ('macros.h', HEADER), ('embed.c', EMBED),
                       ('big.c', b'#define '+long_def+b'\n'),
                       ('broken.c', b'#define PASS 1\n#error stop here\n')]:
        path = work/name
        path.write_bytes(data)
        extra['/'+name] = path
    jobs = [
        ('-E -C -dM -DNUM=40 -DREMOVED -UREMOVED /main.c', 0),
        ('-E -dM -C -DNUM=40 -o /dump.txt /main.c', 0),
        ('-E -dM -dD -P1 -C -DNUM=40 -o /both.i /main.c', 0),
        ('-run /both.i', 42),
        ('-E -dD -P0 -DNUM=40 /main.c', 0),
        ('-E -dM -o /big.txt /big.c', 0),
        ('-E -dM -o /dump.txt /broken.c', 1),
        ('-E -dD -o /macros.h /main.c', 1),
        ('-dM /main.c', 1),
        ('-E -dX /main.c', 1),
        ('-E -P1 -dD -', 0),
        ('/embed.c -ltcc -o /embed.bin', 0),
        ('!/embed.bin', 0),
    ]
    commands = [j[0] for j in jobs]
    results = suite['run_batch'](work, bin_dir, extra, commands, memory=256,
                                 stdin=[b'#define PIPE 55\nPIPE\n\x04' if cmd.endswith(' -')
                                        else b'' for cmd in commands])
    for (cmd, expected), (status, data) in zip(jobs, results, strict=True):
        assert status == expected, (cmd, status, data[-500:])
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    macro = read('/dump.txt')
    assert macro.splitlines() == results[0][1].splitlines(), macro
    assert all(line.startswith((b'// #define ', b'// #undef ')) for line in macro.splitlines()), macro
    assert macro.count(b'// #define __STDC_HOSTED__ 0') == 1
    assert b'// #define __KOLIBRIOS64__ 1' in macro and b'// #define NUM 40' in macro
    assert b'REMOVED' not in macro and b'HIDDEN' not in macro
    assert macro.endswith(b'// #define ADD(a,b) ((a)+(b))\n// #define DISCARD 123\n// #undef DISCARD\n')
    both = read('/both.i')
    assert b'#line 1 "/main.c"' in both and b'#line 1 "/macros.h"' in both, both
    assert b'/* keep this */' in both and b'return ((40)+(2))' in both
    assert b'// #undef DISCARD' in both and b'#line' not in results[4][1]
    assert b'// #define '+long_def+b'\n' in read('/big.txt')
    assert read('/macros.h') == HEADER and b'stop here' in results[6][1]
    assert b'require -E' in results[8][1] and b'unsupported option' in results[9][1]
    assert b'// #define PIPE 55' in results[10][1] and results[10][1].strip().endswith(b'55')
    embedded = results[-1][1]
    first, second = embedded.split(b'first done')
    assert first.count(b'// #define NUM 40') == 1 and b'// #define FIRST 1' in first
    assert b'// #undef DISCARD' in first and b'ignored' not in first and b'silent' not in first
    assert b'#line 1 "<string>"' in second and b'int result=77;' in second
    assert b'second done' in second and b'caller stdout OK' in second
    print('PASS KTCC macro reports, 8301-byte string, #line round trip, stdin and rollback')
    print('PASS libtcc file and string input, initial definitions once per context and caller stdout')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-defines.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
