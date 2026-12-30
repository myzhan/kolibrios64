#!/usr/bin/env python3
"""Exercise the original thread example through the desktop in QEMU."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']


def check(work, bin_dir):
    run = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
    desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
    font = (ROOT / 'kernel/desktop/assets/classic-font.raw').read_bytes()
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk, serial = work / 'desktop.img', work / 'serial.log'
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    path = '/KOLIBRIOS/DEVELOP/EXAMPLES/THREAD'
    files = {name: manifest[name] for name in ('/PROGRAMS/RUN.BIN', path)}
    disk.write_bytes(builder['build_image'](manifest=files)[0])

    def pattern(text):
        return [bool(font[ord(c)*9+j] & (1 << i)) for j in range(9) for c in text for i in range(6)]

    lines = ['THIS EXAMPLE CREATES THREADS BY RUNNING', 'THE SAME CODE MULTIPLE TIMES. ALL WE',
             'NEED IS A NEW STACK FOR EACH THREAD.', 'ALL THREADS SHARE THE SAME MEMORY.']
    expected = b''.join(bytes.fromhex('224466' if bit else 'ffffff')
                        for s in lines for bit in pattern(s.ljust(40)) + [False]*240)
    label = pattern('CREATE NEW THREAD')

    def origin(index):
        return 10 + 16*index

    def front(frame, index):
        pos = origin(index)
        block = HW['crop'](frame, pos+20, pos+34, 240, 40)
        if block != expected:
            return False
        button = HW['crop'](frame, pos+32, pos+94, 6*17, 9)
        return all((button[n*3:n*3+3] == bytes.fromhex('224466')) == bit for n, bit in enumerate(label))

    def visible(index):
        HW['wait_frame'](work, f'window-{index}', lambda frame: front(frame, index))

    def create(index):
        pos = origin(index)
        ui.click(pos+78, pos+97)
        ui.move(pos+274, pos+114)
        visible(index+1)

    def close(index):
        pos = origin(index)
        ui.click(pos+278, pos+9)

    with HW['machine'](work, bin_dir, disk, cpus=2, memory=256, serial=f'file:{serial}'):
        HW['wait_frame'](work, 'boot', lambda _:
                         serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
        ui = desktop(work)
        run(ui, path.lower())
        visible(0)
        ui.key('esc')  # Key events are deliberately ignored.
        for i in range(15):
            create(i)
        # The worker pool is full, but another process must still get a
        # primary window. Closing it should restore the 16th window.
        run(ui, path.lower())
        visible(0)
        close(0)
        visible(15)
        close(15)
        visible(14)
        # A free kernel thread slot must not reset the example's lifetime cap.
        pos = origin(14)
        ui.click(pos+78, pos+97)
        ui.move(pos+274, pos+114)
        visible(14)
        for i in range(14, 0, -1):
            close(i)
            visible(i-1)
        close(0)
        HW['wait_frame'](work, 'last-main', lambda f: not front(f, 0))

        def strip(frame):
            return HW['crop'](frame, 100, 10, 120, 16)

        background = strip(HW['capture'](work, name='background.ppm'))
        # Close the first title bar via its exposed 16 px strip. Worker 1
        # must still own a window and be able to start a new worker itself.
        run(ui, path.lower())
        visible(0)
        create(0)
        close(0)
        HW['wait_frame'](work, 'primary-withdrawn', lambda f: strip(f) == background and front(f, 1))
        create(1)
        close(2)
        visible(1)
        close(1)
        HW['wait_frame'](work, 'last-worker', lambda f: not front(f, 1) and not front(f, 0))


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-thread.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
    print('PASS /KOLIBRIOS/DEVELOP/EXAMPLES/THREAD, 16 distinct windows, lifetime cap and independent close order')
