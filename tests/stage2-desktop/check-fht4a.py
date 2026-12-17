#!/usr/bin/env python3
"""Compare the native Hartley routine with a direct transform and run its demo."""
import argparse
import ctypes
import math
from pathlib import Path
import random
import runpy
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))
AC97SND = runpy.run_path(str(HERE / 'check-ac97snd.py'))
MATCH = AC97SND['mp3info']['matches']
ROOT = HW['REPO']


def verify_transform(art):
    library = art / 'transform.so'
    subprocess.run(['cc', '-shared', '-fPIC', str(ROOT / 'user/fht4a/transform.c'),
                    '-o', str(library)], check=True)
    transform = ctypes.CDLL(str(library)).hartley16
    transform.argtypes = (ctypes.POINTER(ctypes.c_double),)
    transform.restype = None
    rng = random.Random(64)
    cases = [[float(j == i) for j in range(16)] for i in range(16)]
    cases += [[rng.uniform(-512, 512) for _ in range(16)] for _ in range(16)]
    cases += [[512 * 2**(-i/16) * math.cos(2.5*i/16) for i in range(16)]]
    for values in cases:
        data = (ctypes.c_double * 16)(*values)
        transform(data)
        for k, value in enumerate(data):
            expected = sum(x * (math.cos(math.tau * k*n/16) + math.sin(math.tau * k*n/16))
                           for n, x in enumerate(values))
            assert math.isclose(value, expected, rel_tol=1e-12, abs_tol=1e-9), (k, value, expected)


def check(art, bin_dir):
    verify_transform(art)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    serial = art / 'serial.log'
    with HW['machine'](art, bin_dir, disk, serial=f'file:{serial}'):
        ui = DESKTOP['Desktop'](art)
        ui.wait('boot', lambda _: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
        AC97SND['run_command'](ui, 'term --exec /programs/fht4a.bin')

        def report(frame, label, offsets):
            ink, back = bytes.fromhex('e9edf2'), bytes.fromhex('10171f')
            return any(MATCH(frame, x + offset * 8, top + row * 16, label, ink, back)
                       for x, top in ((204, 234), (332, 354)) for row in range(17)
                       for offset in offsets)

        ui.wait('FHT timing', lambda frame: report(frame, 'TSC cycles <- fht time (16 samples)', range(2, 21)))
        ui.wait('native result validated', lambda frame: report(frame, '[Program exited] Status 0', (0,)))
    print('PASS: 16-point Hartley coefficient checks and native timing report')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-fht4a.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve())
