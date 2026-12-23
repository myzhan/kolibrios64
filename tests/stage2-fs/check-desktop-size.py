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
    assert len(build()[0]) == 34*MIB
    with TemporaryDirectory() as tmp:
        source = Path(tmp)/'file'
        source.write_bytes(b'x')
        manifest = {'/PROGRAMS/SYSPANEL.BIN': source}
        assert len(build(manifest=manifest)[0]) == 42*MIB

        # 40 MiB of data fit on 42 MiB, but leave too little for EasyShot.
        source.write_bytes(bytes(MIB))
        manifest.update({f'/LONG NAME DIRECTORY/long-file-{i}.data': source for i in range(39)})
        assert len(build(42, manifest)[0]) == 42*MIB
        image, _ = build(manifest=manifest)
        disk = Fat32(image, long_names=True)
        assert len(image) == 44*MIB
        free = sum(disk.fat_entry(c) == 0 for c in range(2, disk.clusters+2))
        assert free * disk.cluster_bytes >= 3*MIB
        del image, disk

        manifest.update({f'/B{i}': source for i in range(24)})
        try:
            build(manifest=manifest)
        except builder['BuildError'] as exc:
            assert 'loader' in str(exc)
        else:
            raise AssertionError('oversized RAM disk was accepted')
    print('PASS minimal, desktop floor, explicit size, automatic growth and boot limit')


if __name__ == '__main__':
    check()
