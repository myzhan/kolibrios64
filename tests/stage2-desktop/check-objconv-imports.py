#!/usr/bin/env python3
"""Exercise Objconv short import records alongside high-index AMD64 objects."""
import argparse
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
archive = runpy.run_path(str(HERE/'check-objconv-archive.py'))
ROOT, CONV, suite, wide = (archive[k] for k in ('ROOT', 'CONV', 'suite', 'wide'))
member, MAGIC, long_name = (archive[k] for k in ('member', 'MAGIC', 'LONG'))
coff = wide['coff']


def imported(item, name, target):
    """Expected short record preserving timestamp, DLL, hint/ordinal and import kind."""
    dll = item[20:].split(b'\0')[1]
    strings = name+b'\0'+dll+b'\0'+(target+b'\0' if target else b'')
    return (item[:12]+struct.pack('<I', len(strings))+item[16:18]+
            struct.pack('<H', (16 if target else 0)|(item[18]&3))+strings)


def callers(source):
    # Two callers precede the import. Their ADDR64 relocations target
    # the thunk and IAT respectively, one through a high BigObj section.
    clink = archive['clink']
    obj = clink['standard'](bytes(16), [
        clink['SYM'].pack(key, 0, 0, 0, 2, 0) for key in (b'fn', b'__imp_fn')
    ], [(0, 0, 1), (8, 1, 1)])
    big = bytearray(source)
    off = wide['BIG'].unpack_from(big)[-2]
    wide['SYM'].pack_into(big, off+40, b'__imp_fn', 0, 0, 0, 2, 0)
    return {'a.obj': obj, 'b.obj': bytes(big), 'c.obj': coff['short'](b'fn')}


def verify_callers(original, result):
    files, pairs = archive['windows'](result)
    assert [k for k, _ in files] == list(original)
    assert ('client_entry', 'c.obj') in pairs and ('__imp_client_entry', 'c.obj') in pairs
    assert files[2][1] == imported(original['c.obj'], b'client_entry', b'fn')
    for key, data in files[:2]:
        before = original[key]
        big = key == 'b.obj'
        width = 20 if big else 18
        pos, count = struct.unpack_from('<II', data, 48 if big else 8)
        table = pos+count*width
        assert data[:pos] == before[:pos]  # includes all relocations
        assert struct.unpack_from('<I', data, table)[0] == len(data)-table
        for i in range(count):
            slot = pos+i*width
            if (big and i==2) or not big:
                zero, offset = struct.unpack_from('<II', data, slot)
                target = b'__imp_client_entry' if i else b'client_entry'
                assert not zero and data[table+offset:data.index(0, table+offset)] == target
                slot += 8
            assert data[slot:pos+(i+1)*width] == before[slot:pos+(i+1)*width]


