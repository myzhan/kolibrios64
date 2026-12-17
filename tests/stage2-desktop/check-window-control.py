#!/usr/bin/env python3
"""Check native window layering, minimize/restore, focus and hit-testing."""

import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile
import time

from fixture_manifest import fixture_manifest


HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
DEMO = runpy.run_path(str(HERE / 'demo-session.py'))
RED = bytes.fromhex('b02820')
BLUE = bytes.fromhex('1d58b2')
GREEN = bytes.fromhex('228c49')
AMBER = bytes.fromhex('a27616')
ACTIVE = bytes.fromhex('7484a5')
INACTIVE = bytes.fromhex('475676')
SELECTED = bytes.fromhex('ff8000')
FONT = (ROOT / 'kernel/desktop/assets/classic-font.raw').read_bytes()
KEYBOARD = runpy.run_path(str(HERE / 'check-classic-hotkeys.py'))['keyboard']


def classic_label(name, background, ink=b'\xff' * 3):
    return b''.join(ink if x < 5 and FONT[ch*9 + y] & (1 << x) else background
                    for y in range(9) for ch in name.encode('ascii') for x in range(6))


def task_label(frame, name, background, y=749, ink=b'\xff' * 3):
    # Match the actual 6x9 label, without assuming which slot was allocated.
    label = classic_label(name, background, ink)
    for left in range(78, 78 + 11 * 78, 78):
        if HW['crop'](frame, left + 4, y, len(name) * 6, 9) == label:
            return left
    return None


def right_click(ui, x, y):
    ui.move(x, y)
    for state in (2, 0):
        HW['monitor'](ui.art, f'mouse_button {state}')
        time.sleep(.12)


