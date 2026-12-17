#!/usr/bin/env python3
"""Drive QR Tool's image preview, decoder, editor, clipboard and Files picker."""
import argparse
from PIL import Image
from pathlib import Path
import runpy
import tempfile
import zlib

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))
RUN = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
RENDERED = runpy.run_path(str(HERE / 'check-ftpc.py'))['rendered']
PNG = runpy.run_path(str(HERE / 'check-kiv-png.py'))['png']

# KOLIBRI64, QR version 1-M, generated independently with python-qrcode.
# Each row is a 21-bit mask, leftmost module first. No QR library needed in CI.
MODULES = (
    0x1fd47f, 0x105841, 0x175a5d, 0x17445d, 0x17535d, 0x104441, 0x1fd57f,
    0x000400, 0x13f697, 0x0aab9d, 0x1de322, 0x1135da, 0x18d7fe, 0x001dcc,
    0x1fda23, 0x105051, 0x1754ef, 0x175ddc, 0x1747ab, 0x104322, 0x1fd9ae,
)
QUIET = 4
SIDE = len(MODULES) + 2 * QUIET
RESULT = 'RECOGNIZED: KOLIBRI64'
NO_CODE = 'DECODE FAILED: NO CODES FOUND'


def image(blank=False):
    scale = 6
    rows = bytearray()
    for mask in (0,) * QUIET + MODULES + (0,) * QUIET:
        row = bytearray(b'\x00')  # PNG filter None
        for bit in reversed(range(SIDE)):
            shade = 0 if not blank and (mask << QUIET) & (1 << bit) else 255
            row.extend(bytes([shade]) * (3 * scale))
        rows.extend(row * scale)
    return PNG(SIDE * scale, SIDE * scale, 8, 2, [zlib.compress(rows)])


def result(frame, text):
    return RENDERED(frame, (180, 224), 284, 104, text, 0, 0xffffff)


def preview(frame, blank=False):
    # Sample at module centres so interpolation at edges is immaterial.
    coords = [(190 + (2*x+1)*128//SIDE, 234 + (2*y+1)*128//SIDE)
              for y in range(SIDE) for x in range(SIDE)]
    pixels = DESKTOP['pixels'](frame, coords)
    for y, mask in enumerate((0,) * QUIET + MODULES + (0,) * QUIET):
        for x in range(SIDE):
            ink = (mask << QUIET) & (1 << (SIDE-1-x))
            shade = 0 if ink and not blank else 255
            if pixels[y*SIDE+x] != (shade,) * 3:
                return False
    return True


def check(art, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    for name, blank in (('QR.PNG', False), ('BLANK.PNG', True)):
        path = art / name
        path.write_bytes(image(blank))
        files['/' + name] = path
    with Image.open(art/'QR.PNG') as qr:
        # Decode both codes from the original rectangular bitmap. Scaling
        # the preview to a square would distort the finder patterns.
        pair = Image.new('RGB', (2*qr.width, qr.height))
        pair.paste(qr, (0, 0))
        pair.paste(qr, (qr.width, 0))
        pair.save(art/'PAIR.BMP')
        qr.save(art/'CODE.JPG', quality=90)
    for name in ('PAIR.BMP', 'CODE.JPG'):
        files['/'+name] = art/name
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=files)[0])
    serial = art / 'serial.log'

    def picker(frame):
        return any(HW['runtime']['caption_at'](frame, 'Open file', x, y)
                   for x, y in ((200, 204), (328, 324), (328, 320)))

    with HW['machine'](art, bin_dir, disk, serial=f'file:{serial}', memory=256):
        ui = DESKTOP['Desktop'](art)
        ui.wait('boot', lambda _: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
        RUN(ui, 'qrtool /qr.png')
        ui.wait('QR preview and recognized payload', lambda f: result(f, RESULT) and preview(f))
        ui.key('ctrl-a')
        ui.wait('selected QR payload', lambda f:
                RENDERED(f, (180, 224), 284, 104, RESULT, 0xffffff, 0x365672))
        for key in ('ctrl-c', 'x', 'y'):
            ui.key(key)
        ui.wait('selection replaced by typing', lambda f: result(f, 'xy'))
        ui.key('ctrl-a')
        ui.key('ctrl-v')
        ui.wait('clipboard restores payload', lambda f: result(f, RESULT))
        ui.click(510, 249)
        ui.wait('Open image launches Files', picker)
        ui.key('esc')
        ui.wait('cancel preserves QR', lambda f: not picker(f) and result(f, RESULT) and preview(f))
        ui.key('ctrl-o')
        ui.wait('reopen Files', picker)
        fat = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))['Fat32']
        index = next(i for i, entry in enumerate(fat(disk.read_bytes()).root()) if entry.name == 'BLANK.PNG')
        for _ in range(index // 11):
            ui.key('right')
        for _ in range(index % 11):
            ui.key('down')
        ui.key('ret')
        ui.wait('blank image replaces previous result', lambda f: result(f, NO_CODE) and preview(f, True))
        ui.key('esc')
        ui.wait('QR Tool exits', lambda f: not result(f, NO_CODE))
        RUN(ui, '/kolibrios/media/qr_tool /pair.bmp')
        ui.wait('both codes on the original BMP', lambda f: result(f, RESULT) and
                RENDERED(f, (180, 224), 284, 120, RESULT, 0, 0xffffff))
        ui.key('esc')
        ui.wait('BMP closed', lambda f: not result(f, RESULT))
        RUN(ui, 'qrtool /code.jpg')
        ui.wait('JPEG code', lambda f: result(f, RESULT))
        ui.key('esc')
        ui.wait('JPEG closed', lambda f: not result(f, RESULT))
    print('PASS: QR PNG, two codes in BMP, JPEG, clipboard, Files cancellation and no-code result')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-qrtool.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve())
