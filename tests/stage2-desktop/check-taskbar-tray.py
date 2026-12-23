#!/usr/bin/env python3
"""Verify the native tray keyboard layouts and the CPU meter in QEMU."""

import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile
import time


HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
FAT = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))
GREEN = bytes.fromhex('3cb05c')


def classic_label(frame, value):
    font = (ROOT / 'kernel/desktop/assets/classic-font.raw').read_bytes()
    white, blue = bytes.fromhex('ffffff'), bytes.fromhex('0080ff')
    expected = b''.join(white if col < 5 and font[ch*9+row] & (1<<col) else blue
                        for row in range(9) for ch in value.encode('ascii') for col in range(6))
    return HW['crop'](frame, 955, 750, len(value)*6, 9) == expected


def text(frame, x, y, label, ink='121212', paper='f0f0f0'):
    glyphs = HW['glyph_line'](label, bytes.fromhex(ink), bytes.fromhex(paper))
    return HW['crop'](frame, x, y, len(label)*8, 16) == glyphs


def cpu_pixels(frame):
    return HW['crop'](frame, 976, 743, 1, 22).count(GREEN)


def check_original_settings(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = builder['load_manifest'](ROOT / 'user/desktop-manifest.json')
    ini = work / 'lang.ini'
    ini.write_bytes(b'\xef\xbb\xbf[START]\r\nstartlng = 8\r\n'
                    b'[comkey]\nccomkey1=8\nccomkey2=3\nccomkey3=4\n'
                    b'[altkey]\naltkey1=0\naltkey2=1\naltkey3=5x\naltkey0=2\n')
    manifest['/SETTINGS/LANG.INI'] = ini
    tray = work/'taskbar.ini'
    tray.write_bytes(b'[Variables]\nPanelHeight=9x\nSoftenHeight=99\n'
                     b'[Flags]\nCpuUsage=1\nChangeLang=2\n'
                     b'[ApplicationsPaths]\nCpuUsage=/PROGRAMS/SYSMON.BIN\nClock=/SYS/GMON\n')
    manifest['/SETTINGS/TASKBAR.INI'] = tray
    keymap = work / 'keymap.key'
    table = bytearray((ROOT / 'kernel/desktop/assets/classic-keymaps.raw').read_bytes())
    table[7 * 3 * 128 + 0x1e] = ord('x')  # Italian normal plane, physical A
    keymap.write_bytes(table)
    manifest['/SETTINGS/KEYMAP.KEY'] = keymap
    disk = work / 'original-settings.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    guest = work / 'original-settings'
    serial = guest / 'serial.log'
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    with HW['machine'](guest, bin_dir, serial=f'file:{serial}', cpus=2, memory=256,
                       drives=(drive,), devices=('virtio-blk-pci,drive=desktop',)):
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and
                         'K64-FOUNDATION-OK' in serial.read_text())
        ui = DESKTOP(guest)

        def layout(value):
            HW['wait_frame'](guest, 'original-layout-' + value, lambda f: classic_label(f, value))

        layout('It')
        ui.key('ctrl-shift-s')
        layout('It')
        ui.key('shift-shift_r')
        layout('De')
        ui.key('ctrl-shift')
        layout('Ru')
        ui.click(958, 753)
        ui.move(905, 710)
        layout('It')
        ui.key('alt-0')
        layout('Fi')
        ui.key('alt-3')
        layout('Ua')
        ui.key('ctrl-shift')
        layout('It')
        ui.key('alt-1')
        ui.click(102, 95)
        ui.click(102, 95)
        HW['wait_frame'](guest, 'original-layout-editor',
                         lambda f: text(f, 158, 150, 'Untitled', '000000', 'ffffff'))
        ui.key('a')
        ui.key('alt-2')
        ui.key('ctrl-s')
        HW['wait_frame'](guest, 'original-layout-save',
                         lambda f: text(f, 159, 582, 'Save as', '000000', 'eaeaea'))
        for key in ('slash', 'm', 'a', 'p', 'dot', 't', 'x', 't', 'ret'):
            ui.key(key)
        HW['wait_frame'](guest, 'original-layout-saved',
                         lambda f: text(f, 158, 150, 'map.txt', '000000', 'ffffff'))
        assert FAT['Fat32'](disk.read_bytes()).read('/MAP.TXT') == b'x'
        ui.key('esc')
        ui.click(976, 754)
        HW['wait_frame'](guest, 'custom-meter', lambda f: text(f, 180, 136, 'Process'))
        ui.key('esc')
        ui.click(1000, 754)
        HW['wait_frame'](guest, 'custom-clock', lambda f:
                         text(f, 312, 184, 'CPU load', 'efff65', '5080d0'))

    taskbar = work / 'taskbar.cfg'
    taskbar.write_bytes(struct.pack('<4sIIIII', b'KTB1', 477, 28, 4, 3, 2))
    manifest['/SETTINGS/TASKBAR64.CFG'] = taskbar
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    guest = work / 'native-settings-precedence'
    with HW['machine'](guest, bin_dir, disk, cpus=2, memory=256):
        HW['wait_frame'](guest, 'native-layout-precedence', lambda f: classic_label(f, 'De'))
    print('PASS: LANG.INI and KEYMAP.KEY, three-layout cycle, custom Alt slots, native override')


