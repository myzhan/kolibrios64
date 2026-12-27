#!/usr/bin/env python3
"""Build Pascal SPEDump with both guest compilers and inspect real terminal output."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
SOURCE = '/KOLIBRIOS/DEVELOP/SPEDUMP/SPEDUMP.PAS'
NATIVE = '/KOLIBRIOS/DEVELOP/XDPASCAL/NATIVE/'
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
spe = runpy.run_path(str(HERE / 'check-spedump.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {name: files[name] for name in
                ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/XDPK.BIN', SOURCE)}
    # Relocate the standalone Pascal backend with its adjacent units.
    manifest['/X.KEX'] = files[NATIVE + 'X64.KEX']
    for unit in ('SYSTEM.PAS', 'STARTUP.BIN'):
        manifest['/UNITS/' + unit] = files[NATIVE + 'UNITS/' + unit]
    valid = spe['stripped_pe']()
    # Exercise bit 31 in a displayed field on both Pascal integer models.
    struct.pack_into('<I', valid, 76, 0xc0000040)
    truncated = valid[:35]
    missing_nul = bytearray(valid)
    struct.pack_into('<I', missing_nul, 0x10c, 0x11ff)
    missing_nul[-1] = ord('x')
    overflow = bytearray(valid)
    struct.pack_into('<I', overflow, 0x158, 0xffffffff)
    fallback = bytearray(valid)
    struct.pack_into('<I', fallback, 0x100, 0)
    struct.pack_into('<I', fallback, 0x110, 0x10a0)
    struct.pack_into('<I', fallback, 0x2c, 0)
    samples = {'Good Sample.spe': valid, 'short.spe': truncated, 'badname.spe': missing_nul,
               'overflow.spe': overflow, 'fallback.spe': fallback}
    for name, blob in samples.items():
        path = work / name
        path.write_bytes(blob)
        manifest['/' + name] = path
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)

        def execute(command, message, status=0):
            run(command)
            line(message)
            line(f'[Program exited] Status {status}')
            ui.key('esc')

        def inspect(program):
            command = 'term --exec ' + program
            run(command + ' /good sample.spe')
            line('    write_object')
            line('  Name = OUT.SPE')
            line('[Program exited] Status 0')
            ui.key('pgup')
            line('    read_object')
            line('    Ordinal 2A')
            line('  Flags = C0000040')
            ui.key('pgup')
            line('  Name = SPE_DATA')
            ui.key('pgup')
            line('  AddressOfEntryPoint = 1000')
            ui.key('esc')
            for name in ('short', 'badname', 'overflow'):
                execute(command + ' /' + name + '.spe', 'File corrupted or invalid.', 1)
            execute(command + ' /fallback.spe', '    read_object')
            execute(command + ' /absent.spe', 'Could not read the file.', 1)
            execute(command, 'Usage: SPEDump [<file>]')
            print('PASS SPEDump', program, 'headers, imports, exports and malformed images', flush=True)

        execute('term --exec /x.kex ' + SOURCE.lower() + ' /p.kex', 'Complete. Code size:')
        execute('xdpk -o /c.kex ' + SOURCE.lower(), 'XDPK: /c.kex')
        inspect('/p.kex')
        inspect('/c.kex')
    fs = ktcc['Fat32'](disk.read_bytes(), long_names=True)
    native = fs.read('/P.KEX')
    via_c = fs.read('/C.KEX')
    assert native[:8] == via_c[:8] == b'K64APP01' and native != via_c
    assert native[40:2048] == fs.read('/UNITS/STARTUP.BIN')[40:]
    for name, blob in samples.items():
        assert fs.read('/' + name) == blob
    print('PASS X64 and XDPK builds and input preservation')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-spedump-pas.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
