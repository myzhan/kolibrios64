#!/usr/bin/env python3
"""Check configured idle launch, mouse dismissal, rearming and key dismissal."""
import argparse
from fixture_manifest import fixture_manifest
from pathlib import Path
import runpy
import tempfile
import time

helpers = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))


def prepare(disk):
    root = helpers['ROOT']
    builder = runpy.run_path(str(root / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, root / 'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as temp:
        config = Path(temp) / 'system.ini'
        config.write_bytes(b'[other]\r\nprogram=missing\r\n[ScreenSaver]\r\n'
                           b'timeout=1\r\nprogram=/SYS/DEMOS/WEB\r\n')
        files['/SETTINGS/SYSTEM.INI'] = str(config)
        image, _ = builder['build_image'](manifest=files)
        disk.write_bytes(image)


def check(art):
    d = helpers['Desktop'](art)
    grid = [(x, y) for y in range(6, 768, 12) for x in range(6, 1024, 12)]
    asset = (helpers['ROOT'] / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    sample = [(60, 195), (550, 655), (350, 100)]
    base = tuple(tuple(asset[i:i+3][::-1]) for x, y in sample for i in [(1024*y+x)*4])
    desktop = lambda rgb: helpers['pixels'](rgb, sample) == base

    def web(rgb):
        return set(helpers['pixels'](rgb, grid)) == {(0, 0, 0), (255, 255, 255)}

    d.wait('desktop', desktop)
    # A short wait catches accidental immediate launch without relying on a
    # one-to-one mapping between emulated LAPIC time and host wall time.
    time.sleep(2)
    d.move(640, 330)
    d.wait('idle countdown on desktop', desktop)
    d.wait('Web following idle interval', web, timeout=110, interval=1)
    d.move(641, 330)
    d.wait('mouse movement alone wakes screen', desktop)
    d.wait('second idle launch', web, timeout=110, interval=1)
    d.key('a')
    d.wait('ordinary key wakes screen', desktop)
    print('PASS: original INI path, configured idle Web, mouse wake, rearm, keyboard wake')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('path', type=Path)
    parser.add_argument('--prepare', action='store_true')
    args = parser.parse_args()
    (prepare if args.prepare else check)(args.path.resolve())