def check_ini(art, bin_dir, builder, manifest, top, compact=False):
    # Exercise the original text configuration without a BarsCfg override.
    attachment, show_apps = (0, 1) if top else (1, 0)
    ini = art / 'taskbar.ini'
    width = 201 if compact else 800 if top else 200
    palette = ('MenuButton=12, 34, 56\nClnDesktButton=91,41,183\nClock=74,92,255\n'
               'CpuUsage=0,179,120\nCpuUsageBckgr=94,32,240\nChangeLang=94,87,136\n'
               'PageList=8,221,55\nText=234,236,238\nAltTab=163,111,5\n' if top else
               'MenuButton=256,1,1\nClock=12,34\nText=15,18,10x\nChangeLang=1,2,3,4\n')
    ini.write_text('[Variables]\nPanelHeight=24\nButtonTopOffset=4\nButtonBottOffset=2\n'
                   f'PanelWidth={width}\n[Flags]\nAttachment={attachment}\nRunApplButtons={show_apps}\n'
                   f'ClnDesktButton={show_apps}\nMinRightButton=1\nCpuUsage=1\n[Colors]\n{palette}')
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest={**manifest, '/SETTINGS/TASKBAR.INI': ini})[0])
    guest = art / ('compact' if compact else 'top' if top else 'no-buttons')
    serial = guest / 'serial.log'
    wait = HW['wait_frame']
    crop = HW['crop']

    def terminal(frame):
        return crop(frame, 600, 401, 1, 1) == bytes.fromhex('10171f')

    with HW['machine'](guest, bin_dir, disk, serial=f'file:{serial}', memory=256, qmp=True):
        wait(guest, 'ini-boot', lambda _: serial.is_file() and
             'K64-FOUNDATION-OK' in serial.read_text())
        ui = DEMO['Desktop'](guest)
        for _ in range(2):
            ui.click(854, 184 if top else 160)
        wait(guest, 'ini-terminal', terminal)
        if not top:
            # A hidden button cannot still minimize the terminal or open
            # a popup. The only launchable GUI task occupies slot zero.
            ui.click(68, 756)
            ui.click(100, 756)
            right_click(ui, 100, 756)
            ui.move(450, 500)
            frame = HW['capture'](guest, name='disabled-task-buttons.ppm')
            assert terminal(frame)
            assert crop(frame, 67, 756, 1, 1) == bytes.fromhex('687796')
            assert crop(frame, 80, 756, 1, 1) == bytes.fromhex('687796')
            # Width <= 200 means full screen. Bad RGB triples retain defaults.
            assert crop(frame, 14, 756, 1, 1) == bytes.fromhex('006400')
            for x in (954, 984):
                assert crop(frame, x, 756, 1, 1) == bytes.fromhex('0080ff')
            assert crop(frame, 101, 684, 1, 1) != bytes.fromhex('fefefe')
            return

        if compact:
            # Only one button fits. An inactive Terminal on page 0 and
            # an active Run on page 1 make the switch direction observable.
            def tab(frame, color=ACTIVE):
                return crop(frame, 90, 4, 1, 18) == color * 18

            def arrows(frame):
                return bytes.fromhex('08dd37') in crop(frame, 81, 8, 6, 9)

            wait(guest, 'narrow-first-tab', lambda f: tab(f) and not arrows(f))
            ui.key('meta_l-r')
            wait(guest, 'narrow-overflow', lambda f: tab(f, INACTIVE) and arrows(f))
            ui.click(103, 12)
            wait(guest, 'narrow-page-two', tab)
            ui.click(103, 12)
            ui.move(480, 320)
            wait(guest, 'narrow-no-empty-page', tab)

            with KEYBOARD(guest) as key:
                key('alt', True)
                key('tab', True)
                key('tab', False)
                wait(guest, 'narrow-follow-held', lambda f: tab(f, bytes.fromhex('a36f05')))
                key('alt', False)
            wait(guest, 'narrow-focus-terminal', lambda f: tab(f) and terminal(f))
            ui.key('alt-shift-tab')
            wait(guest, 'narrow-follow-reverse', lambda f: tab(f) and not terminal(f))
            ui.click(81, 12)
            ui.move(480, 320)
            wait(guest, 'narrow-page-back', lambda f: tab(f, INACTIVE))
            ui.click(103, 12)
            wait(guest, 'narrow-return-to-run', tab)
            ui.click(94, 12)
            wait(guest, 'narrow-minimized-run', lambda f: tab(f, INACTIVE) and terminal(f))
            ui.click(94, 12)
            wait(guest, 'narrow-restore-run', lambda f: tab(f) and not terminal(f))
            ui.key('alt-f4')
            wait(guest, 'narrow-clamp-after-close', lambda f: tab(f) and not arrows(f) and terminal(f))
            return

        ink = bytes.fromhex('eaecee')

        def geometry(frame):
            return (task_label(frame, 'Terminal', ACTIVE, 8, ink) is not None and
                    crop(frame, 80, 4, 1, 18) == ACTIVE * 18 and
                    crop(frame, 80, 3, 1, 1) != ACTIVE and
                    crop(frame, 80, 22, 1, 1) != ACTIVE)

        wait(guest, 'top-button-insets', geometry)
        frame = HW['capture'](guest, name='top-palette.ppm')
        for x, color in ((14, '0c2238'), (61, '5b29b7'), (730, '5e5788'), (760, '4a5cff')):
            assert crop(frame, x, 7, 1, 1) == bytes.fromhex(color), (x, color)
        assert crop(frame, 799, 12, 1, 1) == bytes.fromhex('687796')
        assert crop(frame, 800, 12, 1, 1) != bytes.fromhex('687796')
        meter = crop(frame, 750, 4, 1, 18)
        assert all(meter[i:i+3] in (bytes.fromhex('00b378'), bytes.fromhex('5e20f0'))
                   for i in range(0, len(meter), 3))
        with KEYBOARD(guest) as key:
            key('alt', True)
            key('tab', True)
            key('tab', False)
            wait(guest, 'custom-switch-color', lambda f:
                 task_label(f, 'Terminal', bytes.fromhex('a36f05'), 8, ink) == 78)
            key('alt', False)
        ui.click(67, 12)
        wait(guest, 'clean-desktop', lambda f: not terminal(f))
        ui.click(67, 12)
        wait(guest, 'restore-desktop', lambda f: terminal(f) and geometry(f))
        for side, button, restore in [('left', 5, 5), ('right', 714, 1019)]:
            ui.click(button, 12)
            ui.move(480, 320)
            wait(guest, 'fold-' + side, lambda f: terminal(f) and
                 crop(f, 14, 7, 1, 1) != bytes.fromhex('0c2238') and
                 crop(f, restore, 2, 1, 1) == bytes.fromhex('687796'))
            ui.click(restore, 12)
            ui.move(480, 320)
            wait(guest, 'expand-' + side, geometry)
        for action in ('Minimize', 'Restore'):
            right_click(ui, 100, 12)
            expected = classic_label(action, bytes.fromhex('ddd7cf'), bytes(3))
            wait(guest, 'top-popup-' + action, lambda f:
                 crop(f, 116, 24 + 46, len(action) * 6, 9) == expected)
            ui.click(129, 24 + 48)
            wait(guest, 'top-action-' + action, lambda f:
                 terminal(f) == (action == 'Restore') and
                 task_label(f, 'Terminal', INACTIVE, 8, ink) is not None)


