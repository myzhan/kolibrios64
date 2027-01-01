#!/usr/bin/env python3
"""Check the Stripped PE parser and its native Terminal frontend."""

import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
suite = runpy.run_path(str(HERE / 'check-ktcc-upstream.py'))
setup, ktcc = suite['setup'], suite['ktcc']


def stripped_pe():
    data = bytearray(0x300)
    struct.pack_into('<HHIIBBBBIIIIBBH', data, 0, 0x4503, 0x102, 0x1000, 0x400000,
                     12, 8, 4, 0, 0x2000, 0x10000, 0x10000, 0x100, 3, 2, 1)
    struct.pack_into('<4I', data, 36, 0x1000, 40, 0x1040, 40)
    struct.pack_into('<8s5I', data, 52, b'SPE_DATA', 0x200, 0x1000, 0x200, 0x100, 0x40000040)
    struct.pack_into('<5I', data, 0x100, 0x10a0, 0, 0, 0x1080, 0x10d0)
    struct.pack_into('<IIHH7I', data, 0x140, 0, 0, 1, 0, 0x1090, 1, 1, 1,
                     0x10b4, 0x10b0, 0x10b8)
    data[0x180:0x189] = b'CORE.DLL\0'
    data[0x190:0x198] = b'OUT.SPE\0'
    struct.pack_into('<3I', data, 0x1a0, 0x10e0, 0x8000002a, 0)
    struct.pack_into('<IIH', data, 0x1b0, 0x10c0, 0x1000, 0)
    data[0x1c0:0x1cd] = b'write_object\0'
    struct.pack_into('<H', data, 0x1e0, 3)
    data[0x1e2:0x1ee] = b'read_object\0'
    return data


def check(art, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {k: files[k] for k in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN',
                                       '/PROGRAMS/SPEDUMP.BIN', '/KOLIBRIOS/DEVELOP/UTILS/SPEDUMP')}
    data = stripped_pe()
    # A single raw argument can contain two consecutive spaces and can
    # extend past the end of a normal XD Pascal String.
    long_name = '/' + 'ab' * 70 + '/' + 'cd' * 64 + '.spe'
    crossing = bytearray(data)
    struct.pack_into('<I', crossing, 36, 0)  # exports only
    for field in (44, 64, 0x14c, 0x160, 0x1b0):
        address = struct.unpack_from('<I', data, field)[0]
        struct.pack_into('<I', crossing, field, address + 0x7fffeff0)
    # A section mapped across two 64 KiB slices must remain contiguous.
    split = data[:0x100] + bytes(0xfef0) + data[0x100:]
    struct.pack_into('<I', split, 72, 0xfff0)
    samples = {'/Good Sample.spe': data, '/a  b.spe': split, long_name: crossing}
    errors = {f'/cut{i}.spe': data[:i] for i in (0, 35, 51, len(data) - 1)}
    bad_import = bytearray(data)
    struct.pack_into('<I', bad_import, 0x10c, 0x11ff)
    bad_import[-1] = ord('x')
    errors['/badname.spe'] = bad_import
    for file, pos, value in (('badexport', 0x158, 0xffffffff),
                             ('badoffset', 72, 0x80000000),
                             ('badsize', 68, 0xfffffffe),
                             ('shortdir', 40, 19),
                             ('badthunk', 0x100, 0x11fe)):
        sample = bytearray(data)
        struct.pack_into('<I', sample, pos, value)
        errors['/' + file + '.spe'] = sample
    for i, (name, blob) in enumerate({**samples, **errors}.items()):
        path = art / f'sample{i}'
        path.write_bytes(blob)
        manifest[name] = path
    # Keep the desktop path in this check. The direct batch console cannot
    # verify that a detached process hands itself off to Terminal.
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    vm = art / 'desktop'
    with setup['machine'](vm, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](vm, disk)
        run('spedump /good sample.spe')
        line('    write_object')
        line('[Program exited] Status 0')
        ui.key('pgup')
        line('    read_object')
        line('    Ordinal 2A')
        ui.key('esc')

        run('spedump /cut35.spe')
        line('File corrupted or invalid.')
        line('[Program exited] Status 1')

    # Capture the complete console output for large paths and malformed
    # inputs in one VM, without keyboard timing on hundreds of characters.
    cases = [('"/a  b.spe"', b'    write_object', 0),
             ('/a  b.spe', b'    write_object', 0),
             (long_name, b'    write_object', 0),
             ('', b'Usage: SPEDump [<file>]', 0),
             ('/missing.spe', b'Could not read the file.', 1)]
    cases.extend((name, b'File corrupted or invalid.', 1) for name in errors)
    commands = ['!/programs/spedump.bin ' + name for name, _, _ in cases]
    commands[0] = '!/kolibrios/develop/utils/spedump '+cases[0][0]
    results = suite['run_batch'](art, bin_dir, manifest, commands)
    for (name, expected, status), (code, output) in zip(cases, results):
        assert code == status and expected in output, (name, code, output)
    assert results[0] == results[1]
    assert b'Dump of "' + long_name.encode() + b'"' in results[2][1]
    fs = ktcc['Fat32']((art / 'disk.img').read_bytes(), long_names=True)
    for name, blob in {**samples, **errors}.items():
        assert fs.read(name) == blob
    print('PASS installed Pascal SPEDump, raw/quoted paths, cross-page data, high RVAs,',
          len(errors), 'malformed images and missing file')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-spedump.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve())
