#!/usr/bin/env python3
"""Verify both COFF linker members of native ar and ranlib outputs."""
import argparse
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
shared = runpy.run_path(str(HERE/'check-ranlib.py'))
suite, ROOT, AR, RANLIB, MAGIC, member = (
    shared[k] for k in ('suite', 'ROOT', 'AR', 'RANLIB', 'MAGIC', 'member'))
imports = runpy.run_path(str(HERE/'check-objcopy-imports.py'))
coff = imports['coff']['coff']
windows, conv = imports['windows'], imports['conv']
inspect = conv['windows']
LONG = 'very_long_coff_library_member.obj'


def second(data):
    size = int(data[56:66])
    return 68 + size + size%2


def touch(data, stamp):
    out = bytearray(data)
    for pos in (8, second(data)):
        out[pos+16:pos+28] = str(stamp).encode().ljust(12)
    return bytes(out)


def verify_link(work, llvm, data):
    files, symbols = inspect(data)
    assert dict(files)['fn.obj'] == (work/'fn.obj').read_bytes()
    assert ('bridge', 'verylong_named_callers.obj') in symbols
    assert ('__imp_fn', 'fn.obj') in symbols
    (work/'rebuilt.lib').write_bytes(data)
    listing = subprocess.check_output([llvm/'llvm-ar', 't', work/'rebuilt.lib'])
    assert listing.decode().splitlines() == [key for key, _ in files]
    arm = subprocess.check_output([llvm/'llvm-nm', '--print-armap', work/'rebuilt.lib'])
    assert b'bridge in verylong_named_callers.obj' in arm and b'__imp_fn in fn.obj' in arm
    print('PASS llvm-lib input and LLVM archive listing and map interoperability')
    if all((llvm/name).is_file() for name in ('clang', 'lld-link', 'llvm-readobj')):
        subprocess.run([llvm/'clang', '--target=x86_64-pc-windows-msvc', '-ffreestanding',
                        '-x', 'c', '-c', '-o', 'client.obj', '-'], check=True, cwd=work,
                       input=b'extern void **bridge; void *start(void){return *bridge;}')
        subprocess.run([llvm/'lld-link', '/entry:start', '/subsystem:console', '/nodefaultlib',
                        '/out:client.exe', 'client.obj', 'rebuilt.lib'], cwd=work, check=True)
        pe = subprocess.check_output([llvm/'llvm-readobj', '--coff-imports', work/'client.exe'])
        assert b'Name: api.dll' in pe and b'Symbol: fn (' in pe
        print('PASS lld-link resolved a guest-reindexed import library')


