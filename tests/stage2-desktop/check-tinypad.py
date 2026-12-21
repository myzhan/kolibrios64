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

    # The boot marker can precede the final desktop repaint. Check the
    # actual wallpaper under the title, tab strip and client on every close.
    base = (desktop['ROOT']/'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    patches = []
    for x, y in ((500, 212), (204, 234), (392, 338)):
        for row in range(y, y + 12):
            pos = 1024 * row + x
            pixels = b''.join(base[i:i+3][::-1] for i in range(4*pos, 4*(pos+80), 4))
            patches.append((3 * pos, pixels))

    def restored(rgb):
        return all(rgb[pos:pos+len(pixels)] == pixels for pos, pixels in patches)

    ui.wait('desktop painted before Tinypad launch', restored)
    ui.click(34, 92)
    ui.click(34, 92)
    see('Tinypad launched', 204, 234, 'Untitled')
    keys(*'alpha', 'ctrl-n', *'beta')
    tab(0, 'Untitled', False)
    tab(1, 'Untitled', True)
    body('second document', 'beta')

    def textbox(label, text, selected=False, offset=0):
        see(label, 204 + offset*8, 522, text, 'e9edf2', '365672' if selected else '182532', height=14)

    # Original tp-tbox editing is independent of the editor's own selection.
    keys('ctrl-n', *'beta', 'ctrl-f', 'shift-b', 'e', 'shift-t', 'a', 'ret', 'ctrl-h')
    see('find recalls original spelling', 260, 499, 'BeTa', 'e9edf2', '365672', height=14)
    keys('ret', *'xkz', 'home', 'right', 'delete', 'y')
    see('replace insert in middle', 260, 522, 'xyz', 'e9edf2', '182532', height=14)
    keys('ret')
    body('case-insensitive replacement', 'xyz')
    keys('ctrl-f', *'xyq', 'shift-left')
    textbox('reverse selection', 'q', True, 2)
    keys('z', 'shift-home')
    textbox('select back to start', 'xyz', True)
    keys('right', 'shift-end')
    textbox('select through end', 'yz', True, 1)
    keys('backspace')
    textbox('erase selection', 'x ')
    keys('esc', 'ctrl-f')
    textbox('cancel keeps last submitted search', 'BeTa', True)
    keys('ctrl-a', 'delete', 'backspace', 'delete', *('a'*77), 'b', 'c')
    textbox('scroll to caret beyond the last visible cell', 'bc', offset=75)
    keys('home')
    textbox('return to first column', 'aaaa')
    keys('esc', 'f4', 'slash', *'mxt', 'dot', *'txt', 'home', 'right', 'right', 'shift-right', 'k')
    textbox('save as path replacement', '/mkt.txt')
    keys('ret')
    hint('save edited path', 'Saved.')
    assert Fat32(disk.read_bytes()).read('/MKT.TXT') == b'xyz'
    keys('ctrl-f4', 'ctrl-f')
    textbox('query history is per tab', '  ')
    keys('esc', 'ctrl-o', 'slash', *'mkt', 'dot', *'tx', 'end', 't', 'ret')
    body('edited path opens saved file', 'xyz')
    keys('ctrl-f4')
    body('return to second document', 'beta')

    # Tab switches between two independent editors. The original search
    # proceeds forward without revisiting replacement text that also matches.
    keys('ctrl-n', *'aa', 'spc', 'shift-a', 'a', 'ctrl-home', 'ctrl-h',
         *'aa', 'tab', *'aaa', 'shift-tab', 'home', 'shift-right')
    see('query retains its own selection', 260, 499, 'a', 'e9edf2', '365672', height=14)
    keys('tab', 'ret')
    body('replace first occurrence', 'aaa Aa')
    keys('ret', 'ret')
    body('replace only original occurrences', 'aaa aaa')
    see('end of replace stops without wrapping', 682, 499, 'Text not found')
    keys('esc', 'ctrl-home', 'ctrl-h')
    see('replace recalls last query', 260, 499, 'aa', 'e9edf2', '365672', height=14)
    keys('a','tab')
    see('replace recalls last value', 260, 522, 'aaa', 'e9edf2', '365672', height=14)
    keys('delete')
    ui.click(711,529)
    ui.move(900,560)
    body('blank replacement removes one character', 'aa aaa')
    ui.click(793,529)
    ui.move(900,560)
    keys('f4')
    path('/repl.txt')
    hint('save repeated replacements', 'Saved.')
    assert Fat32(disk.read_bytes()).read('/REPL.TXT') == b'aa aaa'
    keys('ctrl-f4')
    body('replace preserves adjacent tab', 'beta')

    keys('ctrl-shift-tab')
    tab(0, 'Untitled', True)
    body('first document', 'alpha')
    keys('ctrl-tab', 'ctrl-o')
    path('/missing.txt')
    hint('failed open', 'Could not open as a text file (64 KiB maximum).')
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

    keys('alt-x')
    confirm('Alt+X asks about dirty tabs')
    body('close starts with first unsaved tab', 'alpha')
    keys('ret')
    confirm('close advances to the next unsaved tab')
    body('second unsaved tab', 'beta')
    keys('esc', 'ctrl-shift-tab')
    body('cancel does not discard the earlier tab', 'alpha')
    keys('ctrl-tab')
    body('cancel keeps the active contents too', 'beta')

    ui.click(820, 211)
    confirm('title bar close after cancelling Alt+X')
    keys('s')
    path('/tabone.txt')
    confirm('saving one document advances bulk close')
    body('other document still waiting to save', 'beta')
    keys('s')
    path('/tabtwo.txt')
    ui.wait('Tinypad has closed after saving', restored)
    disk_now = Fat32(disk.read_bytes())
    assert disk_now.read('/TABONE.TXT') == b'alpha'
    assert disk_now.read('/TABTWO.TXT') == b'beta'
    # The tab stop, automatic indent and pair insertion are document edits.
    # Options and their saved values are shared by the window's tabs.
    ui.click(34, 92)
    ui.click(34, 92)
    see('options launch', 204, 234, 'Untitled')
    keys('f6')
    hint('options controls', 'Options')
    keys('2', '3')
    ui.click(720, 528)                 # Optimize save
    keys('esc', 'alt-1', 'tab', 'a', 'ret', 'shift-9', 'b', 'right')
    see('line number', 238, 285, '2', 'ade8f4', '263b4c', height=14)
    see('indent and pair', 254, 285, '        (b)', 'e9edf2', '263b4c', height=14)
    keys('ret', 'semicolon', 'tab', 'c', 'ret', 'apostrophe', 'tab', 'apostrophe')
    keys('f4')
    path('/opts.txt')
    hint('optimized document saved', 'Saved.')
    volume = Fat32(disk.read_bytes())
    assert volume.read('/OPTS.TXT') == b"\ta\n\t(b)\n\t;       c\n\t'       '"
    ini = volume.read('/SETTINGS/TINYPAD.INI')
    for setting in (b'auto_braces=1', b'line_nums=1', b'optim_save=1'):
        assert setting in ini, (setting, ini)
    keys('esc')
    ui.wait('close before reloading options', restored)
    ui.click(34, 92)
    ui.click(34, 92)
    see('restored numbers', 238, 269, '1', 'ade8f4', '263b4c', height=14)
    keys('f3')
    path('/opts.txt')
    see('expand compressed tabs', 254, 285, '        (b)', 'e9edf2', '263b4c', height=14)
    ui.click(254 + 8*9, 288)
    keys('alt-1', 'x', 'ctrl-s')
    hint('save after gutter click', 'Saved.')
    assert Fat32(disk.read_bytes()).read('/OPTS.TXT').splitlines()[1] == b'\t(xb)'
    keys('f6', '1', 'esc', 'ctrl-pgdn', 'ret', 'z', 'ctrl-s')
    hint('save without auto indent', 'Saved.')
    assert Fat32(disk.read_bytes()).read('/OPTS.TXT').endswith(b"       '\nz")
    print('PASS: Tinypad double-field replace, focus, repeat, empty replacement and cancel')
    print('PASS: Tinypad dialog caret, range edits, horizontal scrolling, query recall and replacement')
    print('PASS: Tinypad tab stops, paired brackets, line numbers, INI reload and optimized save')
    print('PASS: Tinypad tab isolation, mouse and keyboard switching, rejected open/save, cancellable title close and FAT32 saves')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    parser.add_argument('disk', type=Path)
    args = parser.parse_args()
    check(args.art, args.disk)
