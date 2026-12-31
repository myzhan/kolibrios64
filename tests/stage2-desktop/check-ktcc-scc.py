#!/usr/bin/env python3
"""Build the original Small-C compiler using KTCC, then assemble its i386 output with fasm2."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']
SCC = suite['SDK']+'SCC/'
RECIPE = suite['SDK']+'BUILD/SCC.RSP'


def check(work, bin_dir, app=None):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {p:v for p,v in files.items() if p.startswith((SCC, '/FASM/')) or
             p in (RECIPE, '/FASM', '/SYS/DEVELOP/FASM')}
    for name, code in {
        'const': '#asm\nuse32\n#endasm\nmain(){return 6*7;}\n',
        'calc': '#asm\nuse32\n#endasm\n#define BASE 7\nint n=2;\nmain(){int i;i=6;return i*BASE+n;}\n',
        'sum': '#asm\nuse32\n#endasm\nsum(a,b) int a,b; {return a+b;}\nmain(){return sum(20,22);}\n',
        'bad': 'main(){return (2+);}\n',
        'badinc': '#include "'+'x'*32+'"\n',
    }.items():
        src = work/(name+'.c')
        src.write_text(code)
        extra['/'+src.name] = src
    for path, data in [('/one/lib.c', '#asm\nuse32\n#endasm\nvalue(){return 40;}\n'),
                       ('/two/main.c', '#include "inc.h"\nmain(){return value()+N;}\n'),
                       ('/two/inc.h', '#define N 2\n')]:
        src = work/Path(path).name
        src.write_text(data)
        extra[path] = src
    example = (SCC+'EXAMPLE/').lower()
    cases = [
        ('@'+RECIPE.lower()+' -MD -o /scc.bin', 0, b''),
        ('!/scc.bin', 7, b'usage: scc'),
        ('!/scc.bin const', 0, b'Small C 386/NT'),
        ('!/scc.bin /calc.c -m -no', 0, b'main()'),
        ('!/scc.bin sum.c', 0, b'Small C 386/NT'),
        ('!/scc.bin '+example+'example.c -o /sample.asm', 0, b'Small C 386/NT'),
        ('!/scc.bin /one/lib.c /two/main.c -o /pair.asm', 0, b'Small C 386/NT'),
        ('!/scc.bin /const.c -o /./CONST.C', 7, b'usage: scc'),
        ('!/scc.bin bad.c -o /const.asm', 7, b'invalid expression'),
        ('!/scc.bin bad.c', 7, b'invalid expression'),
        ('!/scc.bin badinc.c', 7, b'include name too long'),
        ('!/scc.bin missing.c', 7, b'open error'),
    ]
    if app is not None:
        # Use the exact program from the native recipe build. The caller
        # has already verified its C dependencies in that same filesystem.
        extra['/SCC.BIN'] = app
        cases.pop(0)
    for name in ('const','calc','sum','pair','sample'):
        cases.append((f'!/SYS/DEVELOP/FASM --include {example} /{name}.asm /{name}.bin', 0, b''))
    results = suite['run_batch'](work,bin_dir,extra,[cmd for cmd,_,_ in cases],memory=256)
    for (cmd,status,marker),(code,log) in zip(cases,results,strict=True):
        assert code == status and marker in log, (cmd,code,log[-500:])
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)
    compiler = fs.read('/SCC.BIN')
    assert compiler.startswith(b'K64APP01')
    if app is None:
        deps = fs.read('/SCC.D').upper()
        for unit in ('CC1.C','CC2.C','CC3.C','CC4.C','GETARG.C','CC.H','NOTICE.H'):
            assert (SCC+unit).encode() in deps, unit
    else:
        assert compiler == Path(app).read_bytes()
    print('PASS guest Small-C, 5 original C units,',len(compiler),'bytes')
    assert fs.read('/CONST.BIN') == bytes.fromhex('55 89 e5 b8 2a 00 00 00 5d c3')
    assert b'IMUL EBX' in fs.read('/CALC.ASM') and b'MOV EAX,7' in fs.read('/CALC.ASM')
    assert b'CALL _value' in fs.read('/PAIR.ASM') and b'_value:' in fs.read('/PAIR.ASM')
    assert 'BAD.ASM' not in {f.name.upper() for f in fs.readdir('/')}
    assert b'CALL _sum' in fs.read('/SUM.ASM') and b'ADD ESP,8' in fs.read('/SUM.ASM')
    # Read the same original intrinsics from the guest volume for the host comparison.
    (work/'INTRINS.ASM').write_bytes(fs.read(SCC+'EXAMPLE/INTRINS.ASM'))
    fork = Path(os.environ.get('FASM2_DIR',ROOT.parent/'fasm2')).resolve()
    assembler = os.environ.get('FASMG',fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    for name in ('const','calc','sum','pair','sample'):
        (work/'out.asm').write_bytes(fs.read('/'+name.upper()+'.ASM'))
        subprocess.run([assembler,"-iInclude 'fasm2.inc'",'out.asm','host.bin'],cwd=work,
                       env=dict(os.environ,INCLUDE=str(fork/'include')),check=True)
        data = fs.read('/'+name.upper()+'.BIN')
        assert data == (work/'host.bin').read_bytes(), name
    magic,version,entry,end = struct.unpack_from('<8sIII',data)
    assert (magic,version)==(b'MENUET01',1) and 36<=entry<end==len(data)
    print('PASS guest and host fasm2 agree on 5 programs, original EXAMPLE.C',end,'bytes')
    print('PASS K&R calls, constants, macros, diagnostics and includes relative to the source')


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-scc.') as tmp:
        check(Path(tmp),p.parse_args().bin_dir.resolve())