def verify_link(work, llvm, data):
    files, pairs = archive['windows'](data)
    modes = {item[20:item.index(0,20)]: item[18] >> 2 for _, item in files if item[:4]==b'\0\0\xff\xff'}
    assert modes == {b'_realfn': 2, b'_value@8': 3, b'idx': 0}
    assert ('__imp__value@8', 'sample.dll') in pairs
    if not all((llvm/name).exists() for name in ('lld-link', 'clang', 'llvm-readobj')):
        return
    (work/'legacy.lib').write_bytes(data)
    src = b'''
        __declspec(dllimport) int f(void) __asm__("_realfn");
        __declspec(dllimport) int idx(void);
        __declspec(dllimport) extern int value __asm__("_value@8");
        int start(void) { return f()+idx()+value; }
    '''
    subprocess.run([llvm/'clang', '--target=x86_64-pc-windows-msvc', '-ffreestanding', '-x', 'c',
                    '-c', '-o', 'client.obj', '-'], input=src, cwd=work, check=True)
    subprocess.run([llvm/'lld-link', '/entry:start', '/subsystem:console', '/nodefaultlib',
                    '/out:client.exe', 'client.obj', 'legacy.lib'], cwd=work, check=True)
    pe = subprocess.check_output([llvm/'llvm-readobj', '--coff-imports', work/'client.exe'])
    assert b'Name: sample.dll' in pe and b'Symbol:  (12)' in pe
    assert b'Symbol: realfn (' in pe and b'Symbol: value (' in pe, pe
    print('PASS lld-link resolved the renamed library to the original DLL names and ordinal')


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
    refs = callers(entries[big])
    references = MAGIC+b''.join(member(k+'/', v) for k, v in refs.items())
    first = member('api.dll/', entries['code.obj'])
    second = member('api.dll/', entries['data.obj'])
    inputs = {**entries, 'guard.a': b'original', 'amb.lib': MAGIC+first+second, 'refs.lib': references,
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
        (CONV+'-fcoff64 -np:api_:new_ -ns:_alias:_client -nr:ordinal_call:ord '
              '-nr:_function@8:clean -nr:_with_prefix:exported /mix.lib /names.lib', 0),
        (CONV+'-fcoff64 -nr:__imp_fn:__imp_client_entry /refs.lib /calls.lib', 0),
        (CONV+'-nr:api_code:new -lx:code.obj:/new.obj /mix.lib', 0),
        (CONV+'-fcoff64 -nr:api_code:source /mix.lib /guard.a', None),
        (CONV+'-fcoff64 -nr:api_code:api_constant /mix.lib /guard.a', None),
        (CONV+'-fcoff64 -nr:api_code:new -nr:__imp_api_code:__imp_other /mix.lib /guard.a', None),
        (CONV+'-fcoff64 -nr:__imp_api_code:bad /mix.lib /guard.a', None),
        (CONV+'-fcoff64 -ar:api_code:alias /mix.lib /guard.a', None),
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
        cases += [(CONV+'-dh /sample.lib', 0), (CONV+'-fcoff64 /sample.lib /rebuilt.lib', 0),
                  (CONV+'-fcoff64 -nr:realfn:_realfn -nr:value:_value@8 -nr:byord:idx /sample.lib /legacy.lib', 0),
                  (CONV+'-fcoff64 -nr:realfn:fn -nr:value:field -nr:byord:idx /sample.lib /real.lib', 0)]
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
    assert read('/new.obj') == imported(entries['code.obj'], b'new', b'api_code')
    assert read('/refs.lib') == references
    verify_callers(refs, read('/calls.lib'))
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
    changed = entries.copy()
    for key, name, target in (
        ('code', b'new_code', b'api_code'), ('const', b'new_constant', b'api_constant'),
        ('data', b'new_counter', b'api_counter'), ('ord', b'ord', None),
        ('as', b'public_client', b'real_export'), ('und', b'clean', b'function'),
        ('np', b'exported', b'with_prefix'),
    ):
        changed[key+'.obj'] = imported(entries[key+'.obj'], name, target)
    verify_indexes(work, llvm, read('/names.lib'), changed)
    print('PASS Objconv import renames, thunk and IAT references, unchanged BigObj relocations')
    print('PASS code, data, constant, ordinal, decorated and export-as imports in both Windows indices')
    if '/sample.lib' in extra:
        assert b'Import byord from sample.dll' in logs[CONV+'-dh /sample.lib']
        files, pairs = archive['windows'](read('/rebuilt.lib'))
        assert len(files) == 6
        assert all((item, 'sample.dll') in pairs for item in ['realfn', '__imp_realfn', '__imp_value', 'byord'])
        renamed, pairs = archive['windows'](read('/real.lib'))
        assert all((item, 'sample.dll') in pairs for item in ['fn', '__imp_fn', '__imp_field', 'idx'])
        assert renamed[:3] == files[:3]
        for (_, old), (_, new) in zip(files[3:], renamed[3:], strict=True):
            name = old[20:old.index(0, 20)]
            replacement = {b'realfn': b'fn', b'value': b'field', b'byord': b'idx'}[name]
            assert new == imported(old, replacement, None if name==b'byord' else name)
        print('PASS real llvm-dlltool archive with repeated DLL names and import descriptors')
        verify_link(work, llvm, read('/legacy.lib'))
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
