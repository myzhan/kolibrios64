#!/usr/bin/env python3
"""Exercise the original END artwork and a guest-initiated UEFI power transition."""
import argparse
from pathlib import Path
import runpy
import time
from PIL import Image

h = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))


def check(art, mode, shell=False):
    d = h['Desktop'](art)
    monitor = h['runtime']['monitor']
    image = (h['ROOT'] / 'user/end/end.raw').read_bytes()
    desktop = (h['ROOT'] / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    original = Image.frombytes('RGB', (254, 155), image, 'raw', 'BGR').tobytes()
    box = (354, 307, 608, 462)

    def client(frame):
        return Image.frombytes('RGB', (1024, 768), frame).crop(box).tobytes()

    def open_dialog():
        d.click(32, 754)
        d.click(96, 727)
        d.wait('complete stock power dialog', lambda frame: client(frame) == original)

    if shell:
        d.click(854, 160)
        d.click(854, 160)
        prompt = h['runtime']['glyph_line']('0:/> ', b'\xe9\xed\xf2', b'\x10\x17\x1f')
        d.wait('Terminal prompt', lambda frame: any(
            all(frame[3*(1024*(234+16*row+y)+204):3*(1024*(234+16*row+y)+244)] ==
                prompt[120*y:120*(y+1)] for y in range(16)) for row in range(17)))
        for key in ('reboot' if mode == 'reboot' else 'shutdown'):
            d.key(key)
        d.key('ret')
    else:
        open_dialog()
        d.click(354 + 215, 307 + 134)
        d.wait('Cancel returns to desktop', lambda f: h['pixels'](f, [(480, 370)]) ==
               (tuple(desktop[4*(1024*370+480):4*(1024*370+480)+3][::-1]),))
        open_dialog()
        if mode == 'reboot':
            d.key('ret')
        else:
            d.click(354 + 125, 307 + 71)
    wait_power(art, mode, 'Shell' if shell else 'END dialog')


def wait_power(art, mode, source):
    monitor = h['runtime']['monitor']
    deadline = time.monotonic() + 40
    while time.monotonic() < deadline:
        serial = (art / 'serial.log').read_bytes()
        if mode == 'reboot':
            complete = serial.count(b'K64-FOUNDATION-OK') >= 2
        elif 'shutdown' in monitor(art, 'info status').lower():
            complete = True
        else:
            complete = False
        if complete:
            if b'K64-POWER-EFI-RESET' not in serial or b'K64-POWER-EFI-RETURNED' in serial:
                raise ValueError(f'guest {mode} did not use UEFI ResetSystem')
            print(f'PASS: {source} guest UEFI {mode}')
            return
        time.sleep(.2)
    raise ValueError(f'guest {mode} did not complete')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    parser.add_argument('mode', choices=['reboot', 'poweroff'])
    parser.add_argument('--shell', action='store_true')
    args = parser.parse_args()
    check(args.art, args.mode, args.shell)
