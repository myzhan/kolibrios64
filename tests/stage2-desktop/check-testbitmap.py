#!/usr/bin/env python3
"""Verify the SDK's XBM conversion, pitch and clipped SDL blits in QEMU."""
import argparse
from pathlib import Path
import re
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
tools = runpy.run_path(str(HERE/'check-cmm-tools.py'))
setup = tools['setup']
ROOT = setup['ROOT']
X, Y = 192, 248
W, H = 640, 480


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN','/PROGRAMS/TESTBITMAP.BIN')}
    disk = work/'test.img'
    disk.write_bytes(builder['build_image'](40, manifest, include_roms=False)[0])
    source = (ROOT/'user/testbitmap/picture.xbm').read_text()
    bitmap = bytes(int(n,16) for n in re.findall(r'0x[0-9a-fA-F]+', source))
    assert len(bitmap) == 128
    expected = bytearray().join(bytes([y*255//H])*(3*W) for y in range(H))

    def matches(frame):
        for row in range(H):
            i = (X+(Y+row)*1024)*3
            if frame[i:i+W*3] != expected[row*W*3:(row+1)*W*3]:
                return False
        return True

    with setup['machine'](work/'guest', bin_dir, disk) as ui:
        tools['launch'](ui, 'testbitmap')
        ui.wait('640x480 gradient', matches)
        for x,y in ((316,232), (326,247), (5,7), (636,475)):
            ui.click(X+x,Y+y)
            ui.move(900,640)
            # XBM stores its leftmost pixel in bit zero. Check all bytes
            # of the display, including previously stamped areas.
            for j in range(32):
                for i in range(32):
                    dx,dy = x+i-16,y+j-16
                    if 0 <= dx < W and 0 <= dy < H:
                        ink = bitmap[j*4+i//8] & (1<<(i%8))
                        index = (dy*W+dx)*3
                        expected[index:index+3] = bytes(3) if ink else b'\xff'*3
            ui.wait(f'XBM centered at {x},{y}', matches)
        ui.key('a')
        ui.wait('testbitmap closed', lambda frame: not matches(frame))
    print('PASS SDL bitmap gradient, 1-bit XBM, overlap, partial updates and edge clipping')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-testbitmap-', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
