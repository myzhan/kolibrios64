#!/usr/bin/env python3
"""Check the packaged UEFI disk against the inputs used by the desktop build."""
import argparse
from pathlib import Path
import runpy
import struct

ROOT = Path(__file__).resolve().parents[2]
Fat32 = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))['Fat32']


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    disk = (args.bin_dir / 'KolibriOS64.img').read_bytes()
    assert disk[510:512] == b'\x55\xaa' and disk[450] == 0xef
    lba, sectors = struct.unpack_from('<II', disk, 454)
    assert lba > 0 and (lba + sectors) * 512 == len(disk)
    volume = disk[lba * 512:]
    for sector in (0, 6):
        assert struct.unpack_from('<II', volume, sector * 512 + 28) == (lba, sectors)
    esp = Fat32(volume)
    for path, host in [
        ('/EFI/BOOT/BOOTX64.EFI', args.bin_dir / 'BOOTX64.EFI'),
        ('/EFI/KERNEL64.BIN', args.bin_dir / 'KERNEL64.BIN'),
    ]:
        assert esp.read(path) == host.read_bytes(), path
    ramdisk = esp.read('/EFI/RAMDISK.IMG')
    assert ramdisk == (ROOT / 'build/fs-v1/disk-desktop.img').read_bytes()
    desktop = Fat32(ramdisk)
    # EasyShot writes an uncompressed 1024x768 RGB PNG to the boot volume.
    # Keep enough room for the image, headers and settings after each port.
    free = sum(desktop.fat_entry(c) == 0 for c in range(2, desktop.clusters + 2))
    assert free * desktop.cluster_bytes >= 3 * 1024 * 1024, 'desktop lacks screenshot space'
    for path, source in [
        ('/SETTINGS/APP.INI', 'user/settings/app.ini'),
        ('/SETTINGS/ASSOC.INI', 'user/settings/assoc.ini'),
        ('/SYS/SETTINGS/APPICONS.INI', 'user/taskbar/appicons.ini'),
        ('/SETTINGS/TASKBAR.INI', 'user/settings/taskbar.ini'),
        ('/SETTINGS/ICON.INI', 'user/settings/icon.ini'),
        ('/SETTINGS/APP_PLUS.INI', 'user/settings/app_plus.ini'),
        ('/SYS/SETTINGS/DOCKY.INI', 'user/docky/docky.ini'),
        ('/SETTINGS/LANG.INI', 'user/settings/lang.ini'),
        ('/SETTINGS/KEYMAP.KEY', 'kernel/desktop/assets/classic-keymaps.raw'),
    ]:
        assert desktop.read(path) == (ROOT / source).read_bytes(), path
        assert not desktop.resolve(path).attr & 1, path
    print('PASS EFI partition geometry, bootloader, kernel and desktop RAM disk with writable settings')


if __name__ == '__main__':
    main()
