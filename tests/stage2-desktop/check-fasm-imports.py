#!/usr/bin/env python3
"""Check native FASM's cross-assembled KolibriOS COFF exports and application imports."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

HERE = Path(__file__).resolve().parent
defs = runpy.run_path(str(HERE/'check-fasm-predefines.py'))
cli, suite, ROOT, FASM, programs = (defs[k] for k in ('cli', 'suite', 'ROOT', 'FASM', 'programs'))
SOURCES = {
    'unicode': 'develop/libraries/libunicode/libunicode.asm',
    'console': 'develop/libraries/libunicode/examples/console.asm',
    'testcon': 'develop/libraries/console_coff/examples/testcon.asm',
    'eskin': 'system/eskin/eskin.asm',
    'sprintf': 'develop/ktcc/libc.obj/samples/fasm/sprintf_test.asm',
}
HEADERS = ('macros.inc', 'kglobals.inc', 'proc32.inc', 'dll.inc', 'KOSfuncs.inc')


def u32(data, offset):
    return struct.unpack_from('<I', data, offset)[0]


def string(data, offset):
    assert 0 < offset < len(data) and offset % 4 == 0
    return data[offset:data.index(b'\0', offset)].decode('ascii')


def exports(data):
    # Verify the addresses are relocatable after the loader moves .flat.
    machine, sections, _, syms, count, optional = struct.unpack_from('<HHIIIH', data)
    assert (machine, sections, count, optional) == (0x14c, 1, 2, 0)
    assert data[20:28] == b'.flat\0\0\0'
    size, raw, reloc, _, nreloc = struct.unpack_from('<IIIIH', data, 36)
    assert raw+size <= reloc and nreloc == 6 and reloc+10*nreloc <= syms
    code = data[raw:raw+size]
    assert data[syms:syms+8] == b'EXPORTS\0'
    table = u32(data, syms+8)
    assert struct.unpack_from('<HHBB', data, syms+12) == (1, 0, 2, 0)
    assert data[syms+18:syms+26] == b'.flat\0\0\0'
    assert struct.unpack_from('<IHHBB', data, syms+26) == (0, 1, 0, 3, 0)
    for i in range(nreloc):
        assert struct.unpack_from('<IIH', data, reloc+i*10) == (table+i*4, 1, 6)
    result = {}
    for i in range(3):
        name, addr = struct.unpack_from('<II', code, table+i*8)
        assert addr < table and code[addr:addr+4] == bytes.fromhex('5589e553')
        result[string(code, name)] = addr
    assert u32(code, table+24) == 0 and len(set(result.values())) == 3
    assert list(result) == ['utf8.count_codepoints', 'utf8.count_graphemes', 'utf8.is_valid_char']
    return result


def imports(data, specs, version=1, start_skip=0):
    magic, version_in, entry, image, memory, stack, params, path = struct.unpack_from('<8s7I', data)
    assert (magic, version_in, params, path) == (b'MENUET01', version, 0, 0)
    assert entry < len(data) <= image <= memory == stack
    if version == 2:
        assert entry == 48 and data[36:44] == b'KX\0\0\x40\0\0\0'
        table = u32(data, 44)
    else:
        # Manual load uses "push table; call dll.Load". Check its target,
        # the import_table argument at [ebp+8] and the library directory.
        at = entry+start_skip
        assert data[at] == 0x68 and data[at+5] == 0xe8
        table = u32(data, at+1)
        assert at+10+struct.unpack_from('<i', data, at+6)[0] == 36
        assert data[36:42] == bytes.fromhex('5589e58b7508')
        assert b'/sys/lib/\0' in data[36:entry]
    assert entry < table < len(data)
    calls = {}
    for i, (library, names) in enumerate(specs):
        slots, filename = struct.unpack_from('<II', data, table+i*8)
        assert string(data, filename) == library and slots % 4 == 0
        for j, name in enumerate(names):
            slot = slots+4*j
            assert string(data, u32(data, slot)) == name
            opcode = b'\xff\x15'+struct.pack('<I', slot)
            assert opcode in data[entry:table], name
            calls[name] = opcode
        assert u32(data, slots+4*len(names)) == 0
    assert u32(data, table+len(specs)*8) == 0
    return calls


def check(work, bin_dir, tools, require):
    files = cli['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    sdk = {'/PROGRAMS/'+s for s in HEADERS}
    extra = {k: path for k, path in files.items() if k in ('/FASM', '/PROGRAMS/FASM.BIN')
             or k.startswith('/FASM/') or k in sdk}
    if tools:
        extra['/PROGRAMS/FASM.BIN'] = tools/'fasm.bin'
        for name in HEADERS:
            for prefix in ('/FASM/', '/PROGRAMS/'):
                extra[prefix+name] = tools/name
    for name in HEADERS:
        assert (ROOT/extra['/PROGRAMS/'+name]).read_bytes() == (ROOT/extra['/FASM/'+name]).read_bytes()

    def add(name, data):
        path = work/name
        path.write_bytes(data)
        extra['/'+name] = path

    add('abi.asm', b"""use32
