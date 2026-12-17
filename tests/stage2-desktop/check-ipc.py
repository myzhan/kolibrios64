#!/usr/bin/env python3
"""Exchange messages between two independent instances of the IPC example."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
UI = runpy.run_path(str(HERE / 'demo-session.py'))
run_command = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
matches = runpy.run_path(str(HERE / 'check-mp3info.py'))['matches']
ROOT = HW['REPO']
INK, PAPER, GREY, RED, BLACK = (bytes.fromhex(s) for s in
                               ('224466', 'ffffff', 'dddddd', 'ff0000', '000000'))
LEFT, RIGHT, TOP = 100, 536, 124


def read_pid(rgb, x):
    if not matches(rgb, x+16, TOP+10, 'PROCESS ID FOR THIS APP:', INK, PAPER):
        return None
    digits = ''
    for i in range(19):
        digit = next((d for d in '0123456789'
                      if matches(rgb, x+216+i*8, TOP+10, d, BLACK, PAPER)), None)
        if digit is None:
            break
        digits += digit
    return digits if len(digits) >= 4 else None


def check(art, bin_dir):
    art.mkdir(parents=True, exist_ok=True)
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    assert '/PROGRAMS/IPC.BIN' in manifest and '/KOLIBRIOS/DEVELOP/EXAMPLES/IPC' in manifest
    disk = art / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    serial = art / 'serial.log'
    with HW['machine'](art, bin_dir, memory=256, serial=f'file:{serial}',
                       drives=[f'if=virtio,format=raw,file={disk}']):
        ui = UI['Desktop'](art)
        ui.wait('desktop', lambda _: serial.exists() and b'K64-FOUNDATION-OK' in serial.read_bytes())

        def send(pid, text, colon=False):
            for key in pid:
                ui.key(key)
            if colon or len(pid) > 4:
                ui.key('shift-semicolon')
            for key in text:
                ui.key('shift-semicolon' if key == ':' else key)
            ui.key('ret')

        def row(x, index, sender, text):
            y = TOP+112+16*index
            ui.wait(text, lambda rgb: matches(rgb, x+22, y, sender, RED, GREY)
                    and matches(rgb, x+200, y, text, INK, GREY))

        run_command(ui, 'ipc')
        left = ui.wait('first PID', lambda frame: read_pid(frame, LEFT))
        run_command(ui, 'ipc right')
        right = ui.wait('second PID', lambda frame: read_pid(frame, RIGHT))
        assert int(left) and int(right) and left != right
        send(left, 'a:bc')
        row(LEFT, 0, right, 'A:BC')
        send(left, 'next', colon=True)
        row(LEFT, 1, right, 'NEXT')
        ui.click(LEFT+338, TOP+98)
        row(LEFT, 0, right, 'NEXT')
        ui.wait('second row cleared', lambda rgb: matches(rgb, LEFT+200, TOP+128, '    ', INK, GREY))
        ui.click(LEFT+28, TOP+45)
        send(right, 'reply')
        row(RIGHT, 0, left, 'REPLY')
        # Nine visible rows plus one pending record in the native mailbox.
        for i in range(1, 10):
            send(right, str(i))
        row(RIGHT, 8, left, '8')
        ui.click(RIGHT+338, TOP+98)
        row(RIGHT, 0, left, '1')
        row(RIGHT, 8, left, '9')
        ui.click(RIGHT+28, TOP+45)
        ui.key('esc')
        ui.wait('right window closed', lambda rgb: not read_pid(rgb, RIGHT))
        ui.click(LEFT+28, TOP+45)
        send(right, 'gone')
        ui.wait('stale PID', lambda rgb: matches(rgb, LEFT+16, TOP+64, 'No such process.', INK, PAPER))
        row(LEFT, 0, right, 'NEXT')
    print('PASS IPC two-way PID delivery, FIFO pop and backlog, retained sender and departed target')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--art-dir', type=Path)
    args = parser.parse_args()
    if args.art_dir:
        check(args.art_dir.resolve(), args.bin_dir.resolve())
    else:
        with tempfile.TemporaryDirectory(prefix='k64-ipc.') as tmp:
            check(Path(tmp), args.bin_dir.resolve())
