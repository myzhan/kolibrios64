#!/usr/bin/env python3
"""Check Example2's original dialog strings, threaded windows and menu actions."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
FONT = (ROOT / 'kernel/desktop/assets/classic-font.raw').read_bytes()


def text(x, y, label, paper='ffffff'):
    bg = bytes.fromhex(paper)
    rows = [b''.join(bytes(3) if FONT[ord(c)*9+r] & (1 << i) else bg
                     for c in label for i in range(6)) for r in range(9)]

    def visible(rgb):
        for i, row in enumerate(rows):
            pos = ((y+i)*1024+x)*3
            if rgb[pos:pos+len(row)] != row:
                return False
        return True

    return visible


def check(work, bin_dir):
    run = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
    desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk, serial = work / 'desktop.img', work / 'serial.log'
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    disk.write_bytes(builder['build_image'](manifest={p: manifest[p] for p in
                     ('/PROGRAMS/RUN.BIN', '/PROGRAMS/EXAMPLE2.BIN')})[0])
    title = text(110, 128, 'FILE', 'f0f8ff')

    with HW['machine'](work, bin_dir, disk, cpus=2, serial=f'file:{serial}'):
        ui = desktop(work)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        run(ui, 'example2')
        ui.wait('dialog example', title)

        def status(code):
            ui.wait('action ' + code, text(320, 170, code))

        def dialog(answer, x):
            alert = answer == 'OK'
            msg = text(461, 347, 'File not found !') if alert else text(436, 347, 'Save file before exit ?')
            ui.click(175, 168 if alert else 188)
            ui.wait('child window', msg)
            status('MA')
            if x is None:
                ui.click(609, 316)
            else:
                ui.click(x, 387)
            ui.wait('dialog dismissed', lambda rgb: not msg(rgb))
            status(answer)
            ui.wait('main survives dialog close', title)

        dialog('OK', 512)
        dialog('YES', 538)
        dialog('NO', 481)
        dialog('----', None)
        for i, labels in enumerate((('Save File', 'Load File', '-'), ('Copy', 'Paste'), ('Setup', 'About..'))):
            for j, label in enumerate(labels):
                ui.click(132+50*i, 130)
                ui.move(450, 260)
                ui.wait(label, text(110+50*i, 146+14*j, label))
                status('MD')
                ui.click(137+50*i, 149+14*j)
                status(chr(65+i)+chr(65+j))
        ui.click(120, 130)
        ui.move(166, 130)
        ui.move(450, 260)
        ui.wait('switch menu on hover', text(160, 146, 'Copy'))
        ui.click(295, 210)
        status('----')
        ui.click(118, 130)
        ui.wait('Quit entry', text(110, 188, 'Quit'))
        ui.click(129, 190)
        ui.wait('AD closes application', lambda rgb: not title(rgb))
    print('PASS Example2 alert, yes/no, child close, menu switching and all action codes')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-example2-test-', dir='/tmp') as directory:
        check(Path(directory), args.bin_dir.resolve())
