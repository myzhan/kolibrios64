#!/usr/bin/env python3
"""Exercise the original driver catalog, live inventory and native package dispatch."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
SETUP = runpy.run_path(str(HERE/'check-setup.py'))
ROOT = SETUP['ROOT']


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    catalog = '/KOLIBRIOS/DRIVERS/DRVINF.INI'
    source = ROOT / manifest[catalog]
    ini = work/'drivers.ini'
    # A private fixture points to a harmless native UI so no driver is installed.
    ini.write_bytes(source.read_bytes()+b'\n[Legacy]\ninstall=/LEGACY.KEX\n'
                    b'[Native]\ninstall=/PROGRAMS/APPEAR.BIN\n')
    legacy = work/'legacy.kex'
    legacy.write_bytes(b'MENUET01'+bytes(64))
    manifest[catalog] = ini
    manifest['/LEGACY.KEX'] = legacy
    disk = work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])

    def label(x, y, text, ink='121212'):
        ui.wait(text, lambda f: SETUP['MATCH'](f, x, y, text, bytes.fromhex(ink), bytes.fromhex('f0f0f0')))

    with SETUP['machine'](work/'installer', bin_dir, disk) as ui:
        ui.click(990, 161)
        ui.click(990, 161)
        label(172, 264, 'Configuration')
        ui.click(294, 303)
        ui.move(900, 400)
        label(245, 244, 'CAUTION', 'b92234')
        ui.click(318, 364)
        label(535, 136, 'Video ATI KMS')
        label(491, 490, 'Native installer not packaged.')
        ui.key('down')
        label(535, 136, 'Video Intel i915')
        label(535, 156, 'ver 4.6.7-1')
        ui.click(536, 196)
        ui.wait('i915 Readme', lambda f: SETUP['MATCH'](f, 158, 150, 'readme.txt',
                                                        bytes(3), b'\xff'*3))
        ui.key('esc')
        label(535, 136, 'Video Intel i915')
        ui.click(418, 146)
        label(491, 200, 'Bound instances')
        ui.key('left')
        ui.key('end')
        ui.key('up')
        label(491, 490, 'Unsupported executable format.')
        ui.key('ret')
        label(535, 136, 'Legacy')
        ui.key('down')
        label(491, 490, 'Native installer available.')
        ui.key('ret')
        label(524, 160, 'Components Preview')
    print('PASS Driver Installer original metadata, inventory, legacy rejection and native dispatch')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-drvinst.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())
