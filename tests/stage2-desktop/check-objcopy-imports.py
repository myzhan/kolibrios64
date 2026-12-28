#!/usr/bin/env python3
"""Rewrite ordinary and high-section AMD64 objects in Windows import libraries."""
import argparse
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
coff = runpy.run_path(str(HERE/'check-objcopy-coff.py'))
conv = runpy.run_path(str(HERE/'check-objconv-archive.py'))
ar = runpy.run_path(str(HERE/'check-ar.py'))
member, magic = ar['member'], ar['MAGIC']
suite, COPY, STRIP = (coff[k] for k in ('suite', 'COPY', 'STRIP'))
LONG = 'wide_data_object_for_windows.obj'
RENAMED = 'renamed_public_bridge'
BIG_NAMES = ('answer', 'fixed', 'common')


def windows(files):
    """Build the second linker member independently from the first."""
    records, symbols, offsets, longs = [], [], [], bytearray()
    for i, (name, data, exported) in enumerate(files, 1):
        if len(name) > 15:
            label = '/'+str(len(longs))
            longs.extend(name.encode()+b'\0')
        else:
            label = name+'/'
        records.append(member(label, data))
        symbols.extend((key, i) for key in exported)
    strings = b''.join(k.encode()+b'\0' for k, _ in symbols)
    names = member('//', longs) if longs else b''
    size1 = 4+4*len(symbols)+len(strings)
    size2 = 8+4*len(files)+2*len(symbols)+len(strings)
    pos = 8+120+size1+(size1%2)+size2+(size2%2)+len(names)
    for record in records:
        offsets.append(pos)
        pos += len(record)
    first = struct.pack('>I', len(symbols))
    first += b''.join(struct.pack('>I', offsets[i-1]) for _, i in symbols)+strings
    second = struct.pack(f'<{len(files)+2}I', len(files), *offsets, len(symbols))
    second += b''.join(struct.pack('<H', i) for _, i in sorted(symbols))
    second += b''.join(k.encode()+b'\0' for k, _ in sorted(symbols))
    return magic+member('/', first)+member('/', second)+names+b''.join(records)


def short_records(work):
    entries = coff['coff']['import_members'](work)
    del entries[coff['coff']['BIG_MEMBER']]
    out = []
    for key, raw in entries.items():
        name = raw[20:raw.index(0,20)].decode()
        exports = ['__imp_'+name]
        if key!='data.obj':
            exports.append(name)
        out.append(('api.dll', raw, exports))
    return out


def corruptions(short):
    # Keep the corrupt cases small. Include a valid first member so the
    # destination is protected even when a later short record is invalid.
    valid = windows(short[:2])
    length = int(valid[56:66])
    pos = 8+60+length+(length%2)
    hdr = pos+60
    for offset, fmt, value in [
        (hdr, 'I', 1), (hdr+4, 'I', 8), (hdr+12, 'I', 0xffffffff),
        (hdr+16, 'H', 0), (hdr+16, 'H', 3), (hdr+16, 'H', 2),
        (hdr+22, 'B', 88), (72, 'I', 1),
    ]:
        bad = bytearray(valid)
        struct.pack_into('<'+fmt, bad, offset, value)
        yield bad
    yield valid[:pos]+valid[pos:hdr+int(valid[pos+48:pos+58])]+valid[pos:]
    named = windows([(LONG, short[0][1], short[0][2])])
    yield named.replace(LONG.encode()+b'\0', LONG.encode()+b'!')
    yield named.replace(b'/0              ', b'/1              ')
    for data in coff['coff']['invalid_imports']():
        if data[:6]==b'\0\0\xff\xff\0\0':
            yield windows([short[0], ('bad.obj', data, [])])


