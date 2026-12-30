#!/usr/bin/env python3
"""Start BirdBench from Diagnostics and inspect its report on a private FAT32 disk."""
import argparse
import os
import subprocess
import re
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
SETUP = runpy.run_path(str(HERE/'check-setup.py'))
HW = runpy.run_path(str(HERE/'check-hardware-boot.py'))
WEB = runpy.run_path(str(HERE/'check-webview.py'))
ROOT = SETUP['ROOT']


def check_clock(work, bin_dir, builder):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = work/'uptime.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE/'uptime-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork/'include')), check=True)
    disk = work/'clock.img'
    disk.write_bytes(builder['build_image'](manifest={'/PROGRAMS/RUN.BIN': probe})[0])
    fat = runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))

    def done(_):
        try:
            stage = fat['Fat32'](disk.read_bytes()).read('/UPTIME.TXT')
        except fat['Fat32Error']:
            return False
        assert stage == b'0', stage
        return True

    with SETUP['machine'](work/'clock', bin_dir, disk) as ui:
        ui.key('meta_l-r')
        ui.wait('boot time', done)
    print('PASS 18.13 kernel version, 26.9/10 monotonic clock, full-width conversion, counter reset and tick fallback')


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    check_clock(work, bin_dir, builder)
    manifest = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    disk = work/'desktop.img'
    # The random workloads each preallocate four 2 MiB chunks. Keep
    # the complete desktop payload and reserve that space for the test.
    disk.write_bytes(builder['build_image'](manifest=manifest, data_reserve_bytes=9<<20)[0])

    def label(x, y, text):
        ui.wait(text, lambda f: WEB['ui'](f, x, y, text, '121212', 'f0f0f0'))

    with SETUP['machine'](work/'bench', bin_dir, disk) as ui:
        ui.click(990, 161)
        ui.click(990, 161)
        label(172, 264, 'Configuration')
        ui.key('pgdn')
        label(172, 419, 'Diagnostics')
        ui.click(462, 459)
        ui.move(900, 400)
        label(320, 295, 'CPU')
        label(474, 325, 'Fill Rate')
        label(632, 413, 'File System')
        label(494, 467, 'Calibration')
        mark = 3*(1024*474+476)
        def calibration(enabled):
            color = bytes.fromhex('235d9a' if enabled else 'ffffff')
            ui.wait('calibration '+str(enabled), lambda f: f[mark:mark+3] == color)
        calibration(False)
        ui.key('c')
        calibration(True)
        ui.key('c')
        calibration(False)
        ui.click(400, 475)
        ui.click(304, 331)
        ui.key('ret')
        label(300, 255, 'Running Integer (1/1)')
        ui.key('esc')
        label(320, 295, 'CPU')
        ui.click(326, 476)
        ui.click(496, 475)
        ui.move(900, 400)
        calibration(True)
        ui.click(684, 476)
        ui.move(900, 400)
        ui.wait('BirdBench report', lambda f: WEB['tab_label'](f, 0, 'BirdBench', count=1), timeout=150, interval=.5)
    vol = SETUP['FAT'](disk.read_bytes(), long_names=True)
    files = [e.name for e in vol.readdir() if e.name.lower().startswith('bb')]
    assert len(files)==1 and files[0].lower().endswith('.htm'), files
    report = vol.read('/'+files[0])
    results, calibration_block = report.split(b'<h3>Calibration</h3>')
    measures, comparison = results.split(b'<h3>CPU compare</h3>')
    assert b'Unavailable' not in measures and comparison.count(b'<font bg=')==14, report
    rows = re.findall(rb'([0-9]+) +([0-9]+[.][0-9]{2}) [A-Za-z]+/s +<font bg=', measures)
    assert len(rows)==17 and all(float(raw)>0 for _, raw in rows), report
    for name in (b'Memory Latency', b'Surface Write', b'File System', b'Rand Read'):
        assert name in measures, name
    # Match the pasted constants to both the displayed rates and the
    # score formula, without rounding through binary floating point.
    references = {}
    for module in ('cpu', 'gpu', 'disk'):
        source = (ROOT/f'user/bbench/tests_{module}.cmm').read_bytes()
        references.update(re.findall(rb'#define (REF_\w+)\s+(\d+)', source))
    exported = re.findall(rb'^#define (REF_\w+) +(\d+) // ([^\n]+)$', calibration_block, re.M)
    assert len(exported) == len(references) == 17 and {k for k,_,_ in exported} == set(references), report
    for (symbol, value, name), (score, raw) in zip(exported, rows):
        assert int(value) == int(raw.replace(b'.', b'')), (symbol, value, raw)
        assert int(score) == int(value)*1000//int(references[symbol]), (symbol, score)
        assert name.ljust(20)+score in measures, name
    mhz = re.search(rb'TSC (\d+) MHz', measures).group(1)
    cpu = re.search(rb'<h2>CPU - (\d+)</h2>', measures).group(1)
    revision = re.search(rb'BB Revision (\d+)', measures).group(1)
    assert b'cpudb_add("CPU name here", %s, %s, %s);' % (mhz, cpu, revision) in calibration_block
    for color in set(re.findall(rb'<font bg=(#[0-9a-f]+)>', results)):
        assert b"font[bg='%s']{background:%s}" % (color,color) in measures
    print('PASS BirdBench selection, cancellation, 17 measurements, calibration, HTML charts, WebView and disk cleanup')

    # A RAM disk plus 2048x1536 scanout previously left the panel unable
    # to spawn even a second process. Exercise allocation and handoff to a
    # third process using the same RAM disk budget as Video Mode.
    # The constrained boot uses the normal desktop RAM disk. The larger
    # drive used for random I/O need not fit a contiguous UEFI allocation.
    disk = ROOT/'build/fs-v1/disk-desktop.img'
    guest = work/'low-memory'
    serial = guest/'serial.log'
    memory = HW['launcher']['desktop_memory_mib'](disk.stat().st_size)
    with HW['machine'](guest, bin_dir, disk, memory=memory, serial=f'file:{serial}',
                       devices=('virtio-vga,xres=2048,yres=1536',), vga='none'):
        ui = SETUP['DESKTOP']['Desktop'](guest)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        ui.click(990, 161)
        ui.click(990, 161)
        label(172, 264, 'Configuration')
        ui.key('pgdn')
        label(172, 419, 'Diagnostics')
        ui.click(462, 459)
        label(320, 295, 'CPU')
        ui.click(400, 475)
        ui.click(305, 376)
        ui.key('ret')
        ui.wait('RAM disk report', lambda f: WEB['tab_label'](f, 0, 'BirdBench', count=1))
    print(f'PASS {memory} MiB guest with RAM disk, VirtIO scanout, memory copy and report viewer')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-bbench.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())
