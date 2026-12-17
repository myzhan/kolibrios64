#!/usr/bin/env python3
"""Check System Monitor, scheduler totals and mounted volume space in QEMU."""

import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile
import time


HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']


def check(work, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = work / 'sysprobe.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'sysmon-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = builder['load_manifest'](os.environ.get('K64_TEST_DESKTOP_MANIFEST', ROOT / 'user/desktop-manifest.json'))
    manifest['/PROGRAMS/SYSPROBE.BIN'] = probe
    disk = work / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    ext = work / 'ext4.img'
    ext.write_bytes(runpy.run_path(str(HERE / 'check-ext.py'))['make_ext'](True)[0])
    exfat = work / 'exfat.img'
    runpy.run_path(str(HERE / 'check-exfat.py'))['bitmap_disk'](exfat, cycle=False)
    drives = (f'if=none,id=ext4,format=raw,file={ext}',
              f'if=none,id=exfat,format=raw,file={exfat}')
    devices = ('virtio-blk-pci,drive=ext4', 'virtio-blk-pci,drive=exfat')
    guest = work / 'guest'
    serial = guest / 'serial.log'

    def text(frame, x, y, value, background='f0f0f0'):
        expected = HW['glyph_line'](value, bytes.fromhex('121212'), bytes.fromhex(background))
        return HW['crop'](frame, x, y, len(value)*8, 16) == expected

    def wait(label, predicate):
        HW['wait_frame'](guest, label, predicate)

    with HW['machine'](guest, bin_dir, disk, cpus=2, serial=f'file:{serial}', drives=drives, devices=devices):
        wait('boot', lambda _: serial.is_file() and 'K64-SMP-APP-OK' in serial.read_text())
        ui = DESKTOP(guest)
        ui.click(990, 161)
        ui.click(990, 161)
        wait('system-panel', lambda f: text(f, 424, 229, 'KolibriOS System Panel', 'dce0e7'))
        ui.key('pgdn')
        wait('monitoring', lambda f: text(f, 172, 306, 'Monitoring'))
        ui.click(319, 346)
        wait('sysmon', lambda f: text(f, 180, 136, 'Process'))
        wait('disk-capacity', lambda f: any(text(f, 484, 355, f'System disk: {n} MB free of 33 MB')
                                             for n in range(34)))
        wait('secondary-volumes', lambda f:
             text(f, 484, 414, 'Disk 1: 0 MB free of 0 MB') and
             text(f, 484, 463, 'Disk 2: 127 MB free of 128 MB'))
        ui.key('spc')
        wait('compact', lambda f: text(f, 180, 136, 'Process') and not text(f, 484, 355, 'System disk: '))
        ui.key('spc')
        wait('expanded', lambda f: text(f, 484, 355, 'System disk: '))
        ui.move(245, 180)
        HW['monitor'](guest, 'mouse_button 2')
        time.sleep(.15)
        HW['monitor'](guest, 'mouse_button 0')
        title = HW['glyph_line']('Thread Info', bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
        wait('thread-info', lambda f: any(HW['crop'](f, x+16, y+16, 88, 16) == title
                                          for x, y in ((192, 224), (320, 344), (256, 284), (384, 404))))
        ui.key('esc')
        wait('return-to-monitor', lambda f: text(f, 484, 355, 'System disk: '))
        ui.key('esc')
        ui.key('esc')

        ui.click(854, 160)
        ui.click(854, 160)
        special = {' ': 'spc', '/': 'slash', '.': 'dot'}
        for key in 'run /programs/sysprobe.bin':
            ui.key(special.get(key, key))
        ui.key('ret')
        statuses = [HW['glyph_line'](f'Exit status: {status}', b'\xe9\xed\xf2', b'\x10\x17\x1f')
                    for status in range(5)]

        def passed(frame):
            for row in range(17):
                pixels = HW['crop'](frame, 204, 234 + 16*row, 8*14, 16)
                if pixels in statuses:
                    status = statuses.index(pixels)
                    if status:
                        raise ValueError(f'System Monitor probe failed at stage {status}')
                    return True
            return False

        wait('syscall-probe', passed)
    print('PASS: System Monitor, scheduler cycles, FAT32 allocation and reclamation, EXT and exFAT volume meters')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-sysmon.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve())
