#!/usr/bin/env python3
"""Verify original libc.def references without KTCC's automatic runtime."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
sdk = runpy.run_path(str(HERE/'check-ktcc-sdk-exports.py'))
suite, ROOT, LIB = sdk['suite'], sdk['ROOT'], sdk['SDK']+'LIB/'
inspect = runpy.run_path(str(HERE/'check-ar.py'))['inspect']
symbols = runpy.run_path(str(HERE/'check-ktcc-options.py'))['symbols']


def archive_exports(path):
    expected = set(sdk['names'](sdk['ORIGINAL']/'libc.def'))
    entries, index = inspect(Path(path).read_bytes())
    assert len(expected) == 175
    members = {key:symbols(data) for key,data in entries}
    provider = dict(index)
    assert expected <= provider.keys(), expected-provider.keys()
    for name in expected:
        binding, section, _, _ = members[provider[name]][name]
        assert binding in (1, 2) and section, name
    assert members['crt.o']['__errno'][1:] == members['crt.o']['errno'][1:]
    assert all(members[provider[name]][name][0] == 2 for name in ('setjmp','longjmp','__errno'))
    # Interactive console calls are exercised in check-ktcc-clayer-libs.py.
    console = {name for name in expected if name.startswith('con_')}
    assert len(console) == 20
    return expected-console


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    expected = archive_exports(files[LIB+'LIBC.A'])
    extra = {LIB+'LIBC.A': files[LIB+'LIBC.A'], '/CRT.O':files[LIB+'CRT0.O'],
             '/CONTEXT.O':files[LIB+'SETJMP.O'], '/PROBE.C':HERE/'ktcc-libc-exports.c'}
    operations = [
        ('numbers',0), ('strings',0), ('directory',0), ('files',0),
        ('input',0), ('math',0), ('pairs',0), ('time',0), ('jmp',0),
        ('exit',21), ('quick',22), ('abort',1), ('broken',1),
    ]
    commands = ['-Werror -c /probe.c -o /probe.o',
                '-nostdlib /crt.o /probe.o -lc -o /probe.bin',
                '-nostdlib /crt.o /probe.o -lc /context.o -o /explicit.bin',
                '!/explicit.bin jmp']
    commands += ['!/probe.bin '+mode for mode,_ in operations]
    streams = [b'Asample\n431\n\x04' if c.endswith(' input') else b'' for c in commands]
    results = suite['run_batch'](work,bin_dir,extra,commands,stdin=streams,memory=256)
    for cmd,(rc,out) in zip(commands[:4],results[:4],strict=True):
        assert rc == 0, (cmd,rc,out[:500])
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)
    imports = {n for n,(_,sec,_,_) in symbols(fs.read('/PROBE.O')).items() if sec==0}
    assert expected <= imports, expected-imports
    functions, objects, failures = set(), set(), []
    for (mode,rc),(status,out) in zip(operations,results[4:],strict=True):
        lines = out.decode(errors='replace').splitlines()
        if status != rc or b'FAIL ' in out or (b'ran cleanup' in out) != (mode=='exit'):
            failures.append((mode,status,out[-250:]))
            continue
        if mode=='broken':
            assert b'assertion failed: libc-probe' in out and b'test.c:42 in main' in out
        elif mode=='strings':
            assert b'sdk-missing: File not found' in out, out[-200:]
        elif mode=='files':
            assert b'stdio 42' in out and b'wide=4294967303' in out
        functions.update(line[5:] for line in lines if line.startswith('CALL '))
        objects.update(line[5:] for line in lines if line.startswith('DATA '))
    assert not failures, failures
    assert objects=={'__errno','__is'}
    assert functions==expected-objects, ((expected-objects)-functions, functions-expected)
    print('PASS libc.a 175 indexed exports,',len(functions),'non-console calls and',
          len(objects),'data symbols without built-in runtime or companion libraries')


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-libc-sdk.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
