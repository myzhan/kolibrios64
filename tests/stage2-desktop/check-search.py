#!/usr/bin/env python3
"""Search nested FAT32 paths and open the result in Files."""

import argparse
from pathlib import Path
import runpy
import tempfile
import time

from fixture_manifest import fixture_manifest

REPO = Path(__file__).resolve().parents[2]
runtime = runpy.run_path(str(Path(__file__).with_name('check-runtime.py')))
monitor = runtime['monitor']
crop = runtime['crop']
glyph_line = runtime['glyph_line']

BACK = bytes.fromhex('182532')
TITLE = bytes.fromhex('ade8f4')
TEXT = bytes.fromhex('e9edf2')
SELECTED = bytes.fromhex('365672')
MUTED = bytes.fromhex('acbccd')


def prepare(disk):
    builder = runpy.run_path(str(REPO / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, REPO / 'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as tmp:
        local = Path(tmp)
        for path, data in (('/DOCS/NEEDLE2.BIN', b'second'),
                           ('/DOCS/DEEP/NEEDLE.TXT', b'deep content'),
                           ('/DOCS/DEEP/OTHER.TXT', b'other'),
                           ('/DOCS/Long Folder/File With Spaces.txt', b'long file')):
            file = local / path.split('/')[-1]
            file.write_bytes(data)
            manifest[path] = str(file)
        for i in range(27):
            file = local / f'ROW{i:02d}.TXT'
            file.write_bytes(b'row')
            manifest['/SCROLL/' + file.name] = str(file)
        image, _ = builder['build_image'](manifest=manifest)
    disk.write_bytes(image)


def check(art):
    def wait(label, probe):
        until = time.monotonic() + 15
        while time.monotonic() < until:
            if probe():
                return
            time.sleep(0.10)
        raise ValueError(f'missing expected output in {label}')

    serial = art / 'serial.log'
    wait('boot', lambda: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
    wait('scanout', lambda: runtime['parse_ppm'](
        runtime['capture'](art, name='search-scanout.ppm'))[:2] == (2048, 1536))

    ui = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))['Desktop'](art)
    click = ui.click

    def keys(*names):
        for name in names:
            if 'invalid parameter' in monitor(art, f'sendkey {name} 30').lower():
                raise ValueError(f'QEMU rejected {name}')
            time.sleep(0.13)

    def has_text(image, x, y, value, ink=TITLE, bg=BACK):
        return crop(image, x, y, len(value) * 8, 16) == glyph_line(value, ink, bg)

    def frame(name, probe):
        wait(name, lambda: probe(runtime['logical_capture'](art, f'search-{name}.ppm')))

    click(32, 754)
    click(110, 674)
    frame('open', lambda image: has_text(image, 216, 238, 'Search'))
    keys(*'needle', 'ret')
    frame('two', lambda image: has_text(image, 216, 518, '2')
          and has_text(image, 222, 327, '/DOCS/NEEDLE2.BIN', TEXT, SELECTED)
          and has_text(image, 222, 345, '/DOCS/DEEP/NEEDLE.TXT', TEXT)
          and has_text(image, 361, 518, 'F9 opens the result in Files.', MUTED))
    keys('down', 'f9')
    frame('preview', lambda image: has_text(image, 332, 352, '/DOCS/DEEP/NEEDLE.TXT')
          and has_text(image, 732, 380, 'deep content', TEXT))
    keys('backspace')
    frame('parent', lambda image: has_text(image, 332, 352, '/DOCS/DEEP'))
    keys('esc')
    frame('back', lambda image: has_text(image, 216, 238, 'Search'))
    # Tab cycles through query, folder and results. Enter on a result
    # uses @OPEN and the default TXT association, not Files preview.
    keys('tab', 'tab')
    frame('list-focus', lambda image: has_text(image, 361, 518, 'Enter opens.', MUTED))
    keys('home', 'pgdn', 'ret')
    frame('associated-text', lambda image: has_text(
        image, 158, 150, 'NEEDLE.TXT', bytes(3), b'\xff'*3))
    keys('esc')
    frame('list-return', lambda image: has_text(image, 361, 518, 'Enter opens.', MUTED))
    ui.move(251, 351)
    monitor(art, 'mouse_button 2')
    time.sleep(.15)
    monitor(art, 'mouse_button 0')
    ui.move(920, 550)
    frame('right-button-preview', lambda image: has_text(image, 332, 352, '/DOCS/DEEP/NEEDLE.TXT')
          and has_text(image, 732, 380, 'deep content', TEXT))
    keys('backspace', 'esc')
    frame('list-return-again', lambda image: has_text(image, 361, 518, 'Enter opens.', MUTED))
    keys('tab', 'delete', *'spaces', 'ret')
    frame('long-path', lambda image: has_text(image, 216, 518, '1')
          and has_text(image, 222, 327, '/DOCS/Long Folder/File With Spaces.txt', TEXT, SELECTED)
          and has_text(image, 361, 518, 'F9 opens the result in Files.', MUTED))
    def picker():
        ui.wait('Choose folder', lambda rgb: any(runtime['caption_at'](rgb, 'Choose folder', x, y)
                for x, y in ((200, 204), (328, 324), (328, 320))))

    def complete(image, count):
        return (has_text(image, 216, 518, str(count))
                and has_text(image, 361, 518, 'F9 opens the result in Files.', MUTED))

    # The only spaces match is in a sibling of DEEP. Cancel must keep
    # DEEP. Picking its parent must include the long file name again.
    keys('tab', 'delete', 'slash', *'docs', 'slash', *'deep', 'ret')
    frame('deep-only', lambda image: complete(image, 0))
    keys('f3')
    picker()
    keys('esc')
    frame('cancelled-picker', lambda image: complete(image, 0))
    keys('ret')
    frame('unchanged-scope', lambda image: complete(image, 0))
    click(740, 299)
    ui.move(920, 550)
    picker()
    keys('backspace', 'f4')
    frame('picked-parent', lambda image: complete(image, 0))
    keys('ret')
    frame('expanded-scope', lambda image: complete(image, 1))
    keys('delete', 'slash', *'missing', 'ret')
    frame('invalid-path', lambda image: has_text(
        image, 361, 518, 'Cannot open the starting directory.', MUTED))
    # 27 rows exceed both the default and enlarged list heights.
    keys('delete', 'slash', *'scroll', 'tab', 'delete', *'row', 'ret')

    def result(image, visible_index, file_index, selected=False):
        return has_text(image, 222, 327 + 18 * visible_index,
                        f'/scroll/ROW{file_index:02d}.TXT', TEXT, SELECTED if selected else BACK)

    frame('scroller', lambda image: complete(image, 27) and result(image, 0, 0, True)
          and result(image, 9, 9))
    click(799, 498)  # BoxLib down arrow
    frame('arrow', lambda image: result(image, 0, 1, True) and result(image, 9, 10))
    ui.drag((799, 354), (799, 494))
    ui.move(920, 550)
    frame('last-page', lambda image: result(image, 0, 17, True) and result(image, 9, 26))
    keys('end')
    frame('last-row', lambda image: result(image, 9, 26, True))
    ui.drag((827, 539), (907, 611))  # 720 x 392, 14 results
    ui.move(970, 650)
    frame('expanded', lambda image: result(image, 0, 13) and result(image, 13, 26, True)
          and has_text(image, 216, 590, '27') and has_text(image, 786, 265, 'Search', TEXT, SELECTED))
    keys('pgup')
    frame('expanded-page-up', lambda image: result(image, 0, 12, True))
    ui.drag((907, 611), (657, 485))  # 470 x 266, 7 results
    ui.move(970, 650)
    frame('compact', lambda image: result(image, 0, 12, True) and result(image, 6, 18)
          and has_text(image, 216, 464, '27'))
    keys('pgdn')
    frame('compact-page-down', lambda image: result(image, 6, 19, True))
    click(554, 274)  # Search button moved with the narrower client
    ui.move(970, 650)
    frame('compact-restart', lambda image: result(image, 0, 0, True)
          and has_text(image, 252, 464, 'F9 opens the result in Files.', MUTED))
    keys('esc')
    print('PASS Search scrollbar, resize, adaptive page keys, recursion, Files preview, associated editor, folder picker, cancellation and invalid root')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('path', type=Path, nargs='?')
    parser.add_argument('--bin-dir', type=Path)
    parser.add_argument('--prepare', action='store_true')
    args = parser.parse_args()
    try:
        if args.bin_dir:
            if args.path or args.prepare:
                parser.error('--bin-dir creates a temporary disk and session')
            setup = runpy.run_path(str(Path(__file__).with_name('check-setup.py')))
            with tempfile.TemporaryDirectory() as tmp:
                disk, art = Path(tmp)/'disk.img', Path(tmp)/'vm'
                prepare(disk)
                with setup['machine'](art, args.bin_dir.resolve(), disk):
                    check(art)
        elif not args.path:
            parser.error('provide --bin-dir or a disk/session path')
        elif args.prepare:
            prepare(args.path.resolve())
        else:
            check(args.path.resolve())
    except (OSError, ValueError) as error:
        parser.exit(1, f'FAIL: {error}\n')
