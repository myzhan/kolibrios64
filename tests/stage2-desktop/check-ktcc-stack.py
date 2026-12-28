#!/usr/bin/env python3
"""Verify KTCC and libtcc main stack reservations in a running 64-bit guest."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

HERE=Path(__file__).resolve().parent
suite=runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT,SDK=suite['ROOT'],suite['SDK']
CLIENT=r'''
#include <libtcc.h>
int main(void) {
    TCCState *s=tcc_new();
    if(!s || tcc_set_options(s,"-stack=33554432") ||
       tcc_set_output_type(s,TCC_OUTPUT_EXE) || tcc_add_file(s,"/stack.c",0) ||
       tcc_output_file(s,"/embed.bin")) return 1;
    tcc_delete(s);
    s=tcc_new();
    if(!s || tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
       !tcc_set_options(s,"-stack=32768")) return 2;
    tcc_delete(s);
    return 0;
}
'''


def check(work,bin_dir):
    paths=suite['fixture_manifest'](suite['builder'],ROOT/'user/desktop-manifest.json')
    extra={p:paths[p] for p in ('/LIB/UNICODE.K64',SDK+'LIB/UNICODE.DEF',SDK+'LIB/LIBTCC.A')}
    client=work/'client.c'
    client.write_text(CLIENT)
    extra.update({'/stack.c':HERE/'ktcc-stack.c','/client.c':client})
    cases=[]
    images={'plain':('-stack=33554431',40,9),
            'imports':('-Wl,--stack,33554432 -DIMPORT -lunicode',40,11),
            'large':('--stack=0x2000000 -DBIG',48,13),
            'both':('-stack=33554432 -DIMPORT -DBIG -lunicode',48,15)}
    for name,(options,_,_) in images.items():
        cases.extend([(f'{options} /stack.c -o /{name}.bin',0),(f'!/{name}.bin K',42)])
    cases.extend([('-stack=33554432 -run /stack.c K',42),
                  ('-Wl,--whole-archive -ltcc -run /client.c',0),('!/embed.bin K',42)])
    for opt in ('-stack=0','-stack=1x','-stack=134217729','-stack=18446744073709551616',
                '-stack=4096 -c','-stack=4096 -r','-stack=4096 -shared','-stack=4096 -E'):
        cases.append((f'{opt} /stack.c -o /plain.bin',1))
    cases.append(('!/plain.bin K',42))
    results=suite['run_batch'](work,bin_dir,extra,[cmd for cmd,_ in cases],memory=256)
    for (cmd,expected),(rc,out) in zip(cases,results,strict=True):
        assert rc==expected,(cmd,expected,rc,out[:300],results)
        if expected==42:
            assert b'sparse stack OK' in out
    fs=suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)
    for name,(_,header,flags) in images.items():
        data=fs.read('/'+name+'.bin')
        assert struct.unpack_from('<I4xQ',data,8)==(header,flags)
        assert struct.unpack_from('<I',data,36)==(32*1024*1024,)
    assert fs.read('/embed.bin')==fs.read('/plain.bin')
    print('PASS KTCC -stack, direct run, imports, segments, libtcc, worker, first-touch buffers and output safety')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-tccstack.',dir='/tmp') as tmp:
        check(Path(tmp),parser.parse_args().bin_dir.resolve())
