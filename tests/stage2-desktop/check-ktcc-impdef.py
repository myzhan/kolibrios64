#!/usr/bin/env python3
"""Build upstream tiny_impdef and the K64 port, then compare real exports."""
import argparse
import os
from pathlib import Path
import re
import runpy
import shutil
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']
SOURCE = SDK+'TINY_IMPDEF.C'
TOOL = '/PROGRAMS/IMPDEF.BIN'
STOCK = SDK+'IMPDEF/'
RECIPE = SDK+'BUILD/IMPDEF.RSP'
PRIVATE = ('TINY_IMPDEF.C', 'WINDOWS.H', 'MALLOC.H', 'IO.H')
LONG_NAME = b'export_'+b'x'*259


def fixture(wide):
    # Two named exports and one ordinal-only export. The strings live in
    # another section, with a different RVA-to-file offset adjustment.
    data = bytearray(0x600)
    data[:2] = b'MZ'
    struct.pack_into('<I', data, 60, 0x80)
    opt = 240 if wide else 224
    struct.pack_into('<4sHHIIIHH', data, 0x80, b'PE\0\0', 0x8664 if wide else 0x14c,
                     2, 0, 0, 0, opt, 0x2022 if wide else 0x2102)
    struct.pack_into('<H', data, 0x98, 0x20b if wide else 0x10b)
    struct.pack_into('<II', data, 0x98+32, 0x1000, 0x200)
    struct.pack_into('<II', data, 0x98+56, 0x3000, 0x200)
    struct.pack_into('<III', data, 0x98+opt-132, 16, 0x1000, 0x80)
    for i, name in enumerate((b'.edata', b'.text')):
        struct.pack_into('<8s8I', data, 0x98+opt+40*i, name, 0x200, (i+1)*0x1000,
                         0x200, (i+1)*0x200, 0, 0, 0, 0x60000020 if i else 0x40000040)
    struct.pack_into('<7I', data, 0x200+12, 0x1060, 1, 3, 2, 0x1030, 0x1040, 0x1050)
    struct.pack_into('<3I', data, 0x230, 0x2000, 0x2001, 0x2002)
    struct.pack_into('<2I', data, 0x240, 0x2010, 0x2030)
    struct.pack_into('<2H', data, 0x250, 2, 0)
    data[0x260:0x26b] = b'sample.dll\0'
    data[0x400:0x403] = b'\xc3'*3
    data[0x410:0x416] = b'Alpha\0'
    data[0x430:0x437] = b'_Sum@8\0'
    return data


def stock_fixture(wide):
    # The original parser calculates one RVA adjustment from .edata for
    # both the directory and its strings. Put the names in that section,
    # keeping the ordinal-only entry and reversed name ordinals. Cross
    # the original 256-byte realloc threshold even without libpng16.dll.
    data = fixture(wide)
    struct.pack_into('<2I', data, 0x240, 0x1070, 0x1080)
    struct.pack_into('<I', data, 0x98+(240 if wide else 224)-124, 0x200)
    data[0x270:0x276] = data[0x410:0x416]
    data[0x280:0x281+len(LONG_NAME)] = LONG_NAME+b'\0'
    return data


def llvm_names(path):
    reader = os.getenv('LLVM_READOBJ') or shutil.which('llvm-readobj')
    if not reader:
        reader = next(Path('/opt/homebrew/opt').glob('llvm*/bin/llvm-readobj'), None)
    if not reader:
        return None
    output = subprocess.check_output([reader, '--coff-exports', path])
    return sorted(re.findall(rb'^  Name: ([^\r\n]+)', output, re.M))


