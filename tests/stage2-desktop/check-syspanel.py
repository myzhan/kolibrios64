#!/usr/bin/env python3
"""Check both stock System Panel entry points and native diagnostics in QEMU."""

import argparse
from pathlib import Path
import re
import runpy
import tempfile
from kf_fixture import packed_kf
from fixture_manifest import snapshot_manifest
import struct
import subprocess
import time
from types import SimpleNamespace

REPO = Path(__file__).resolve().parents[2]
runtime = runpy.run_path(str(Path(__file__).with_name('check-runtime.py')))
launcher = runtime['runner']
PANEL_INK = bytes.fromhex('121212')
PANEL_BACK = bytes.fromhex('f0f0f0')
TOP = bytes.fromhex('dce0e7')
CPU_INK = bytes.fromhex('161616')
CPU_MUTED = bytes.fromhex('585858')


def check_desktop(art):
    monitor = runtime['monitor']
    mouse_x, mouse_y = 517, 387

    def wait(label, probe):
        deadline = time.monotonic() + 18
        while time.monotonic() < deadline:
            if probe():
                return
            time.sleep(0.12)
        raise ValueError(f'missing {label}')

    def frame(label, probe):
        wait(label, lambda: probe(runtime['logical_capture'](art, f'syspanel-{label}.ppm')))

    def text(label, x, y, value, ink=PANEL_INK, background=PANEL_BACK):
        glyphs = runtime['glyph_line'](value, ink, background)
        frame(label, lambda image: runtime['crop'](image, x, y, len(value) * 8, 16) == glyphs)

    def click(x, y):
        nonlocal mouse_x, mouse_y
        while (x, y) != (mouse_x, mouse_y):
            dx = min(127, max(-127, x - mouse_x))
            dy = min(127, max(-127, y - mouse_y))
            monitor(art, f'mouse_move {dx} {dy}')
            mouse_x += dx
            mouse_y += dy
            time.sleep(0.06)
        for state in (1, 0):
            monitor(art, f'mouse_button {state}')
            time.sleep(0.14)

    def keys(*names):
        for name in names:
            if 'invalid parameter' in monitor(art, f'sendkey {name} 30').lower():
                raise ValueError(f'QEMU rejected {name}')
            time.sleep(0.15)

    serial = art / 'serial.log'
    wait('boot marker', lambda: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
    wait('VirtIO scanout', lambda: runtime['parse_ppm'](
        runtime['capture'](art, name='syspanel-scanout.ppm'))[:2] == (2048, 1536))

    # The stock desktop shortcut opens the panel at the default origin.
    click(990, 161)
    click(990, 161)
    text('shortcut', 424, 229, 'KolibriOS System Panel', background=TOP)
    text('configuration', 172, 264, 'Configuration')
    tile = (REPO / 'user/syspanel/panelicons.bgrx').read_bytes()[8192:12288]
    icon = b''.join(tile[index:index + 3][::-1] for index in range(0, 4096, 4))
    frame('date-icon', lambda image: runtime['crop'](image, 361, 290, 32, 32) == icon)
    click(230, 303)
    text('autorun-cedit', 158, 150, 'autorun.dat', bytes(3), b'\xff' * 3)
    keys('esc')
    text('back-from-autorun', 172, 264, 'Configuration')

    keys('pgdn')
    text('diagnostics', 172, 419, 'Diagnostics')
    click(378, 354)
    text('gmon', 312, 184, 'CPU load', bytes.fromhex('efff65'), bytes.fromhex('5080d0'))
    keys('esc')
    text('back-from-gmon', 172, 419, 'Diagnostics')
    click(546, 354)
    text('amdtemp', 340, 424, 'Temperature sensor unavailable.',
         bytes.fromhex('e9edf2'), bytes.fromhex('182532'))
    keys('esc')
    text('back-from-amdtemp', 172, 419, 'Diagnostics')
    # This VM has no network device. Check the stock argument expansion
    # without depending on a public server or issuing a real download.
    click(630, 459)
    text('speed-url', 200, 207, 'http://kolibrios.org/speedtest/100MB.zip', bytes(3), b'\xff'*3)
    text('speed-mode', 195, 331, 'Network speed test. No file is saved.', bytes(3), bytes.fromhex('eaeaea'))
    keys('esc')
    text('back-from-speed', 172, 419, 'Diagnostics')
    click(210, 459)
    text('pci', 336, 356, 'PCI Device Enumerator', bytes.fromhex('172737'), bytes.fromhex('ffffff'))
    keys('esc')
    text('back-to-panel', 172, 419, 'Diagnostics')
    click(294, 459)
    text('cpu', 336, 351, 'CPUID - Processor Information', CPU_INK)
    text('vendor', 524, 420, 'GenuineIntel', CPU_INK)
    keys('2')
    text('feature-name', 342, 420, 'FPU', CPU_MUTED)
    text('feature-value', 446, 420, 'Yes', CPU_INK)
    keys('3')
    text('cache-columns', 342, 415, 'Level', CPU_MUTED)
    text('cache-level', 342, 435, 'L1', CPU_INK)
    keys('esc', 'esc')
    click(32, 754)
    click(100, 623)
    text('start-menu', 424, 229, 'KolibriOS System Panel', background=TOP)
    keys('esc')

    def preview(path, opener='syspanel'):
        click(32, 754)
        click(100, 699)
        prompt = runtime['glyph_line']('Open a program', bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
        frame('run-prompt', lambda image: any(runtime['crop'](image, x, y, 112, 16) == prompt
                                            for x, y in ((214, 252), (342, 372))))
        mapping = {'/': 'slash', ' ': 'spc', '.': 'dot', '@': 'shift-2'}
        keys(*(mapping.get(ch, ch) for ch in opener + ' ' + path), 'ret')
        text('font-toolbar', 245, 130, 'Bold', background=TOP)

    preview('/sys/fonts/tahoma.kf', '/sys/@open')
    # Decode a real Tahoma glyph independently. The first Russian letter
    # in the phrase is CP866 0x90, stored in KF's CP1251 slot 0xd0.
    font = (REPO / 'user/fb2read/tahoma.kf').read_bytes()

    def glyph(pt, code, crop_w, color, bold=False):
        block = 156 + struct.unpack_from('<I', font, 4*(pt-8))[0]
        size = struct.unpack_from('<I', font, block)[0]
        w, h = font[block+size-2:block+size]
        stride = (size-6)//256
        start = block + 4 + code*stride
        raw = int.from_bytes(font[start:start+stride], 'little')
        rows = [(raw >> (j*w)) & ((1 << w)-1) for j in range(h)]
        if bold:
            rows = [row | (row << 1) for row in rows]
        return b''.join(color if row & (1 << i) else b'\xff'*3
                        for row in rows for i in range(crop_w))

    x, y = 215+14, 124+28+12
    purple = bytes.fromhex('4e4153')
    blended = bytes(200 + c*55//255 for c in purple)
    frame('font-smoothed', lambda image: runtime['crop'](image, x+6, y+3, 1, 1) == blended)
    click(311, 138)
    frame('font-phrase', lambda image: runtime['crop'](image, x, y, 8, 12)
          == glyph(10, 0xd0, 8, purple))
    click(399, 138)
    frame('font-black', lambda image: runtime['crop'](image, x, y, 8, 12)
          == glyph(10, 0xd0, 8, bytes(3)))
    click(231, 138)
    frame('font-bold', lambda image: runtime['crop'](image, x, y, 8, 12)
          == glyph(10, 0xd0, 8, bytes(3), True))
    keys('tab')
    # Size 16 has 19 pixel rows, so there are 23 cells of width 21.
    ax, ay = 215+20+21*(65%23), 124+28+21*(65//23)
    frame('font-chars', lambda image: runtime['crop'](image, ax, ay, 20, 19)
          == glyph(16, 65, 20, bytes(3), True))
    click(562, 138)
    frame('font-phrase-again', lambda image: runtime['crop'](image, x, y, 8, 12)
          == glyph(10, 0xd0, 8, bytes(3), True))
    keys('esc')
    preview('/packed.kf', '/sys/@open')
    click(311, 138)
    frame('packed-font-phrase', lambda image: runtime['crop'](image, x, y, 8, 12)
          == glyph(10, 0xd0, 8, purple))
    keys('esc')
    preview('/bad.kf')
    text('invalid-kpck', 225, 174, 'Font is not loaded.', bytes.fromhex('ff00ff'), b'\xff'*3)
    keys('esc')
    preview('/missing.kf')
    text('font-missing', 225, 174, 'Font is not loaded.', bytes.fromhex('ff00ff'), b'\xff'*3)
    keys('esc')
    print('PASS System Panel launchers, native tools, KF glyphs, styles, tabs and missing font')


def check_catalog(disk):
    fat=runpy.run_path(str(Path(__file__).parents[1]/'stage2-fs/fat32_model.py'))['Fat32']
    volume=fat(disk.read_bytes(),long_names=True)
    catalog=(REPO/'user/syspanel/catalog.inc').read_text()
    paths=re.findall(r'^path_(\d+) db ([0-9,]+)$',catalog,re.M)
    assert [int(index) for index,_ in paths]==list(range(29)),paths
    program=volume.read('/PROGRAMS/SYSPANEL.BIN')
    for _,raw in paths:
        encoded=bytes(map(int,raw.split(',')))
        assert encoded[-1]==0 and encoded in program,encoded
        path=encoded[:-1].decode('ascii')
        assert volume.read(path).startswith(b'K64APP01'),path
    print('PASS all 29 System Panel entries refer to installed native programs')


def check(art, bin_dir):
    art.mkdir(parents=True, exist_ok=True)
    (art / 'serial.log').unlink(missing_ok=True)
    disk = art / 'disk.img'
    builder=runpy.run_path(str(REPO/'tools/build-fat32-image.py'))
    with tempfile.TemporaryDirectory() as tmp:
        fixtures=snapshot_manifest(REPO/'build/fs-v1/disk-desktop.img',Path(tmp)/'files',REPO)
        files=builder['load_manifest'](fixtures)
        custom=Path(tmp)/'packed.kf'
        custom.write_bytes(packed_kf())
        files['/PACKED.KF']=custom
        bad=Path(tmp)/'bad.kf'
        bad.write_bytes(b'KPCK'+bytes(12))
        files['/BAD.KF']=bad
        disk.write_bytes(builder['build_image'](manifest=files)[0])
    check_catalog(disk)
    esp = launcher['make_esp'](str(art), str(bin_dir))
    args = SimpleNamespace(qemu='qemu-system-x86_64', mem=128,
                           cpu='qemu64,+popcnt,vendor=GenuineIntel',
                           disk=str(disk), desktop=True, display='none')
    argv = launcher['qemu_argv'](args, str(art), esp)
    with (art / 'qemu.log').open('w') as log:
        proc = subprocess.Popen(argv, cwd=art, stdout=log, stderr=subprocess.STDOUT)
        try:
            check_desktop(art)
        finally:
            if proc.poll() is None:
                proc.terminate()
            proc.wait(timeout=15)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art_dir', type=Path)
    parser.add_argument('--bin-dir', required=True, type=Path)
    options = parser.parse_args()
    check(options.art_dir.resolve(), options.bin_dir.resolve())