def check(art, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', str(ROOT.parent / 'fasm2'))).resolve()
    assembler = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
    probe = art / 'wprobe.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'",
                    str(HERE / 'window-control-probe.asm'), str(probe)],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    # Keep the focus and minimized-window counts independent of startup apps.
    manifest = {name: manifest[name] for name in ('/PROGRAMS/TERM.BIN', '/PROGRAMS/SHELL.BIN', '/PROGRAMS/RUN.BIN')}
    manifest['/PROGRAMS/WPROBE.BIN'] = probe
    manifest['/PROGRAMS/@KEEP.BIN'] = probe
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    guest = art / 'guest'
    serial = guest / 'serial.log'
    with HW['machine'](guest, bin_dir, disk, serial=f'file:{serial}', cpus=2, memory=256, qmp=True):
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        ui = DEMO['Desktop'](guest)
        ui.click(854, 160)
        ui.click(854, 160)
        special = {' ': 'spc', '/': 'slash', '.': 'dot'}
        for char in 'run /programs/wprobe.bin':
            ui.key(special.get(char, char))
        ui.key('ret')
        glyphs = [HW['glyph_line'](f'Exit status: {code}', b'\xe9\xed\xf2', b'\x10\x17\x1f')
                  for code in range(10)]

        def exit_status(frame):
            for row in range(17):
                line = HW['crop'](frame, 204, 234 + row * 16, 14 * 8, 16)
                if line in glyphs:
                    code = glyphs.index(line)
                    if code:
                        raise ValueError(f'window control probe failed at stage {code}')
                    return True
            return False

        def ready(frame):
            exit_status(frame)
            return (HW['crop'](frame, 735, 398, 1, 1) == GREEN and
                    HW['crop'](frame, 895, 404, 1, 1) == BLUE)

        def window_colors(label, main, overlap):
            def matches(frame):
                exit_status(frame)
                return (HW['crop'](frame, 735, 398, 1, 1) == main and
                        HW['crop'](frame, 895, 404, 1, 1) == overlap)
            HW['wait_frame'](guest, label, matches)

        # Same PID, different TIDs. The overlap follows stacking order.
        # Both threads verify the keyboard owner after an actual keystroke.
        window_colors('worker-active', RED, GREEN)
        buttons = {}

        def find_buttons(frame):
            exit_status(frame)
            buttons['Main'] = task_label(frame, 'Main', INACTIVE)
            buttons['Tools'] = task_label(frame, 'Tools', ACTIVE)
            return all(buttons.values()) and buttons['Main'] != buttons['Tools']

        HW['wait_frame'](guest, 'distinct-task-captions', find_buttons)

        def task_click(target, label, active, hidden=None):
            # Click clear of the glyphs. The two side samples belong to
            # only one client each, so hiding differs from lowering it.
            ui.click(buttons[target] + 62, 754)

            def matches(frame):
                exit_status(frame)
                for title, left in buttons.items():
                    if task_label(frame, title, ACTIVE if title == active else INACTIVE) != left:
                        return False
                return ((HW['crop'](frame, 735, 398, 1, 1) == RED) == (hidden != 'Main') and
                        (HW['crop'](frame, 965, 404, 1, 1) == GREEN) == (hidden != 'Tools') and
                        HW['crop'](frame, 895, 404, 1, 1) == (RED if active == 'Main' else GREEN))

            HW['wait_frame'](guest, label, matches)

        # The default bottom taskbar starts at y=740. The popup hugs
        # the work area and preserves the active sibling on passive restore.
        left, top = buttons['Tools'] + 62, 740 - 61

        def menu_text(frame, row, text):
            expected = classic_label(text, bytes.fromhex('ddd7cf'), bytes(3))
            return HW['crop'](frame, left + 4, top + row, len(text) * 6, 9) == expected

        def popup(label, restore=False):
            right_click(ui, left, 754)
            action = '\x18 Restore' if restore else '\x19 Minimize'
            HW['wait_frame'](guest, label, lambda frame:
                             menu_text(frame, 28, 'X Close      Alt + F4') and
                             menu_text(frame, 46, action) and
                             task_label(frame, 'Main', ACTIVE) == buttons['Main'])

        def dismissed(label, hidden=False):
            HW['wait_frame'](guest, label, lambda frame:
                             not menu_text(frame, 28, 'X Close      Alt + F4') and
                             task_label(frame, 'Main', ACTIVE) == buttons['Main'] and
                             HW['crop'](frame, 895, 404, 1, 1) == RED and
                             (HW['crop'](frame, 965, 404, 1, 1) == GREEN) != hidden)

        task_click('Main', 'select-main', 'Main')
        popup('worker-popup-escape')
        ui.key('esc')
        dismissed('escape-dismissed')
        popup('worker-popup-outside')
        ui.click(965, 407)
        ui.move(left, 754)
        dismissed('outside-dismissed')
        popup('worker-popup-minimize')
        ui.click(left + 40, top + 48)
        dismissed('passive-minimize', True)
        popup('worker-popup-restore', True)
        ui.click(left + 40, top + 48)
        dismissed('passive-restore')
        task_click('Main', 'minimize-main', 'Tools', 'Main')
        task_click('Main', 'restore-main', 'Main')
        task_click('Tools', 'select-worker', 'Tools')
        task_click('Tools', 'minimize-worker', 'Main', 'Tools')
        task_click('Tools', 'restore-worker', 'Tools')
        with KEYBOARD(guest) as key:
            key('alt', True)
            key('tab', True)
            key('tab', False)
            HW['wait_frame'](guest, 'highlight-one-sibling', lambda frame:
                             task_label(frame, 'Main', SELECTED) == buttons['Main'] and
                             task_label(frame, 'Tools', ACTIVE) == buttons['Tools'])
            key('alt', False)
        window_colors('main-switched', RED, RED)
        ui.key('m')
        window_colors('main-key', AMBER, AMBER)
        ui.key('alt-tab')
        window_colors('worker-switched', AMBER, GREEN)
        ui.key('w')
        window_colors('worker-key', AMBER, BLUE)
        # A close request must reach Tools even with Main in front. The
        # worker acknowledges both menu actions before a title-bar close.
        ui.click(buttons['Main'] + 62, 754)
        popup('worker-popup-close')
        ui.click(left + 40, top + 30)
        window_colors('worker-close-click', AMBER, GREEN)
        ui.click(buttons['Main'] + 62, 754)
        popup('worker-popup-shortcut')
        ui.key('alt-f4')
        window_colors('worker-close-key', AMBER, RED)
        ui.click(988, 348)
        HW['wait_frame'](guest, 'lower-focused-window', ready)
        ui.key('r')
        HW['wait_frame'](guest, 'restore-kept-focus', lambda frame:
                         HW['crop'](frame, 735, 398, 1, 1) == AMBER)
        ui.click(885, 330)
        ui.move(830, 395)
        HW['wait_frame'](guest, 'upper-layer-over-maximized', lambda frame:
                         HW['crop'](frame, 500, 400, 1, 1) == AMBER and
                         HW['crop'](frame, 895, 404, 1, 1) == BLUE)
        ui.key('q')
        HW['wait_frame'](guest, 'window-control-exit', exit_status)
    check_ini(art, bin_dir, builder, manifest, top=True)
    check_ini(art, bin_dir, builder, manifest, top=False)
    check_ini(art, bin_dir, builder, manifest, top=True, compact=True)
    print('PASS: TASKBAR.INI width, Alt+Tab pagination, folding, palette, show desktop, attachment, button insets and visibility, top context menu')
    print('PASS: same-process taskbar titles, context menu, select/minimize/restore, Alt+Tab, targeted redraw, TID restore, worker input, close, slot reuse and fault cleanup, partial move/resize, local redraw, TID activation, focus query, deactivation, minimize active/all, @ exemption, layers, restore, shade, maximize and hit-testing')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-win-control.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve())
