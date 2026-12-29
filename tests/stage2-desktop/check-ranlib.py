#!/usr/bin/env python3
"""Reindex GNU, thin and BSD archives with the native ranlib command."""
import argparse
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
times = runpy.run_path(str(HERE/'check-ar-times.py'))
thin = runpy.run_path(str(HERE/'check-ar-thin.py'))
suite, bsd, ROOT, AR, MAGIC, member, inspect = (
    times[key] for key in ('suite', 'bsd', 'ROOT', 'AR', 'MAGIC', 'member', 'inspect'))
RANLIB = '!/programs/ranlib.bin '


def check(work, kernel, llvm):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {name: files[name] for name in ('/PROGRAMS/AR.BIN', '/PROGRAMS/RANLIB.BIN')}
    stamp = times['seconds'](2000, 2, 29, 13, 36, 4)
    obj, longname, label = bsd['OBJ'], bsd['LONG'], '__.SYMDEF_64 SORTED'
    plain = MAGIC+times['dated']('unit.o', obj, stamp, 42)
    old = MAGIC+member('/', struct.pack('>II', 1, 80)+b'old\0')+plain[8:]
    apple = bsd['big_archive']([(longname, obj)], label, darwin=True)
    # Body valid even though this thin directory has no backing object.
    offline = thin['MAGIC']+member('/', bytes(4))+thin['proxy'](b'gone.o')[8:]
    seed = {
        'with space.a': plain, 'fresh.a': plain, 'after.a': plain, 'bare.a': plain,
        'stale.a': old, 'touch.a': old, 'apple.a': apple, 'stamp.a': apple,
        'noobj.a': offline, 'missing.a': offline, 'empty.a': MAGIC,
        'bad.a': old[:72]+struct.pack('>I', 81)+old[76:],
        'err.a': MAGIC+member('unit.o/', obj[:44]),
        'zeros.a': old[:24]+b'1700000000  '+old[36:], 'guard.a': old,
        'thin.a': thin['proxy'](),
    }
    # Extract first for writable files. Failure tests must not depend on a
    # read-only fixture or a destination which never existed.
    sources = {
        'seed.a': MAGIC+b''.join(member(name+'/', data) for name, data in seed.items()),
        'unit.o': obj,
        'answer.c': b'int answer(void){return 42;}',
        'main.c': b'int answer(void); int main(void){return answer();}',
        'clock.c': b'#include <stdio.h>\n#include <time.h>\n'
                   b'int main(void){printf("%ld\\n",(long)time(0));return 0;}',
        'args': b'-U @/nested -D /stale.a /empty.a /apple.a',
        'nested': b'"/with space.a" /thin.a',
    }
    for i, (name, data) in enumerate(sources.items()):
        extra['/'+name] = work/f'in{i}'
        extra['/'+name].write_bytes(data)
    cases = [
        (AR+'x /seed.a', 0), (RANLIB+'--help', 0), (RANLIB+'-v', 0),
        (RANLIB+'-D', 1), (RANLIB+'@/args', 0),
        (RANLIB+'-t /bare.a', 1),
        (RANLIB+'/absent.a /missing.a /err.a /bad.a /after.a', 1),
        (RANLIB+'-t /bad.a', 1), (RANLIB+'/guard.a -Z', 1),
        (RANLIB+'-tUD /zeros.a', 0),
        ('/clock.c -o /clock.bin', 0), ('!/clock.bin', 0),
        (RANLIB+'-Ut /touch.a /stamp.a /noobj.a', 0),
        (RANLIB+'-DU -- /fresh.a', 0), ('!/clock.bin', 0),
        ('-c /answer.c -o /answer.o', 0), (AR+'rcS /lib.a /answer.o', 0),
        (RANLIB+'/lib.a', 0),
        ('/main.c /lib.a -o /test.bin', 0), ('!/test.bin', 42),
    ]
    results = suite['run_batch'](work, kernel, extra, [cmd for cmd, _ in cases])
    logs = {}
    bounds = []
    for (cmd, code), (actual, log) in zip(cases, results, strict=True):
        assert code == actual, (cmd, actual, log[:350])
        if cmd == '!/clock.bin':
            bounds.append(int(log.strip()))
        logs[cmd] = log
    assert b'Usage: ranlib' in logs[RANLIB+'--help'] and b'ranlib' in logs[RANLIB+'-v']
    assert b'ranlib: no archive map' in logs[RANLIB+'-t /bare.a']
    failures = logs[RANLIB+'/absent.a /missing.a /err.a /bad.a /after.a']
    for name in ('absent', 'missing', 'err', 'bad'):
        assert ('/'+name+'.a').encode() in failures, failures
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    for name in ('guard.a', 'bare.a', 'bad.a', 'err.a', 'missing.a'):
        assert read('/'+name) == seed[name]
    assert read('/zeros.a') == old
    for name in ('touch.a', 'stamp.a', 'noobj.a', 'fresh.a'):
        data = read('/'+name)
        assert 0 < bounds[0] <= int(data[24:36]) <= bounds[1], (name, bounds, data[24:36])
        if name != 'fresh.a':
            assert data[:24]+data[36:] == seed[name][:24]+seed[name][36:]
    print('PASS ranlib -t, -D, -U, real RTC bounds, untouched bytes and batch error handling')
    canonical = read('/with space.a')
    assert read('/after.a') == read('/stale.a') == canonical and int(canonical[24:36]) == 0
    assert read('/fresh.a')[36:] == canonical[36:]
    assert list(times['metadata'](canonical)) == [(stamp, 42)]
    assert inspect(canonical) == ([('unit.o', obj)], [(s, 'unit.o') for s in bsd['EXPORTS']])
    assert inspect(read('/empty.a')) == ([], [])
    assert thin['thin'](read('/thin.a')) == ([('unit.o', 0, len(obj))], [(s, 0) for s in bsd['EXPORTS']])
    members, kind, symbols = bsd['parse_big'](read('/apple.a'), label, darwin=True)
    assert kind == label and members == [(longname, obj+b'\n'*(-len(obj)%8))]
    assert symbols == [(s, 0) for s in sorted(bsd['EXPORTS'])]
    library = read('/lib.a')
    assert inspect(library) == ([('answer.o', read('/answer.o'))], [('answer', 'answer.o')])
    print('PASS GNU, thin, Darwin64 sorted index, response files, KTCC archive link and execution')
    if llvm:
        (work/'lib.a').write_bytes(library)
        listing = subprocess.check_output([llvm/'llvm-nm', '--print-armap', work/'lib.a'])
        assert b'answer in answer.o' in listing
        (work/'answer.o').write_bytes(read('/answer.o'))
        subprocess.run([llvm/'llvm-ar', 'rcS', 'ref.a', 'answer.o'], check=True, cwd=work)
        subprocess.run([llvm/'llvm-ranlib', '-D', 'ref.a'], check=True, cwd=work)
        assert subprocess.check_output([llvm/'llvm-nm', '--print-armap', work/'ref.a']) == listing
        print('PASS llvm-nm and llvm-ranlib interoperability')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    llvm = bsd['llvm_tools']()
    if llvm and not (llvm/'llvm-ranlib').is_file():
        llvm = None
    if args.require_llvm and not llvm:
        parser.error('set LLVM_BIN to a directory with llvm-ar, llvm-ranlib and llvm-nm')
    with tempfile.TemporaryDirectory(prefix='k64-ranlib.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), llvm)
