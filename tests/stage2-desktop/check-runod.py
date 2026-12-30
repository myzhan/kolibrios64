#!/usr/bin/env python3
"""Check the native program and save dialogs through RunOD and Heed."""

import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))
AC97SND = runpy.run_path(str(HERE / 'check-ac97snd.py'))
MATCH = AC97SND['mp3info']['matches']
ROOT = HW['REPO']
FAT = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))['Fat32']
PROBE = 'Probe With Space.BIN'
CLIENT_X = 275
CLIENT_Y = 564


def text(label, x, y, ink='e9edf2', background='182532'):
    return lambda frame: MATCH(frame, x, y, label, bytes.fromhex(ink),
                               bytes.fromhex(background))


def type_line(ui, value):
    keys = {' ': 'spc', '"': 'shift-apostrophe', '.': 'dot', '/': 'slash'}
    for char in value:
        ui.key(keys.get(char, char))


def check_save_dialog(ui, disk):
    def volume():
        return FAT(disk.read_bytes(), long_names=True)

    def pick_entry(entries, name):
        index = next(i for i, entry in enumerate(entries) if entry.name.upper() == name)
        for key in ['right'] * (index // 11) + ['down'] * (index % 11):
            ui.key(key)
        ui.key('ret')

    def picker(frame):
        return any(HW['runtime']['caption_at'](frame, 'Save file', x, y)
                   for x, y in ((200, 204), (328, 324)))

    def editor_text(label, y, ink):
        return lambda frame: any(text(label, 210 + dx, y + dy, ink)(frame)
                                 for dx, dy in ((0, 0), (128, 120)))

    def pick_folder():
        ui.key('f3')
        ui.wait('Save file dialog', picker)
        pick_entry(volume().root(), 'SAVE')

    AC97SND['run_command'](ui, 'heed /save/source.bin')
    ui.wait('Heed opened source', editor_text('Opened.', 503, 'ade8f4'))
    ui.key('4')
    ui.key('1')
    ui.key('f4')
    type_line(ui, 'kept')
    ui.key('f3')
    ui.wait('initial Save file dialog', picker)
    ui.key('esc')
    ui.wait('cancel returns to the original typed path', editor_text('kept', 522, 'e9edf2'))
    pick_folder()
    ui.key('f4')
    type_line(ui, 'bad/name')
    ui.key('ret')
    ui.wait('invalid filename rejected', lambda frame:
            any(text('Enter a valid filename in the current folder.', x, y, 'ade8f4')(frame)
                for x, y in ((204, 487), (332, 607))))
    ui.key('f4')
    type_line(ui, 'copy out.bin')
    ui.key('ret')
    ui.wait('new file saved', editor_text('Saved.', 503, 'ade8f4'))
    assert volume().read('/SAVE/copy out.bin') == b'ABC'
    assert volume().read('/SAVE/SOURCE.BIN') == b'ZBC'

    ui.key('f4')
    pick_folder()
    entries = volume().readdir('/SAVE')
    pick_entry(entries, 'SOURCE.BIN')
    ui.wait('read-only target rejected', lambda frame:
            any(text('This path cannot be used for saving.', x, y, 'ade8f4')(frame)
                for x, y in ((204, 487), (332, 607))))
    pick_entry(entries, 'EXIST.BIN')
    ui.wait('existing file requires confirmation', lambda frame:
            any(text('Replace the existing file?', x, y, 'ade8f4')(frame)
                for x, y in ((204, 268), (332, 388))))
    ui.key('esc')
    assert volume().read('/SAVE/EXIST.BIN') == b'old'
    ui.key('ret')
    ui.key('ret')
    ui.wait('confirmed replacement saved', editor_text('Saved.', 503, 'ade8f4'))
    assert volume().read('/SAVE/EXIST.BIN') == b'ABC'


def check(art, bin_dir):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
    probe = art / 'probe.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'runod-probe.asm', probe],
                   env={**os.environ, 'INCLUDE': str(fork / 'include')}, check=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    # Old installations have only FILES.BIN. Check both open and save there.
    files = {k: v for k, v in files.items() if k.upper() != '/SYS/FILE MANAGERS/OPENDIAL'}
    files.pop('/PROGRAMS/RUNOD.BIN', None)
    files['/' + PROBE] = probe
    files['/SYS/PROBE RUN'] = probe
    files['/PROGRAMS/OLDPROBE.BIN'] = probe
    for name, data in {'SOURCE.BIN': b'ZBC', 'EXIST.BIN': b'old'}.items():
        source = art / name
        source.write_bytes(data)
        files['/SAVE/' + name] = source
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](
        manifest=files, writable_paths=('/SAVE/EXIST.BIN',))[0])
    entries = FAT(disk.read_bytes(), long_names=True).root()
    index = next(i for i, entry in enumerate(entries) if entry.name.upper() == PROBE.upper())
    serial = art / 'serial.log'

    def picker(frame):
        return any(HW['runtime']['caption_at'](frame, 'Open file', x, y)
                   for x, y in ((200, 204), (328, 324)))

    def launched(_):
        fs = FAT(disk.read_bytes(), long_names=True)
        return any(entry.name == 'RUNOD.OK' for entry in fs.root()) and fs.read('/RUNOD.OK') == b'OK'

    with HW['machine'](art, bin_dir, serial=f'file:{serial}',
                       drives=(f'if=none,id=runod,file={disk},format=raw',),
                       devices=('virtio-blk-pci-transitional,drive=runod',)):
        ui = DESKTOP['Desktop'](art)
        ui.wait('boot', lambda _: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
        AC97SND['run_command'](ui, '/sys/run')
        ui.wait('RunOD', text('Type the name of a program', CLIENT_X+8, CLIENT_Y+4))
        type_line(ui, 'missing')
        ui.key('ret')
        ui.wait('invalid program status', text('Could not open or start this program.',
                                                CLIENT_X+8, CLIENT_Y+82, 'ade8f4'))
        ui.key('insert')
        ui.wait('Insert opens Files', picker)
        ui.key('esc')
        ui.wait('Cancel leaves the command untouched',
                text('missing', CLIENT_X+12, CLIENT_Y+28, 'e9edf2', '263b4c'))
        ui.click(CLIENT_X+421, CLIENT_Y+34)
        ui.wait('Browse opens Files', picker)
        for key in ['right'] * (index // 11) + ['down'] * (index % 11):
            ui.key(key)
        ui.key('ret')
        ui.wait('quoted file returned', text(f'"/{PROBE}"', CLIENT_X+12, CLIENT_Y+28,
                                             'e9edf2', '263b4c'))
        type_line(ui, ' 42 "two words"')
        ui.click(CLIENT_X+237, CLIENT_Y+64)
        ui.wait('arguments delivered to the picked program', launched)
        ui.wait('RunOD stays open after launching',
                text('Program started successfully.', CLIENT_X+8, CLIENT_Y+82, 'ade8f4'))
        for cmd, name in [('"probe run"42 "two words"', 'SYS.OK'),
                          ('oldprobe 42 "two words"', 'ALIAS.OK')]:
            ui.key('ctrl-a')
            type_line(ui, cmd)
            ui.key('ret')
            def complete(_):
                fs = FAT(disk.read_bytes(), long_names=True)
                return any(e.name == name for e in fs.root()) and fs.read('/'+name) == b'OK'
            ui.wait('RunOD executes ' + cmd, complete)
        ui.key('esc')
        ui.wait('Escape closes RunOD', lambda frame:
                not text('Type the name of a program', CLIENT_X+8, CLIENT_Y+4)(frame))
        check_save_dialog(ui, disk)
    print('PASS: /SYS/RUN system lookup, legacy fallback, adjacent arguments, Browse, Insert, cancellation, quoted launch path, arguments and result')
    print('PASS: Heed Save As browses, cancels, rejects invalid names, creates and confirms replacement')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-runod.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())
