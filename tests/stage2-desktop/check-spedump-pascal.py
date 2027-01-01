#!/usr/bin/env python3
"""Build Pascal SPEDump with both guest compilers and inspect real terminal output."""
import argparse
from pathlib import Path
import runpy
import struct
import sys
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
SOURCE = '/KOLIBRIOS/DEVELOP/SPEDUMP/SPEDUMP.PAS'
NATIVE = '/KOLIBRIOS/DEVELOP/XDPASCAL/NATIVE/'
spe = runpy.run_path(str(HERE / 'check-spedump.py'))
suite = spe['suite']
builder = suite['builder']


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {name: files[name] for name in
                ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/XDPKC.BIN', SOURCE)}
    # Compile the installed entry with the same guest backend as the portable
    # example and compare the whole native image before its launch trampoline.
    sys.path.insert(0, str(ROOT / 'tools'))
    try:
        source = runpy.run_path(str(ROOT / 'tools/gen-spedump.py'))['native_source']()
    finally:
        sys.path.pop(0)
    (work / 'native.pas').write_bytes(source)
    manifest['/N.PAS'] = work / 'native.pas'
    manifest['/PROGRAMS/SPEDUMP.BIN'] = files['/PROGRAMS/SPEDUMP.BIN']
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
    commands = ['!/x.kex ' + SOURCE.lower() + ' /p.kex',
                '!/programs/xdpkc.bin -o /c.kex ' + SOURCE.lower(),
                '!/x.kex /n.pas /n.kex']
    programs = ('/p.kex', '/c.kex', '/programs/spedump.bin')
    cases = [('/good sample.spe', 0, b'    write_object'),
             ('/short.spe', 1, b'File corrupted or invalid.'),
             ('/badname.spe', 1, b'File corrupted or invalid.'),
             ('/overflow.spe', 1, b'File corrupted or invalid.'),
             ('/fallback.spe', 0, b'    read_object'),
             ('/absent.spe', 1, b'Could not read the file.'),
             ('', 0, b'Usage: SPEDump [<file>]')]
    commands.extend('!' + program + ' ' + arg for arg, _, _ in cases for program in programs)
    results = suite['run_batch'](work, bin_dir, manifest, commands)
    for (code, output), message in zip(results[:3],
                                       (b'Complete. Code size:', b'XDPK: /c.kex', b'Complete. Code size:')):
        assert code == 0 and message in output, (code, output)
    for i, (arg, expected, message) in enumerate(cases):
        rows = results[3 + i * 3:6 + i * 3]
        code, output = rows[0]
        assert code == expected and message in output, (arg, code, output)
        assert rows[0] == rows[1] == rows[2], (arg, rows)
    for field in (b'AddressOfEntryPoint = 1000', b'Name = SPE_DATA', b'Flags = C0000040',
                  b'Name = CORE.DLL', b'    read_object', b'    Ordinal 2A', b'Name = OUT.SPE'):
        assert field in results[3][1], field
    print('PASS identical reports from native Pascal, XDPK and the installed program')
    fs = suite['fat']['Fat32']((work / 'disk.img').read_bytes(), long_names=True)
    native = fs.read('/P.KEX')
    via_c = fs.read('/C.KEX')
    assert native[:8] == via_c[:8] == b'K64APP01' and native != via_c
    assert native[40:2048] == fs.read('/UNITS/STARTUP.BIN')[40:]
    installed = fs.read('/PROGRAMS/SPEDUMP.BIN')
    rebuilt = fs.read('/N.KEX')
    assert installed[:12] == rebuilt[:12] and installed[16:len(rebuilt)] == rebuilt[16:]
    assert struct.unpack_from('<I', installed, 12)[0] == len(rebuilt) < len(installed)
    print('PASS guest XD Pascal exactly reproduced the installed Pascal payload')
    for name, blob in samples.items():
        assert fs.read('/' + name) == blob
    print('PASS X64 and XDPK builds and input preservation')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-spedump-pas.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
