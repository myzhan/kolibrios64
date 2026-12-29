#!/usr/bin/env python3
"""Check GOP scaling and a synthetic RGBX handover."""

import argparse
from concurrent.futures import ThreadPoolExecutor
import json
import os
from pathlib import Path
import runpy
import shutil
import socket
import struct
import subprocess
import time
import tempfile

REPO = Path(__file__).resolve().parents[2]
hardware = runpy.run_path(str(Path(__file__).with_name('check-hardware-boot.py')))
CANVAS_WIDTH, CANVAS_HEIGHT = 1024, 768


def detailed(width, height, flags=0x80, unit=1):
    # DisplayID encodes the active dimensions, clock and porches minus one.
    clock = {(1920, 1080): 148500, (2560, 1440): 241500, (3840, 2160): 594000}
    return ((clock[width, height] // unit - 1).to_bytes(3, 'little') + bytes([flags]) +
            struct.pack('<8H', width-1, 279, 87, 43, height-1, 44, 3, 4))


def displayid_blocks(case):
    def extension(data):
        body = data.ljust(127, b'\0')
        return body + bytes([-sum(body) & 255])

    def section(timings, *, v1=False, rev=0, tail=b'', corrupt=False):
        data = bytes([3 if v1 else 0x22, rev, len(timings)]) + timings + tail
        body = bytes([0x13 if v1 else 0x20, len(data), 3, 0]) + data
        return extension(bytes([0x70]) + body + bytes([(-sum(body) + corrupt) & 255]))

    fhd = detailed(1920, 1080)
    uhd = detailed(3840, 2160)
    cta = extension(bytes((2, 3, 6, 0, 0x41, 16)))
    if case == 'v1':
        return [section(detailed(2560, 1440, unit=10), v1=True)]
    if case == 'preferred':
        return [cta, section(detailed(1920, 1080, 0) + uhd, rev=1)]
    if case == 'base':
        return [section(uhd)]
    if case == 'fallback':
        return [section(detailed(1920, 1080, 0), rev=2)]
    if case == 'cta-first':
        return [section(detailed(3840, 2160, 0)), cta]
    if case == 'malformed':
        # An outer EDID checksum alone cannot validate the inner section.
        # A valid first timing must not hide a truncated trailing block.
        return [section(uhd, corrupt=True), section(uhd, tail=b'\x81\0'),
                section(uhd, tail=b'\x81\0\1'), section(uhd + b'\0'),
                section(uhd, rev=2), section(detailed(3840, 2160, 0x90)), section(fhd)]
    raise ValueError(case)


def preference_blocks(case):
    """A compatibility 1080p base DTD precedes the CTA preference."""
    def cta(data, descriptors=b'', corrupt=False):
        payload = bytes((2, 3, 4+len(data), 0)) + data + descriptors
        return payload.ljust(127, b'\0') + bytes([(-sum(payload)+corrupt) & 255])

    def preferences(*refs):
        return bytes([0xe1+len(refs), 0x0d, *refs])

    def type7(width, height, flags=4):
        return bytes((0xf6, 0x22, 2)) + detailed(width, height, flags)

    def type10(*records, extra=0, tail=b''):
        desc = b''.join(struct.pack('<BHHB', flags, w-1, h-1, 59) + bytes(extra)
                        for w, h, flags in records) + tail
        return bytes((0xe2 + len(desc), 0x2a, extra << 4)) + desc

    if case == 'vfp-type7':
        return [cta(preferences(145, 16)), cta(type7(3840, 2160))]
    if case == 'vfp-type10':
        return [cta(type7(3840, 2160, 0x14) + preferences(145, 146, 147, 16)),
                cta(type10((3840, 2160, 0x82), (2560, 1440, 2), extra=1))]
    if case == 'vfp-last':
        block = type10(*[(1920, 1080, 2)]*4)
        return [cta(preferences(160, 16) + block*3),
                cta(type10(*[(1920, 1080, 2)]*3, (2560, 1440, 2)) + type7(3840, 2160))]
    if case == 'vfp-truncated':
        return [cta(preferences(145, 146, 16) + type10((3840, 2160, 2), tail=b'x')),
                cta(type7(3840, 2160))]
    if case == 'vfp-vtdb-corrupt':
        return [cta(preferences(145, 16)), cta(type7(3840, 2160), corrupt=True),
                cta(type7(2560, 1440))]
    vdb = bytes((0x42, 16, 97))
    # DTD 2 is interlaced. DTD 3 is a progressive 2560x1440 mode.
    dtd = bytes.fromhex('565e 00a0a0 a02950 30203500 000000 00001a')
    timings = dtd[:17] + b'\x9a' + dtd
    if case == 'vfp-direct':
        return [cta(vdb), cta(preferences(97, 16))]
    if case == 'vfp-forward':
        return [cta(vdb + preferences(130, 131, 16)), cta(b'', timings)]
    if case == 'vfp-reserved':
        return [cta(preferences(128, 144, 145, 225, 107, 16))]
    if case == 'vfp-base':
        return [cta(preferences(129, 97))]
    if case == 'vfp-invalid':
        return [cta(preferences(97) + b'\x5f'), cta(preferences(97), corrupt=True)]
    if case == 'vfp-corrupt-ref':
        return [cta(preferences(130, 16)), cta(b'', dtd, corrupt=True), cta(b'', dtd)]
    raise ValueError(case)


def build_loader(art, bin_dir, preferred=None, rgbx=False, reject_4k=False,
                 bad_edid=False, discovered=False, cta=None, masks=False, displayid=None):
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
        if displayid:
            if displayid != 'base':
                edid[54:72] = bytes(18)
            blocks = displayid_blocks(displayid)
            edid[126] = len(blocks)
            edid[127] = -sum(edid[:127]) & 255
            edid.extend(b''.join(blocks))
        if cta and cta.startswith('vfp-'):
            blocks = preference_blocks(cta)
            edid[126] = len(blocks)
            edid[127] = -sum(edid[:127]) & 255
            edid.extend(b''.join(blocks))
        elif cta:
            edid[54:72] = bytes(18)
            edid[126] = 1
            edid[127] = -sum(edid[:127]) & 255
            extension = bytearray(128)
            extension[:6] = bytes((2, 3, 6, 0, 0x41, 97))
            if cta == 'overrun':
                extension[4] = 0x5f
            extension[127] = (-sum(extension) + int(cta == 'corrupt')) & 255
            edid.extend(extension[:64] if cta == 'short' else extension)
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
            fixture += f'\nalign 8\nfixture_edid_interface: dd {len(edid)}, 0\n                        dq fixture_edid'
        else:
            original = '        fstcall gop_read_preferred'
            replacement = f'        lea     rcx, [fixture_edid]\n        mov     edx,{len(edid)}\n        call    gop_parse_edid'
        if source.count(original) != 1:
            raise ValueError('missing EDID fixture anchor')
        source = source.replace(original, replacement)
        source = source.replace('gop_edid_guid:', fixture + '\ngop_edid_guid:')
    if masks:
        # Supply a private copy, without changing firmware-owned mode tables.
        original = 'proc gop_pixel_format\n'
        assert source.count(original) == 1
        source = source.replace(original, original + """        push    rcx
        sub     rsp,40
        mov     rcx,rsp
        mov     dword [rcx+EFI_GRAPHICS_OUTPUT_MODE_INFORMATION.PixelFormat],2
        lea     rax,[rcx+EFI_GRAPHICS_OUTPUT_MODE_INFORMATION.PixelInformation]
        mov     dword [rax],0xff0000
        mov     dword [rax+4],0xff00
        mov     dword [rax+8],0xff
        mov     dword [rax+12],0xff000000
        call    test_pixel_format
        add     rsp,40
        pop     rcx
        ret
endp
proc test_pixel_format
""")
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


def viewport(size, policy):
    width, height = size
    if policy == 'fill':
        return 0, 0, width, height
    if policy == 'safe':
        x, y = width // 20, height // 20
        return x, y, width - 2 * x, height - 2 * y
    fit_width = min(width, height * CANVAS_WIDTH // CANVAS_HEIGHT)
    fit_height = min(height, width * CANVAS_HEIGHT // CANVAS_WIDTH)
    return (width - fit_width) // 2, (height - fit_height) // 2, fit_width, fit_height


def compare(ppm, wallpaper, size, rgbx, policy='fit'):
    width, height, pixels = hardware['runtime']['parse_ppm'](ppm)
    if (width, height) != size:
        return False
    left, top, fit_width, fit_height = viewport(size, policy)
    left_margin = bytes(left * 3)
    right_margin = bytes((width - left - fit_width) * 3)
    black_row = bytes(width * 3)
    source_columns = [column * CANVAS_WIDTH // fit_width for column in range(fit_width)]
    # The CPU load changes between frames. Check both colours and the
    # fill direction while accepting any transition at a logical row.
    meter_left = left + (973 * fit_width + 1023) // 1024
    meter_right = left + (980 * fit_width + 1023) // 1024
    meter = [bytes.fromhex(c) for c in ('b02326', '3cb05c')]
    meter = [(c[::-1] if rgbx else c) * (meter_right - meter_left) for c in meter]
    busy = False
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
        if 743 <= source_y < 765:
            stripe = screen_row[3*meter_left:3*meter_right]
            if not busy and stripe == meter[1]:
                if (row - top - 1) * CANVAS_HEIGHT // fit_height == source_y:
                    return False
                busy = True
            if stripe != meter[int(busy)]:
                return False
        texture_row = source_y * CANVAS_WIDTH * 4
        for column, source_x in enumerate(source_columns, left):
            if (743 <= source_y < 765 and 973 <= source_x < 980
                    or 750 <= source_y <= 758 and 987 <= source_x < 1017
                    or 387 <= source_y < 405 and 517 <= source_x < 529):
                continue
            start = texture_row + source_x * 4
            expected = wallpaper[start:start + 3]
            if not rgbx:
                expected = expected[::-1]
            if screen_row[column * 3:(column + 1) * 3] != expected:
                return False
    return True


def check_cursor_damage(art, wallpaper, size, rgbx, policy='fit'):
    width, _ = size
    left, top, fit_width, fit_height = viewport(size, policy)
    x0, y0 = 517, 387
    dx, dy = 37, -26
    parse = hardware['runtime']['parse_ppm']

    def x_edge(x):
        return left + (x * fit_width + CANVAS_WIDTH - 1) // CANVAS_WIDTH

    def y_edge(y):
        return top + (y * fit_height + CANVAS_HEIGHT - 1) // CANVAS_HEIGHT

    def background(x, y):
        offset = (y * CANVAS_WIDTH + x) * 4
        bgr = wallpaper[offset:offset + 3]
        return bgr if rgbx else bgr[::-1]

    def pixel(rgb, x, y):
        offset = (y * width + x) * 3
        return rgb[offset:offset + 3]

    initial_frame = 'desktop.ppm' if policy == 'fit' else f'desktop-{policy}.ppm'
    _, _, initial = parse((art / initial_frame).read_bytes())
    sprite = {}
    for j in range(18):
        for i in range(12):
            x, y = x0 + i, y0 + j
            color = pixel(initial, x_edge(x), y_edge(y))
            if color != background(x, y):
                sprite[i, j] = color
    if not sprite:
        raise ValueError('initial GOP cursor is missing')

    def patch_matches(rgb, x, y, cursor):
        for py in range(y_edge(y), y_edge(y + 18)):
            sy = (py - top) * CANVAS_HEIGHT // fit_height
            for px in range(x_edge(x), x_edge(x + 12)):
                sx = (px - left) * CANVAS_WIDTH // fit_width
                expected = cursor.get((sx - x, sy - y), background(sx, sy))
                if pixel(rgb, px, py) != expected:
                    return False
        return True

    def patches(ppm, old, new):
        w, h, rgb = parse(ppm)
        return ((w, h) == size and patch_matches(rgb, *old, {})
                and patch_matches(rgb, *new, sprite))

    a, b = (x0, y0), (x0 + dx, y0 + dy)
    hardware['monitor'](art, f'mouse_move {dx} {dy}')
    hardware['wait_frame'](art, f'{policy}-cursor-moved', lambda ppm: patches(ppm, a, b))
    hardware['monitor'](art, f'mouse_move {-dx} {-dy}')
    hardware['wait_frame'](art, f'{policy}-cursor-restored', lambda ppm: patches(ppm, b, a))
    print(f'PASS: {art.name}, {policy} viewport damage updates restore the old pixels')


def wide_desktop(classic):
    """Compose the complete Home fixture and the unchanged shortcut overlays."""
    oracle = runpy.run_path(str(Path(__file__).with_name('check-wallpaper.py')))
    frame = bytearray(oracle['wide_wallpaper_oracle'](*oracle['independent_decode']()))
    assets = REPO / 'kernel/desktop/assets'
    for name in ('classic-overlay.runs', 'classic-overlay-bottom.runs'):
        source = (assets / name).read_bytes()
        offset = 0
        while True:
            (start,) = struct.unpack_from('<I', source, offset)
            offset += 4
            if start == 0xffffffff:
                break
            (count,) = struct.unpack_from('<I', source, offset)
            offset += 4
            for target in range(start * 4, (start + count) * 4, 4):
                b, g, r, alpha = source[offset:offset + 4]
                offset += 4
                weight = alpha + 1
                for channel, overlay in enumerate((b, g, r)):
                    index = target + channel
                    frame[index] = (frame[index] * (256 - weight) + overlay * weight) // 256
    # The original taskbar is painted on top of any background.
    bar = 740 * CANVAS_WIDTH * 4
    frame[bar:] = classic[bar:]
    return bytes(frame)


def check_viewport_cycle(case, wallpaper, wide, size, rgbx):
    for policy in ('fill', 'safe', 'fit'):
        background = wallpaper if policy == 'fit' else wide
        hardware['monitor'](case, 'sendkey ctrl-alt-f9 60')
        hardware['wait_frame'](case, f'desktop-{policy}',
                               lambda frame: compare(frame, background, size, rgbx, policy))
        if policy == 'safe':
            check_cursor_damage(case, background, size, rgbx, policy)
    print('PASS: 4K in-place Fit / Fill / Safe Area cycle and full desktop boundaries')


def check_viewport_tablet(art, bin_dir, ramdisk, wallpaper, wide):
    size = (1920, 1080)
    loader = build_loader(art, bin_dir, size)
    devices = ('VGA,vgamem_mb=64,xres=1920,yres=1080', 'qemu-xhci,id=usb',
               'usb-kbd,bus=usb.0', 'usb-tablet,bus=usb.0')
    with hardware['machine'](art, loader, ramdisk, machine='pc,i8042=off',
                             vga='none', devices=devices, qmp=True):
        hardware['wait_frame'](art, 'desktop', lambda f: compare(f, wallpaper, size, False))
        for policy in ('fill', 'safe'):
            hardware['monitor'](art, 'sendkey ctrl-alt-f9 60')
            hardware['wait_frame'](art, policy,
                                   lambda f: compare(f, wide, size, False, policy))
        left, top, width, height = viewport(size, 'safe')
        x = left + 32 * width // CANVAS_WIDTH
        y = top + 754 * height // CANVAS_HEIGHT

        with socket.socket(socket.AF_UNIX) as connection:
            connection.settimeout(10)
            connection.connect(str(art / 'qmp.sock'))
            with connection.makefile('rwb') as stream:
                if 'QMP' not in json.loads(stream.readline()):
                    raise ValueError('missing QMP greeting')

                def command(name, **arguments):
                    stream.write(json.dumps({'execute': name, 'arguments': arguments}).encode() + b'\n')
                    stream.flush()
                    for line in stream:
                        response = json.loads(line)
                        if 'error' in response:
                            raise ValueError(response['error'])
                        if 'return' in response:
                            return
                    raise ValueError(f'missing QMP reply to {name}')

                command('qmp_capabilities')
                command('input-send-event', events=[
                    {'type': 'abs', 'data': {'axis': 'x', 'value': x * 32767 // (size[0] - 1)}},
                    {'type': 'abs', 'data': {'axis': 'y', 'value': y * 32767 // (size[1] - 1)}},
                ])
                for down in (True, False):
                    time.sleep(0.12)
                    command('input-send-event', events=[
                        {'type': 'btn', 'data': {'button': 'left', 'down': down}},
                    ])

        def menu(frame):
            w, h, rgb = hardware['runtime']['parse_ppm'](frame)
            # Select the first output pixel sampling logical (197, 734).
            mx = left + (197 * width + CANVAS_WIDTH - 1) // CANVAS_WIDTH
            my = top + (734 * height + CANVAS_HEIGHT - 1) // CANVAS_HEIGHT
            offset = (w * my + mx) * 3
            return (w, h) == size and rgb[offset:offset + 3] == bytes.fromhex('ddd7cf')

        hardware['wait_frame'](art, 'safe-area-start-menu', menu)
    print('PASS: absolute USB tablet clicks the taskbar after an in-place Safe Area transition')


def check(art, bin_dir):
    wallpaper = (REPO / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    wide = wide_desktop(wallpaper)
    ramdisk = REPO / 'build/fs-v1/disk-desktop.img'
    def verify(label, size, *, preferred=None, rgbx=False, firmware_mode=None,
               reject_4k=False, bad_edid=False, discovered=False, firmware_edid=True, cta=None, masks=False, displayid=None):
        # Long checkouts can overflow the platform's UNIX socket path.
        # Keep the logs and frames, releasing both ESP copies per guest.
        with tempfile.TemporaryDirectory(prefix='k64-gop.', dir='/tmp') as tmp:
            case = Path(tmp)/label
            try:
                loader = bin_dir
                if preferred or rgbx or reject_4k:
                    loader = build_loader(case, bin_dir, preferred, rgbx, reject_4k, bad_edid, discovered, cta, masks, displayid)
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
                    if size == (3840, 2160) or rgbx:
                        check_cursor_damage(case, wallpaper, size, rgbx)
                    if size == (3840, 2160):
                        check_viewport_cycle(case, wallpaper, wide, size, rgbx)
            finally:
                target = art/label
                target.mkdir(parents=True, exist_ok=True)
                for pattern in ('*.log', '*.ppm'):
                    for path in case.glob(pattern):
                        shutil.move(path, target/path.name)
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
            workers.submit(verify, 'displayid-type-i', (2560, 1440), preferred=(2560, 1440),
                           firmware_mode=(1920, 1080), displayid='v1'),
            workers.submit(verify, 'displayid-type-vii', (3840, 2160), preferred=(3840, 2160),
                           firmware_mode=(1920, 1080), discovered=True, displayid='preferred'),
            *(workers.submit(verify, 'displayid-' + kind, (1920, 1080), preferred=(1920, 1080),
                             firmware_mode=(2048, 1536), displayid=kind)
              for kind in ('base', 'malformed', 'fallback', 'cta-first')),
            *(workers.submit(verify, kind, result, preferred=(1920, 1080),
                             firmware_mode=(2048, 1536), cta=kind)
              for kind, result in (('vfp-direct', (3840, 2160)), ('vfp-forward', (2560, 1440)),
                                   ('vfp-reserved', (3840, 2160)), ('vfp-base', (1920, 1080)),
                                   ('vfp-type7', (3840, 2160)), ('vfp-type10', (2560, 1440)),
                                   ('vfp-last', (2560, 1440)), ('vfp-truncated', (1920, 1080)),
                                   ('vfp-vtdb-corrupt', (1920, 1080)), ('vfp-invalid', (1920, 1080)), ('vfp-corrupt-ref', (1920, 1080)))),
            workers.submit(verify, 'cta-uhd-masks', (3840, 2160), preferred=(3840, 2160),
                           firmware_mode=(1920, 1080), cta='valid', masks=True),
            *(workers.submit(verify, 'cta-' + kind, (2048, 1536), preferred=(3840, 2160),
                             firmware_mode=(2048, 1536), cta=kind)
              for kind in ('short', 'corrupt', 'overrun')),
            workers.submit(verify, 'tall-edid', (3200, 2400),
                           preferred=(3200, 2400), firmware_mode=(3840, 2160)),
            workers.submit(verify, 'setmode-fallback', (2048, 1536), preferred=(3840, 2160),
                           firmware_mode=(1920, 1080), reject_4k=True),
            workers.submit(verify, 'bad-edid-firmware-fallback', (2048, 1536),
                           preferred=(800, 600), firmware_mode=(2048, 1536), bad_edid=True),
            workers.submit(verify, 'firmware-without-edid', (2048, 1536),
                           firmware_mode=(1920, 1080), firmware_edid=False),
            workers.submit(check_viewport_tablet, art/'viewport-tablet', bin_dir, ramdisk, wallpaper, wide),
        )
        for result in cases:
            result.result()


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    parser.add_argument('--bin-dir', required=True, type=Path)
    options = parser.parse_args()
    check(options.art_dir.resolve(), options.bin_dir.resolve())
