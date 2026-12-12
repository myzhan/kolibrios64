#!/usr/bin/env python3
"""Check the Video Mode panel, VirtIO previews, and firmware scanout reporting."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import runpy
import tempfile


HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
RUNTIME = HW['runtime']
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']


def matches(frame, x, y, label, ink='121212', paper='f0f0f0'):
    expected = HW['glyph_line'](label, bytes.fromhex(ink), bytes.fromhex(paper))
    return HW['crop'](frame, x, y, len(label)*8, 16) == expected


def size(frame):
    return RUNTIME['parse_ppm'](frame, qemu_row_padding=True)[:2]


def open_panel(guest):
    serial = guest / 'serial.log'
    wait = HW['wait_frame']
    wait(guest, 'boot', lambda _: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
    ui = DESKTOP(guest)
    ui.click(990, 161)
    ui.click(990, 161)
    wait(guest, 'system-panel', lambda f: matches(f, 424, 229, 'KolibriOS System Panel', paper='dce0e7'))
    ui.click(403, 315)
    return ui


def check_virtio(guest, bin_dir, disk):
    vnc = guest / 'vnc.sock'
    with HW['machine'](guest, bin_dir, disk, serial=f'file:{guest / "serial.log"}',
                       devices=('virtio-vga,xres=2048,yres=1536',), vga='none', vnc_socket=vnc):
        ui = open_panel(guest)

        def wait(label, predicate):
            HW['wait_frame'](guest, label, predicate)

        wait('virtio-panel', lambda f: size(f) == (2048, 1536) and matches(f, 196, 148, 'VirtIO GPU'))
        ui.click(389, 226)
        ui.key('f2')
        wait('manual-preview', lambda f: size(f) == (1024, 768) and
             matches(f, 204, 386, 'Keep', paper='daeefa'))
        ui.key('esc')
        wait('reverted', lambda f: size(f) == (2048, 1536) and matches(f, 476, 148, 'Follow host', '326684'))
        ui.click(264, 343)
        ui.key('0')
        ui.key('tab')
        ui.key('0')
        ui.key('f2')
        wait('zero-invalid', lambda f: size(f) == (2048, 1536) and matches(
            f, 196, 430, 'Enter a size from 320 x 240 to 4096 x 3072.', 'b63a47'))
        ui.click(264, 343)
        for key in '1111':
            ui.key(key)
        ui.key('tab')
        for key in '777':
            ui.key(key)
        ui.key('f2')
        wait('custom-preview', lambda f: size(f) == (1111, 777))
        ui.key('esc')
        wait('custom-reverted', lambda f: size(f) == (2048, 1536) and
             matches(f, 204, 386, 'Preview', paper='e2e4e8'))
        ui.click(389, 226)
        ui.key('f2')
        wait('second-preview', lambda f: size(f) == (1024, 768) and matches(f, 204, 386, 'Keep', paper='daeefa'))
        ui.key('ret')
        wait('manual-committed', lambda f: matches(f, 476, 148, 'Manual size', '326684') and
             matches(f, 204, 386, 'Preview', paper='e2e4e8'))

        with RUNTIME['rfb_display'](vnc) as resize:
            resize(1600, 900)
            wait('manual-holds', lambda f: size(f) == (1024, 768) and matches(f, 476, 176, 'Host: 1600 x 900'))

            def widescreen(frame):
                width, height, rgb = RUNTIME['parse_ppm'](frame, qemu_row_padding=True)
                if (width, height) != (1600, 900):
                    return False
                row = rgb[100 * width * 3:101 * width * 3]
                return row[:600] == bytes(600) and row[-600:] == bytes(600) and any(row[600:-600])

            ui.key('f3')
            wait('automatic-preview', widescreen)
            wait('timer-restores-manual', lambda f: size(f) == (1024, 768) and
                 matches(f, 204, 386, 'Preview', paper='e2e4e8'))
            ui.key('f3')
            wait('automatic-again', widescreen)
            ui.key('ret')
            resize(2048, 1536)
            wait('host-follows-again', lambda f: size(f) == (2048, 1536) and
                 matches(f, 476, 148, 'Follow host', '326684') and
                 matches(f, 204, 386, 'Preview', paper='e2e4e8'))
    print('PASS: Video Mode preview, cancel, keep, timeout, manual lock and host resize')


def check_gop(guest, bin_dir, disk):
    with HW['machine'](guest, bin_dir, disk, serial=f'file:{guest / "serial.log"}'):
        ui = open_panel(guest)
        HW['wait_frame'](guest, 'gop-panel', lambda f: matches(f, 196, 148, 'UEFI GOP') and
                         matches(f, 196, 210, 'Firmware selects the output mode at boot.') and
                         matches(f, 196, 236, 'Ctrl+Alt+F9 cycles Fit, Fill and Safe Area.'))
        ui.key('esc')
        HW['wait_frame'](guest, 'back-to-panel', lambda f:
                         matches(f, 424, 229, 'KolibriOS System Panel', paper='dce0e7'))
    print('PASS: Video Mode reports the firmware scanout without changing it')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-vmode.', dir='/tmp') as tmp:
        root = Path(tmp)
        disk = ROOT / 'build/fs-v1/disk-desktop.img'
        with ThreadPoolExecutor(max_workers=2) as pool:
            cases = [pool.submit(check_virtio, root / 'virtio', args.bin_dir.resolve(), disk),
                     pool.submit(check_gop, root / 'gop', args.bin_dir.resolve(), disk)]
            for case in cases:
                case.result()
