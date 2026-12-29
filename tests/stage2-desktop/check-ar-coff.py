#!/usr/bin/env python3
"""Exercise GNU archive maps for AMD64 COFF objects and mixed ELF64 libraries."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
shared = runpy.run_path(str(HERE/'check-ar.py'))
ROOT, builder, setup, ktcc = (shared[key] for key in ('ROOT', 'builder', 'setup', 'ktcc'))
inspect, member, MAGIC = (shared[key] for key in ('inspect', 'member', 'MAGIC'))
HEADER = struct.Struct('<HHIIIHH')
SECTION = struct.Struct('<8sIIIIIIHHI')
SYMBOL = struct.Struct('<8sIhHBB')
LONG = 'very_long_coff_name.obj'
BIG_MEMBER = 'very_long_import_name.obj'
BIG_UUID = bytes.fromhex('c7a1bad1eebaa94baf20faf66aa4dcb8')
BIG_SYMBOL = struct.Struct('<8sIiHBB')


def bigobj(n=1):
    """BigObj v2. A full-sized fixture uses real 32-bit section references."""
    head = 56+40*n
    sections = SECTION.pack(b'.text', 0, 0, 1, head, 0, 0, 0, 0, 0x60500020)
    strings = b'big_entry\0'
    records = [BIG_SYMBOL.pack(struct.pack('<II', 0, 4), 0, 1, 32, 2, 0)]
    if n>1:
        sections += SECTION.pack(b'.meta', 0, 0, 0, 0, 0, 0, 0, 0, 0x40101040)
        sections += SECTION.pack(b'.pad', 0, 0, 0, 0, 0, 0, 0, 0, 0x40100040)*(n-3)
        sections += SECTION.pack(b'.data', 0, 0, 0, 0, 0, 0, 0, 0, 0xc0101040)
        records += [
            BIG_SYMBOL.pack(b'.meta', 0, 2, 0, 3, 1),
            struct.pack('<12xHBBH2x', n & 65535, 5, 0, n >> 16),
            BIG_SYMBOL.pack(b'weakref', 0, 0, 0, 105, 1), struct.pack('<II12x', 5, 3),
            BIG_SYMBOL.pack(b'high', 0, n, 0, 2, 0),
            BIG_SYMBOL.pack(b'upper', 0, n-2, 0, 2, 0),
            BIG_SYMBOL.pack(b'absval', 1, -1, 0, 2, 0),
            BIG_SYMBOL.pack(b'DBG', 0, -2, 0, 3, 0),
            BIG_SYMBOL.pack(b'common', 32, 0, 0, 2, 0),
        ]
    return (struct.pack('<HHHHI16s16xIII', 0, 65535, 2, 0x8664, 0, BIG_UUID, n, head+1, len(records))
            + sections + b'\xc3' + b''.join(records) + struct.pack('<I', len(strings)+4) + strings)


def short(name, kind=0, mode=1, ordinal=0, export_as=b''):
    body = name + b'\0api.dll\0' + (export_as+b'\0' if mode==4 else b'')
    return HEADER.pack(0, 65535, 0x86640000, 0, len(body), ordinal, (mode<<2)|kind) + body


def import_members(work):
    entries = {
        BIG_MEMBER: bigobj(),
        'code.obj': short(b'api_code'),
        'data.obj': short(b'api_counter', kind=1),
        'const.obj': short(b'api_constant', kind=2),
        'ord.obj': short(b'ordinal_call', mode=0, ordinal=37),
        'np.obj': short(b'_with_prefix', mode=2),
        'und.obj': short(b'_function@8', mode=3),
        'as.obj': short(b'public_alias', mode=4, export_as=b'real_export'),
    }
    dlltool = os.getenv('K64_COFF_DLLTOOL')
    if dlltool:
        (work/'api.def').write_text('LIBRARY api.dll\nEXPORTS\napi_code\napi_counter DATA\nordinal_call @37 NONAME\n')
        subprocess.run([dlltool, '-m', 'i386:x86-64', '-d', 'api.def', '-l', 'host.lib'],
                       cwd=work, check=True)
        lib = (work/'host.lib').read_bytes()
        assert lib.startswith(MAGIC)
        pos, found = 8, {}
        while pos<len(lib):
            size = int(lib[pos+48:pos+58])
            data = lib[pos+60:pos+60+size]
            if data.startswith(b'\0\0\xff\xff\0\0\x64\x86'):
                found[data[20:data.index(0, 20)]] = data
            pos += 60+size+(size & 1)
        for name, path in [(b'api_code', 'code.obj'), (b'api_counter', 'data.obj'),
                           (b'ordinal_call', 'ord.obj')]:
            entries[path] = found[name]
    return entries


def archive_map(data):
    """Decode the GNU first linker member, retaining target offsets even for duplicate names."""
    assert data[:9]==MAGIC+b'/'
    size = int(data[56:66])
    number, = struct.unpack_from('>I', data, 68)
    offsets = struct.unpack_from(f'>{number}I', data, 72)
    # llvm-ar can count padding inside the directory's size field.
    strings = data[72+4*number:68+size].rstrip(b'\0').split(b'\0')
    assert len(strings)==number
    return [(name.decode(), offset) for name, offset in zip(strings, offsets)]


def invalid_imports():
    obj = bigobj(3)
    sym = 56+40*3+1

    def change(source, pos, fmt, value):
        data = bytearray(source)
        struct.pack_into('<'+fmt, data, pos, value)
        return bytes(data)

    yield obj[:8]
    yield obj[:55]
    yield change(obj, 4, 'H', 1)                     # unsupported anonymous object
    yield change(obj, 6, 'H', 0x1c4)                 # unsupported ARMNT machine
    yield change(obj, 12, 'B', 0)                    # wrong UUID
    yield change(obj, 36, 'I', 7)                    # unsupported metadata
    yield change(obj, 44, 'I', 0x40000003)           # would wrap section span
    yield change(obj, 48, 'I', 150)                  # symbols in final section header
    yield change(obj, 52, 'I', 0x4000000a)           # would wrap symbol span
    yield change(obj, sym+12, 'I', 0x10001)          # bad high section bits
    yield change(obj, sym+2*20+16, 'H', 1)           # bad associative parent
    yield change(obj, sym+4*20, 'I', 2)              # alias to a 20-byte auxiliary
    yield change(obj, sym+9*20+19, 'B', 1)           # truncated BigObj auxiliary
    imp = short(b'api_code')
    yield imp[:19]
    yield change(imp, 6, 'H', 0x1c4)
    yield change(imp, 12, 'I', 0xffffffff)
    yield change(imp, 18, 'H', 7)                    # invalid import type
    yield change(imp, 18, 'H', 20)                   # unknown name transformation
    yield change(imp, 18, 'H', 0x8004)               # reserved type bits
    yield change(imp, 18, 'H', 16)                   # EXPORTAS without a third name
    yield change(imp, 18, 'H', 0)                    # ordinal zero
    yield short(b'')
    yield short(b'api_code', mode=4, export_as=b'')
    yield short(b'api\0bad')                        # unexpected extra string
    yield imp[:-1]+b'X'                              # missing DLL terminator
    yield change(imp, 29, 'B', 0)                    # empty DLL name


def coff():
    strings = bytearray(4)

    def symbol(name, sec, storage=2, value=0, aux=0, typ=0):
        if len(name) > 8:
            key = struct.pack('<II', 0, len(strings))
            strings.extend(name+b'\0')
        else:
            key = name
        return SYMBOL.pack(key, value, sec, typ, storage, aux)

    records = [
        symbol(b'.section_with_long_name', 1, 3, aux=1),
        struct.pack('<IHHIHBBH', 8, 1, 0, 0, 1, 0, 0, 0),
        symbol(b'.file', -2, 103, aux=2),
        # Opaque FILE auxiliaries deliberately look like external symbols.
        symbol(b'fake', 1), symbol(b'ignore', 1),
        symbol(b'eight888', 1),
        symbol(b'long_external_function', 1, aux=1, typ=32), bytes(18),
        symbol(b'undefined', 0),
        symbol(b'common_buffer', 0, value=64),
        symbol(b'absolute', -1, value=42),
        symbol(b'local', 1, 3),
        symbol(b'weakalias', 0, 105, aux=1), struct.pack('<II10x', 14, 3),
        symbol(b'weakref', 0, 105, aux=1), struct.pack('<II10x', 5, 2),
        symbol(b'gnu_weak', 1, 127), symbol(b'gnu_ref', 0, 127),
        symbol(b'weakdef', 1, 105),
    ]
    struct.pack_into('<I', strings, 0, len(strings))
    return (HEADER.pack(0x8664, 1, 0, 78, len(records), 0, 0) +
            SECTION.pack(b'/4', 0, 0, 8, 60, 68, 0, 1, 0, 0xc0300040) +
            bytes(8) + struct.pack('<IIH', 0, 8, 1) + b''.join(records) + strings)


def extended():
    n = 65536
    return (HEADER.pack(0x8664, 1, 0, 60+n+10*(n+1), 1, 0, 0) +
            SECTION.pack(b'.data', 0, 0, n, 60, 60+n, 0, 65535, 0, 0xc1100040) +
            bytes(n) + struct.pack('<IIH', n+1, 0, 0) +
            b''.join(struct.pack('<IIH', i, 0, 12) for i in range(n)) +
            SYMBOL.pack(b'large', 0, 1, 0, 2, 0) + struct.pack('<I', 4))


def corruptions(obj):
    def change(offset, fmt, value):
        b = bytearray(obj)
        struct.pack_into('<'+fmt, b, offset, value)
        return bytes(b)

    sym = 78
    yield obj[:12]                                  # truncated AMD64 header
    yield change(2, 'H', 0xffff)                    # section table spans EOF
    yield change(8, 'I', 20)                        # symbols in section headers
    yield change(12, 'I', 0xffffffff)               # overflowing symbol count
    yield change(20, '8s', b'/9999999')             # long section name
    yield change(40, 'I', 68)                       # raw data overlaps relocations
    yield change(44, 'I', sym)                      # relocations overlap symbols
    yield change(54, 'H', 1)                        # missing line number records
    yield change(56, 'I', 0xc1300040)               # overflow flag without sentinel
    yield change(68, 'I', 1)                        # truncated ADDR64 write
    yield change(72, 'I', 1)                        # relocation to auxiliary
    yield change(72, 'I', 19)                       # relocation beyond symbols
    yield change(sym+6*18+4, 'I', 3)                # symbol name in length field
    yield change(sym+6*18+4, 'I', 0xffffffff)       # name beyond string table
    yield change(sym+6*18+12, 'H', 2)               # missing section
    yield change(sym+13*18, 'I', 3)                 # alias to FILE auxiliary
    yield change(sym+15*18, 'I', 12)                # alias cycle
    yield change(sym+15*18+4, 'I', 0)               # invalid search characteristic
    yield change(sym+18*18+17, 'B', 1)              # truncated auxiliary
    yield change(sym+19*18, 'I', 0xffffffff)        # oversized string table
    yield obj[:-1]+b'X'                             # unterminated long name


def definitions(data):
    """Read the fasm2/Clink output independently of the guest's archive map."""
    _, _, _, table, count, _, _ = HEADER.unpack_from(data)
    strings, result, i = table+count*18, [], 0
    while i<count:
        name, value, sec, _, kind, aux = SYMBOL.unpack_from(data, table+i*18)
        if name[:4]==bytes(4):
            start = strings+struct.unpack_from('<I', name, 4)[0]
            name = data[start:data.index(0, start)]
        if kind==2 and (sec>0 or sec==-1 or (not sec and value)):
            result.append(name.rstrip(b'\0').decode())
        i += 1+aux
    assert i==count
    return result


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN',
                '/PROGRAMS/TCC.BIN', '/PROGRAMS/CLINK.BIN', '/PROGRAMS/AR.BIN')}
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')

    def assemble(src, name, *flags):
        dest = work/name
        subprocess.run([assembler, "-iInclude 'fasm2.inc'", *flags, HERE/src, dest],
                       env=dict(os.environ, INCLUDE=str(fork/'include')), check=True)
        return dest.read_bytes()

    refs = assemble('clink-probe.asm', 'refs.obj')
    weak = assemble('clink-weak.asm', 'weak.obj')
    defs = assemble('clink-probe.asm', 'defs.obj', '-iPROVIDER = 1')
    symbols = coff()
    imports = import_members(work)
    wide = bigobj(65536)
    bad = list(corruptions(symbols)) + list(invalid_imports())
    files_to_add = {
        '/src/refs.obj': refs, '/src/weak.obj': weak, '/src/defs.obj': defs,
        **{'/src/'+name: data for name, data in imports.items()},
        '/wide.obj': wide,
        '/'+LONG: symbols, '/large.obj': extended(), '/plain': b'plain',
        '/nosym.obj': (HEADER.pack(0x8664, 1, 0, 0, 0, 0, 0) +
                       SECTION.pack(b'.bss', 0, 0, 64, 0, 0, 0, 0, 0, 0xc0300080)),
        '/unit.c': b'int archive_answer(void){return 42;}\n',
        '/main.c': b'int archive_answer(void); int main(void){return archive_answer()!=42;}\n',
        '/merge.mri': b'CREATE /merge.a\nADDLIB /raw.a\nADDMOD /unit.o\nSAVE\nEND\n',
        '/mix2.mri': (f'CREATE /mix2.a\nADDMOD /unit.o\nADDLIB /imports.a ({BIG_MEMBER}, code.obj)\n'
                      'SAVE\nEND\n').encode(),
        '/invalid.a': MAGIC+member('bad.obj/', bad[-1]),
        '/safe.a': MAGIC+member('keep/', b'keep'),
        **{f'/bad{i:02}.obj': data for i, data in enumerate(bad, 1)},
    }
    options = [f'-iBAD_COUNT = {len(bad)}']
    writable = ['/SAFE.A', '/INVALID.A']
    if os.getenv('K64_COFF_DLLTOOL'):
        files_to_add['/host.lib'] = (work/'host.lib').read_bytes()
        writable.append('/HOST.LIB')
        options.append('-iTEST_DLLTOOL = 1')
    clang = os.getenv('K64_COFF_CLANG')
    if clang:
        obj = work/'clang.obj'
        subprocess.run([clang, '--target=x86_64-windows-msvc', '-fcommon', '-O2',
                        '-x', 'c', '-c', '-o', obj, '-'], check=True,
                       input=b'extern int ref; int c_common; int long_function_name(void){return ref+c_common;}')
        files_to_add['/clang.obj'] = obj.read_bytes()
        options.append('-iTEST_CLANG = 1')
    manifest['/BATCH.BIN'] = work/'batch.bin'
    assemble('ar-coff.asm', 'batch.bin', *options)
    for i, (name, data) in enumerate(files_to_add.items()):
        path = work/f'item-{i}'
        path.write_bytes(data)
        manifest[name.upper()] = path
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False, data_reserve_bytes=6<<20,
                                            writable_paths=writable)[0])
    with setup['machine'](work/'vm', bin_dir, disk, pcie=True):
        _, run, line, _ = ktcc['compiler_session'](work/'vm', disk, timeout=60)
        run('term --exec /batch.bin')
        line('[Program exited] Status 0')

    volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)
    read = volume.read
    raw = read('/RAW.A')
    assert definitions(weak)==[] and definitions(refs)==['_EXPORTS']
    provider = definitions(defs)
    assert sorted(provider)==['external_function', 'external_name']
    raw_names = [('_EXPORTS', 'refs.obj')] + [(symbol, 'defs.obj') for symbol in provider]
    assert inspect(raw)==([('refs.obj', refs), ('weak.obj', weak), ('defs.obj', defs)], raw_names)
    assert (read('/REFS.OBJ'), read('/WEAK.OBJ'), read('/DEFS.OBJ'))==(refs, weak, defs)
    joined = read('/JOINED.OBJ')
    exports = definitions(joined)
    assert sorted(exports)==['EXPORTS', 'external_function', 'external_name']
    expected = [(name, 'joined.obj') for name in exports]
    expected.extend((name, LONG) for name in ('eight888', 'long_external_function',
                    'common_buffer', 'absolute', 'gnu_weak', 'weakdef'))
    assert inspect(read('/OBJECTS.A'))==([('joined.obj', joined), ('nosym.obj', files_to_add['/nosym.obj']),
            ('plain', b'plain'), (LONG, symbols)], expected)
    assert inspect(read('/LARGE.A'))==([('large.obj', files_to_add['/large.obj'])], [('large', 'large.obj')])
    print('PASS AMD64 COFF symbols, weak aliases, COMMON, absolute, auxiliaries, long names, Clink and 65536 relocations')
    assert inspect(read('/MERGE.A'))==([('unit.o', read('/UNIT.O')), ('weak.obj', weak),
            ('refs.obj', refs), ('defs.obj', defs)], [('archive_answer', 'unit.o')] + raw_names)
    assert read('/GO.BIN')[:8]==b'K64APP01'
    print('PASS mixed ELF64/COFF MRI library, move, map rebuild and KTCC execution')
    high_names = ['big_entry', 'high', 'upper', 'absval', 'common']
    assert inspect(read('/WIDE.A'))==([('wide.obj', wide)], [(s, 'wide.obj') for s in high_names])
    imp_names = [('big_entry', BIG_MEMBER)]
    for name, path in [('api_code', 'code.obj'), ('api_counter', 'data.obj'),
                       ('api_constant', 'const.obj'), ('ordinal_call', 'ord.obj'),
                       ('_with_prefix', 'np.obj'), ('_function@8', 'und.obj'), ('public_alias', 'as.obj')]:
        imp_names.append(('__imp_'+name, path))
        if path!='data.obj':
            imp_names.append((name, path))
    import_archive = read('/IMPORTS.A')
    assert inspect(import_archive)==(list(imports.items()), imp_names)
    for name, data in imports.items():
        assert read('/'+name.upper())==data
    assert inspect(read('/MIX2.A'))==(list(imports.items())[:2]+[('unit.o', read('/UNIT.O'))],
                                     imp_names[:3]+[('archive_answer', 'unit.o')])
    print('PASS 65536 BigObj sections, 32-bit COMDAT and symbol indices, CODE/DATA/CONST and five import name modes')
    for name in ('/safe.a', '/invalid.a'):
        assert read(name.upper())==files_to_add[name]
    print(f'PASS {len(bad)} malformed COFF inputs and invalid reindex leave writable archives intact')
    if clang:
        assert inspect(read('/CLANG.A'))==([('clang.obj', files_to_add['/clang.obj'])],
                [(name, 'clang.obj') for name in definitions(files_to_add['/clang.obj'])])
        print('PASS Clang MSVC object with COMMON and undefined symbols')
    if '/host.lib' in files_to_add:
        original = files_to_add['/host.lib']
        rebuilt = read('/HOST.LIB')
        assert inspect(rebuilt)==inspect(original)
        assert archive_map(rebuilt)==archive_map(original)
        print('PASS llvm-dlltool import archive reindexed with the same descriptor, IAT and thunk offsets')
    llvm_ar = os.getenv('K64_COFF_AR')
    if llvm_ar:
        for name, data in imports.items():
            (work/name).write_bytes(data)
        subprocess.run([llvm_ar, '--format=gnu', 'rcs', 'reference.a', *imports], cwd=work, check=True)
        reference = archive_map((work/'reference.a').read_bytes())
        assert [symbol for symbol, _ in reference]==[symbol for symbol, _ in imp_names]
        (work/'wide.obj').write_bytes(wide)
        subprocess.run([llvm_ar, '--format=gnu', 'rcs', 'high.a', 'wide.obj'], cwd=work, check=True)
        high = archive_map((work/'high.a').read_bytes())
        # GNU BFD suppresses undefined symbols even for SEARCH_ALIAS.
        # LLVM 18 indexes this extra alias in addition to its fallback.
        assert [name for name, _ in high if name!='weakref']==high_names
        print('PASS llvm-ar agrees on public, IAT and defined BigObj names in archive order')
    lld = os.getenv('K64_COFF_LLD')
    if lld:
        (work/'raw.a').write_bytes(raw)
        subprocess.run([lld, '/machine:x64', '/nodefaultlib', '/entry:external_function',
                        '/include:_EXPORTS', '/subsystem:console', '/out:test.exe', 'raw.a'],
                       cwd=work, check=True)
        assert (work/'test.exe').read_bytes()[:2]==b'MZ'
        print('PASS lld-link resolves archive references through the guest symbol directory')
        (work/'imports.a').write_bytes(import_archive)
        subprocess.run([lld, '/machine:x64', '/nodefaultlib', '/entry:big_entry', '/include:api_code',
                        '/include:__imp_api_counter', '/include:ordinal_call', '/subsystem:console',
                        '/out:import.exe', 'imports.a'], cwd=work, check=True)
        image = (work/'import.exe').read_bytes()
        assert image[:2]==b'MZ' and b'api.dll\0' in image and b'api_code\0' in image and b'api_counter\0' in image
        assert struct.pack('<Q', (1<<63)|37) in image
        print('PASS lld-link loads a BigObj entry and named, data and ordinal imports from the guest library')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ar-coff.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
