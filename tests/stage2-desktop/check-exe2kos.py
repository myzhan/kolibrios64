#!/usr/bin/env python3
"""Compile EXE2KOS on K64, inspect MENUET01 and execute converted PE32+ code."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
FP = '/KOLIBRIOS/DEVELOP/FP/'
NATIVE = '/KOLIBRIOS/DEVELOP/XDPASCAL/NATIVE/'
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))


def pe(code, native):
    assert len(code) <= 512
    image = bytearray(0x600)
    image[:2] = b'MZ'
    struct.pack_into('<I', image, 60, 0x80)
    size = 240 if native else 224
    struct.pack_into('<4sHHIIIHH', image, 0x80, b'PE', 0x8664 if native else 0x14c,
                     3, 0, 0, 0, size, 0x22 if native else 0x102)
    opt = 0x98
    data = 0x200000 if native else 0x3000
    struct.pack_into('<Hxx5I', image, opt, 0x20b if native else 0x10b,
                     512, 512, 4096, 0x1000, 0x1000)
    if native:
        struct.pack_into('<Q', image, opt+24, 0x100400000)
    else:
        struct.pack_into('<II', image, opt+24, data, 0x10000)
    struct.pack_into('<II', image, opt+32, 4096, 512)
    struct.pack_into('<II', image, opt+56, data+8192, 512)
    struct.pack_into('<H', image, opt+68, 1)
    struct.pack_into('<I', image, opt+72, 8192)
    struct.pack_into('<I', image, opt+size-132, 16)
    # Unsorted sections, virtual tail beyond raw bytes, and a pure BSS.
    for i, section in enumerate(((b'.data', 4096, data, 512, 1024, 0xc0000040),
                                 (b'.bss', 4096, data+4096, 0, 0, 0xc0000080),
                                 (b'.text', len(code), 4096, 512, 512, 0x60000020))):
        struct.pack_into('<8s4I12xI', image, opt+size+i*40, *section)
    image[512:512+len(code)] = code
    image[1024:1037] = b'?64 EXE2KOS!\n'
    return image


def samples(work):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    code = work / 'text.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'exe2kos-native.asm', code],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    native = pe(code.read_bytes(), True)
    original = pe(b'\x31\xc0\xcd\x40', False)
    cases = {'32.exe': original, '64.exe': native, 'short.exe': native[:500]}
    for name, offset, value in (('imports', 0x98+120, 4096), ('base', 0x98+28, 0),
                                ('machine', 0x84, 0x0003aa64), ('range', 0x98+240+20, 0xfffffff0),
                                ('entry', 0x98+16, 0x200000), ('rw', 0x98+240+12, 0x1000),
                                ('overlap', 0x98+240+52, 0x200000)):
        invalid = native.copy()
        struct.pack_into('<I', invalid, offset, value)
        cases[name+'.exe'] = invalid
    return cases


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {name: files[name] for name in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN',
                '/PROGRAMS/XDPKC.BIN', FP+'BIN/START64.BIN', '/PROGRAMS/EXE2KOS.BIN')}
    manifest['/E.PAS'] = files[FP+'UTILS/EXE2KOS/EXE2KOS.PAS']
    manifest['/X.KEX'] = files[NATIVE+'X64.KEX']
    for unit in ('SYSTEM.PAS', 'STARTUP.BIN'):
        manifest['/UNITS/'+unit] = files[NATIVE+'UNITS/'+unit]
    cases = samples(work)
    for name, payload in cases.items():
        path = work / name
        path.write_bytes(payload)
        manifest['/'+name] = path
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False,
                                           writable_paths=('/64.EXE',))[0])
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)

        def execute(command, message, status=0):
            print(command, flush=True)
            run(command)
            line(message)
            line(f'[Program exited] Status {status}')
            ui.key('esc')

        execute('term --exec /x.kex /e.pas /p.kex', 'Complete. Code size:')
        execute('xdpkc -o /c.kex /e.pas', 'XDPK: /c.kex')
        execute('term --exec /programs/exe2kos.bin', 'exe2kos <exe input file> [kos output file]')
        execute('term --exec /programs/exe2kos.bin /32.exe', 'Converting')
        for name in ('p', 'c'):
            command = 'term --exec /'+name+'.kex'
            execute(command+' /32.exe /'+name+'.kos', 'Converting')
            execute(command+' /64.exe /'+name+'64.kex', 'Converting')
            execute('term --exec /'+name+'64.kex', 'K64 EXE2KOS!')
            execute(command+' /64.exe /64.EXE', 'Cannot convert a file onto itself.', 1)
        for name in list(cases)[2:]:
            execute('term --exec /programs/exe2kos.bin /'+name+' /p.kos', 'Invalid or unsupported PE image.', 1)
    fs = ktcc['Fat32'](disk.read_bytes(), long_names=True)
    assert fs.read('/P.KEX') == fs.read('/PROGRAMS/EXE2KOS.BIN') != fs.read('/C.KEX')
    for name, payload in cases.items():
        assert fs.read('/'+name) == payload
    expected = bytearray(0x13200)
    struct.pack_into('<8s7I', expected, 0, b'MENUET01', 1, 0x11000, len(expected),
                     0x17400, 0x17400, 0x15000, 0x15200)
    expected[0x11000:0x11200] = cases['32.exe'][512:1024]
    expected[0x13000:] = cases['32.exe'][1024:]
    assert fs.read('/32') == fs.read('/P.KOS') == fs.read('/C.KOS') == expected
    converted = fs.read('/P64.KEX')
    assert converted == fs.read('/C64.KEX')
    assert struct.unpack_from('<3I', converted, 24) == (4096, 4608, 2)
    assert converted[4096:4608] == cases['64.exe'][512:1024]
    assert converted[4640:] == cases['64.exe'][1024:]
    print('PASS EXE2KOS two Pascal compilers, PE32 layout, native execution and rejected inputs')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-exe2kos.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
