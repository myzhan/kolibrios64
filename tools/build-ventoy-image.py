#!/usr/bin/env python3
"""Package the native loader, kernel and desktop RAM disk in one UEFI disk image."""
import argparse
from pathlib import Path
import runpy


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bin_dir", type=Path)
    parser.add_argument("ramdisk", type=Path)
    args = parser.parse_args()
    size = args.ramdisk.stat().st_size
    if not (0 < size <= 64 * 1024 * 1024 and size % 512 == 0):
        parser.error("the loader requires a sector-aligned RAM disk of at most 64 MiB")
    directory = args.bin_dir.resolve()
    output = directory / "KolibriOS64.img"
    builder = runpy.run_path(str(Path(__file__).with_name("build-fat32-image.py")))
    builder["write_efi_disk"](output, {
        "/EFI/BOOT/BOOTX64.EFI": directory / "BOOTX64.EFI",
        "/EFI/KERNEL64.BIN": directory / "KERNEL64.BIN",
        "/EFI/RAMDISK.IMG": args.ramdisk.resolve(),
    })
    print(f"Ventoy UEFI image: {output} ({output.stat().st_size // (1024 * 1024)} MiB)")


if __name__ == "__main__":
    main()
