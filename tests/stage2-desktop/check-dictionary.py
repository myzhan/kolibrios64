#!/usr/bin/env python3
"""Check Dictionary's stock CP866 vocabulary, search and selection."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
run = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
Desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
font = (ROOT / 'kernel/desktop/assets/classic-font.raw').read_bytes()


def text(f, x, y, value):
    for i, ch in enumerate(value.encode('cp866')):
        # The original 8-pixel pitch shares row zero with the previous descenders.
        for row in range(1, 8):
            bits = font[ch * 9 + row]
            start = 3 * ((564+y+row)*1024 + 524+x+6*i)
            for col in range(6):
                if f[start+3*col] != (0 if bits & (1 << col) else 255):
                    return False
    return True


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk, serial = work / 'desktop.img', work / 'serial.log'
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/DICTIONARY.BIN')}
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    source = (ROOT / 'user/dictionary/dictionary.wrd').read_text(encoding='cp866')
    words = [line.split("'")[1].split(' ', 1) for line in source.splitlines() if line.startswith("db '")]
    assert len(words) == 1359
    with HW['machine'](work, bin_dir, disk, serial=f'file:{serial}'):
        ui = Desktop(work)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        run(ui, 'dictionary the')
        ui.wait('first exact term and prefix order', lambda f: text(f, 7, 25, 'определенный артикль') and
                text(f, 7, 37, 'they') and text(f, 127, 37, 'они, у них, им') and text(f, 7, 45, 'there'))
        ui.click(550, 612)
        ui.move(370, 525)
        ui.wait('choose second word', lambda f: text(f, 7, 25, 'там') and text(f, 7, 37, 'therefore'))
        ui.key('shift-a')
        ui.wait('letter case', lambda f: text(f, 7, 37, 'and') and text(f, 7, 157, 'air'))
        ui.key('pgdn')
        ui.wait('next page', lambda f: text(f, 7, 37, 'against'))
        ui.key('pgup')
        ui.wait('previous page', lambda f: text(f, 7, 37, 'and'))
        ui.key('ctrl-a')
        for ch in 'roll':
            ui.key(ch)
        value = next(v for word, v in words if word == 'roll')
        ui.wait('long translation', lambda f: text(f, 7, 25, value[:81]) and text(f, 7, 33, value[81:]))
        ui.key('ctrl-a')
        for ch in 'sick':
            ui.key(ch)
        ui.wait('last vocabulary entry', lambda f: text(f, 7, 25, 'больной'))
        ui.key('z')
        ui.wait('clear old results', lambda f: text(f, 7, 25, ' '*10) and text(f, 7, 37, ' '*10))
        ui.key('esc')
    print('PASS Dictionary exact and prefix matches, CP866, paging, selection and bounds')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-dictionary-test-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
