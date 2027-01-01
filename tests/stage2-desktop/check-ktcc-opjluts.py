#!/usr/bin/env python3
"""Run OpenJPEG's Tier-1 table generator and recompile the original consumer in K64."""
import argparse
from pathlib import Path
import re
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']
PROJECT = SDK+'LIBOPENJPEG/'
RECIPE = SDK+'BUILD/OPJLUTS.RSP'
SOURCE = PROJECT+'T1_GENERATE_LUTS.C'
TABLES = PROJECT+'T1_LUTS.H'


def check_tables(data, expected):
    assert data==expected, (len(data),len(expected),data[:80])
    arrays = re.findall(rb'static (?:short|char) (lut_\w+)\[.*?\] = \{(.*?)\};',data,re.S)
    sizes = {name:len(values.rstrip().split(b',')) for name,values in arrays}
    assert sizes=={b'lut_ctxno_zc':1024, b'lut_ctxno_sc':256, b'lut_spb':256,
                   b'lut_nmsedec_sig':128, b'lut_nmsedec_sig0':128,
                   b'lut_nmsedec_ref':128, b'lut_nmsedec_ref0':128}, sizes


def check(work,bin_dir):
    manifest = suite['fixture_manifest'](suite['builder'],ROOT/'user/desktop-manifest.json')
    files = {name.upper():path for name,path in manifest.items()}
    # Do not install the reference table next to t1.c. Its quoted include
    # must resolve through the requested -I directory for each build.
    extra = {name:path for name,path in files.items()
             if name in (RECIPE,SOURCE,PROJECT+'CLI/MAIN.C',PROJECT+'T1.C',
                         SDK+'BUILD/TINYCC.RSP',SDK+'LIB/LIBC.A')
             or name.startswith(SDK+'TINYCC/')
             or (name.startswith(PROJECT) and name.endswith('.H') and name!=TABLES)}
    extra['/SYS/DEVELOP/OPJLUTS'] = files['/SYS/DEVELOP/OPJLUTS']
    expected = Path(files[TABLES]).read_bytes()
    extra['/ref/t1_luts.h'] = files[TABLES]
    for tag in ('k','t'):
        # Seed separate output directories without relying on shell mkdir.
        # /k alone is the short form of /KOLIBRIOS.
        extra['/'+tag+'out/t1_generate_luts.c'] = files[SOURCE]
    tasks = [('@'+SDK.lower()+'build/tinycc.rsp -o /cc',0,b'TCC: /cc')]
    tasks += [('!/sys/develop/opjluts',0,expected),
              ('!/sys/develop/opjluts /t1_luts.h',0,b''),
              ('!/sys/develop/opjluts /t1_luts.h',2,b'Cannot create')]
    compilers = [('k',''),('t','!/cc ')]
    for tag,prefix in compilers:
        app = '/'+tag+'gen'
        tasks += [(prefix+'@'+RECIPE.lower()+' -MD -o '+app,0,b''),
                  ('!'+app,0,expected),
                  ('!'+app+' -',0,expected),
                  ('!'+app+' /'+tag+'out/t1_luts.h',0,b''),
                  ('!'+app+' /'+tag+'out/t1_luts.h',2,b'Cannot create'),
                  ('!'+app+' /missing/out.h',2,b'Cannot create'),
                  ('!'+app+' /one /two',2,b'Usage:')]
    for tag,prefix in compilers:
        # Compile the unmodified standalone example without the file wrapper.
        tasks.append((f'{prefix}-Werror -D__amd64__ -I{PROJECT.lower()} /{tag}out/t1_generate_luts.c -lm -o /{tag}direct',0,b''))
        tasks.append((f'!/{tag}direct',0,expected))
        for origin in ('ref','tout' if tag=='k' else 'kout'):
            tasks.append((f'{prefix}-Werror -D__amd64__ -I/{origin} -c {PROJECT.lower()}t1.c '
                          f'-MD -o /{tag}{origin}.o',0,b''))
    results = suite['run_batch'](work,bin_dir,extra,[cmd for cmd,_,_ in tasks],memory=384)
    for (cmd,status,marker),(rc,log) in zip(tasks,results,strict=True):
        assert rc==status and marker in log, (cmd,rc,len(log),log[-250:])
        if marker==expected:
            check_tables(log,expected)
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)
    for tag,other in (('K','T'),('T','K')):
        assert fs.read('/'+tag+'GEN').startswith(b'K64APP01')
        deps = set(fs.read('/'+tag+'GEN.D').upper().split())
        for key in (SOURCE,PROJECT+'CLI/MAIN.C',PROJECT+'T1.H',PROJECT+'INT.H',SDK+'INCLUDE/OPENJPEG.H'):
            assert key.encode() in deps, (tag,key)
        assert not any(p.endswith(b'/T1_LUTS.H') for p in deps)
        check_tables(fs.read('/'+tag+'OUT/T1_LUTS.H'),expected)
        for origin in ('REF',other+'OUT'):
            names = set(fs.read('/'+tag+origin+'.D').upper().split())
            assert (PROJECT+'T1.C').encode() in names
            assert {n for n in names if n.endswith(b'/T1_LUTS.H')}=={f'/{origin}/T1_LUTS.H'.encode()}, names
        reference = fs.read('/'+tag+'REF.O')
        assert reference.startswith(b'\x7fELF\x02\x01') and fs.read('/'+tag+other+'OUT.O')==reference
    assert fs.read('/ref/t1_luts.h')==fs.read('/t1_luts.h')==expected
    print('PASS KTCC and TinyCC OPJLUTS, seven tables, 2048 entries,',len(expected),'bytes, stdout and file errors')
    print('PASS original OpenJPEG t1.c with cross-generated headers, both ELF64 objects match reference builds')


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-opjluts.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
