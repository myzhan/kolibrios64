#!/usr/bin/env python3
"""Exercise original BoxLib exports via separately compiled guest C clients."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
sdk = runpy.run_path(str(HERE/'check-ktcc-sdk-exports.py'))
suite, ROOT, LIB = sdk['suite'], sdk['ROOT'], sdk['SDK']+'LIB/'
inspect = runpy.run_path(str(HERE/'check-ar.py'))['inspect']
symbols = runpy.run_path(str(HERE/'check-ktcc-options.py'))['symbols']


CLIENTS = {'widgets':'ktcc-box-archive.c', 'controls':'sdk-controls.c',
           'tree':'sdk-tree.c', 'ted':'sdk-ted.c'}


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    expected = set(sdk['names'](sdk['ORIGINAL']/'box_lib.def'))
    versions = {n for n in expected if n.startswith('version_')}
    archive = LIB+'LIBBOX_LIB.A'
    entries, index = inspect(Path(files[archive]).read_bytes())
    members = {key:symbols(data) for key,data in entries}
    provider = dict(index)
    assert len(expected)==95 and expected <= provider.keys(), expected-provider.keys()
    for name in expected:
        binding, section, _, _ = members[provider[name]][name]
        assert binding in (1,2) and section, name
    trace = work/'trace.h'
    trace.write_text(r'''#include <stdio.h>
#define CALL(fn) (puts("\nCALL " #fn), fn)
#define DATA(sym) (puts("\nDATA " #sym), &(sym))
''')
    extra = {path:files[path] for path in (archive, '/LIB/BOXLIB.K64')}
    extra['/TRACE.H'] = trace
    commands = []
    for name,source in CLIENTS.items():
        extra['/'+name.upper()+'.C'] = HERE/source
        commands += [f'-Werror -DK64_TRACE_EXPORTS -c /{name}.c -o /{name}.o',
                     f'/{name}.o -lbox_lib -o /{name}.bin', f'!/{name}.bin']
    results = suite['run_batch'](work,bin_dir,extra,commands,memory=256)
    failures = [(cmd,status,out[-450:]) for cmd,(status,out) in zip(commands,results,strict=True)
                if status]
    assert not failures, failures
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)
    observed = set()
    for name,(_,out) in zip(CLIENTS,results[2::3],strict=True):
        imports = {n for n,(_,sec,_,_) in symbols(fs.read('/'+name.upper()+'.O')).items() if not sec}
        lines = out.decode(errors='replace').splitlines()
        calls = {line[5:] for line in lines if line.startswith('CALL ')}
        data = {line[5:] for line in lines if line.startswith('DATA ')}
        assert calls and calls <= expected-versions and data <= versions, (name,calls,data)
        assert calls | data <= imports, (name,(calls|data)-imports)
        observed.update(calls|data)
    assert expected == observed, expected-observed
    print('PASS libbox_lib.a',len(expected-versions),'functions and',len(versions),
          'version objects via',len(CLIENTS),'independent KTCC clients')


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-box-sdk.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
