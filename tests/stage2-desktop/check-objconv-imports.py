#!/usr/bin/env python3
"""Exercise Objconv short import records alongside high-index AMD64 objects."""
import argparse
from pathlib import Path
import runpy
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
archive = runpy.run_path(str(HERE/'check-objconv-archive.py'))
ROOT, CONV, suite, wide = (archive[k] for k in ('ROOT', 'CONV', 'suite', 'wide'))
member, MAGIC, long_name = (archive[k] for k in ('member', 'MAGIC', 'LONG'))
coff = wide['coff']


def malformed():
    # Keep a valid first member. A late corrupt import must prevent
    # extraction of that first member as well as rebuilding the library.
    good = member('code.obj/', coff['short'](b'valid'))
    for data in coff['invalid_imports']():
        if data[:6] != b'\0\0\xff\xff\0\0':
            continue
        if data[6:8] == b'\x4c\x01':
            data = data[:6]+b'\x64\xaa'+data[8:]  # unsupported machine
        yield MAGIC+good+member('late.obj/', data)


def verify_indexes(work, llvm, data, expected):
    files, pairs = archive['windows'](data)
    assert files == sorted(expected.items()), [k for k, _ in files]
    # Both the big-endian and little-endian directories must name the
    # public COFF symbol, even for ordinal and EXPORTAS records.
    names = []
    for key, item in files:
        if key == long_name+'.obj':
            names.extend((s, key) for s in archive['DEFS']|{'linkptr'})
        else:
            name = item[20:item.index(0, 20)].decode()
            names.append(('__imp_'+name, key))
            if key != 'data.obj':
                names.append((name, key))
    assert pairs == sorted(names), pairs
    if llvm:
        path = work/'inspect.lib'
        path.write_bytes(data)
        listing = subprocess.check_output([llvm/'llvm-ar', 't', path]).decode().splitlines()
        assert listing == sorted(expected)
        symbols = subprocess.check_output([llvm/'llvm-nm', '--print-armap', path]).decode()
        for symbol, key in pairs:
            assert f'{symbol} in {key}' in symbols, symbol


