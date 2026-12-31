#!/usr/bin/env python3
"""Exercise automatic FAT32 sizing separately from the packaged disk."""
from pathlib import Path
import runpy
from tempfile import TemporaryDirectory

from fat32_model import Fat32

ROOT = Path(__file__).resolve().parents[2]
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
build = builder['build_image']
MIB = 1024**2


def check():
    memory = runpy.run_path(str(ROOT/'tools/run-qemu-debug.py'))['desktop_memory_mib']
    for size, expected in ((0,128), (50,128), (51,160), (80,160), (81,192), (84,192), (92,192),
                           (100,192), (101,224), (128,224), (129,256), (148,256)):
        assert memory(size*MIB) == expected, size
    assert memory(80*MIB+1) == 192
    assert len(build()[0]) == 34*MIB
    with TemporaryDirectory() as tmp:
        source = Path(tmp)/'file'
        source.write_bytes(b'x')
        manifest = {'/PROGRAMS/SYSPANEL.BIN': source}
        assert len(build(manifest=manifest)[0]) == 42*MIB

        # 40 MiB of data fit on 42 MiB, but leave too little for atomic wallpaper replacement.
        source.write_bytes(bytes(MIB))
        manifest.update({f'/LONG NAME DIRECTORY/long-file-{i}.data': source for i in range(39)})
        assert len(build(42, manifest)[0]) == 42*MIB
        image, _ = build(manifest=manifest)
        disk = Fat32(image, long_names=True)
        assert len(image) == 47*MIB
        free = sum(disk.fat_entry(c) == 0 for c in range(2, disk.clusters+2))
        assert free * disk.cluster_bytes >= 6*MIB+1024
        del image, disk

        manifest.update({f'/B{i}': source for i in range(24)})
        assert builder['BOOT_LIMIT_MIB'] == 148
        assert 64*MIB < len(build(manifest=manifest)[0]) < 92*MIB
        manifest.update({f'/B{i}': source for i in range(24,44)})
        assert len(build(manifest=manifest)[0]) == 92*MIB
        manifest.update({f'/B{i}': source for i in range(44,99)})
        assert len(build(manifest=manifest)[0]) == 148*MIB
        manifest['/OVER'] = source
        try:
            build(manifest=manifest)
        except builder['BuildError'] as exc:
            assert 'loader' in str(exc)
        else:
            raise AssertionError('oversized RAM disk was accepted')
        # These data disks are attached through storage drivers, not EFI.
        image, _ = build(manifest=manifest, data_reserve_bytes=9*MIB)
        disk = Fat32(image, long_names=True)
        free = sum(disk.fat_entry(c) == 0 for c in range(2, disk.clusters+2))
        assert free * disk.cluster_bytes >= 9*MIB
        assert len(image) > 148*MIB
        for args in ({'data_reserve_bytes': -1}, {'data_reserve_bytes': 0, 'size_mib': 34}):
            try:
                build(**args)
            except builder['BuildError']:
                continue
            raise AssertionError('invalid disk reserve accepted')
    print('PASS minimal, desktop floor, explicit size, automatic growth, boot limit and data disk reserve')


if __name__ == '__main__':
    check()
