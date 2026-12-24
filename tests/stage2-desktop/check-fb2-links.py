#!/usr/bin/env python3
"""Check FB2 browser arguments, visit history, wheel and zoom in a private VM."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
reader = runpy.run_path(str(HERE/'check-fb2read.py'))
root = reader['ROOT']
machine = runpy.run_path(str(HERE/'check-volume.py'))['machine']
run_command = runpy.run_path(str(HERE/'check-ac97snd.py'))['run_command']
monitor = reader['h']['runtime']['monitor']
pixels = reader['h']['pixels']
fat = runpy.run_path(str(root/'tests/stage2-fs/fat32_model.py'))
url = 'https://example.invalid/' + 'z'*140 + '?x=1&y=2'


def prepare(work):
    build = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files = fixture_manifest(build, root/'user/desktop-manifest.json')
    fork = Path(os.environ.get('FASM2_DIR',root.parent/'fasm2')).resolve()
    browser = work/'browser.bin'
    assembler = os.environ.get('FASMG')
    command = [assembler, "-iInclude 'fasm2.inc'"] if assembler else [fork/'fasm2']
    subprocess.run([*command, HERE/'fb2-browser.asm', browser], check=True,
                   env=dict(os.environ, INCLUDE=str(fork/'include')))
    files = {path: files[path] for path in ('/PROGRAMS/RUN.BIN','/PROGRAMS/FB2READ.BIN',
                                          '/SYS/FONTS/TAHOMA.KF')}
    files['/PROGRAMS/PROBE.BIN'] = browser
    ini = work/'reader.ini'
    ini.write_text('[Paths]\nbrowser=/PROGRAMS/PROBE.BIN\nhistory=/HIST.DAT\n')
    files['/SYS/SETTINGS/FB2READ.INI'] = ini
    book = work/'test.fb2'
    book.write_text('<FictionBook><body><p><a href="'+url.replace('&','&amp;')+'">Web</a></p>'
                    '<p><a href="file:///TEST.FB2">File</a></p>'
                    '<p><a href="http://example.invalid/&#10;">Bad</a></p>'
                    '<p><a href="#chapter">Jump</a></p>'
                    '<p><a href="#chapter">See also</a></p>'
                    + '<p>'+'W'*200+'</p>' + '<p>Line</p>'*24
                    + '<p id="chapter">Anchor</p>'+'<p>End</p>'*48+'</body></FictionBook>')
    files['/TEST.FB2'] = book
    disk = work/'disk.img'
    disk.write_bytes(build['build_image'](manifest=files,include_roms=False)[0])
    return disk


def check(ui,disk):
    def read(name):
        try:
            return fat['Fat32'](disk.read_bytes()).read(name)
        except fat['Fat32Error']:
            return None

    def glyph(ch, row=0, size=16, ink=(0,0,0)):
        _,height,solid,_ = reader['glyph'](ord(ch),size)
        points = [(241+x,109+row*(height+8)+y) for x,y in solid]
        return lambda frame: all(c==ink for c in pixels(frame,points))

    def click(row):
        ui.click(244,113+row*(reader['glyph'](65,16)[1]+8))
        ui.move(422,260)

    def launch():
        run_command(ui,'fb2read /test.fb2')
        ui.move(422,260)

    blue,visited = (0,0,255),(128,0,128)
    launch()
    ui.wait('unvisited external URL',glyph('W',ink=blue))
    click(1)
    click(2)
    assert read('/URL.TXT') is None
    click(0)
    ui.wait('browser argument',lambda _:read('/URL.TXT')==url.encode())
    ui.wait('visited web link',glyph('W',ink=visited))
    monitor(ui.art,'mouse_move 0 0 -1')
    ui.wait('wheel down three lines',glyph('J',ink=blue))
    monitor(ui.art,'mouse_move 0 0 1')
    ui.wait('wheel up',glyph('W',ink=visited))
    click(3)
    ui.wait('internal anchor',glyph('A'))
    ui.key('equal')
    ui.wait('zoom keeps chapter offset',glyph('A',size=18))
    ui.key('minus')
    ui.wait('zoom out',glyph('A'))
    ui.key('left')
    ui.wait('return to visited note',glyph('J',3,ink=visited))
    ui.wait('duplicate target visit',glyph('S',4,ink=visited))
    ui.key('esc')
    ui.wait('history',lambda _:read('/HIST.DAT'))
    history=read('/HIST.DAT')
    assert len(history)==608 and history[544:]==b'\x03'+bytes(62)+b'\x80'
    launch()
    ui.wait('restored internal and external visits',lambda f:
            glyph('W',ink=visited)(f) and glyph('J',3,ink=visited)(f))
    ui.key('esc')
    print('PASS FB2 browser, XML query, rejected links, wheel, reflow and visit history')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-fb2-',dir='/tmp') as folder:
        work=Path(folder)
        disk=prepare(work)
        with machine(work/'vm',args.bin_dir.resolve(),disk) as ui:
            check(ui,disk)