def check(work, bin_dir):
    paths = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    files = {k: paths[k] for k in (SOURCE, TOOL, '/LIB/BASE64.K64', '/LIB/UNICODE.K64',
                                    SDK+'LIB/UNICODE.DEF')}
    files[RECIPE] = paths[RECIPE]
    for name in PRIVATE:
        files[STOCK+name] = paths[STOCK+name]
    files['/x.c'] = HERE/'ktcc-shared-math.c'
    files['/client.c'] = HERE/'ktcc-shared-main.c'

    def add(name, data):
        path = work/name
        path.write_bytes(data)
        files['/'+name] = path

    add('stock32.dll', stock_fixture(False))
    add('stock64.dll', stock_fixture(True))
    add('small.dll', fixture(False))
    add('wide.dll', fixture(True))
    add('short.dll', fixture(False)[:0x430])
    for name, offset, value in [('many', 0x218, 0xffffffff), ('outside', 0x244, 0x2200),
                                ('ordinal', 0x250, 3), ('wrongcpu', 0x84, 0x2aa64)]:
        bad = fixture(False)
        struct.pack_into('<I', bad, offset, value)
        add(name+'.dll', bad)
    bad = fixture(True)
    bad[0x430:] = b'x'*(len(bad)-0x430)
    add('nonul.dll', bad)
    bad = bytearray((ROOT/paths['/LIB/BASE64.K64']).read_bytes())
    struct.pack_into('<I', bad, 36, 1)
    add('bad.k64', bad)

    commands, expected = [], []
    def run(command, status=0):
        commands.append(command)
        expected.append(status)

    run(f'-Werror {SOURCE} -o /tool.bin')
    run('!/tool.bin -v /small.dll')
    run('!'+TOOL+' -o /big.def /wide.dll')
    run('!/tool.bin /lib/base64.k64 -o /codec.def')
    run('-shared -DLARGE_MODULE -o /math.k64 /x.c -lunicode')
    run('!'+TOOL+' math.k64 -o /fresh.def')
    run('/client.c /fresh.def -o /client.bin')
    run('!/client.bin')
    # The invalid inputs must leave a previously generated writable .def alone.
    for name in ('many.dll', 'outside.dll', 'ordinal.dll', 'wrongcpu.dll', 'short.dll',
                 'nonul.dll', 'missing.dll', 'bad.k64'):
        run('!/tool.bin /'+name+' -o /big.def', 1)
    run('!/tool.bin /math.k64 -o /./MATH.K64', 1)
    run('!/tool.bin /small.dll -o', 1)
    run('!/tool.bin /small.dll /wide.dll', 1)
    run('!/tool.bin /small.dll -o /small.dll.def', 0)
    run('!/tool.bin /wide.dll -o /short.dll', 1)  # read-only image file
    # Build both single-machine versions from the very same original
    # source. Neither reads K64 modules or resolves cross-section strings.
    run('@'+RECIPE.lower()+' -MD -o /stock64.bin')
    run('@'+RECIPE.lower()+' -UTCC_TARGET_X86_64 -MD -o /stock32.bin')
    verbose = len(commands)
    run('!/stock64.bin -v /stock64.dll')
    run('!/stock32.bin /stock32.dll -o /i386.def')
    run('!'+TOOL+' /stock64.dll -o /native64.def')
    run('!/tool.bin /stock32.dll -o /native32.def')
    # Keep the original parser's restrictions separate from the native
    # port's checks above. A failed extraction must not truncate a .def.
    wrong = len(commands)
    run('!/stock64.bin /stock32.dll -o /stock64.def', 1)
    run('!/stock32.bin /stock64.dll -o /i386.def', 1)
    run('!/stock64.bin /wide.dll -o /stock64.def', 1)
    run('!/stock32.bin /small.dll -o /i386.def', 1)
    run('!/stock64.bin /missing.dll -o /stock64.def', 1)
    run('!/stock32.bin /stock32.dll -o', 1)
    reference = suite['REFERENCE'].resolve()
    upstream = reference/'source/win32/tools/tiny_impdef.c'
    if upstream.is_file():
        assert Path(files[STOCK+'TINY_IMPDEF.C']).read_bytes() == upstream.read_bytes()
    original = reference.parents[2]/'data/common/lib/libpng16.dll'
    if original.is_file():
        files['/libpng16.dll'] = original
        run('!/tool.bin /libpng16.dll')
        run('!/stock32.bin /libpng16.dll -o /stockpng.def')

    results = suite['run_batch'](work, bin_dir, files, commands)
    for command, status, (rc, output) in zip(commands, expected, results):
        assert rc == status, (command, rc, output[:512])
    assert results[1][1].splitlines() == [b'--> /small.dll', b'<-- small.def',
                                          b'2 symbol(s) found']
    assert results[7][1].splitlines() == [b'KTCC shared OK']
    assert results[verbose][1].splitlines() == [
        b'--> /stock64.dll', b'<-- stock64.def', b'2 symbol(s) found']
    for _, log in results[wrong:wrong+4]:
        assert b'could not get exported function names' in log, log
    assert b'no such file' in results[wrong+4][1]
    assert b'Usage: tiny_impdef' in results[wrong+5][1]
    volume = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    assert volume.read('/STOCK32.BIN') != volume.read('/STOCK64.BIN')
    for bits, dest in [('32', 'I386'), ('64', 'STOCK64')]:
        exe = '/STOCK'+bits
        assert volume.read(exe+'.BIN').startswith(b'K64APP01')
        deps = volume.read(exe+'.D').upper().split()
        for name in PRIVATE:
            assert (STOCK+name).encode() in deps, (name, deps)
        assert SOURCE.encode() not in deps
        name = 'stock'+bits+'.dll'
        expected_def = b'LIBRARY '+name.encode()+b'\n\nEXPORTS\nAlpha\n'+LONG_NAME+b'\n'
        assert volume.read('/'+dest+'.DEF') == volume.read('/NATIVE'+bits+'.DEF') == expected_def
        names = llvm_names(work/name)
        if names is not None:
            assert names == [b'Alpha', LONG_NAME], names
    print('PASS original tiny_impdef, PE32/PE32+, long exports, ordinal filtering and machine selection')
    module = volume.read('/MATH.K64')
    size, _, rw, span = struct.unpack_from('<4I',module,8)
    assert size == len(module) and size-rw >= 98305 and span-size >= 2 << 20
    exports = runpy.run_path(str(ROOT/'tools/gen-ktcc-defs.py'))['exports']
    assert exports(module) == [b'advance', b'balance']
    print('PASS large initialized module and 2 MiB BSS, host and guest import definitions')
    for source, dest in [('small', 'SMALL'), ('wide', 'BIG')]:
        data = volume.read('/'+dest+'.DEF')
        assert data == b'LIBRARY '+source.encode()+b'.dll\n\nEXPORTS\nAlpha\n_Sum@8\n', data
        names = llvm_names(work/(source+'.dll'))
        if names is not None:
            assert names == [b'Alpha', b'_Sum@8'], names
    assert volume.read('/SMALL.DLL.DEF') == volume.read('/SMALL.DEF')
    assert volume.read('/SHORT.DLL') == (work/'short.dll').read_bytes()
    assert volume.read('/MATH.K64').startswith(b'K64LIB03')
    assert volume.read('/CODEC.DEF').splitlines() == [
        b'LIBRARY /lib/base64.k64', b'', b'EXPORTS', b'base64_encode', b'base64_decode']
    rows = volume.read('/FRESH.DEF').splitlines()
    assert rows[:3] == [b'LIBRARY /math.k64', b'', b'EXPORTS'] and sorted(rows[3:]) == [
        b'advance', b'balance'], rows
    if original.is_file():
        assert volume.read('/STOCKPNG.DEF') == volume.read('/LIBPNG16.DEF')
        lines = volume.read('/LIBPNG16.DEF').splitlines()
        assert lines[:3] == [b'LIBRARY libpng16.dll', b'', b'EXPORTS']
        assert {b'png_create_read_struct', b'png_get_image_width', b'png_read_image'} <= set(lines[3:])
        names = llvm_names(original)
        if names is not None:
            assert sorted(lines[3:]) == names
        print('PASS upstream libpng16.dll,', len(lines)-3, 'named exports')
    print('PASS tiny_impdef', len(commands), 'guest commands, PE32/PE32+, K64LIB02/03 and relink')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-impdef.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
