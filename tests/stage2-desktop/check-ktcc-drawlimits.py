#!/usr/bin/env python3
"""Check KTCC logical bounds and uncovered pixels on a fixed QEMU scanout."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, builder, setup = (suite[name] for name in ('ROOT', 'builder', 'setup'))
hw = runpy.run_path(str(HERE/'check-hardware-boot.py'))


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    apps = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or p in apps}
    manifest['/L.C'] = HERE/'ktcc-drawlimits.c'
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work/'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = suite['ktcc']['compiler_session'](art, disk)
        run('tcc -Werror -o /l.bin /l.c')
        line('TCC: /l.bin')
        line('[Program exited] Status 0')
        ui.key('esc')
        run('/l.bin')
        ui.wait('Bounds', lambda f: setup['RUNTIME']['caption_at'](f, 'Bounds', 108, 104, True))

        def scanout(ppm, clipped):
            width, height, pixels = hw['runtime']['parse_ppm'](ppm)
            if (width, height) != (2048, 1536):
                return False

            def rgb(x, y):
                i = (y*width + x)*3
                return pixels[i:i+3]

            if clipped:
                return (rgb(170, 180) == bytes.fromhex('148b4d') and
                        rgb(852, 200) != bytes(3) and rgb(853, 200) == bytes(3) and
                        rgb(490, 536) != bytes(3) and rgb(490, 537) == bytes(3) and
                        not any(pixels[537*width*3:]))
            return rgb(170, 180) == bytes.fromhex('de8f24') and rgb(1400, 1111) != bytes(3)

        for name, clipped in [('clipped', True), ('restored', False)]:
            ui.key('n')
            try:
                hw['wait_frame'](art, name, lambda ppm: scanout(ppm, clipped))
            except ValueError:
                fs = suite['fat']['Fat32'](disk.read_bytes(), long_names=True)
                if any(e.name.upper() == 'FAIL.DAT' for e in fs.readdir('/')):
                    line_no = int.from_bytes(fs.read('/FAIL.DAT'), 'little')
                    raise AssertionError(f'ktcc-drawlimits.c failed on line {line_no}')
                raise
        ui.key('n')
        print('PASS KTCC 18.24 logical canvas, pointer clamp, black margins and physical mode retention')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-limits.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
