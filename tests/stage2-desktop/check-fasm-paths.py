#!/usr/bin/env python3
"""Check FASM 1.73 include search order and K64 absolute include/file paths in QEMU."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
defs = runpy.run_path(str(HERE/'check-fasm-predefines.py'))
cli, suite, ROOT, FASM, programs = (defs[k] for k in ('cli', 'suite', 'ROOT', 'FASM', 'programs'))


def check(work, bin_dir, tools, require):
    files = cli['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {k: path for k, path in files.items() if k in ('/FASM', '/PROGRAMS/FASM.BIN')
             or k.startswith('/FASM/')}
    if tools:
        extra['/PROGRAMS/FASM.BIN'] = tools/'fasm.bin'

    # The original translation include expects lang.inc next to itself or
    # on the include path. Prefix each possible provider with distinct data.
    texts, mouse, expected = defs['original'](require)
    path = programs/'other/mousepos/mousepos.asm'
    include = b'include "../../encoding.inc"'
    if path.exists():
        include = next(line for line in path.read_bytes().splitlines() if line.endswith(b'/encoding.inc"'))
    form = '/PROGRAMS/develop/fasm/1.73/traslations.inc'
    base = '/PROGRAMS/other/mousepos/'
    project = include+b'\n'+mouse+b'\n'
    long_dir = '/'+('directories'*11)+'/'+('include'*20)
    inputs = {
        form: texts, '/local/traslations.inc': texts, '/local/lang.inc': b"db 'local:'\n",
        '/lang.inc': b"db 'cwd:'\n", '/alt/lang.inc': b"db 'alt:'\n",
        '/libs/src/lang.inc': b"include '..\\headers\\nested.inc'\n",
        '/libs/headers/nested.inc': b"db 'nested:'\nfile '../data/blob':1,3\n",
        '/libs/data/blob': b'xABCy', '/data/blob': b'wrong',
        long_dir+'/lang.inc': b"db 'long:'\n",
        base+'mousepos.asm': project, base+'back.asm': project.replace(b'../', b'..\\'),
        '/PROGRAMS/encoding.inc': b"db 'from-project:'\ninclude '/FASM/encoding.inc'\n",
        '/pkg/sub/other/missing.asm': project,
        '/master.inc': b"db 'absolute:'\n", '/payload': b'XYZ',
        '/src/master.inc': b"db 'shadow:'\n", '/src/payload': b'BAD',
        '/src/bad.inc': b"db 99\n", '/alt/bad.inc': b"db 98\n",
        '/src/local.bin': b'1234', '/src/bad.bin': b'no', '/alt/data.bin': b'no',
        '/src/plain.asm': b"include 'master.inc'\nfile 'local.bin'\n",
        '/src/miss.asm': b"include '/bad.inc'\n",
        '/src/missfile.asm': b"file '/bad.bin'\n",
        '/src/misslen.asm': b"file '/bad.bin':0,1\n",
        '/src/relative.asm': b"file 'data.bin'\n",
        '/src/safe.asm': b"db 'preserved'\n",
    }
    cases = [
        (FASM+f'-dlang=ru_RU --include /libs/src --include /alt {form} /nested', 0),
        (FASM+f'-dlang=ru_RU --include /alt --include /libs/src {form} /altout', 0),
        (FASM+'-dlang=ru_RU --include /alt /local/traslations.inc /localout', 0),
        (FASM+f'-dlang=ru_RU --include {long_dir} {form} /long', 0),
        (FASM+f'-dlang=ru_RU --include {long_dir}/absent {form} /cwd', 0),
        (FASM+f'-dlang=ru_RU {base}mousepos.asm /mouse', 0),
        (FASM+f'-dlang=ru_RU {base}back.asm /back', 0),
        (FASM+'/src/plain.asm /plain', 0), (FASM+'/src/safe.asm /guard', 0),
    ]
    prefixes = ('/', '\\', '0:/', '0:\\')
    for i, prefix in enumerate(prefixes):
        inputs[f'/src/abs{i}.asm'] = (f"include '{prefix}master.inc'\nfile '{prefix}payload'\n"
                                      f"file '{prefix}payload':1,2\n").encode()
        cases.append((FASM+f'/src/abs{i}.asm /abs{i}', 0))
    missing = ('/src/miss.asm', '/src/missfile.asm', '/src/misslen.asm',
               '/src/relative.asm', '/pkg/sub/other/missing.asm')
    cases.extend((FASM+'-dlang=ru_RU --include /alt '+path+' /guard', 2) for path in missing)
    for name, data in inputs.items():
        path = work/name.lstrip('/')
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(data)
        extra[name] = path
    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _ in cases], memory=256)
    for (cmd, expected_rc), (rc, log) in zip(cases, results, strict=True):
        assert rc == expected_rc, (cmd, expected_rc, rc, log[:500])
        if rc:
            assert b'not found' in log, log[:500]
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    text = expected['ru_RU']
    local = read('/localout')[len(b'local:'):]
    assert local and text.startswith(local)
    for output, mark in [('nested', b'nested:ABC'), ('altout', b'alt:'), ('cwd', b'cwd:'),
                         ('long', b'long:'), ('localout', b'local:')]:
        data = read('/'+output)
        assert data == mark+local, (output, data[:48])
    assert read('/mouse') == read('/back')
    assert read('/mouse').startswith(b'from-project:')
    assert local+read('/mouse')[len(b'from-project:'):] == text
    assert read('/plain') == b'shadow:1234'
    for i in range(len(prefixes)):
        assert read(f'/abs{i}') == b'absolute:XYZYZ'
    assert read('/guard') == b'preserved'
    print(f'PASS {len(cases)} guest commands, FASM include precedence, nested VFAT paths and mousepos ../../encoding.inc')
    print('PASS absolute include, whole/sliced file, missing targets and preserved prior output')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--tools', type=Path, help='directory containing private fasm.bin')
    parser.add_argument('--require-upstream', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-fasm-paths.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.tools.resolve() if args.tools else None,
              args.require_upstream)
