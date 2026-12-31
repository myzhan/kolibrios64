#!/usr/bin/env python3
"""Use original i386 export metadata to link a native 64-bit KTCC client."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
assemble = runpy.run_path(str(HERE/'check-objcopy-sound.py'))['assemble']
SDK = suite['SDK']
COFF = SDK+'COFF/'
CONV = '/KOLIBRIOS/DEVELOP/UTILS/OBJCONV'
CLINK = '/SYS/DEVELOP/CLINK'
OBJ2DEF = '/SYS/DEVELOP/OBJ2DEF'
# Metadata for an old i386 module. The positive addends are important:
# upstream obj2def treats an inline zero as the end of the list.
NAMES = """format MS COFF
section '.text' code readable executable
public _entry
_entry:
    nop
    mov eax,[esp+4]
    ret
section '.rdata' data readable
public _names
_names db 0,'wide_add',0
"""
TABLE = """format MS COFF
extrn _names
extrn _entry
section '.data' data readable writeable
public _EXPORTS
_EXPORTS:
    dd _names+1, _entry+1
    dd 0,0
"""


def check(work, bin_dir):
    files = fixture_manifest(suite['builder'],suite['ROOT']/'user/desktop-manifest.json')
    extra = {k:v for k,v in files.items() if k in (CONV,CLINK,OBJ2DEF,'/LIB/UNICODE.K64')
             or k.startswith((COFF, SDK+'CLINK/', SDK+'OBJ2DEF/'))}
    for name, source in [('names.obj',NAMES),('table32.obj',TABLE)]:
        assemble(work,name,source)
        extra['/'+name] = work/name
    # Using a bare file name in obj2def writes LIBRARY wide.obj. The KTCC
    # loader maps this to /LIB/WIDE.K64. Only the 64-bit code runs.
    client = COFF+'CLIENT.C'
    cases = [
        '-Werror '+SDK+'CLINK/MAIN.C -o /link32',
        '-Werror '+SDK+'OBJ2DEF/MAIN.C -o /def32',
        '!/link32 /names.obj /table32.obj -o /wide.obj',
        '!/def32 wide.obj',
        '-Werror -c '+COFF+'WIDE.C -o /impl.o',
        '-Werror -c '+COFF+'TABLE.C -o /exports.o',
        '!'+CONV+' -fcoff64 /impl.o /impl.obj',
        '!'+CONV+' -fcoff64 /exports.o /exports.obj',
        '!'+CLINK+' --no-undefined /impl.obj /exports.obj -o /joined.obj',
        '!'+OBJ2DEF+' --library /lib/wide.k64 /joined.obj',
        '!'+CONV+' -felf64 /joined.obj /round.o',
        '-shared /round.o -o /lib/wide.k64',
        '-Werror '+client+' /wide.def -o /from32',
        '!/from32',
        '-Werror '+client+' /joined.def -o /from64',
        '!/from64',
        '-Werror '+client+' /round.o -o /static',
        '!/static',
    ]
    results = suite['run_batch'](work,bin_dir,extra,cases,memory=256)
    for cmd,(status,log) in zip(cases,results,strict=True):
        assert status==0,(cmd,status,log[:1024])
        if cmd in ('!/from32','!/from64','!/static'):
            assert b'wide_add returned 8589934599' in log,(cmd,log)
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True).read
    assert read('/wide.def').replace(b'\r\n',b'\n')==b'LIBRARY wide.obj\n\nEXPORTS\nwide_add\n'
    assert read('/joined.def')==b'LIBRARY /lib/wide.k64\n\nEXPORTS\nwide_add\n'
    for name, machine in [('wide',0x14c),('joined',0x8664)]:
        assert struct.unpack_from('<H',read('/'+name+'.obj'))[0]==machine
    assert read('/round.o').startswith(b'\x7fELF\x02\x01')
    assert read('/lib/wide.k64').startswith(b'K64LIB03')
    for path in ('/from32','/from64'):
        assert b'/lib/wide.k64\0' in read(path).lower()
    # Only the spelling of the import path differs. All generated code,
    # call stubs, import slots and the rest of the data must be identical.
    assert read('/from32').replace(b'/LIB/wide.K64\0',b'/lib/wide.k64\0')==read('/from64')
    assert b'/lib/wide.k64\0' not in read('/static').lower()
    print('PASS original Clink + Obj2Def i386 DEF, native AMD64 COFF and ELF64 round trip')
    print('PASS two native imports and direct static call returned 8589934599')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=suite['ROOT']/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-coff-api.') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
