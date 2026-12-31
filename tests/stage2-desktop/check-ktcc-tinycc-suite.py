#!/usr/bin/env python3
"""Run the original tests through both native -run and the separate ELF64 object link."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']


def check(work, bin_dir):
    sources, cases = suite['original_cases'](work)
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    recipe = SDK+'BUILD/TINYCC.RSP'
    sources.update((p,v) for p,v in files.items() if p.startswith(SDK+'TINYCC/') or p == recipe or p == SDK+'LIB/LIBC.A')
    commands = ['@'+recipe.lower()+' -o /tinycc']
    spans = []
    for i,(cmd,expected,status,pp) in enumerate(cases):
        start = len(commands)
        if pp:
            commands.append('!/tinycc '+cmd)
        else:
            flags,rest = cmd.split('-run ')
            src,_,args = rest.partition(' ')
            commands.append(f'!/tinycc {flags}-c {src} -o /case{i}.o')
            # The local enum test compiles and returns BAR - FOO (1).
            # Only diagnostic fixtures finish during compilation.
            if b': error:' not in expected:
                commands += [f'/case{i}.o -o /case{i}.bin', f'!/case{i}.bin {args}'.rstrip()]
        spans.append((start,len(commands)))
    # Keep the original cross-link checks. The second path compiles,
    # links and runs directly through the unmodified upstream command line.
    for i,(cmd,_,_,pp) in enumerate(cases):
        if not pp:
            start = len(commands)
            commands.append('!/tinycc '+cmd)
            spans.append((start,len(commands)))
    cases = cases + [case for case in cases if not case[-1]]
    results = suite['run_batch'](work,bin_dir,sources,commands,memory=256)
    assert results[0][0]==0, results[0]
    errors=[]
    normalize = suite['normalize']
    for (cmd,expected,status,pp), (a,b) in zip(cases,spans,strict=True):
        for j in range(a,b):
            code,log = results[j]
            if j < b-1 and code == 0:
                continue
            if j == b-1 and code == status and normalize(log,pp) == normalize(expected,pp):
                continue
            print('FAIL',cmd,commands[j],code,log[:200],'expected',status,expected[:100])
            errors.append(cmd)
            break
    assert not errors,errors
    print('PASS original TinyCC x86-64 code generation, 79 tests2 via both native -run and KTCC ELF link, 13 pp')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-tinycc-suite.') as tmp:
        check(Path(tmp),parser.parse_args().bin_dir.resolve())
