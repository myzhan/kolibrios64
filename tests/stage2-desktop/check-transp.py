#!/usr/bin/env python3
"""Verify live window compositing, including maximized backdrop updates."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
image = runpy.run_path(str(HERE / 'check-virtdisk.py'))
desktop = image['desktop']
runtime = desktop['runtime']
root = image['ROOT']
A = (0x90,0x20,0x11)
B = (0x21,0x71,0x82)
MASK = 0x4e


def prepare(disk):
    builder = image['builder']
    manifest = fixture_manifest(builder, root / 'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as work:
        probe = Path(work) / 'cprobe.bin'
        fork = Path(os.environ.get('FASM2_DIR', root.parent / 'fasm2')).resolve()
        host = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
        subprocess.run([host, "-iInclude 'fasm2.inc'", HERE / 'window-composite-probe.asm', probe],
                       env={**os.environ, 'INCLUDE': str(fork / 'include')}, check=True)
        manifest['/PROGRAMS/CPROBE.BIN'] = probe
        disk.write_bytes(builder['build_image'](manifest=manifest)[0])


def check(art):
    ui = image['ImageDesktop'](art)
    title = 'Open a program'
    glyphs = runtime['glyph_line'](title, bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
    width = len(title) * 24

    def run_dialog(rgb):
        for x,y in ((214,252), (342,372)):
            offset = 3*(1024*y+x)
            if all(rgb[offset+j*3072:offset+j*3072+width] == glyphs[j*width:(j+1)*width]
                   for j in range(16)):
                return x,y
        return None

    def launch(path):
        ui.key('meta_l-r')
        x,y = ui.wait('Run dialog', run_dialog)
        ui.type_line(path)
        ui.text('Run command', x+2, y+73, path, 'e9edf2', '263b4c')
        ui.key('ret')

    def expect(label, *pairs):
        points, colors = zip(*pairs)
        ui.wait(label, lambda rgb: desktop['pixels'](rgb, points) == colors)

    def mask(rgb):
        return tuple(channel | MASK for channel in rgb)

    launch('cprobe')
    expect('opaque background and invalid mode rejected', ((180,220),A), ((400,280),A))
    launch('/demos/transp')
    expect('transparent client over opaque window', ((180,220),mask(A)), ((400,280),A))

    ui.move(950,440)
    expect('underlying repaint through transparent client', ((180,220),mask(B)), ((400,280),B))
    ui.move(750,440)
    expect('another repaint drops old RGB bits', ((180,220),mask(A)), ((400,280),A))

    ui.click(255,90)
    expect('maximized client retains lower layers', ((180,220),A), ((400,280),mask(A)))
    ui.move(950,440)
    expect('covered window repaints under maximized client', ((180,220),B), ((400,280),mask(B)))
    ui.click(989,9)
    expect('restore normal compositing', ((180,220),mask(B)), ((400,280),B))

    ui.move(145,92)
    runtime['monitor'](art, 'mouse_button 1')
    time.sleep(.15)
    ui.move(270,92)
    runtime['monitor'](art, 'mouse_button 0')
    expect('moved client uses the new backdrop', ((180,220),A), ((250,220),mask(A)))

    ui.key('esc')
    expect('closing removes the compositor effect', ((180,220),A), ((250,220),A))
    print('PASS Transparent tint, lower-window repaint, maximize, restore, drag and close')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('path', type=Path)
    parser.add_argument('--prepare', action='store_true')
    args = parser.parse_args()
    (prepare if args.prepare else check)(args.path.resolve())
