#!/usr/bin/env python3
"""Run HWPROBE on demand from the standard desktop over a USB keyboard."""
import argparse
from pathlib import Path
import runpy
import subprocess
import tempfile
import time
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


REPORT_POSITIONS = ((204, 234), (332, 354), (332, 350))


def report_probe(lines, *, native=False, coverage=False, size=(3840, 2160)):
    rows = [(row*16, label, 'e9edf2', '10171f') for row, label in lines]
    return viewport_probe(rows, REPORT_POSITIONS, native=native, coverage=coverage, size=size)


def viewport_probe(lines, positions, *, native=False, coverage=False, size=(3840, 2160)):
    glyph_line = coverage_line if coverage else HW['glyph_line']
    expected = [(dy, len(label)*8, glyph_line(
        label, bytes.fromhex(ink), bytes.fromhex(paper))) for dy, label, ink, paper in lines]

    def report(ppm):
        width, height, pixels = HW['runtime']['parse_ppm'](ppm)
        if (width, height) != size:
            return False
        # Sample one physical pixel for each logical pixel in the Fit viewport.
        fit_w = min(width, height * 4 // 3)
        fit_h = min(height, width * 3 // 4)
        left, top = (width-fit_w)//2, (height-fit_h)//2

        def matches(x, y, n, glyphs):
            for row in range(16):
                sy = y + row if native else top + ((y + row)*fit_h + 767)//768
                for col in range(n):
                    # The boot pointer overlaps the top of the host row.
                    if 517 <= x+col < 529 and 387 <= y+row < 405:
                        continue
                    sx = x + col if native else left + ((x + col)*fit_w + 1023)//1024
                    at = (sy*width + sx)*3
                    ref = (row*n + col)*3
                    if pixels[at:at+3] != glyphs[ref:ref+3]:
                        return False
            return True
        return any(all(matches(x, y+dy, n, glyphs) for dy, n, glyphs in expected)
                   for x, y in positions)

    return report


def run_report(art, high):
    serial = art / 'serial.log'

    def ready(ppm):
        log = serial.read_bytes() if serial.is_file() else b''
        if b'ERROR: ' in log:
            raise ValueError(log[log.index(b'ERROR: '):].splitlines()[0].decode(errors='replace'))
        if b'K64-FOUNDATION-OK' in log:
            return HW['runtime']['parse_ppm'](ppm)[:2]

    size = HW['wait_frame'](art, 'desktop', ready)
    width, height = size
    assert width >= 1024 and height >= 768, size
    lines = [
        (0, 'HWPROBE  CPU 4/4 online'),
        (1, f'Output   {width}x{height}  32bpp BGRX  pitch {width*4} B  GOP'),
        (3, 'xHCI0 1B36:000D stage=08 on=01 ports=08 pwr=08 conn=02 OC=00 HID=03 K+M+'),
        (4, 'HDA codec 1AF4:0012 CAD=0 OUT=03 HP=00 LINE=00 AUTO=00'),
        (5, 'PCI BDF VID:DID   Class  Type'),
    ]
    # Exercise Win+R on the unmodified desktop, including a real program
    # lookup and argument forwarding through TERM. Do not edit AUTORUN.DAT.
    def key(name):
        HW['monitor'](art, f'sendkey {name} 40')
        time.sleep(.12)

    def run_dialog(coverage):
        return viewport_probe([(0, 'Open a program', 'ade8f4', '182532')],
                              [(214, 252), (342, 372)], coverage=coverage, size=size)

    dialogs = [run_dialog(c) for c in (False, True)]
    key('meta_l-r')
    HW['wait_frame'](art, 'run', lambda ppm: any(match(ppm) for match in dialogs))
    keys = {' ': 'spc', '-': 'minus', '/': 'slash', '.': 'dot'}
    for ch in 'term --exec /programs/hwprobe.bin --audio':
        key(keys.get(ch, ch))
    key('ret')

    def report(coverage):
        plain = report_probe(lines, coverage=coverage, size=size)
        if not high:
            return plain
        # Check the unit after four digits, independent of UEFI reservations.
        x_offset = 8 * (len('HWPROBE  CPU 4/4 online  ') + 4)
        units = viewport_probe([(0, ' MiB  ', 'e9edf2', '10171f')],
                               [(x+x_offset, y) for x, y in REPORT_POSITIONS],
                               coverage=coverage, size=size)
        return lambda ppm: plain(ppm) and units(ppm)

    probes = [('bitmap', report(False)), ('coverage', report(True))]
    font = HW['wait_frame'](art, 'report', lambda ppm: next(
        (name for name, match in probes if match(ppm)), None))
    print(f'PASS Win+R HWPROBE, four CPUs, {width}x{height} GOP, {font} text, '
          'USB keyboard and mouse, HDA codec and analog pin report' +
          (', high memory in MiB' if high else ''))


def check(art, image, high=False, *, ramdisk=None):
    art.mkdir(exist_ok=True, parents=True)
    (art / 'serial.log').unlink(missing_ok=True)
    cfg = SimpleNamespace(qemu='qemu-system-x86_64', cpu='qemu64,+popcnt', mem=8192 if high else 256,
                          smp=4, disk=None, desktop=True, display='none', pcm_audio='none', pcm_device='hda')
    with tempfile.TemporaryDirectory(prefix='k64-hwprobe-') as temp:
        if ramdisk is None:
            drive = f'file={image.resolve(strict=True)},format=raw,snapshot=on'
        else:
            esp = HW['launcher']['make_esp'](temp, str(image.parent))
            (Path(esp)/'EFI/RAMDISK.IMG').symlink_to(ramdisk.resolve(strict=True))
            drive = HW['launcher']['esp_drive'](esp)
        cmd = HW['launcher']['qemu_argv'](cfg, str(art), None, machine='q35', boot_drive=drive)
        cmd[cmd.index('virtio-vga,xres=2048,yres=1536')] = 'VGA,vgamem_mb=64,xres=3840,yres=2160'
        with (art / 'qemu.log').open('w') as log:
            proc = subprocess.Popen(cmd, stdout=log, stderr=log)
            try:
                run_report(art, high)
            finally:
                HW['stop_qemu'](proc)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    parser.add_argument('--bin-dir', type=Path, default=HW['REPO'] / 'build/fasm2')
    parser.add_argument('--ramdisk', type=Path, help='boot an existing desktop RAM disk with the EFI loader and kernel from --bin-dir')
    parser.add_argument('--highmem', action='store_true', help='8 GiB guest with a memory readout')
    args = parser.parse_args()
    check(args.art.resolve(), args.bin_dir.resolve() / 'KolibriOS64.img', args.highmem, ramdisk=args.ramdisk)
