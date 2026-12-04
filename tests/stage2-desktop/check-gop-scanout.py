#!/usr/bin/env python3
"""Check GOP scaling and a synthetic RGBX handover."""

import argparse
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import runpy
import shutil
import subprocess

REPO = Path(__file__).resolve().parents[2]
hardware = runpy.run_path(str(Path(__file__).with_name('check-hardware-boot.py')))
CANVAS_WIDTH, CANVAS_HEIGHT = 1024, 768


def build_loader(art, bin_dir, preferred=None, rgbx=False, reject_4k=False,
                 bad_edid=False, discovered=False):
    tree = art / 'source'
    shutil.copytree(REPO / 'kernel', tree, dirs_exist_ok=True)
    boot = tree / 'boot/bootx64.asm'
    source = boot.read_text()
    if preferred:
        width, height = preferred
        edid = bytearray(128)
        edid[:8] = bytes.fromhex('00ffffffffffff00')
        edid[54:56] = bytes.fromhex('e83a')  # nonzero detailed-timing clock
        edid[56], edid[58] = width & 255, (width >> 8) << 4
        edid[59], edid[61] = height & 255, (height >> 8) << 4
        edid[-1] = (-sum(edid) + int(bad_edid)) & 255
        fixture = 'fixture_edid: db ' + ','.join(str(value) for value in edid)
        if discovered:
            original = '''        fstcall qword [r10 + EFI_BOOT_SERVICES.HandleProtocol], \\
                [r13], r12, gop_edid_interface'''
            replacement = '''        lea     rax, [gop_edid_discovered_guid]
        cmp     r12, rax
        mov     eax, 1
        jne     .fixture_edid_status
        lea     rax, [fixture_edid_interface]
        mov     [gop_edid_interface], rax
        xor     eax, eax
.fixture_edid_status:'''
            fixture += '\nalign 8\nfixture_edid_interface: dd 128, 0\n                        dq fixture_edid'
        else:
            original = '        fstcall gop_read_preferred'
            replacement = '        lea     rcx, [fixture_edid]\n        call    gop_parse_edid'
        if source.count(original) != 1:
            raise ValueError('missing EDID fixture anchor')
        source = source.replace(original, replacement)
        source = source.replace('gop_edid_guid:', fixture + '\ngop_edid_guid:')
    if rgbx:
        original = '        mov     [gop_format], eax'
        if source.count(original) != 1:
            raise ValueError('missing GOP format fixture anchor')
        source = source.replace(original, '        mov     dword [gop_format], 0')
    if reject_4k:
        original = '        fstcall qword [r10 + EFI_GRAPHICS_OUTPUT_PROTOCOL.SetMode], r10, r12'
        if source.count(original) != 1:
            raise ValueError('missing GOP SetMode fixture anchor')
        source = source.replace(original, f'''        cmp     r15d, (1 shl 25) + 2048*1536 + 1
        jb      .fixture_setmode
        mov     eax, 1
        jmp     .fixture_mode_status
.fixture_setmode:
{original}
.fixture_mode_status:''')
    boot.write_text(source)

    fork = Path(os.environ.get('FASM2_DIR', str(REPO.parent / 'fasm2'))).resolve()
    fasmg = os.environ.get('FASMG', str(fork / 'build/fasm2-bootstrap/fasmg-macos-x64'))
    output = art / 'bin'
    output.mkdir(exist_ok=True)
    shutil.copyfile(bin_dir / 'KERNEL64.BIN', output / 'KERNEL64.BIN')
    subprocess.run([fasmg, "-iInclude 'fasm2.inc'", str(boot), str(output / 'BOOTX64.EFI')],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    return output


def compare(ppm, wallpaper, size, rgbx):
    width, height, pixels = hardware['runtime']['parse_ppm'](ppm)
    if (width, height) != size:
        return False
    fit_width = min(width, height * CANVAS_WIDTH // CANVAS_HEIGHT)
    fit_height = min(height, width * CANVAS_HEIGHT // CANVAS_WIDTH)
    left = (width - fit_width) // 2
    top = (height - fit_height) // 2
    left_margin = bytes(left * 3)
    right_margin = bytes((width - left - fit_width) * 3)
    black_row = bytes(width * 3)
    source_columns = [column * CANVAS_WIDTH // fit_width for column in range(fit_width)]
    # Ignore moving clock digits and the cursor sprite. Both are layered
    # onto the source canvas and have independent desktop checks.
    for row in range(height):
        screen_row = pixels[row * width * 3:(row + 1) * width * 3]
        if not top <= row < top + fit_height:
            if screen_row != black_row:
                return False
            continue
        source_y = (row - top) * CANVAS_HEIGHT // fit_height
        if (screen_row[:left * 3] != left_margin
                or screen_row[(left + fit_width) * 3:] != right_margin):
            return False
        texture_row = source_y * CANVAS_WIDTH * 4
        for column, source_x in enumerate(source_columns, left):
            if (750 <= source_y <= 758 and 987 <= source_x < 1017
                    or 387 <= source_y < 399 and 517 <= source_x < 529):
                continue
            start = texture_row + source_x * 4
            expected = wallpaper[start:start + 3]
            if not rgbx:
                expected = expected[::-1]
            if screen_row[column * 3:(column + 1) * 3] != expected:
                return False
    return True


def check(art, bin_dir):
    wallpaper = (REPO / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    ramdisk = REPO / 'build/fs-v1/disk-desktop.img'
    def verify(label, size, *, preferred=None, rgbx=False, firmware_mode=None,
               reject_4k=False, bad_edid=False, discovered=False, firmware_edid=True):
        case = art/label
        loader = bin_dir
        if preferred or rgbx or reject_4k:
            loader = build_loader(case, bin_dir, preferred, rgbx, reject_4k, bad_edid, discovered)
        options = {}
        if firmware_mode:
            width, height = firmware_mode
            device = f'VGA,vgamem_mb=64,xres={width},yres={height}'
            if not firmware_edid:
                device += ',edid=off'
            options = {'vga': 'none', 'devices': (device,)}
        with hardware['machine'](case, loader, ramdisk, **options):
            hardware['wait_frame'](case, 'desktop',
                                   lambda frame: compare(frame, wallpaper, size, rgbx))
        width, height = size
        print(f'PASS: {label}, {width}x{height}, desktop pixels and output boundaries')

    with ThreadPoolExecutor(max_workers=2) as workers:
        cases = (
            workers.submit(verify, 'small-edid', (800, 600), preferred=(800, 600)),
            workers.submit(verify, 'qhd-edid', (2560, 1440), preferred=(2560, 1440),
                           firmware_mode=(2560, 1440)),
            workers.submit(verify, 'fhd-edid-on-uhd-firmware', (1920, 1080),
                           preferred=(1920, 1080), firmware_mode=(3840, 2160)),
            workers.submit(verify, 'discovered-edid-on-uhd-firmware', (1920, 1080),
                           preferred=(1920, 1080), firmware_mode=(3840, 2160), discovered=True),
            workers.submit(verify, 'wide-rgbx-handover', (1920, 1080), preferred=(1920, 1080), rgbx=True),
            workers.submit(verify, 'uhd-edid', (3840, 2160),
                           preferred=(3840, 2160), firmware_mode=(3840, 2160)),
            workers.submit(verify, 'tall-edid', (3200, 2400),
                           preferred=(3200, 2400), firmware_mode=(3840, 2160)),
            workers.submit(verify, 'setmode-fallback', (2048, 1536), preferred=(3840, 2160),
                           firmware_mode=(1920, 1080), reject_4k=True),
            workers.submit(verify, 'bad-edid-firmware-fallback', (2048, 1536),
                           preferred=(800, 600), firmware_mode=(2048, 1536), bad_edid=True),
            workers.submit(verify, 'firmware-without-edid', (2048, 1536),
                           firmware_mode=(1920, 1080), firmware_edid=False),
        )
        for result in cases:
            result.result()


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    parser.add_argument('--bin-dir', required=True, type=Path)
    options = parser.parse_args()
    check(options.art_dir.resolve(), options.bin_dir.resolve())
