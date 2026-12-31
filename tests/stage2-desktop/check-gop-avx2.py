#!/usr/bin/env python3
"""Compare native scanout to a scalar model, including untouched output pairs."""
import argparse
from itertools import product
from pathlib import Path
import runpy
import struct
import tempfile
import time

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
hw = runpy.run_path(str(HERE/'check-hardware-boot.py'))
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))


def tile_vectors(work):
    # One mixed and one solid match, a solid mismatch, a late second
    # color after an early mismatch, and a last-row high-byte change.
    src = [0xffffffff] * (89*11)
    dst = [0xbadbad] * (93*11)
    for x, y in [(15, 7), (63, 7), (79, 7)]:
        src[y*89+x] ^= 1 << 31
    expected = dst[:]
    for y in range(11):
        expected[y*93:y*93+83] = src[y*89:y*89+83]
    dst = expected[:]
    for x, y in [(32, 0), (48, 0), (79, 7), (82, 10), (22, 9)]:
        dst[y*93+x] ^= 1 << 31
    colors = []
    for x in range(0, 80, 16):
        mixed = any(src[y*89+x+i] != src[x] for i in range(16) for y in range(8))
        colors.append(src[x] | (mixed << 32))
    blob = work/'tiles.bin'
    blob.write_bytes(struct.pack(f'<{len(src)+2*len(dst)}I5Q', *src, *dst, *expected, *colors))
    return f"""        align 64
wide_maps rd 4
wide_rows dd 0
wide_classes dd 0
wide_colors dq 5 dup -1
        dd 0
wide_src:
        file '{blob}'
wide_dst = wide_src + 89*11*4
wide_expected_dst = wide_dst + 93*11*4
wide_expected_colors = wide_expected_dst + 93*11*4
"""


def upload_vectors(work):
    pages = bytes((i*17 + (i >> 12)) & 255 for i in range(8192))
    expected = bytearray([0xa5])*3344
    for y in range(3):
        start = 4 + 1112*y
        expected[start:start+1100] = (pages[8191-y:] + pages[:1099-y])
    initial = expected[:]
    for y in range(3):
        for pos in (0, 3, 127, 1024, 1099):
            initial[4 + 1112*y + pos] ^= 128
    # Both fragments at the split pixel, two whole groups and the
    # final byte of the row. Fragments only write from the first mismatch.
    written = sum((1+y) + (64-3) + 2*64 + 1 for y in range(3))
    band = struct.pack('<4I32s', 0, 2, written, 0, b'\x03\x00\x03')
    blob = work/'upload.bin'
    blob.write_bytes(pages + initial + expected + band)
    return f"""        align 4096
wide_upload_pages:
        file '{blob}'
wide_upload_initial = wide_upload_pages + 8192
wide_upload_expected = wide_upload_initial + 3344
wide_upload_clean dd 0
wide_upload_groups dd 0
wide_upload_dst rb 3344
"""


