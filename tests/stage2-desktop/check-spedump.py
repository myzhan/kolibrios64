#!/usr/bin/env python3
"""Check the Stripped PE parser and its native Terminal frontend."""

import argparse
import ctypes
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))
AC97SND = runpy.run_path(str(HERE / 'check-ac97snd.py'))
MATCH = AC97SND['mp3info']['matches']
ROOT = HW['REPO']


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


def check_parser(art, data):
    sink = art / 'sink.c'
    sink.write_text(
        '#include <stddef.h>\n#include <string.h>\n'
        'static char output[8192]; static size_t used;\n'
        'const char *report(void) { return output; }\n'
        'void reset(void) { used = 0; output[0] = 0; }\n'
        'int spe_write(const char *s, size_t n) {\n'
        '    if (n >= sizeof(output) - used) return -1;\n'
        '    memcpy(output + used, s, n); used += n; output[used] = 0; return (int)n;\n'
        '}\n'
    )
    shared = art / 'spedump.so'
    subprocess.run(['cc', '-shared', '-fPIC', '-Wall', '-Wextra', '-Werror',
                    ROOT / 'user/spedump/spedump.c', sink, '-o', shared], check=True)
    native = ctypes.CDLL(str(shared))
    native.spe_dump.argtypes = (ctypes.c_char_p, ctypes.c_size_t)
    native.spe_dump.restype = ctypes.c_int
    native.report.restype = ctypes.c_char_p

    def report(blob):
        native.reset()
        status = native.spe_dump(bytes(blob), len(blob))
        return status, native.report().decode('ascii')

    status, output = report(data)
    assert status == 0
    for expected in ('AddressOfEntryPoint = 1000', 'Name = SPE_DATA', 'Name = CORE.DLL',
                     'read_object', 'Ordinal 2A', 'Name = OUT.SPE', 'write_object'):
        assert expected in output, output
    for length in (0, 35, 51, len(data) - 1):
        assert report(data[:length])[0] == 1, length

    bad_import = bytearray(data)
    struct.pack_into('<I', bad_import, 0x10c, 0x11ff)
    bad_import[-1] = ord('x')
    assert report(bad_import)[0] == 1, 'unterminated import name'
    bad_export = bytearray(data)
    struct.pack_into('<I', bad_export, 0x158, 0xffffffff)
    assert report(bad_export)[0] == 1, 'export name table outside the file'


def check(art, bin_dir):
    data = stripped_pe()
    check_parser(art, data)
    sample = art / 'sample.spe'
    sample.write_bytes(data)
    truncated = art / 'short.spe'
    truncated.write_bytes(data[:35])
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    files['/Good Sample.spe'] = sample
    files['/SHORT.SPE'] = truncated
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=files)[0])
    serial = art / 'serial.log'

    def report(label, indent=0):
        ink, back = bytes.fromhex('e9edf2'), bytes.fromhex('10171f')
        return lambda frame: any(MATCH(frame, x + indent * 8, y + row * 16, label, ink, back)
                                 for x, y in ((204, 234), (332, 354)) for row in range(17))

    with HW['machine'](art, bin_dir, disk, serial=f'file:{serial}'):
        ui = DESKTOP['Desktop'](art)
        ui.wait('boot', lambda _: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
        AC97SND['run_command'](ui, 'spedump /good sample.spe')
        ui.wait('native export name', report('write_object', 4))
        ui.wait('successful exit status', report('[Program exited] Status 0'))
        ui.key('pgup')
        ui.wait('native import name', report('read_object', 4))
        ui.wait('native ordinal import', report('Ordinal 2A', 4))
        ui.key('esc')
        AC97SND['run_command'](ui, 'spedump /short.spe')
        ui.wait('native malformed file error', report('File corrupted or invalid.'))
        ui.wait('failed exit status', report('[Program exited] Status 1'))
    print('PASS: SPEDump file and section headers, name and ordinal imports, exports and malformed input')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-spedump.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve())
