#!/usr/bin/env python3
"""Create FAT32 volumes from the desktop, validating both copies of metadata."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
setup = runpy.run_path(str(HERE/'check-setup.py'))
ROOT = setup['ROOT']
MiB = 1 << 20


def validate(data, partition, label):
    if partition:
        assert data[510:512] == b'\x55\xaa' and data[450] == 12
        start, size = struct.unpack_from('<II', data, 454)
        assert start == 2048 and size == len(data)//512 - start
        data = data[start*512:]
    fs = setup['FAT'](data)
    assert data[:1024] == data[3072:4096]
    assert struct.unpack_from('<I',data,28)[0] == (2048 if partition else 0)
    assert data[71:82] == label.ljust(11)
    assert struct.unpack_from('<II',data,512+488) == (fs.clusters-1,3)
    span = struct.unpack_from('<I',data,36)[0]*512
    fat = 32*512
    root = fat+span*2
    assert data[fat:fat+span] == data[fat+span:root]
    assert fs.fat_entry(2) == 0x0fffffff and not any(data[fat+12:fat+span])
    assert data[root:root+12] == label.ljust(11)+b'\x08'
    assert not any(data[root+12:]) and not fs.readdir()


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    disk = work/'disk.img'
    manifest = {k:files[k] for k in ('/PROGRAMS/RUN.BIN','/PROGRAMS/FORMAT.BIN')}
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False,
                                            data_reserve_bytes=72*MiB)[0])
    with setup['machine'](work/'vm',bin_dir,disk) as ui:
        def status(s):
            ui.move(930,660)
            ui.wait(s, lambda frame: setup['MATCH'](frame,116,388,s,
                    bytes.fromhex('245e91'),bytes.fromhex('e9edf1')), timeout=90)
        def keys(*seq):
            for key in seq:
                ui.key(key)
        run = setup['AC97SND']['run_command']
        run(ui,'format')
        keys('3','3','ret','esc')
        status('Cancelled.')
        keys('ret','ret')
        status('Temporary volume created.')
        keys('ret','ret')
        status('Cannot create volume.')
        ui.key('esc')
        run(ui,'format /cancel.img')
        keys('ret','ret')
        status('Writing FAT32 image')
        ui.key('esc')
        status('Cancelled.')
        ui.key('esc')
        run(ui,'format /raw.img')
        keys('3','2','ret')
        status('Check size and FAT32 allocation unit.')
        keys('ctrl-a','3','3','tab',*'source','ret','ret')
        status('FAT32 image created.')
        ui.key('ret')
        status('File already exists.')
        ui.key('esc')
        run(ui,'format /part.img')
        keys('3','4')
        ui.click(151,361)
        keys('ret','ret')
        status('FAT32 image created.')
        ui.key('esc')
        run(ui,'format /full.img')
        keys('3','3','ret','ret')
        status('Image not created.')
    outer = setup['FAT'](disk.read_bytes())
    assert not {'CANCEL.IMG','FULL.IMG'}.intersection(f.name for f in outer.readdir())
    validate(outer.read('/RAW.IMG'),False,b'SOURCE')
    validate(outer.read('/PART.IMG'),True,b'KOLIBRIOS')
    print('PASS Format temporary volume, raw and MBR FAT32, cancellation, conflicts and out of space')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,required=True)
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-format-',dir='/tmp') as name:
        check(Path(name),args.bin_dir.resolve())
