#!/usr/bin/env python3
"""Check the three KTCC frontend stacks and the separate Pascal bootstrap paths."""
from argparse import ArgumentParser
from pathlib import Path
import runpy
import struct
import tempfile

HERE=Path(__file__).resolve().parent
suite=runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
boot=runpy.run_path(str(HERE/'check-ktcc-bootstrap.py'))
ROOT=suite['ROOT']


def check(work,bin_dir):
    files=suite['fixture_manifest'](suite['builder'],ROOT/'user/desktop-manifest.json')
    extra={}
    for name in ('TCC','XDPKC','CMM'):
        path='/PROGRAMS/'+name+'.BIN'
        image=(ROOT/files[path]).read_bytes()
        assert struct.unpack_from('<8sI4xQ12xI',image)==(b'K64APP01',40,9,16<<20),name
        extra[path]=files[path]
    # XDPK now names the Pascal-built driver. It uses a Pascal startup
    # template, with compiler metadata where KTCC puts its stack size.
    native='/KOLIBRIOS/DEVELOP/XDPASCAL/NATIVE/'
    driver='/PROGRAMS/XDPK.BIN'
    assert files[driver]==files[native+'X64.KEX'] and files[driver]!=files['/PROGRAMS/XDPKC.BIN']
    extra[driver]=files[driver]
    for unit in ('SYSTEM.PAS','SYSUTILS.PAS','STARTUP.BIN'):
        path=native+'UNITS/'+unit
        extra[path]=files[path]
    extra['/hello.pas']=files[boot['PASCAL']]
    extra['/encode.c']=files[boot['CMM']+'ENCODE.C']
    extra['/base64.h']=files[boot['CMM']+'BASE64.H']
    # Each nesting level enters the expression parser again, with only one
    # value ever live. The malformed variant also exercises unwinding.
    depth=2048
    for name,missing in (('deep',0),('bad',1)):
        src=work/(name+'.c')
        src.write_text('int main(void){return '+'('*depth+'42'+')'*(depth-missing)+';}\n')
        extra['/'+src.name]=src
    cases=[('/deep.c -o /deep.bin',0,b''),('!/deep.bin',42,b''),
           ('/bad.c -o /deep.bin',1,b'error:'),('!/deep.bin',42,b''),
           ('!/programs/xdpkc.bin /hello.pas -o /seed.bin',0,b'XDPK:'),
           ('!/seed.bin',0,b'Hello, World!'),
           ('!/programs/xdpk.bin /hello.pas -o /pas.bin',0,b'XD Pascal x86-64'),
           ('!/pas.bin',0,b'Hello, World!'),
           ('!/programs/cmm.bin -o /enc.bin /encode.c',0,b'C--:'),
           ('!/enc.bin',0,b'S2V2aW4gdmFuIFpvbm5ldmVsZA==')]
    results=suite['run_batch'](work,bin_dir,extra,[x[0] for x in cases])
    for (cmd,expected,msg),(rc,out) in zip(cases,results,strict=True):
        assert rc==expected and msg in out,(cmd,expected,rc,out[:300],results)
    print('PASS demand-paged compiler stacks, 2048 nested expressions, rollback, XDPKC, self-hosted XDPK and C--')


if __name__=='__main__':
    parser=ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-tools.',dir='/tmp') as tmp:
        check(Path(tmp),parser.parse_args().bin_dir.resolve())
