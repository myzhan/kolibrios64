#!/usr/bin/env python3
"""Compare RDInfo's five classic fields with the actual RAM and IDE FATs."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest, seed_dock

HERE = Path(__file__).resolve().parent
HW = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
ROOT = HW['REPO']
FAT = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))


def wide_disk(path, blob):
    # Keep the 8 GiB disk sparse, with just the root directory allocated.
    geom = FAT['compute_geometry'](8 * 1024**3 // 512, 64)
    header = bytearray(blob[:geom['fat_start']])
    for offset in (0, 6 * 512):
        header[offset + 13] = geom['spc']
        struct.pack_into('<II', header, offset + 32, geom['total_sectors'], geom['spf'])
    with path.open('wb') as out:
        out.truncate(geom['total_sectors'] * 512)
        out.seek(0)
        out.write(header)
        for copy in range(FAT['NUM_FATS']):
            out.seek(geom['fat_start'] + copy * geom['spf'] * 512)
            out.write(struct.pack('<III', 0xffffff8, 0xfffffff, 0xfffffff))
    return geom


def check(work, bin_dir):
    run = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
    desktop = runpy.run_path(str(HERE / 'demo-session.py'))['Desktop']
    font = (ROOT / 'kernel/desktop/assets/classic-font.raw').read_bytes()
    disk, wide, serial = work / 'desktop.img', work / 'wide.img', work / 'serial.log'
    files = fixture_manifest(FAT, ROOT / 'user/desktop-manifest.json')
    seed_dock(files, work)
    blob, ram = FAT['build_image'](manifest=files)
    disk.write_bytes(blob)
    start = ram['fat_start'] + 8
    entries = struct.iter_unpack('<I', blob[start:start + 4 * ram['clusters']])
    ram_free = sum((word & 0xfffffff) == 0 for word, in entries)
    ide = wide_disk(wide, blob)

    def line(frame, x, y, value, ink='000000'):
        pixels = b''.join(bytes.fromhex(ink if font[ord(c)*9+j] & (1 << i) else 'ccddee')
                          for j in range(9) for c in value for i in range(6))
        return HW['crop'](frame, x, y+24, len(value)*6, 9) == pixels

    def report(name, path, geom, free):
        count, unit = geom['clusters'], geom['cluster_bytes']
        labels = ['All clusters:', 'Free clusters:', 'Cluster size:', 'Full space(kb):', 'Free space(kb):']
        values = [count, free, unit, count*unit//1024, free*unit//1024]
        HW['wait_frame'](work, name, lambda f:
            line(f, 10, 63, path, '365268') and
            all(line(f, 10, n*10, label) and line(f, 110, n*10, str(value).ljust(17))
                for n, (label, value) in enumerate(zip(labels, values), 1)))

    with HW['machine'](work, bin_dir, disk, memory=256, serial=f'file:{serial}',
                       drives=(f'if=ide,index=1,format=raw,file={wide}',)):
        HW['wait_frame'](work, 'boot', lambda _:
                         serial.exists() and 'K64-FOUNDATION-OK' in serial.read_text())
        ui = desktop(work)
        run(ui, 'rdinfo')
        report('ram', '/rd/1', ram, ram_free)
        ui.key('esc')
        run(ui, 'rdinfo /hd1/1')
        report('wide', '/hd1/1', ide, ide['clusters']-1)
        ui.key('esc')
        run(ui, 'rdinfo /rd/')
        report('alias', '/rd/1', ram, ram_free)
        ui.key('esc')
        run(ui, 'rdinfo /rd/9')
        HW['wait_frame'](work, 'missing', lambda f:
                         line(f, 10, 63, 'Volume unavailable', '992222') and line(f, 110, 10, ' '*17))
        ui.key('esc')


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-rdinfo.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
    print('PASS RDInfo RAM disk, 8 GiB IDE volume, mount aliases and missing partition')