include 'proc32.inc'
include 'macros.inc'
include 'dll.inc'
invoke target
cinvoke target, 'ABCD', 123
stdcall noargs
proc noargs
    ret
endp
target dd 0
// db 55
    //do not assemble these words
db 84/2, 'x//y'
""")
    add('bad.asm', b"include 'macros.inc'\nlibrary missing,'missing.obj'\n")
    add('slash.asm', b"db 1 // invalid_expression\n")
    add('tables.asm', b"""use32
include 'macros.inc'
library one,'one.obj',two,'two.obj'
import one,unused,'unused'
import two,fn,'function'
call [fn]
export fn,'dispatch'
""")
    cases = [('abi', '/abi.asm', 0), ('abi', '/bad.asm', 2),
             ('abi', '/slash.asm', 2), ('tables', '/tables.asm', 0)]
    missing = [programs/p for p in SOURCES.values() if not (programs/p).is_file()]
    if missing and require:
        raise FileNotFoundError(missing)
    if not missing:
        for name, source in SOURCES.items():
            extra['/PROGRAMS/'+source] = programs/source
            cases.append((name, '/PROGRAMS/'+source, 0))
    cmds = [FASM+source+' /'+name for name, source, _ in cases]
    results = suite['run_batch'](work, bin_dir, extra, cmds, memory=256)
    for cmd, (_, _, want), (rc, log) in zip(cmds, cases, results, strict=True):
        assert rc == want, (cmd, want, rc, log[:800])
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert read('/abi') == bytes.fromhex('ff151c000000 6a7b 6841424344 ff151c000000 83c408 '
                                         'e800000000 c3 00000000 2a')+b'x//y'
    data = read('/tables')
    one, n1, two, n2, end = struct.unpack_from('<5I', data)
    assert (string(data, n1), string(data, n2), end) == ('one.obj', 'two.obj', 0)
    assert b'unused' not in data and u32(data, one) == u32(data, two+4) == 0
    assert string(data, u32(data, two)) == 'function'
    call = data.index(b'\xff\x15'+struct.pack('<I', two))
    export, address, end = struct.unpack_from('<3I', data, call+6)
    assert (string(data, export), address, end) == ('dispatch', two, 0)
    print('PASS procedure ABI, blank arguments, forward and unused imports, exports, // comments and error preservation')
    if missing:
        print('SKIP upstream project inputs unavailable')
        return

    library = exports(read('/unicode'))
    con = ['con_init', 'con_write_asciiz', 'con_exit']
    console = read('/console')
    calls = imports(console, [('console.obj', con+['con_printf']),
                              ('/cd1/1/libunicode.obj', list(library)[:2])])
    assert console.count(calls['con_printf']+bytes.fromhex('83c408')) == 6
    for name in list(library)[:2]:
        assert console.count(calls[name]) == 3
    testcon = read('/testcon')
    imports(testcon, [('console.obj', con)])
    assert b'con_gets\0' not in testcon and b'START\0' not in testcon
    eskin = read('/eskin')
    imports(eskin, [('libini.obj', ['ini_get_str', 'ini_get_int'])], version=38, start_skip=12)
    assert b'/sys/settings/system.ini\0' in eskin and eskin.count(b'\x8f\x05') == 2
    sprintf = read('/sprintf')
    calls = imports(sprintf, [('libc.obj', ['sprintf', 'strcmp', 'strlen', 'puts'])], version=2)
    for name, nargs in [('sprintf', 7), ('strcmp', 2), ('strlen', 1), ('puts', 1)]:
        assert calls[name]+bytes([0x83, 0xc4, 4*nargs]) in sprintf
    print('PASS original libunicode i386 COFF exports and DIR32 relocations match console imports')
    print('PASS original testcon and eskin manual DLL loading, KTCC sprintf KX autoload and C stack cleanup')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--tools', type=Path, help='private directory containing fasm.bin and SDK headers')
    parser.add_argument('--require-upstream', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-fasm-imports.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.tools.resolve() if args.tools else None,
              args.require_upstream)
