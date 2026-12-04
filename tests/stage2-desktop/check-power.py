#!/usr/bin/env python3
"""Exercise the original END artwork and a real guest-initiated ACPI transition."""
import argparse
from pathlib import Path
import runpy
import time
from PIL import Image

h = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))


def check(art, mode):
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

    open_dialog()
    d.click(354 + 215, 307 + 134)
    d.wait('Cancel returns to desktop', lambda f: h['pixels'](f, [(480, 370)]) ==
           (tuple(desktop[4*(1024*370+480):4*(1024*370+480)+3][::-1]),))
    open_dialog()
    if mode == 'reboot':
        d.key('ret')
    else:
        d.click(354 + 125, 307 + 71)
    deadline = time.monotonic() + 40
    while time.monotonic() < deadline:
        if mode == 'reboot':
            if (art / 'serial.log').read_bytes().count(b'K64-FOUNDATION-OK') >= 2:
                print('PASS: END cold reboot reached a second guest desktop')
                return
        elif 'shutdown' in monitor(art, 'info status').lower():
            print('PASS: END artwork, Cancel and guest ACPI poweroff')
            return
        time.sleep(.2)
    raise ValueError(f'guest {mode} did not complete')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    parser.add_argument('mode', choices=['reboot', 'poweroff'])
    args = parser.parse_args()
    check(args.art, args.mode)