def check(work, kernel, llvm):
    manifest = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {name: manifest[name] for name in ('/PROGRAMS/AR.BIN', '/PROGRAMS/RANLIB.BIN')}
    items = [(LONG, coff['bigobj'](), ('big_entry',)),
             ('api.obj', coff['short'](b'zeta'), ('__imp_zeta', 'zeta')),
             ('note', b'plain', ()), ('a.obj', conv['bridge'](), ('bridge',))]
    original = windows(items)
    short = imports['short_records'](work)
    # Structural errors only. A valid archive containing a malformed object
    # can still be listed and touched without trying to recompile its map.
    damaged = list(imports['corruptions'](short))[:11]
    damaged.append(original.replace(b'__imp_zeta', b'__imp_beta', 1))
    broken = bytearray(original)
    struct.pack_into('<I', broken, second(original)+64+2*4, 8)  # ownerless member's offset
    damaged.append(broken)
    seed = {'win.lib': original, 'clear.lib': original, 'mri.lib': original,
            'time.lib': original, 'times.lib': touch(original, 123456789),
            'rm.lib': original, 'dup.lib': original, 'conv.a': MAGIC+member('a.obj/', items[-1][1]),
            'mal.lib': windows([('bad.obj', coff['bigobj']()[:40], ())]),
            'empty.lib': windows([]), 'stale.lib': windows([('a.obj', items[-1][1], ('old',))]),
            **{f'bad{i}.lib': raw for i, raw in enumerate(damaged)}}
    if llvm:
        imports['linker_fixture'](work, llvm)
        seed['real.lib'] = (work/'linked.lib').read_bytes()

    inputs = {'seed.a': MAGIC+b''.join(member(k+'/', v) for k, v in seed.items()),
              'in/api.obj': coff['short'](b'alpha', kind=1), 'in/b.obj': items[-1][1],
              'script': b'OPEN /mri.lib\nDELETE note\nSAVE\nCREATE /from.a\nADDLIB /win.lib (a.obj)\nSAVE\nEND\n'}
    for name, data in inputs.items():
        path = work/name
        path.parent.mkdir(exist_ok=True)
        path.write_bytes(data)
        extra['/'+name] = path
    cases = [
        (AR+'x /seed.a', 0), (AR+'t /win.lib', 0), (AR+'x /win.lib', 0),
        (AR+'--target=pe-x86-64 rcs /fresh.lib /'+LONG+' /api.obj /note /a.obj', 0),
        (AR+'s --target pe-x86-64 /conv.a', 0),
        (AR+'s /win.lib', 0), (RANLIB+'/win.lib /stale.lib /empty.lib', 0),
        (AR+'-M /script', 0), (AR+'d /rm.lib note', 0),
        (AR+'q /dup.lib /in/b.obj', 0), (AR+'r /win.lib /in/api.obj', 0),
        (AR+'m /win.lib '+LONG, 0),
        (RANLIB+'-tU /time.lib', 0), (RANLIB+'-tD /times.lib', 0),
        (AR+'dS /clear.lib api.obj', 0), (RANLIB+'-t /clear.lib', 1),
        (AR+'s /clear.lib', 0), (AR+'t /mal.lib', 0), (RANLIB+'/mal.lib', 1),
        (AR+'--target=pe-x86-64 qS /win.lib /note', 1),
        (AR+'rcT --target=pe-x86-64 /win.lib /note', 1),
        (AR+'--target=unknown s /win.lib', 1),
    ]
    for i in range(len(damaged)):
        for cmd in (AR+'t ', AR+'s ', RANLIB+'-tU '):
            cases.append((cmd+f'/bad{i}.lib', 1))
    if llvm:
        cases.extend([(AR+'t /real.lib', 0), (RANLIB+'-tD /real.lib', 0), (RANLIB+'/real.lib', 0)])
    results = suite['run_batch'](work, kernel, extra, [cmd for cmd, _ in cases])
    for (cmd, wanted), (status, log) in zip(cases, results, strict=True):
        assert status == wanted and (not status or log), (cmd, status, log[:250])
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert results[1][1].decode().splitlines() == [n for n, _, _ in items]
    assert read('/seed.a') == inputs['seed.a']
    for name, data, _ in items:
        assert read('/'+name) == data
    for name, raw in seed.items():
        if name.startswith('bad') or name == 'mal.lib':
            assert read('/'+name) == raw
    assert read('/times.lib') == original
    timed = read('/time.lib')
    stamp = int(timed[24:36])
    assert stamp > 0 and timed == touch(original, stamp)

    def verify(path, expected):
        files, pairs = inspect(read('/'+path))
        assert files == [(key, raw) for key, raw, _ in expected]
        assert pairs == sorted((name, key) for key, _, exports in expected for name in exports)

    verify('fresh.lib', items)
    verify('empty.lib', [])
    verify('conv.a', items[3:])
    verify('stale.lib', items[3:])
    verify('rm.lib', items[:2]+items[3:])
    verify('mri.lib', items[:2]+items[3:])
    verify('clear.lib', items[:1]+items[2:])
    verify('dup.lib', items+[('b.obj', items[3][1], ('bridge',))])
    verify('win.lib', [('api.obj', inputs['in/api.obj'], ('__imp_alpha',))]+items[2:]+items[:1])
    assert shared['inspect'](read('/from.a')) == ([('a.obj', items[-1][1])], [('bridge', 'a.obj')])
    print(f'PASS {len(cases)} commands, two COFF maps, long names, duplicate definitions, MRI, dates and errors')
    if llvm:
        verify_link(work, llvm, read('/real.lib'))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    tools = shared['bsd']['llvm_tools']()
    if tools and not (tools/'llvm-lib').is_file():
        tools = None
    if args.require_llvm and not tools:
        parser.error('set LLVM_BIN to a directory with llvm-lib, llvm-ar and llvm-nm')
    with tempfile.TemporaryDirectory(prefix='k64-ar-win.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), tools)
