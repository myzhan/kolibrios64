#!/usr/bin/env python3
"""Boot ESkin through the shipped launcher with real KIV and KPCK input."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile
import zlib

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
PACKED = runpy.run_path(str(HERE/'check-packed-skin.py'))
SETUP = PACKED['SETUP']
ROOT = PACKED['ROOT']
pixel = PACKED['pixel']
red = bytes.fromhex('bb2233')
green = bytes.fromhex('22cc55')


def png():
    def chunk(tag, contents):
        return (struct.pack('>I', len(contents)) + tag + contents
                + struct.pack('>I', zlib.crc32(tag + contents)))
    return (b'\x89PNG\r\n\x1a\n'
            + chunk(b'IHDR', struct.pack('>IIBBBBB', 2, 2, 8, 2, 0, 0, 0))
            + chunk(b'IDAT', zlib.compress((b'\0'+red+green)*2))
            + chunk(b'IEND', b''))


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    source = (ROOT/'kernel/desktop/assets/areasq.skn').read_bytes()
    for name, data in [('PACK.SKN', PACKED['pack'](source, 1)[0]), ('HOME.PNG', png())]:
        path = work/name
        path.write_bytes(data)
        manifest['/SYS/'+name] = path
    ini = work/'system.ini'
    manifest['/SETTINGS/SYSTEM.INI'] = ini
    disk = work/'desktop.img'
    for mode, param, expected in [
            ('tile', br'\T__/sys/home.png', (red, green, red)),
            ('stretch', br'\S__/sys/home.png', (red, red, green)),
            ('missing', br'\T__/sys/absent.png', None)]:
        ini.write_bytes(b'[style]\r\nbg_program=/sys/media/kiv\r\nbg_param=' + param
                        + b'\r\nskin=/sys/pack.skn\r\nbuttons_gradient=1\r\n')
        disk.write_bytes(builder['build_image'](manifest=manifest)[0])
        with SETUP['machine'](work/mode, bin_dir, disk) as ui:
            def colors(frame):
                return tuple(pixel(frame, x, 600) for x in (300, 301, 700))
            if expected:
                ui.wait(mode, lambda f: colors(f) == expected)
            PACKED['launch'](ui, '/programs/checkbox.bin')
            ui.wait('AreaSq from compressed boot skin', lambda f:
                    pixel(f, 95, 30) == bytes.fromhex('3e3635') and
                    (colors(f) == expected if expected else all(c not in (red, green) for c in colors(f))))
            if mode == 'tile':
                ui.key('esc')
                PACKED['launch'](ui, 'kiv /sys/home.png')
                ui.key('w')
                ui.wait('KIV changes tile to stretch', lambda f: colors(f) == (red, red, green))
                ui.key('esc')
                volume = SETUP['FAT'](disk.read_bytes(), long_names=True)
                saved = volume.read('/SETTINGS/SYSTEM.INI')
                assert saved == ini.read_bytes().replace(br'\T__', br'\S__'), saved
                PACKED['launch'](ui, 'palitra')
                ui.wait('Palitra', lambda f: pixel(f, 282, 250) == b'\xff'*3)
                ui.click(410, 458)
                ui.wait('Palitra gradient', lambda f: pixel(f, 0, 0) == bytes(3))
        volume = SETUP['FAT'](disk.read_bytes(), long_names=True)
        saved = volume.read('/SETTINGS/SYSTEM.INI')
        if mode == 'tile':
            assert saved == ini.read_bytes().replace(b'/sys/media/kiv', b'').replace(param, b''), saved
        else:
            assert saved == ini.read_bytes()
        print('PASS ESkin', mode, 'and packed startup skin')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-eskin-test.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())
