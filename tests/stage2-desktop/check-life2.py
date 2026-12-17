#!/usr/bin/env python3
"""Check Life2 pattern import, simulation and the native canvas."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

image = runpy.run_path(str(Path(__file__).with_name('check-virtdisk.py')))
desktop = image['desktop']
root = image['ROOT']


def prepare(disk):
    builder = image['builder']
    manifest = fixture_manifest(builder, root / 'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as work:
        block = Path(work) / 'block.lif'
        block.write_bytes(b'#Life 1.05\r\n#N\r\n#P -2 -2\r\n**\r\n**\r\n')
        blinker = Path(work) / 'blink.lif'
        blinker.write_bytes(b'#LifeBin 2.0\n\x03\0\x03\0\x03\0\0\0')
        manifest['/BLOCK.LIF'] = block
        manifest['/BLINK.LIF'] = blinker
        disk.write_bytes(builder['build_image'](manifest=manifest)[0])


def check(art, disk):
    ui = image['ImageDesktop'](art)
    title = 'Open a program'
    glyphs = desktop['runtime']['glyph_line'](title, bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
    width = len(title) * 24

    def run_dialog(rgb):
        for x, y in ((214, 252), (342, 372)):
            start = 3*(1024*y+x)
            if all(rgb[start+j*3072:start+j*3072+width] == glyphs[j*width:(j+1)*width]
                   for j in range(16)):
                return x, y
        return None

    ui.key('meta_l-r')
    x, y = ui.wait('Run dialog', run_dialog)
    command = '/kolibrios/demos/life2 /block.lif'
    ui.type_line(command)
    ui.text('original Life2 path and pattern argument', x+2, y+73, command, 'e9edf2', '263b4c')
    ui.key('ret')

    def cells(live, dead):
        points = live + dead
        expected = ((255,255,255),)*len(live) + ((0,0,0),)*len(dead)
        return lambda rgb: desktop['pixels'](rgb, points) == expected

    block = [(298,272), (299,272), (298,273), (299,273)]
    ui.wait('CRLF Life pattern with signed block origin', cells(block, [(300,272),(299,274)]))
    ui.keys('g', 'm', 'c')
    ui.wait('clear and show toolbar', cells([], [(300,284),(300,285),(298,282)]))
    line = [(299,284),(300,284),(301,284)]
    upright = [(300,283),(300,284),(300,285)]
    for point in line:
        ui.click(*point)
    ui.move(580,320)
    ui.wait('horizontal blinker drawn', cells(line, [(300,283),(300,285)]))
    ui.key('spc')
    ui.wait('one generation rotates the blinker', cells(upright, [(299,284),(301,284)]))
    ui.key('spc')
    ui.wait('two generations restore the blinker', cells(line, [(300,283),(300,285)]))

    ui.key('c')
    ui.key('o')

    def picker_line(frame, value, x, y, fg, bg):
        text = desktop['runtime']['glyph_line'](value, bytes.fromhex(fg), bytes.fromhex(bg))
        n = len(value) * 24
        start = 3*(1024*y+x)
        return all(frame[start+j*3072:start+j*3072+n] == text[j*n:(j+1)*n] for j in range(16))

    starts = ((192,224), (320,344))
    ui.wait('native file picker', lambda rgb: any(
        picker_line(rgb, 'F3 Preview', x+12, y+281, 'acbccd', '182532') for x,y in starts))
    volume = image['Fat32'](disk.read_bytes())
    entries = [entry for entry in volume.root() if entry.is_dir or entry.name.lower().endswith(('.lif','.bmp'))]
    index = next(i for i, entry in enumerate(entries) if entry.name == 'BLINK.LIF')
    ui.keys(*(['right'] * (index//11)), *(['down'] * (index%11)))
    ui.wait('filtered LifeBin selection', lambda rgb: any(
        picker_line(rgb, 'BLINK.LIF', x+76, y+41+(index%11)*20, 'e9edf2', '304b65') for x,y in starts))
    ui.key('ret')
    ui.wait('filtered picker imports LifeBin blinker', cells(line, [(300,283),(300,285)]))

    ui.key('esc')
    ui.wait('Life2 window closed', lambda frame: not cells(line, [(300,283),(300,285)])(frame))
    print('PASS Life2 original path, Life 1.05 and LifeBin imports, editing and Conway single-step')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('path', type=Path)
    parser.add_argument('disk', type=Path, nargs='?')
    parser.add_argument('--prepare', action='store_true')
    args = parser.parse_args()
    if args.prepare:
        prepare(args.path.resolve())
    else:
        check(args.path.resolve(), args.disk.resolve())
