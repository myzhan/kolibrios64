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
              '/headers/system.h':'#include "nested.h"\n',
              '/headers/nested.h':'#define SYSTEM 1\n',
              '/src/item.c':'#include <system.h>\n#include "local.h"\n#include "local.h"\n'
                            'int value(void){return SYSTEM+LOCAL;}\n',
              '/src/scan.c':'#include <system.h>\nnot valid C\n',
              '/src/missing.c':'#include "absent.h"\n',
              '/targets.rsp':'-MM\n-MT\n@literal\n-MQbuild $dir#1\n-MF/quoted.mk\n',
              **saved}
    for i,(name,text) in enumerate(fixtures.items()):
        src=work/f'input{i}'
        src.write_text(text)
        sources[name]=src
    args='-g -MD -I "/with spaces" -isystem /headers -DLIMIT=39 -std=c99 -Wall -Werror '+\
         '-funsigned-char -O2 -e entrypoint -Wl,--defsym,tag=0x10000002a -Wl,-Ttext=100402000'
    commands=['-Wl,--whole-archive -ltcc -run /options.c','!/custom.bin',
              args+' /custom.c -o /direct.bin','!/direct.bin']
    paths=' -I "/with spaces" -isystem /headers '
    scans=[
        ('-M -MP -MF /full.mk'+paths+'/src/item.c /src/scan.c',0),
        ('-MM -MP -o /short.mk'+paths+'/src/item.c /src/scan.c',0),
        ('-MM -MF -'+paths+'/src/item.c',0),
        ('-c -MMD -MP -MTraw -MQ "x $y#z" -MF/direct.mk'+paths+'/src/item.c -o /item.o',0),
        ('@/targets.rsp'+paths+'/src/item.c',0),
        ('-MM -MF /old.d'+paths+'/src/item.c /src/missing.c',1),
        ('-MM -MF /HEADERS/NESTED.H'+paths+'/src/item.c',1),
        ('-MMD -c -MF /HEADERS/SYSTEM.H'+paths+'/src/item.c -o /old.o',1),
        ('-MM /part.c -MT',1),
        ('-MQtarget /part.c',1),
    ]
    result=suite['run_batch'](work,bin_dir,sources,commands+[cmd for cmd,_ in scans])
    for (cmd,expected),(rc,log) in zip(scans,result[4:],strict=True):
        assert rc==expected,(cmd,rc,log[-512:])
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
    full=disk.read('/full.mk')
    short=disk.read('/short.mk')
    item=b'item.o: \\\n /src/item.c \\\n /with\\ spaces/local.h\n'
    phony=b'/with\\ spaces/local.h:\n'
    assert short==item+phony+b'scan.o: \\\n /src/scan.c\n',short
    assert result[6][1].replace(b'\r\n',b'\n')==item,result[6]
    assert full.count(b'/headers/nested.h:\n')==full.count(b'/headers/system.h:\n')==2,full
    assert full.count(phony)==1 and b'/src/item.c:' not in full,full
    expected=item.replace(b'item.o:',b'raw x\\ $$y\\#z:')+phony
    assert disk.read('/library.mk')==disk.read('/direct.mk')==expected,disk.read('/library.mk')
    assert disk.read('/quoted.mk').startswith(b'@literal build\\ $$dir\\#1:'),disk.read('/quoted.mk')
    assert disk.read('/library.o')==disk.read('/item.o')
    for path in ('/headers/system.h','/headers/nested.h'):
        assert disk.read(path)==fixtures[path].encode()
    assert not any(e.name.lower().endswith('.o') for e in disk.readdir('/src'))
    print('PASS Make targets, system-header filtering, dependency-only scans and late failures')
    print('PASS identical CLI and embedded images, source maps and dependency lists, both return 42')
    print('PASS deferred library selection, dialect and flag resets, soname, module exports')
    print('PASS 14 invalid combinations and rollback of debug, DEF and dependency files')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-liboptions.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