def vectors(work):
    data = bytearray()
    cases = []
    for fmt, stream, partial, offset, pitch in product(range(2), range(2), range(2), (0, 16), (96, 112, 128)):
        canvas = bytearray()
        old = bytearray()
        output = bytearray([0x77]) * (128*32+64)
        shadow = bytearray()
        damage = bytearray()
        groups = bulk = 0
        for y in range(32):
            spans = [(0, 32), (64, 96)] if partial else [(0, 96)]
            # Equal strides collapse whole rows into a single span.
            if partial or pitch != 96 or y == 0:
                for lo, hi in spans:
                    n = 96*32 if not partial and pitch == 96 else hi-lo
                    if stream and (offset+pitch*y+lo)%32:
                        n -= 32  # two 16-byte edges, even for a one-group span
                    groups += n//32
                    if stream:
                        bulk += n//128
            damage += struct.pack('<8I', *(v for pair in spans for v in pair), *([0]*(8-2*len(spans))))
            for x in range(24):
                # All 16 pair masks, differing in either the first or second pixel.
                pixel = bytes((x+1, y+3, x^0xa5, 0x80+y))
                dirty = bool(y & (1 << ((x//2) % 4)))
                previous = bytearray(pixel)
                if dirty and (x & 1) == (y >> 4):
                    previous[(x//8+y) % 4] ^= 0x80
                canvas += pixel
                old += previous
                active = any(lo <= x*4 < hi for lo, hi in spans)
                shadow += pixel if active and not stream else previous
                if active and (stream or dirty):
                    start = offset+y*pitch+x*4
                    output[start:start+4] = pixel if fmt else pixel[2::-1]+pixel[3:]
        assert len(canvas) == len(old) == len(shadow) == 3072
        start = len(data)
        data += canvas + old + shadow + output + damage
        assert len(data)-start == 14400
        cases.append(f'''        mov     dword [video_gop_format],{fmt}
        mov     dword [video_gop_pitch],{pitch//4}
        mov     byte [cfl_flip_copy],{stream}
        mov     byte [video_gop_present_kind],{partial*2}
        lea     rax,[wide_output+{offset}]
        mov     [video_gop_origin],rax
        lea     rbp,[wide_cases+{start}]
        mov     ebx,{32*(64 if partial else 96)}
        mov     edx,{groups}
        mov     eax,{bulk}
        call    wide_case''')
    source = work/'vectors.bin'
    source.write_bytes(data)
    return f"""        align 64
wide_count dd 0
wide_bulk dd 0
        align 64
wide_output rb 4160
wide_shadow rb 3072
wide_saved:
        rb 192
wide_cases:
        file '{source}'
""", '\n'.join(cases)


def check(work, bin_dir):
    data, cases = vectors(work)
    code = (HERE/'gop-avx2-fixture.inc').read_text().replace('; CASES', cases)
    code = code.replace('        k64_report wide_ok', '        call    wide_tiles\n        call    wide_upload\n        k64_report wide_ok')
    code += '\n' + (HERE/'tiles-avx2-fixture.inc').read_text()
    code += '\n' + (HERE/'upload-avx2-fixture.inc').read_text()
    data += tile_vectors(work) + upload_vectors(work)
    boot = '        k64_report smp_msg_tlb_ok, .fail'
    point = '        vmovdqu ymm9,[rsi+rcx]'
    # Count AVX2 comparisons and streaming stores. Output correctness alone would also
    # pass if every update silently went through the old SSE2 path.
    wide = (ROOT/'kernel/video/gop-avx2.inc').read_text()
    store = '        vmovntdq [r8+rcx+off],ymm9'
    assert wide.count(point) == wide.count(store) == wide.count('\nbulk:\n') == 1
    counted = wide.replace(point, '        inc     dword [wide_count]\n'+point)
    counted = counted.replace(store, '        inc     dword [wide_count]\n'+store)
    counted = counted.replace('\nbulk:\n', '\nbulk:\n        inc     dword [wide_bulk]\n')
    fixture = hw['fixture_kernel'](work, bin_dir, [
        ('video/data.inc', 'video_avx2              db 0', data+'video_avx2              db 0'),
        ('video/gop-avx2.inc', wide, counted),
        ('app/window-tiles-avx2.inc', '.wide_row:', '.wide_row:\n        inc     dword [wide_rows]'),
        ('app/window-tiles-avx2.inc', '.wide_classify:', '.wide_classify:\n        inc     dword [wide_classes]'),
        ('app/window-upload-avx2.inc', '        vmovdqu ymm0,[rdx+r9]',
         '        inc     dword [wide_upload_groups]\n        vmovdqu ymm0,[rdx+r9]'),
        ('cpu/smp.inc', 'smp_tlb_selftest:', code+'\nsmp_tlb_selftest:'),
        ('core/foundation.inc', boot, boot+'\n        call    wide_test'),
    ])
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](include_roms=False, manifest={
        '/PROGRAMS/RUN.BIN': ROOT/'build/user-run/run.bin'})[0])
    log = work/'serial.log'
    with hw['machine'](work, fixture, disk, cpus=4, cpu='max', memory=256, serial=f'file:{log}'):
        deadline = time.monotonic()+60
        while time.monotonic() < deadline:
            serial = log.read_bytes() if log.exists() else b''
            if b'WIDE-FAIL' in serial:
                raise AssertionError(serial[-320:])
            if b'WIDE-OK' in serial:
                print('PASS AVX2/SSE2 upload, 48 wide groups, split pixels, negative step, guards, damage and YMM')
                print('PASS AVX2 client composition, 5 cold descriptors, 55 full rows, partial edges, masks and YMM')
                print('PASS 48 scanout cases, pair masks, RGBX/BGRX, alternating pitch, 128-byte flips, damage and YMM')
                return
            time.sleep(.1)
        raise TimeoutError(serial[-320:])


def panel(work, bin_dir):
    # Use the unmodified production kernel and VMODE. A positive numerator
    # must come from actual scanout submissions, including parallel stripes.
    desktop = runpy.run_path(str(HERE/'demo-session.py'))['Desktop']
    matches = runpy.run_path(str(HERE/'check-mp3info.py'))['matches']
    disk = work/'panel.img'
    disk.write_bytes(builder['build_image'](include_roms=False, manifest={
        '/PROGRAMS/RUN.BIN': ROOT/'build/user-vmode/vmode.bin'})[0])
    for cpu, enabled in [('max', True), ('max,-avx2', False)]:
        art = work/('avx2' if enabled else 'sse')
        log = art/'serial.log'
        with hw['machine'](art, bin_dir, disk, cpus=4, cpu=cpu, memory=256, serial=f'file:{log}'):
            ui = desktop(art)
            ui.wait('desktop', lambda _: log.is_file() and b'K64-FOUNDATION-OK' in log.read_bytes())
            ui.key('meta_l-r')
            paper = bytes.fromhex('f0f0f0')
            ink = bytes.fromhex('326684' if enabled else '121212')
            ui.wait('VMODE', lambda f: matches(f, 196, 148, 'UEFI GOP', bytes.fromhex('121212'), paper))
            crop = hw['runtime']['crop']

            def label(ppm, x, y, text, color):
                return crop(ppm, x, y, 8*len(text), 16) == hw['glyph_line'](text, color, paper)

            def count(ppm, match=label):
                for n in (range(1,65) if enabled else [0]):
                    if match(ppm, 636, 178, f'AVX2 {n}/', ink):
                        return n+1
            # Exercise actual 1024x768 scaled output before switching to 1:1.
            ui.key('f11')
            scaled = ui.wait('scaled timing', lambda frame: count(frame, matches))-1
            ui.key('esc')
            ui.wait('back to mode', lambda f: matches(f, 196, 148, 'UEFI GOP', bytes.fromhex('121212'), paper))
            ui.key('f6')
            hw['wait_frame'](art, 'native', lambda ppm: label(ppm, 196, 148, 'UEFI GOP', bytes.fromhex('121212')))
            ui.key('f11')

            actual = hw['wait_frame'](art, 'frame-count', count)-1
            print('PASS VMODE F11', cpu, 'scaled AVX2 frames', scaled, 'native', actual)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-avx2-', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
        panel(Path(tmp), args.bin_dir.resolve())