def inspect(work, llvm, data, items, bridge, all_stripped=False):
    files, pairs = conv['windows'](data)
    assert [name for name,_ in files] == [name for name,_,_ in items]
    assert [raw for _,raw in files[2:]] == [raw for _,raw,_ in items[2:]]
    names = [(sym,key) for key,_,exports in items[2:] for sym in exports]
    if not all_stripped:
        names += [(k, LONG) for k in BIG_NAMES]+[(bridge, 'caller.obj')]
        large = bridge == RENAMED
        coff['verify'](files[0][1], 65536 if large else 6, True, coff['NAME'] if large else b'.data')
        obj = files[1][1]
        pos, count = struct.unpack_from('<II', obj, 8)
        assert count == 2
        label = obj[pos:pos+8]
        if label.startswith(bytes(4)):
            off = pos+count*18+struct.unpack_from('<I', label, 4)[0]
            label = obj[off:obj.index(0, off)]
        assert label.rstrip(b'\0') == bridge.encode()
        reloc, = struct.unpack_from('<I', obj, 44)
        assert struct.unpack_from('<IIH', obj, reloc) == (0, 1, 1)
    assert pairs == sorted(names), pairs
    if llvm:
        path = work/'output.lib'
        path.write_bytes(data)
        listing = subprocess.check_output([llvm/'llvm-ar', 't', path]).decode().splitlines()
        assert listing == [key for key, _ in files]
        if not all_stripped:
            arm = subprocess.check_output([llvm/'llvm-nm', '--print-armap', path]).decode()
            for name, key in pairs:
                assert f'{name} in {key}' in arm, name


def linker_fixture(work, llvm):
    # A real llvm-lib file has NUL padding in the linker members and an
    # extra LF after the last long name. The caller needs the IAT symbol.
    name = 'verylong_named_callers.obj'
    clink = conv['clink']
    sym = clink['SYM']
    obj = clink['standard'](bytes(8), [
        sym.pack(b'bridge', 0, 1, 0, 2, 0), sym.pack(b'__imp_fn', 0, 0, 0, 2, 0),
    ], [(0, 1, 1)])
    (work/name).write_bytes(obj)
    (work/'fn.obj').write_bytes(coff['coff']['short'](b'fn'))
    subprocess.run([llvm/'llvm-lib','/machine:x64','/out:linked.lib','fn.obj',name],
                   cwd=work, check=True)


def verify_link(work, llvm, data):
    files, pairs = conv['windows'](data)
    assert len(files)==2 and dict(pairs)[RENAMED]=='verylong_named_callers.obj'
    assert dict(files)['fn.obj']==(work/'fn.obj').read_bytes()
    (work/'renamed.lib').write_bytes(data)
    names = subprocess.check_output([llvm/'llvm-nm', '--print-armap', work/'renamed.lib'])
    assert b'__imp_fn in fn.obj' in names and RENAMED.encode()+b' in verylong' in names
    if not all((llvm/n).exists() for n in ('clang','lld-link','llvm-readobj')):
        return
    src = f'extern void **{RENAMED}; void *start(void) {{return *{RENAMED};}}'
    subprocess.run([llvm/'clang','--target=x86_64-pc-windows-msvc','-ffreestanding','-x','c',
                    '-c','-o','client.obj','-'], cwd=work, input=src.encode(), check=True)
    subprocess.run([llvm/'lld-link','/entry:start','/subsystem:console','/nodefaultlib',
                    '/out:client.exe','client.obj','renamed.lib'], cwd=work, check=True)
    pe = subprocess.check_output([llvm/'llvm-readobj','--coff-imports',work/'client.exe'])
    assert b'Name: api.dll' in pe and b'Symbol: fn (' in pe
    print('PASS lld-link resolved a rewritten llvm-lib archive through the unchanged short import')


