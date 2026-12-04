#!/usr/bin/env python3
"""Verify FAT32 mutation policy and staged commit across writable RAM and read-only USB."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile

here = Path(__file__).resolve().parent
hw = runpy.run_path(str(here/'check-hardware-boot.py'))
helpers = runpy.run_path(str(here/'demo-session.py'))
root = hw['REPO']
builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))


def check(bin_dir):
    with tempfile.TemporaryDirectory(prefix='kolibri-stream-media-') as tmp:
        art = Path(tmp)
        fork = Path(os.environ.get('FASM2_DIR',root.parent/'fasm2'))
        asm = os.environ.get('FASMG',fork/'build/fasm2-bootstrap/fasmg-macos-x64')
        probe = art/'probe.bin'
        subprocess.run([asm,"-iInclude 'fasm2.inc'",here/'stream-media.asm',probe],
                       env=dict(os.environ,INCLUDE=str(fork/'include')),check=True)
        ram = art/'ram.img'
        ram.write_bytes(builder['build_image'](34,{'/PROGRAMS/15.BIN':str(probe)})[0])
        src = art/'src.txt'
        src.write_bytes(b'USB!')
        usb = art/'usb.img'
        big = art/'big.bin'
        big.write_bytes(bytes((i+(i>>9))&255 for i in range(4099)))
        contents = builder['build_image'](34,{'/SRC.TXT':str(src),'/TREE/SUB/BIG.BIN':str(big)})[0]
        usb.write_bytes(contents)
        serial = art/'serial.log'
        drive = f'if=none,id=ro,format=raw,readonly=on,file={usb}'
        with hw['machine'](art,bin_dir,ram,memory=256,serial=f'file:{serial}',
                           drives=(drive,),devices=('qemu-xhci,id=xhci','usb-storage,drive=ro,bus=xhci.0')):
            hw['wait_frame'](art,'boot',lambda _:serial.exists() and b'K64-FOUNDATION-OK' in serial.read_bytes())
            d = helpers['Desktop'](art)
            d.click(986,560)
            d.click(986,560)
            def result(frame):
                color = helpers['pixels'](frame,[(420,410)])[0]
                if color[:2] == (202,0):
                    raise RuntimeError('native probe failed at assertion '+str(color[2]))
                return color == (39,145,90)
            d.wait('mixed volume ring-3 probe',result)
        if usb.read_bytes() != contents:
            raise ValueError('read-only USB disk was modified')
    print('PASS: read-only USB source, writable RAM, cross-volume copy and move, staged append, collision and commit-as with exact contents')


if __name__ == '__main__':
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    check(ap.parse_args().bin_dir.resolve())
