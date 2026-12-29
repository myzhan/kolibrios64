#!/usr/bin/env python3
"""Boot the diagnostic Ventoy image without sending keyboard or mouse events."""
import argparse
from pathlib import Path
import runpy
import subprocess
from types import SimpleNamespace

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))


def coverage_line(text, fg, bg):
    fonts = HW['REPO'] / 'user/charsets/fonts'
    tiles = {}
    for ch in set(text):
        wide = ord(ch) >= 0x3000
        width, first = (16, 0x3000) if wide else (8, 32)
        with (fonts / f'UI{width}.A4').open('rb') as source:
            source.seek(4+(ord(ch)-first)*width*8)
            data = source.read(width*8)
        levels = [n for b in data for n in (b & 15, b >> 4)]
        weights = [n + int(n >= 8) for n in levels]
        tiles[ch] = [bytes((f*a + b*(16-a) + 8)//16 for a in weights[i:i+width]
                           for f,b in zip(fg,bg)) for i in range(0,len(weights),width)]
    return b''.join(tiles[ch][y] for y in range(16) for ch in text)


def report_probe(lines, *, native=False, coverage=False):
    rows = [(row*16, label, 'e9edf2', '10171f') for row, label in lines]
    return viewport_probe(rows, ((204, 234), (332, 354), (332, 350)), native=native, coverage=coverage)


def viewport_probe(lines, positions, *, native=False, coverage=False):
    glyph_line = coverage_line if coverage else HW['glyph_line']
    expected = [(dy, len(label)*8, glyph_line(
        label, bytes.fromhex(ink), bytes.fromhex(paper))) for dy, label, ink, paper in lines]

    def report(ppm):
        width, height, pixels = HW['runtime']['parse_ppm'](ppm)
        if (width, height) != (3840, 2160):
            return False
        # Sample one physical pixel for each logical pixel in the Fit viewport.
        def matches(x, y, n, glyphs):
            for row in range(16):
                sy = y + row if native else ((y + row)*2160 + 767)//768
                for col in range(n):
                    # The boot pointer overlaps the top of the host row.
                    if 517 <= x+col < 529 and 387 <= y+row < 405:
                        continue
                    sx = x + col if native else 480 + ((x + col)*2880 + 1023)//1024
                    at = (sy*width + sx)*3
                    ref = (row*n + col)*3
                    if pixels[at:at+3] != glyphs[ref:ref+3]:
                        return False
            return True
        return any(all(matches(x, y+dy, n, glyphs) for dy, n, glyphs in expected)
                   for x, y in positions)

    return report


def check(art, image, high=False):
    art.mkdir(exist_ok=True, parents=True)
    (art / 'serial.log').unlink(missing_ok=True)
    cfg = SimpleNamespace(qemu='qemu-system-x86_64', cpu='qemu64,+popcnt', mem=8192 if high else 256,
                          smp=4, disk=None, desktop=True, display='none', pcm_audio='none', pcm_device='hda')
    cmd = HW['launcher']['qemu_argv'](cfg, str(art), None, machine='q35',
            boot_drive=f'file={image},format=raw,snapshot=on')
    cmd[cmd.index('virtio-vga,xres=2048,yres=1536')] = 'VGA,vgamem_mb=64,xres=3840,yres=2160'
    lines = [
        (0, 'HWPROBE  CPU 4/4 online'),
        (1, 'Output   3840x2160  32bpp BGRX  pitch 15360 B  GOP'),
        (3, 'xHCI0 1B36:000D stage=08 on=01 ports=08 pwr=08 conn=02 OC=00 HID=03 K+M+'),
        (4, 'HDA codec 1AF4:0012 CAD=0 OUT=03 HP=00 LINE=00 AUTO=00'),
        (5, 'PCI BDF VID:DID   Class  Type'),
    ]
    report = report_probe(lines, coverage=True)
    if high:
        # Check the unit after four digits, independent of UEFI reservations.
        x_offset = 8 * (len('HWPROBE  CPU 4/4 online  ') + 4)
        units = viewport_probe([(0, ' MiB  ', 'e9edf2', '10171f')],
                               [(x+x_offset, y) for x, y in ((204, 234), (332, 354), (332, 350))], coverage=True)
        plain = report
        report = lambda ppm: plain(ppm) and units(ppm)

    with (art / 'qemu.log').open('w') as log:
        proc = subprocess.Popen(cmd, stdout=log, stderr=log)
        try:
            HW['wait_frame'](art, 'report', report)
        finally:
            HW['stop_qemu'](proc)
    print('PASS packaged diagnostic image, four CPUs, 4K GOP, USB keyboard and mouse, HDA codec and analog pin report')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    parser.add_argument('--bin-dir', type=Path, default=HW['REPO'] / 'build/nec8')
    parser.add_argument('--highmem', action='store_true', help='8 GiB guest with a memory readout')
    args = parser.parse_args()
    check(args.art.resolve(), args.bin_dir.resolve() / 'KolibriOS64.img', args.highmem)