def check(work, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = work / 'trayload.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'tray-load.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = builder['load_manifest'](ROOT / 'user/desktop-manifest.json')
    manifest['/PROGRAMS/TRAYLOAD.BIN'] = probe
    disk = work / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    drive = f'if=none,id=desktop,format=raw,file={disk}'

    def boot(guest):
        serial = guest / 'serial.log'
        return HW['machine'](guest, bin_dir, serial=f'file:{serial}', cpus=2, drives=(drive,),
                             devices=('virtio-blk-pci,drive=desktop',))

    def desktop(guest):
        serial = guest / 'serial.log'
        HW['wait_frame'](guest, 'boot', lambda _: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
        return DESKTOP(guest)

    guest = work / 'configure'
    with boot(guest):
        ui = desktop(guest)

        def wait(label, predicate):
            HW['wait_frame'](guest, label, predicate)

        def layout(value):
            label = f'layout-{value}-caps' if value.isupper() else f'layout-{value}'
            wait(label, lambda frame: classic_label(frame, value))

        def type_text(value):
            special = {'/': 'slash', '.': 'dot', ' ': 'spc'}
            for ch in value:
                ui.key(special.get(ch, ch))

        # The serial boot marker can precede the first taskbar repaint.
        stock = (ROOT / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
        english_label = b''.join(stock[i:i+3][::-1] for y in range(749, 760)
                                 for i in range((y*1024+953)*4, (y*1024+971)*4, 4))
        wait('english-at-boot', lambda f: HW['crop'](f, 953, 749, 18, 11) == english_label)
        ui.click(990, 161)
        ui.click(990, 161)
        wait('system-panel', lambda f: text(f, 424, 229, 'KolibriOS System Panel', paper='dce0e7'))
        ui.click(210, 389)
        wait('docky-tab', lambda f: text(f, 167, 153, 'Dock position'))
        ui.key('f6')
        wait('keyboard-options', lambda f: text(f, 468, 351, 'Startup keyboard layout'))
        ui.click(480, 311)              # CPU usage starts enabled in the stock INI
        ui.click(480, 311)              # restore after toggling
        for _ in range(3):              # Startup layout English -> Russian
            ui.click(485, 399)
        ui.key('f2')
        layout('Ru')
        ui.key('esc')
        ui.key('esc')

        ui.click(958, 753)
        ui.move(905, 710)
        wait('english-after-click', lambda f: HW['crop'](f, 953, 749, 18, 11) == english_label)
        ui.key('ctrl-shift')
        layout('Ru')
        ui.key('alt-3')
        layout('Ua')
        ui.key('alt-2')
        layout('Ru')
        ui.click(102, 95)
        ui.click(102, 95)
        wait('cedit', lambda f: text(f, 158, 150, 'Untitled', '000000', 'ffffff'))
        type_text('ghbdtn ')
        ui.key('caps_lock')
        layout('RU')
        type_text('ghbdtn')
        ui.key('caps_lock')
        layout('Ru')
        ui.key('alt-1')
        ui.key('ctrl-s')
        wait('save-as', lambda f: text(f, 159, 582, 'Save as', '000000', 'eaeaea'))
        type_text('/layout.txt')
        ui.key('ret')
        wait('saved-document', lambda f: text(f, 158, 150, 'layout.txt', '000000', 'ffffff'))
        assert FAT['Fat32'](disk.read_bytes()).read('/LAYOUT.TXT') == 'привет ПРИВЕТ'.encode('cp866')
        ui.key('esc')

        wait('idle-meter', lambda f: cpu_pixels(f) <= 5 and
             HW['crop'](f, 976, 744, 1, 1) == bytes.fromhex('b02326'))
        ui.click(32, 754)
        ui.click(100, 699)
        wait('run', lambda f: any(text(f, x, y, 'Open a program', 'ade8f4', '182532')
                                  for x, y in ((214, 252), (342, 372))))
        type_text('/programs/trayload.bin')
        ui.key('ret')
        peak = 0

        def busy(frame):
            nonlocal peak
            peak = max(peak, cpu_pixels(frame))
            return peak >= 9

        try:
            wait('busy-meter', busy)
        except ValueError as err:
            raise ValueError(f'CPU load meter peaked at {peak} of 22 pixels') from err
        wait('idle-after-load', lambda f: cpu_pixels(f) <= 5)
        ui.click(976, 754)
        wait('cpu-monitor', lambda f: text(f, 312, 184, 'CPU load', 'efff65', '5080d0'))

    persisted = FAT['Fat32'](disk.read_bytes(), long_names=True).read('/SETTINGS/TASKBAR64.CFG')
    assert struct.unpack('<4sIIIII', persisted) == (b'KTB1', 989, 28, 4, 3, 3)
    guest = work / 'reboot'
    with boot(guest):
        desktop(guest)
        HW['wait_frame'](guest, 'startup-russian', lambda f: classic_label(f, 'Ru'))
    print('PASS: tray keyboard shortcuts, saved CP866 text, restored layout and live CPU meter')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-tray.', dir='/tmp') as work:
        work = Path(work)
        bin_dir = options.bin_dir.resolve()
        check(work, bin_dir)
        check_original_settings(work, bin_dir)
