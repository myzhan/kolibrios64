#!/usr/bin/env python3
"""Check the original TextEdit palettes, extension mappings, toolbar and storage."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
demo = runpy.run_path(str(HERE / 'demo-session.py'))
fat = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))
FONT = (ROOT / 'user/charsets/fonts/Unicode-8x16.raw').read_bytes()


def launch(ui, name):
    ui.click(32, 754)
    ui.click(100, 699)
    for ch in name:
        ui.key({'/':'slash', ' ':'spc', '.':'dot', '_':'shift-minus'}.get(ch, ch))
    ui.key('ret')


def glyphs(ui, col, value, ink, paper='000000'):
    x, y = 199 + 8*col, 171
    colors = (tuple(bytes.fromhex(paper)), tuple(bytes.fromhex(ink)))
    def check(frame):
        return all(demo['pixels'](frame, [(x+i*8+c, y+r)])[0] ==
                   colors[(FONT[ord(ch)*16+r] >> c) & 1]
                   for i,ch in enumerate(value) for r in range(16) for c in range(8))
    ui.wait(value + ' in ' + ink, check)


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk, serial = work / 'desktop.img', work / 'serial.log'
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p:v for p,v in files.items() if p.startswith('/KOLIBRIOS/UTILS/TEDIT/')
                or p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/T_EDIT.BIN', '/PROGRAMS/CEDIT.BIN')}
    config = '/KOLIBRIOS/UTILS/TEDIT/T_EDIT.INI'
    custom = work / 'custom.ini'
    custom.write_bytes(Path(manifest[config]).read_bytes() + b'\nsyntax_8=ini.syn\next_8=cfg\n')
    manifest[config] = custom
    for name, text in [('A.ASM', ' mov eax,1 ; example'), ('B.CFG', ' [Options]'),
                       ('C.HTML', ' <body> <custom>'), ('D.CPP', ' int n; // test')]:
        path = work / name
        path.write_bytes((text+'\r\n').encode())
        manifest['/'+name] = path
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False,
                                            writable_paths=('/A.ASM',))[0])
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    with HW['machine'](work, bin_dir, serial=f'file:{serial}', memory=256,
                       devices=('virtio-blk-pci,drive=desktop',), drives=(drive,)):
        ui = demo['Desktop'](work)
        ui.wait('desktop', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        launch(ui, 't_edit /a.asm')
        glyphs(ui, 1, 'mov', 'ffffff')
        glyphs(ui, 5, 'eax', '00ff00')
        glyphs(ui, 11, '; example', '808080')
        ui.key('end')
        ui.key('f1')
        for ch in 'mov':
            ui.key(ch)
        ui.key('ret')
        glyphs(ui, 20, 'mov', '808080')
        ui.key('ctrl-z')
        ui.click(585, 126)
        glyphs(ui, 5, 'eax', 'd0d0d0', '1c1c1c')
        ui.click(560, 126)
        glyphs(ui, 1, 'mov', 'ffff00', '1c1c1c')
        ui.key('end')
        ui.key('x')
        ui.click(505, 126)
        glyphs(ui, 19, 'e', '808080', '1c1c1c')
        ui.click(530, 126)
        glyphs(ui, 20, 'x', '808080', '1c1c1c')
        ui.click(220, 126)
        def saved(_):
            try:
                return fat['Fat32'](disk.read_bytes()).read('/A.ASM') == b' mov eax,1 ; examplex\r\n'
            except fat['Fat32Error']:
                return False
        ui.wait('redo and save with CRLF', saved)
        glyphs(ui, 1, 'mov', 'ffff00', '1c1c1c')
        ui.key('esc')
        for name, word, color, bg in [('b.cfg', '[Options]', '00ff00', '1c1c1c'),
                                      ('c.html', '<body>', 'c0c0c0', 'ffffff'),
                                      ('d.cpp', 'int', '00ffff', '000000')]:
            launch(ui, 't_edit /'+name)
            glyphs(ui, 1, word, color, bg)
            if name == 'c.html':
                glyphs(ui, 8, '<custom>', '0000ff', 'ffffff')
            ui.key('esc')
        launch(ui, 'cedit /a.asm')
        glyphs(ui, 1, 'mov', 'cfd0d1', '25282d')
    print('PASS TextEdit syntax files, toolbar undo/redo, CRLF save and shared CEdit rendering')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-tedit-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
