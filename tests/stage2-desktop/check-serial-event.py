#!/usr/bin/env python3
"""Check SYS_WAIT_EVENT serial RX ownership, wakeup, purge and queue lifetime."""
import argparse
import os
from pathlib import Path
import runpy
import socket
import subprocess
import tempfile
import time

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
FAT = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))


def check(work, bin_dir, usb):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = work / 'probe.bin'
    port = 5 if usb else 2
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", f'-iPROBE_COM = {port}',
                    HERE / 'serial-event-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk = work / 'test.img'
    disk.write_bytes(builder['build_image'](manifest={'/PROGRAMS/RUN.BIN': probe})[0])
    guest = work / 'guest'
    serial = guest / 'serial.log'
    devices = ['virtio-blk-pci,drive=desktop']
    if usb:
        devices.extend(('qemu-xhci,id=xhci', 'usb-serial,chardev=peer,bus=xhci.0,always-plugged=on'))
    else:
        devices.append('isa-serial,chardev=peer,index=1')

    def booted(_):
        log = serial.read_text() if serial.exists() else ''
        return 'K64-FOUNDATION-OK' in log and (not usb or 'vid=0403 pid=6001' in log)

    def stage(wanted):
        deadline = time.monotonic() + 20
        mark = b''
        while time.monotonic() < deadline:
            try:
                mark = FAT['Fat32'](disk.read_bytes()).read('/STAGE.TXT')
                if mark == wanted:
                    return
                if mark and mark not in (b'A', b'B', b'C', b'D'):
                    raise ValueError(f'COM{port} failed at {mark!r}, waiting for {wanted!r}')
            except FAT['Fat32Error']:
                pass
            time.sleep(0.1)
        raise ValueError(f'COM{port} timed out at {mark!r}, waiting for {wanted!r}')

    with socket.socket() as listener:
        listener.bind(('127.0.0.1', 0))
        listener.listen()
        listener.settimeout(10)
        dev = f'socket,id=peer,host=127.0.0.1,port={listener.getsockname()[1]}'
        with HW['machine'](guest, bin_dir, serial=f'file:{serial}', cpus=2,
                           devices=devices, chardevs=(dev,),
                           drives=(f'if=none,id=desktop,format=raw,file={disk}',)):
            with listener.accept()[0] as peer:
                HW['wait_frame'](guest, 'boot', booted)
                HW['wait_desktop'](guest)
                Desktop(guest).key('meta_l-r')
                for label in (b'A', b'B', b'C', b'D'):
                    stage(label)
                    time.sleep(0.1)  # let the owner enter its blocking wait
                    peer.sendall(label.lower())
                stage(b'P')
    print(f'PASS COM{port} serial RX wakeup, read, isolation, purge, close and process exit')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--usb', action='store_true', help='test COM5 USB FTDI instead of COM2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-serial-event.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve(), args.usb)
