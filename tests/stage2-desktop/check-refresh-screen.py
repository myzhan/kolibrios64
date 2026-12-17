#!/usr/bin/env python3
"""Verify Refresh Screen repairs GOP output damage outside the canvas."""
import argparse
from pathlib import Path
import runpy
import tempfile


here = Path(__file__).resolve().parent
hardware = runpy.run_path(str(here / 'check-hardware-boot.py'))
desktop = runpy.run_path(str(here / 'demo-session.py'))
root = desktop['ROOT']
x, y = 700, 180


def check(art, bin_dir, disk):
    fixture = hardware['fixture_kernel'](art, bin_dir, [
        ('video/data.inc', 'video_gop_seeded:       db 0',
         'test_gop_corrupted:      db 0\nvideo_gop_seeded:       db 0'),
        ('drivers/video/gop-framebuffer.inc',
         '        jmp     video_gop_present\n.out:',
         f'''        sub     rsp, 40
        call    video_gop_present
        add     rsp, 40
        cmp     byte [test_gop_corrupted], 0
        jne     .out
        mov     byte [test_gop_corrupted], 1
        mov     eax, [video_gop_fit_height]
        imul    eax, {y}
        xor     edx, edx
        mov     ecx, VIDEO_ST_HEIGHT
        div     ecx
        imul    eax, [video_gop_pitch]
        imul    edx, [video_gop_fit_width], {x}
        shr     edx, 10
        add     eax, edx
        mov     rdx, [video_gop_origin]
        mov     dword [rdx + rax*4], 0x00ff00ff
.out:'''),
    ])
    serial = art / 'serial.log'
    backing = (root / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    offset = (1024*y + x)*4
    original = backing[offset:offset + 3][::-1]

    def pixel(frame):
        return hardware['crop'](frame, x, y, 1, 1)

    with hardware['machine'](art, fixture, disk, serial=f'file:{serial}'):
        hardware['wait_frame'](art, 'gop-damage',
                               lambda frame: pixel(frame) == b'\xff\x00\xff')
        ui = desktop['Desktop'](art)
        ui.click(32, 754)
        ui.click(100, 699)
        for key in 'refrscrn':
            ui.key(key)
        hardware['wait_frame'](art, 'damage-survives-run',
                               lambda frame: pixel(frame) == b'\xff\x00\xff')
        ui.key('ret')
        hardware['wait_frame'](art, 'restored-gop-pixel',
                               lambda frame: pixel(frame) == original)
    print('PASS Refresh Screen forces a full GOP write with an unchanged canvas')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', required=True, type=Path)
    parser.add_argument('--disk', type=Path, default=root / 'build/fs-v1/disk-desktop.img')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-refresh-test-', dir='/tmp') as directory:
        check(Path(directory), args.bin_dir.resolve(), args.disk.resolve())
