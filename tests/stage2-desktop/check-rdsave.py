#!/usr/bin/env python3
"""Export the live firmware image through RDsave to a different FAT32 disk."""
import argparse
from pathlib import Path
import runpy

h = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
ROOT = h['ROOT']


def check(art, target, source):
    d = h['Desktop'](art)
    rt = h['runtime']

    def message(f, label):
        ink, back = bytes.fromhex('141414'), bytes.fromhex('d4d0c8')
        expected = rt['glyph_line'](label, ink, back)
        width = 8 * len(label) * 3
        begin = 3 * ((200 + 24 + 93) * 1024 + 212)
        return all(f[begin + y*3072:begin + y*3072 + width] == expected[y*width:(y+1)*width]
                   for y in range(16))

    d.click(32, 754)
    d.click(96, 727)
    d.click(354+165, 307+134)
    d.move(680, 490)
    if source is None:
        d.wait('RDsave reports absence of a RAM image', lambda f: message(f, 'No firmware RAM disk loaded'))
        d.key('esc')
        print('PASS: END launches a separate RDsave window and explains disk-only boots')
        return
    # Check same-volume refusal and then restore the default path via Select.
    d.key('tab')
    for key in ('0', 'shift-semicolon', 'slash', 'x'):
        d.key(key)
    d.key('ret')
    d.wait('refuse a snapshot of itself', lambda f: message(f, 'Choose an external volume and file'))
    d.click(200+340,224+40)
    for key in ('1', 'shift-semicolon', 'slash', 'r', 'd', 'dot', 'i', 'm', 'g'):
        d.key(key)
    d.click(200+154,224+77)
    # The cursor tail covers two pixels of the status line after clicking Save.
    d.move(680, 490)
    d.wait('completed live RAM disk export', lambda f: message(f, 'RAM-drive saved successfully'),
           timeout=420, interval=1)
    fat = runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))['Fat32']
    payload = fat(target.read_bytes()).read('/RD.IMG')
    expected = source.read_bytes()
    if payload != expected:
        offset = next((i for i,(a,b) in enumerate(zip(payload, expected)) if a != b),
                      min(len(payload), len(expected)))
        raise ValueError(f'RAM image mismatch at {offset:#x}, sizes {len(payload)} / {len(expected)}')
    print(f'PASS: distinct FAT32 media, self-save rejection and {len(payload)} exact bytes')


if __name__ == '__main__':
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('art', type=Path)
    ap.add_argument('target', type=Path)
    ap.add_argument('source', type=Path, nargs='?')
    args = ap.parse_args()
    check(args.art, args.target, args.source)
