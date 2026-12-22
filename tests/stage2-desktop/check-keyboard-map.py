#!/usr/bin/env python3
"""Check native keyboard table replacement with live PS/2 or USB events."""

import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile


HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
DEMO = runpy.run_path(str(HERE / 'demo-session.py'))


def check(art, bin_dir, usb):
    fork = Path(os.environ.get('FASM2_DIR', str(ROOT.parent / 'fasm2'))).resolve()
    assembler = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
    probe = art / 'kprobe.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'",
                    str(HERE / 'keyboard-map-probe.asm'), str(probe)],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = builder['load_manifest'](ROOT / 'user/desktop-manifest.json')
    manifest['/PROGRAMS/KPROBE.BIN'] = probe
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    guest = art / 'guest'
    serial = guest / 'serial.log'
    devices = ('qemu-xhci,id=xhci,p2=4,p3=4',
               'usb-kbd,bus=xhci.0,port=1,usb_version=1',
               'usb-mouse,bus=xhci.0,port=2,usb_version=1') if usb else ()
    machine = 'pc,i8042=off' if usb else 'pc'
    glyphs = [HW['glyph_line'](f'Exit status: {code}', b'\xe9\xed\xf2', b'\x10\x17\x1f')
              for code in range(7)]

    def exit_status(frame):
        for row in range(17):
            line = HW['crop'](frame, 204, 234 + row * 16, 14 * 8, 16)
            if line in glyphs:
                code = glyphs.index(line)
                if code:
                    raise ValueError(f'keyboard map probe failed at stage {code}')
                return True
        return False

    def ready(frame):
        exit_status(frame)
        return bytes.fromhex('9647cf') in HW['crop'](frame, 698, 338, 40, 20)

    with HW['machine'](guest, bin_dir, disk, serial=f'file:{serial}', cpus=2, memory=256,
                       machine=machine, devices=devices):
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        ui = DEMO['Desktop'](guest)
        ui.click(854, 160)
        ui.click(854, 160)
        special = {' ': 'spc', '/': 'slash', '.': 'dot'}
        for char in 'run /programs/kprobe.bin':
            ui.key(special.get(char, char))
        ui.key('ret')
        HW['wait_frame'](guest, 'keyboard-map-ready', ready)
        for key in ('a', 'shift-a', 'alt-a', 'alt-b', 'caps_lock', 'a',
                    'shift-a', 'caps_lock', 'ctrl-a', 'alt_r-a', 'a', 'semicolon', 'a',
                    'shift-f6', 'ctrl_r-f6', 'meta_l-f6', 'meta_r-f6', 'f6'):
            ui.key(key)
        HW['wait_frame'](guest, 'keyboard-map-exit', exit_status)
    print(f'PASS ({"USB" if usb else "PS/2"}): get, set, reset, modifier planes, queued Unicode, modifier snapshots, raw key codes and CP866 paste')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--usb', action='store_true')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-kmap.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve(), options.usb)
