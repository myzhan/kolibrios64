#!/usr/bin/env python3
"""Check the stock template's three captions and the native UTF-8 title path."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
runtime = runpy.run_path(str(HERE / 'check-runtime.py'))


def check(work, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {k: files[k] for k in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TEMPLATE.BIN')}
    for lang in ('RU', 'FR'):
        path = work / (lang + '.bin')
        subprocess.run([assembler, "-iInclude 'fasm2.inc'", f'-iTEMPLATE_{lang} = 1',
                        ROOT / 'user/template/template.asm', path],
                       env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
        manifest[f'/PROGRAMS/TEMP{lang}.BIN'] = path
    disk = work / 'test.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    serial = work / 'serial.log'
    font = (ROOT / 'user/charsets/fonts/cp866-8x16.raw').read_bytes()
    ru = 'Шаблон прогр'.encode('cp866')

    def russian(rgb):
        for y in range(16):
            for i, glyph in enumerate(ru):
                for x in range(8):
                    offset = ((104+y)*1024+108+i*8+x)*3
                    ink = bool(font[glyph*16+y] & (128 >> x))
                    if (rgb[offset:offset+3] == b'333') != ink:
                        return False
        return True

    with HW['machine'](work, bin_dir, disk, serial=f'file:{serial}'):
        ui = Desktop(work)
        ui.wait('boot', lambda _: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
        for command, title in (('template', 'Template pro'), ('tempfr', 'La programme'), ('tempru', None)):
            ui.key('meta_l-r')
            for key in command:
                ui.key(key)
            ui.key('ret')
            visible = russian if title is None else lambda f: runtime['caption_at'](f, title, 108, 104)
            ui.wait(command, visible)
            ui.key('a')
            ui.wait('unchanged after key', visible)
            ui.click(288, 112)
            ui.wait('closed', lambda f: not visible(f))
    print('PASS Template English, French and UTF-8 Russian captions and close button')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-template.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
