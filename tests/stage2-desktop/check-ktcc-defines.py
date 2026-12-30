#!/usr/bin/env python3
"""Exercise KTCC macro reports, -P1 line records and application/CRT isolation."""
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
OPTIONS = '-Werror -DK64_ERRNO_H -Dcallback=9 -Dstatus=7'
DEFINES = OPTIONS+' -DSHARED=40 -DADD2(x)=((x)+2) -U__TINYC__'
# SHARED is a private stdio flag. K64_ERRNO_H guards optional library
# declarations, callback appears in constructor startup and status in -run.
APP = br'''
#if defined(__TINYC__) || SHARED!=40 || callback!=9 || status!=7 || !defined(K64_ERRNO_H)
#error options lost before compiling the application
#endif
char *strerror(int);
static int initialized;
static void __attribute__((constructor)) init(void){initialized=SHARED;}
int main(void){return *strerror(0)=='N' ? ADD2(initialized) : 1;}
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
    s=tcc_new();
    if(!s || tcc_set_options(s,"''' + OPTIONS.encode() + br'''") ||
       tcc_set_output_type(s,TCC_OUTPUT_EXE)) return 4;
    tcc_define_symbol(s,"SHARED","40");
    tcc_define_symbol(s,"ADD2(x)","((x)+2)");
    tcc_undefine_symbol(s,"__TINYC__");
    if(tcc_add_file(s,"/app.c",TCC_FILETYPE_C) ||
       tcc_output_file(s,"/api.bin")) return 5;
    tcc_delete(s);
    puts("caller stdout OK");
    return 0;
}
'''


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    archive = SDK+'LIB/LIBTCC.A'
    extra = {p: f for p, f in files.items()
             if p in (archive, SDK+'BOOT.TXT') or p.startswith(SDK+'SOURCE')}
    long_def = b'LONG "' + b'z'*8301 + b'"'
    for name, data in [('main.c', SOURCE), ('macros.h', HEADER), ('embed.c', EMBED), ('app.c', APP),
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
        (DEFINES+' /app.c -o /direct.bin', 0),
        ('!/direct.bin', 42),
        (DEFINES+' -run /app.c', 42),
        ('@'+SDK+'BOOT.TXT -o /self.bin', 0),
        ('!/self.bin '+DEFINES+' -run /app.c', 42),
        ('/embed.c -ltcc -o /embed.bin', 0),
        ('!/embed.bin', 0),
        ('!/api.bin', 42),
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
    assert read('/direct.bin') == read('/api.bin')
    embedded = results[-2][1]
    first, second = embedded.split(b'first done')
    assert first.count(b'// #define NUM 40') == 1 and b'// #define FIRST 1' in first
    assert b'// #undef DISCARD' in first and b'ignored' not in first and b'silent' not in first
    assert b'#line 1 "<string>"' in second and b'int result=77;' in second
    assert b'second done' in second and b'caller stdout OK' in second
    print('PASS KTCC macro reports, 8301-byte string, #line round trip, stdin and rollback')
    print('PASS libtcc file and string input, initial definitions once per context and caller stdout')
    print('PASS CLI, -run, self-host and libtcc macro isolation for startup and optional libc units')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-defines.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