def check(work, bin_dir, require, binary):
    llvm = runpy.run_path(str(HERE/'check-objcopy-bsd.py'))['llvm_tools']()
    if require and not llvm:
        raise RuntimeError('LLVM tools not found')
    if not binary:
        manifest = fixture_manifest(suite['builder'], ROOT/'user/desktop-manifest.json')
        binary = manifest['/PROGRAMS/OBJCONV.BIN']
    extra = {'/PROGRAMS/OBJCONV.BIN': binary}
    entries = coff['import_members'](work)
    del entries[coff['BIG_MEMBER']]
    big = long_name+'.obj'
    entries[big] = wide['synthetic'](65537)
    first = member('api.dll/', entries['code.obj'])
    second = member('api.dll/', entries['data.obj'])
    inputs = {**entries, 'guard.a': b'original', 'amb.lib': MAGIC+first+second,
              'client.c': b'extern long long *linkptr; int main(void){return *linkptr;}'}
    cases = [
        (CONV+'-fcoff64 -lib /mix.lib '+' '.join('/'+key for key in entries), 0),
        (CONV+'-dh /mix.lib', 0),
        (CONV+'-d -lx:ord.obj /mix.lib', 0),
        (CONV+'-lx:as.obj:/copy.obj /mix.lib', 0),
        (CONV+'-ld:data.obj /mix.lib /less.lib', 0),
        (CONV+f'-felf64 -lx:{big}:/wide.o /mix.lib', 0),
        ('/client.c /wide.o -o /go.bin', 0), ('!/go.bin', 42),
        (CONV+'-felf64 -lib /wide.a /wide.o', 0),
        (CONV+'-dh /wide.a', 0),
        (CONV+'-felf64 /mix.lib /guard.a', None),
        (CONV+'-felf64 -lx:as.obj:/guard.a /mix.lib', None),
        (CONV+'-fcoff64 -nr:api_code:new /mix.lib /guard.a', None),
        (CONV+'-lx:api.dll:/guard.a /amb.lib', None),
        (CONV+'-lx:code.obj:/guard.a -lx:data.obj:/GUARD.A /mix.lib', None),
        (CONV+'-lx:code.obj:/guard.a -lx:as.obj:/mix.lib /mix.lib', None),
        (CONV+'-lx:code.obj:/MIX.LIB /mix.lib', None),
    ]
    if llvm and (llvm/'llvm-dlltool').exists():
        (work/'sample.def').write_text('LIBRARY sample.dll\nEXPORTS\n realfn\n value DATA\n byord @12 NONAME\n')
        subprocess.run([llvm/'llvm-dlltool', '-m', 'i386:x86-64', '-d', 'sample.def', '-l', 'sample.lib'],
                       cwd=work, check=True)
        extra['/sample.lib'] = work/'sample.lib'
        cases += [(CONV+'-dh /sample.lib', 0), (CONV+'-fcoff64 /sample.lib /rebuilt.lib', 0)]
    for i, bad in enumerate(malformed()):
        inputs[f'bad{i}.lib'] = bad
        option = '-lx:code.obj:/guard.a' if i % 2 else '-fcoff64'
        suffix = '' if i % 2 else ' /guard.a'
        cases.append((CONV+f'{option} /bad{i}.lib'+suffix, None))
    for name, data in inputs.items():
        path = work/name
        path.write_bytes(data)
        extra['/'+name] = path
    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _ in cases], memory=512, disk_mib=96)
    logs = {}
    for (cmd, expected), (status, log) in zip(cases, results, strict=True):
        ok = status and b'Error ' in log if expected is None else status == expected
        assert ok, (cmd, status, log[:1000])
        logs[cmd] = log
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert read('/guard.a') == b'original'
    assert read('/copy.obj') == entries['as.obj']
    log = logs[CONV+'-dh /mix.lib']
    for item in (b'Symbol index 2', b'Longnames header', b'linkptr', b'source', b'ordinal 37',
                 b'__imp_api_code', b'__imp_api_counter', b'api_constant', b'export as real_export',
                 b'Import public_alias from api.dll', b'no prefix', b'undecorate'):
        assert item in log, (item, log)
    log = logs[CONV+'-d -lx:ord.obj /mix.lib']
    assert b'ordinal 37' in log and b'api_code' not in log
    assert b'linkptr' in logs[CONV+'-dh /wide.a']
    sections, _, symbols, rels = wide['inspect'](read('/wide.o'))
    assert symbols['linkptr'][1] == sections['.refs'][0] > 65535
    assert rels['.rela.refs'][0] == (0, 'source', 1, 8)
    print('PASS Objconv selective extraction, high-index ELF64 archive dump and KTCC runtime')
    verify_indexes(work, llvm, read('/mix.lib'), entries)
    verify_indexes(work, llvm, read('/less.lib'), {k:v for k, v in entries.items() if k != 'data.obj'})
    print('PASS code, data, constant, ordinal, decorated and export-as imports in both Windows indices')
    if '/sample.lib' in extra:
        assert b'Import byord from sample.dll' in logs[CONV+'-dh /sample.lib']
        files, pairs = archive['windows'](read('/rebuilt.lib'))
        assert len(files) == 6
        assert all((item, 'sample.dll') in pairs for item in ['realfn', '__imp_realfn', '__imp_value', 'byord'])
        print('PASS real llvm-dlltool archive with repeated DLL names and import descriptors')
    print(f'PASS {sum(expected is None for _, expected in cases)} rejected operations without overwriting files')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--objconv-bin', type=Path)
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-objconv-imports.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.require_llvm,
              args.objconv_bin.resolve() if args.objconv_bin else None)
