#!/usr/bin/env python3
"""Build the original libtcc example and exercise native memory relocation."""
import argparse
from pathlib import Path
import re
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']
SDK = suite['SDK']


def check(work,bin_dir):
    files = fixture_manifest(suite['builder'], ROOT/'user/desktop-manifest.json')
    part = work/'part.c'
    part.write_text('int part(void) {return 40;}\n')
    data = work/'blob.dat'
    data.write_bytes(b'head\x00\xff\n\x80tail')
    asm = work/'asset.s'
    asm.write_text('.data\n.globl asset\nasset:\n.incbin "blob.dat",4,4\n')
    example = files[SDK+'LIBTCC_TEST.C']
    assert Path(example).read_bytes()==(suite['UPSTREAM']/'libtcc_test.c').read_bytes()
    abi = suite['UPSTREAM']/'abitest.c'
    sources = {'/outputs.c': HERE/'ktcc-outputs.c', '/libtest.c': example, '/abi.c': abi,
               '/client.c': HERE/'ktcc-embed.c', '/part.c': part,
               '/assets/blob.dat': data, '/asset.s': asm,
               SDK+'LIB/LIBTCC.A': files[SDK+'LIB/LIBTCC.A']}
    for path,macro in (('/local/input.h','LOCAL 3'),('/headers/system.h','SYSTEM 2')):
        fixture=work/Path(path).name
        fixture.write_text('#define '+macro+'\n')
        sources[path]=fixture
    sources.update((p,f) for p,f in files.items() if p.upper().startswith(SDK+'SOURCE'))
    commands = ['-Wl,--whole-archive -ltcc -run '+name for name in ('libtest.c','client.c','abi.c')]
    commands.extend(['-c '+SDK+'SOURCE/EMBED.C -o embed.o','embed.o -run libtest.c'])
    commands.extend(['libtest.c -ltcc -o /example.bin','!/example.bin'])
    commands.extend(['-Wl,--whole-archive -ltcc -run outputs.c','!/made.bin','!/raw.bin'])
    results = suite['run_batch'](work,bin_dir,sources,commands)
    results = [(status, data.replace(b'\r\n',b'\n')) for status,data in results]
    assert results[:2] == [(0, b'Hello World!\nfib(32) = 2178309\nadd(32, 64) = 96\n'),
                       (0, b'embedded KTCC OK\n')], results
    names = re.findall(rb'^  RUN_TEST\((\w+)\);',abi.read_bytes(),re.M)
    # The original source redefines EXIT_FAILURE as -1 after stdlib.h.
    warning = b'abi.c:9: warning: EXIT_FAILURE redefined\n'
    expected = b''.join(n+b'... \nsuccess\n' for n in names)
    assert len(names)==19 and results[2]==(0,warning+expected), results[2]
    assert results[3][0]==0 and b'embed.o' in results[3][1],results[3]
    assert results[4]==results[0],results[4]
    assert results[5][0]==0 and b'/example.bin' in results[5][1],results[5]
    assert results[6]==results[0],results[6]
    assert results[7]==(0,b'\nint count = 42;\n\nint part(void) {return 40;}\noutput modes OK\n'),results[7]
    assert results[8:]==[(37,b'answer=42\n'),(91,b'')],results[8:]
    disk=suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)
    assert disk.read('/PART.C')==part.read_bytes()
    assert disk.read('/ASSETS/BLOB.DAT')==data.read_bytes()
    assert not any(e.name.upper()=='SECOND.BIN' for e in disk.readdir('/'))
    print('PASS 19 libtcc entry points including DLL output and selective / whole archive linking')
    print('PASS executable, freestanding startup, failure protection, preprocessing and external data')
    print('PASS 19 upstream ABI cases and guest rebuild of embedded compiler')
    print('PASS libtcc example, callbacks, state reuse, diagnostics, object I/O and tcc_run')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-libtcc.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
