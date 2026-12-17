#!/usr/bin/env python3
"""Test the original 30.3 named root binding and the SearchAP client."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
paths = runpy.run_path(str(HERE / 'check-path-encoding.py'))
ROOT = paths['ROOT']


def check(work, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    app = work / 'searchap.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", ROOT / 'user/searchap/searchap.asm', app],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    data = work / 'marker'
    data.write_bytes(b'ALIAS')
    probe = work / 'probe.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'directory-alias-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    build = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))['build_image']
    disk = work / 'desktop.img'
    usb = work / 'extra.img'
    usb.write_bytes(build(manifest={'/USB.TXT': data})[0])
    disk.write_bytes(build(manifest={
        '/PROGRAMS/RUN.BIN': probe,
        '/PROGRAMS/SEARCHAP.BIN': app,
        '/KOLIBRIOS/STOCK.TXT': data,
        '/My Tools/FILE.TXT': data,
    })[0])
    hw = paths['HW']
    fat = paths['FAT']
    guest = work / 'guest'
    serial = guest / 'serial.log'
    drives = (f'if=none,id=desktop,format=raw,file={disk}',
              f'if=none,id=usbdata,format=raw,file={usb},readonly=on')
    devices = ('virtio-blk-pci,drive=desktop', 'qemu-xhci,id=xhci',
               'usb-storage,id=addon,bus=xhci.0,port=3,drive=usbdata')

    def marker(expected):
        def check_status(_):
            try:
                status = fat['Fat32'](disk.read_bytes()).read('/RESULT.TXT')
            except fat['Fat32Error']:
                return False
            if status == expected:
                return True
            if status == b'R' or not status:
                return False
            raise ValueError(f'directory alias failed at stage {status!r}')
        return check_status

    with hw['machine'](guest, bin_dir, serial=f'file:{serial}', cpus=2, drives=drives,
                       devices=devices):
        hw['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        paths['Desktop'](guest).key('meta_l-r')
        hw['wait_frame'](guest, 'usb-bound', marker(b'R'))
        hw['monitor'](guest, 'device_del addon')
        hw['wait_frame'](guest, 'alias-rebound', marker(b'0'))
    volume = fat['Fat32'](disk.read_bytes(), long_names=True)
    assert volume.read('/My Tools/NEW.TXT') == b'OK'
    print('PASS 70.1/80.1 device root, 30.3 SearchAP named directory, USB detach, root collisions, CWD, case and component bounds')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-dir-alias.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve())
