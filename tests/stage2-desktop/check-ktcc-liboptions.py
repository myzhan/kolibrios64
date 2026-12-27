#!/usr/bin/env python3
"""Compare command line and libtcc code, debug maps, dependencies and failure handling."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE=Path(__file__).resolve().parent
suite=runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT,SDK=suite['ROOT'],suite['SDK']
CUSTOM='''#include "local.h"
#include <system.h>
#if !defined(__STRICT_ANSI__) || !defined(__CHAR_UNSIGNED__) || !defined(__OPTIMIZE__)
#error missing compiler flags
#endif
extern char tag[];
int entrypoint(char *raw) {
    if ((unsigned long)tag!=0x10000002aUL || (char)-1!=255) return 2;
    return LIMIT+LOCAL+SYSTEM;
}
'''


def check(work,bin_dir):
    files=suite['fixture_manifest'](suite['builder'],ROOT/'user/desktop-manifest.json')
    sources={'/options.c':HERE/'ktcc-liboptions.c',SDK+'LIB/LIBTCC.A':files[SDK+'LIB/LIBTCC.A']}
    saved={'/old.o/keep':'object directory','/old.k64/keep':'module directory','/old.bin/keep':'binary directory',
           '/old.def':'previous definition','/old.dbg':'previous debug',
           '/old.d':'previous dependencies','/part.c':'int part(void){return 40;}\n'}
    fixtures={'/custom.c':CUSTOM,'/with spaces/local.h':'#define LOCAL 2\n',
              '/headers/system.h':'#define SYSTEM 1\n',**saved}
    for i,(name,text) in enumerate(fixtures.items()):
        src=work/f'input{i}'
        src.write_text(text)
        sources[name]=src
    args='-g -MD -I "/with spaces" -isystem /headers -DLIMIT=39 -std=c99 -Wall -Werror '+\
         '-funsigned-char -O2 -e entrypoint -Wl,--defsym,tag=0x10000002a -Wl,-Ttext=100402000'
    commands=['-Wl,--whole-archive -ltcc -run /options.c','!/custom.bin',
              args+' /custom.c -o /direct.bin','!/direct.bin']
    result=suite['run_batch'](work,bin_dir,sources,commands)
    assert result[0][0]==0 and result[0][1].strip()==b'libtcc options OK',result
    assert result[1]==result[3]==(42,b'') and result[2][0]==0,result
    disk=suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)
    for name,text in saved.items():
        assert disk.read(name)==text.encode(),name
    assert disk.read('/custom.bin')==disk.read('/direct.bin')
    debug=disk.read('/custom.dbg')
    assert b'0x0000000100402000 entrypoint' in debug and b'custom.c:8' in debug,debug
    assert debug==disk.read('/direct.dbg')
    rule=disk.read('/custom.mk')
    assert b'/with\\ spaces/local.h' in rule and b'/headers/system.h' in rule,rule
    assert rule.replace(b'/custom.bin:',b'/direct.bin:')==disk.read('/direct.d')
    assert b'.k64.line.part.c:1' in disk.read('/part.o')
    assert b'/part.c' in disk.read('/part.d')
    assert disk.read('/published.k64').startswith(b'K64LIB03')
    assert disk.read('/published.def')==b'LIBRARY /lib/published.k64\n\nEXPORTS\npart\n'
    assert b'/part.c' in disk.read('/published.d')
    print('PASS identical CLI and embedded images, source maps and dependency lists, both return 42')
    print('PASS deferred library selection, dialect and flag resets, soname, module exports')
    print('PASS 14 invalid combinations and rollback of debug, DEF and dependency files')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-liboptions.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