def check(work, kernel, private, require):
    llvm = runpy.run_path(str(HERE/'check-objcopy-bsd.py'))['llvm_tools']()
    if require and not llvm:
        raise RuntimeError('LLVM tools not found')
    manifest = suite['fixture_manifest'](suite['builder'], suite['ROOT']/'user/desktop-manifest.json')
    extra = {p: private/Path(p).name.lower() if private else manifest[p]
             for p in ('/PROGRAMS/OBJCOPY.BIN', '/PROGRAMS/STRIP.BIN')}
    short = short_records(work)
    items = [(LONG, coff['obj'](65537, True), BIG_NAMES),
             ('caller.obj', conv['bridge'](), ('bridge',)), *short]
    source = windows(items)
    small = windows([(LONG, coff['obj'](7, True), BIG_NAMES), *items[1:]])
    inputs = {'in.lib': source, 'guard': b'unchanged', 'api.lib': windows(short),
              'small.lib': small,
              'plain.a': magic+member('/', bytes(4))+member('api.dll/', short[0][1])}
    cases = [
        (COPY+'-g --rename-section .data=.new.data.segment --redefine-sym bridge='+RENAMED+
         ' /in.lib /edit.lib', 0),
        (STRIP+'-S -o /debug.lib /small.lib', 0),
        (STRIP+'-s -o /all.lib /debug.lib', 0),
        (COPY+'-D /api.lib /det.lib', 0),
        (COPY+'-g /plain.a /gnu.a', 0),
        (COPY+'--redefine-sym api_code=other /small.lib /guard', 1),
        (COPY+'--redefine-sym bridge=__imp_api_counter /small.lib /guard', 1),
        (COPY+'--prefix-symbols p_ /api.lib /guard', 1),
        (STRIP+'-N __imp_api_counter -o /guard /api.lib', 1),
        (STRIP+'-w -N api_* -o /guard /api.lib', 1),
        (COPY+'-O elf64-x86-64 /api.lib /guard', 1),
    ]
    if llvm and (llvm/'llvm-lib').exists():
        linker_fixture(work, llvm)
        extra['/linked.lib'] = work/'linked.lib'
        cases.append((COPY+'--redefine-sym bridge='+RENAMED+' /linked.lib /rename.lib', 0))
    if llvm and (llvm/'llvm-dlltool').exists():
        (work/'sample.def').write_text('LIBRARY demo.dll\nEXPORTS\n foo\n bar DATA\n ordinal @8 NONAME\n')
        subprocess.run([llvm/'llvm-dlltool','-m','i386:x86-64','-d','sample.def','-l','real.lib'],
                       cwd=work, check=True)
        extra['/real.lib'] = work/'real.lib'
        cases.append((STRIP+'-S -o /kept.lib /real.lib', 0))
    for i,data in enumerate(corruptions(short)):
        inputs[f'err{i}.lib'] = data
        cases.append((COPY+f'-g /err{i}.lib /guard', 1))
    for name, raw in inputs.items():
        path = work/name
        path.write_bytes(raw)
        extra['/'+name] = path
    results = suite['run_batch'](work, kernel, extra, [c for c,_ in cases], memory=192, disk_mib=64)
    for (cmd, expected), (status, log) in zip(cases,results,strict=True):
        assert status==expected, (cmd, expected, status, log[:350])
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert read('/in.lib')==source and read('/guard')==b'unchanged'
    for path in ('/edit.lib','/debug.lib','/all.lib'):
        inspect(work, llvm, read(path), items, RENAMED if path=='/edit.lib' else 'bridge', path=='/all.lib')
    assert conv['windows'](read('/det.lib')) == conv['windows'](inputs['api.lib'])
    records, pairs = ar['inspect'](read('/gnu.a'))
    assert records == [(short[0][0],short[0][1])]
    assert pairs == [(s,'api.dll') for s in short[0][2]]
    print('PASS Objcopy and Strip mixed COFF and BigObj, duplicate DLL names, NUL long names and two indices')
    if '/linked.lib' in extra:
        verify_link(work, llvm, read('/rename.lib'))
    if '/real.lib' in extra:
        records, pairs = ar['inspect'](read('/kept.lib'))
        assert len(records)==6 and ('__imp_bar','demo.dll') in pairs and ('ordinal','demo.dll') in pairs
        for _,payload in records[-3:]:
            assert payload in read('/real.lib')
        print('PASS preserved llvm-dlltool short records and indexed DLL descriptors')
    print(f'PASS {sum(expect for _, expect in cases)} invalid edits and archives rejected before publication')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=suite['ROOT']/'build/fasm2')
    parser.add_argument('--tools', type=Path, help='directory containing private objcopy.bin and strip.bin')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-objcopy-imp.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.tools.resolve() if args.tools else None, args.require_llvm)
