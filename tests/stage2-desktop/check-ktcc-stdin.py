#!/usr/bin/env python3
"""Exercise source input on descriptor zero in native KTCC and embedded libtcc."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']
RUN = b'''#include <stdio.h>
#include <string.h>
#include "answer.h"
int main(int n,char **v) {
    return n==4 && !strcmp(v[0],"-") && !strcmp(v[1],"@literal") &&
        !strcmp(v[2],"two words") && !strcmp(v[3],"-o") && getchar()=='Z' ? ANSWER : 2;
}
'''
EMBED = b'''#include <stdio.h>
#include <libtcc.h>
int main(void) {
    for(int i=0;i<2;i++) {
        if(i && !freopen("/more.c","r",stdin)) return 3;
        TCCState *s=tcc_new();
        if(!s || tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
           tcc_add_file(s,"-",TCC_FILETYPE_C)) return 4;
        char *argv[]={"unit",0};
        if(tcc_run(s,1,argv)!=41+i) return 5;
        tcc_delete(s);
    }
    return 42;
}
'''


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    archive = SDK+'LIB/LIBTCC.A'
    extra = {archive: files[archive]}
    for name, data in [('answer.h', b'#define ANSWER 42\n'), ('embed.c', EMBED),
                       ('more.c', b'int main(void){return 42;}'),
                       ('call.c', b'extern int reply(void);int main(void){return reply();}'),
                       ('options', b'-run\n-\n@literal\ntwo words\n-o\n')]:
        path = work/name
        path.write_bytes(data)
        extra['/'+name] = path
    source = b'#include "answer.h"\nint reply(void){return ANSWER;}\n'
    jobs = [
        ('-E -P -DANSWER=42 -', b'ANSWER\n\x04', 0, b'42'),
        ('-E -P -o /out.i -', b'#define LIMIT 1123\nLIMIT\n\x04', 0, b''),
        ('-c -MD -MF /part.d -o /part.o -', source+b'\x04', 0, b''),
        ('-o /check.bin /call.c /part.o', b'', 0, b''),
        ('!/check.bin', b'', 42, b''),
        ('-run - @literal "two words" -o', b'/*'+b'a'*24579+b'*/\n'+RUN+b'\x04Z', 42, b''),
        ('@/options', RUN+b'\x04Z', 42, b''),
        ('-x assembler -c -o /reply.o -', b'.text\n.globl reply\nreply:\nmov $42,%eax\nret\n\x04', 0, b''),
        ('/reply.o -run /call.c', b'', 42, b''),
        ('-c -', source+b'\x04', 0, b'a.out'),
        ('-c -o /part.o -', b'#error bad input\n\x04', 1, b'<stdin>'),
        ('/part.o -run /call.c', b'', 42, b''),
        ('- -', b'', 1, b'standard input specified twice'),
        ('-o /embed.bin /embed.c -ltcc', b'', 0, b''),
        ('!/embed.bin', b'int main(void){return 41;}\x04', 42, b''),
    ]
    results = suite['run_batch'](work, bin_dir, extra, [j[0] for j in jobs], memory=256,
                                 stdin=[j[1] for j in jobs])
    for (cmd, _, expected, marker), (status, out) in zip(jobs, results, strict=True):
        assert status == expected and marker in out, (cmd, status, out[:300])
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert read('/out.i').strip() == b'1123'
    assert read('/part.o') == read('/a.out') and read('/part.o').startswith(b'\x7fELF\x02')
    deps = read('/part.d')
    assert b'answer.h' in deps and b'-' not in deps, deps
    print('PASS native stdin preprocessing, C, assembly, dependencies, default output and rollback')
    print('PASS -run argv, @list, 24 KiB comment, typed-ahead byte and redirected libtcc stdin')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-stdin.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
