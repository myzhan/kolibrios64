#!/usr/bin/env python3
"""Exercise Tinypad document tabs and cancellable window close requests."""
import argparse
from pathlib import Path
import runpy

HERE = Path(__file__).resolve().parent
desktop = runpy.run_path(str(HERE / 'demo-session.py'))
runtime = desktop['runtime']
Fat32 = runpy.run_path(str(desktop['ROOT'] / 'tests/stage2-fs/fat32_model.py'))['Fat32']


def check(art, disk):
    ui = desktop['Desktop'](art)

    def keys(*values):
        for key in values:
            ui.key(key)

    def path(name):
        ui.key('alt-1')
        keys(*({'/': 'slash', '.': 'dot'}.get(char, char) for char in name), 'ret')

    def see(label, x, y, text, fg='ade8f4', bg='182532', height=16):
        expected = runtime['glyph_line'](text, bytes.fromhex(fg), bytes.fromhex(bg))
        width = len(text) * 8
        ui.wait(label, lambda rgb: all(
            rgb[(1024 * (y + row) + x) * 3:(1024 * (y + row) + x + width) * 3] ==
            expected[row * width * 3:(row + 1) * width * 3] for row in range(height)))

    def body(label, text):
        see(label, 206, 269, text, 'e9edf2', '263b4c', height=14)

    def hint(label, text):
        see(label, 204, 499, text)

    def confirm(label):
        see(label, 204, 522, 'Unsaved changes   S Save   ENTER Discard   ESC Cancel')

    def tab(index, title, active):
        see(f'tab {index} {title}', 210 + index * 152, 234, title,
            'e9edf2', '365672' if active else '263b4c')

    title_pixel = 3 * (212 * 1024 + 500)
    original = runtime['parse_ppm'](runtime['logical_capture'](art, 'tinypad-before.ppm'))[2]
    wallpaper = original[title_pixel:title_pixel + 3]

    ui.click(34, 92)
    ui.click(34, 92)
    see('Tinypad launched', 204, 234, 'Untitled')
    keys(*'alpha', 'ctrl-n', *'beta')
    tab(0, 'Untitled', False)
    tab(1, 'Untitled', True)
    body('second document', 'beta')

    keys('ctrl-shift-tab')
    tab(0, 'Untitled', True)
    body('first document', 'alpha')
    keys('ctrl-tab', 'f3')
    path('/missing.txt')
    hint('failed open', 'Could not open as a text file (8 KiB maximum).')
    body('failed open preserves the current document', 'beta')
    keys('ctrl-o')
    path('/example.asm')
    tab(2, 'example.asm', True)
    keys('ctrl-f4')
    body('closing a clean tab restores the adjacent document', 'beta')

    ui.click(225, 236)
    body('mouse changes tabs', 'alpha')
    keys('ctrl-f4')
    confirm('close dirty tab')
    keys('s')
    hint('dirty unnamed tab offers Save As', 'New file path')
    path('/missing/fail.txt')
    hint('save failure keeps the prompt', 'Could not save.')
    keys('esc')
    body('failed save and cancel preserve edited text', 'alpha')
    tab(1, 'Untitled', False)

    for _ in range(6):
        keys('ctrl-n')
    keys('ctrl-n')
    hint('tab capacity', 'Close a tab before opening another document.')
    keys('ctrl-tab')
    body('cycle wraps from last tab to the first', 'alpha')
    keys('ctrl-shift-tab', *(['ctrl-f4'] * 6))
    body('closing later tabs keeps earlier edits', 'beta')

    ui.click(820, 211)
    confirm('title bar close asks about dirty tabs')
    body('close starts with first unsaved tab', 'alpha')
    keys('ret')
    confirm('close advances to the next unsaved tab')
    body('second unsaved tab', 'beta')
    keys('esc', 'ctrl-shift-tab')
    body('cancel does not discard the earlier tab', 'alpha')
    keys('ctrl-tab')
    body('cancel keeps the active contents too', 'beta')

    ui.click(820, 211)
    confirm('title bar close can be requested again')
    keys('s')
    path('/tabone.txt')
    confirm('saving one document advances bulk close')
    body('other document still waiting to save', 'beta')
    keys('s')
    path('/tabtwo.txt')
    ui.wait('Tinypad has closed after saving', lambda rgb: rgb[title_pixel:title_pixel + 3] == wallpaper)
    disk_now = Fat32(disk.read_bytes())
    assert disk_now.read('/TABONE.TXT') == b'alpha'
    assert disk_now.read('/TABTWO.TXT') == b'beta'
    print('PASS: Tinypad tab isolation, mouse and keyboard switching, rejected open/save, cancellable title close and FAT32 saves')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    parser.add_argument('disk', type=Path)
    args = parser.parse_args()
    check(args.art, args.disk)
