#!/usr/bin/env python3
"""Exercise Jpegview's file field, slideshow and wallpaper controls."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
JPEG = runpy.run_path(str(HERE / 'check-kiv-jpeg.py'))


def matches(frame, x, y, color):
    start = (y * 1024 + x) * 3
    return all(abs(a - b) <= 6 for a, b in zip(frame[start:start+3], color))


def check(work, bin_dir):
    run = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
    desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk, serial = work / 'desktop.img', work / 'serial.log'
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/JPEGVIEW.BIN', '/PROGRAMS/FILES.BIN')}
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = work / 'jprobe.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'jpegview-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    manifest['/PROGRAMS/JPROBE.BIN'] = probe
    samples = JPEG['fixtures']()
    baseline, progressive = (samples[name] for name in JPEG['FILES'][:2])
    for name, data in (('/SYS/JPEGVIEW.JPG', baseline), ('/P/A.JPG', baseline),
                       ('/P/B.TXT', b'unrelated'), ('/P/C.JPG', progressive[:50]),
                       ('/P/D.JPEG', progressive)):
        path = work / Path(name).name
        path.write_bytes(data)
        manifest[name] = path
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    red, green, blue, white = JPEG['PALETTE']
    with HW['machine'](work, bin_dir, disk, serial=f'file:{serial}'):
        ui = desktop(work)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        run(ui, 'jpegview')
        ui.wait('default file', lambda f: matches(f, 122, 146, red) and matches(f, 202, 226, white))
        ui.click(243, 390)
        for key in ('slash', 'p', 'slash', 'd', 'dot', 'j', 'p', 'e', 'g', 'ret'):
            ui.key(key)
        ui.wait('progressive via path', lambda f: matches(f, 122, 146, green))
        ui.click(125, 390)
        ui.wait('first slide', lambda f: matches(f, 122, 146, red))
        ui.wait('skip damaged and unrelated files', lambda f: matches(f, 122, 146, green))
        ui.click(470, 390)
        ui.wait('stretch wallpaper', lambda f: matches(f, 690, 150, red) and matches(f, 690, 520, blue))
        for state in (2, 0):
            HW['runtime']['monitor'](work, f'mouse_button {state}')
            time.sleep(.15)
        ui.wait('tile wallpaper', lambda f: matches(f, 690, 150, green) and matches(f, 690, 478, white))
        ui.key('esc')
        run(ui, 'jpegview /p/a.jpg')
        ui.wait('launch path', lambda f: matches(f, 122, 146, red) and matches(f, 202, 226, white))
        ui.key('f3')
        ui.wait('Open file', lambda f: any(HW['runtime']['caption_at'](f, 'Open file', x, y)
                                          for x, y in ((200, 204), (328, 324))))
        ui.key('esc')
        ui.key('esc')
        run(ui, 'jprobe')
        ui.wait('IPC dimensions and BGR', lambda f: matches(f, 690, 150, blue) and matches(f, 690, 478, blue))
    print('PASS JPEGVIEW IPC, path, picker, baseline, progressive, slideshow and stretch/tile wallpaper')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-jpegview-test-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
