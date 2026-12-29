#!/usr/bin/env python3
"""Verify physical backing, accounting and recycling on both sides of 4 GiB."""
import argparse
import os
from pathlib import Path
import re
import runpy
import struct
import subprocess
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
hw = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
root = hw['REPO']
fat = runpy.run_path(str(root / 'tests/stage2-fs/fat32_model.py'))
build = runpy.run_path(str(root / 'tools/build-fat32-image.py'))
MIB = 1 << 20


def high_map(art, high, large):
    """Read the active CR3 and walk just the shared high-RAM branch."""
    monitor = hw['monitor']
    address = 0x000ffffffffff000

    def table(pa):
        assert pa < 1 << 32 and not pa % 4096 and pa, hex(pa)
        path = art / 'table.raw'
        path.unlink(missing_ok=True)
        monitor(art, f'pmemsave {pa:#x} 0x1000 "{path}"')
        return struct.unpack('<512Q', path.read_bytes())

    regions = []
    counts = {30: 0, 21: 0, 12: 0}

    def walk(entry, base, shift):
        if not entry & 1:
            return
        assert entry & 6 == 2 and entry >> 63, (hex(base), hex(entry))
        pa = entry & address
        if shift == 12 or entry & 128:
            assert shift <= 30 and pa == base >= 1 << 32, (shift, hex(base), hex(entry))
            counts[shift] += 1
            if regions and regions[-1][1] == base:
                regions[-1][1] += 1 << shift
            else:
                regions.append([base, base+(1 << shift)])
            return
        for i, child in enumerate(table(pa)):
            walk(child, base+(i << (shift-9)), shift-9)

    registers = monitor(art, 'info registers')
    cr3 = int(re.search(r'\bCR3=([0-9a-fA-F]+)', registers)[1], 16) & address
    walk(table(cr3)[256], 0, 39)
    assert sum(end-start for start, end in regions) == high, (regions, high)
    assert bool(counts[30]) == (large and high >= 1 << 30), counts
    print('PASS high RAM supervisor RW/NX mappings, 1 GiB / 2 MiB / 4 KiB leaves',
          counts[30], counts[21], counts[12])
    return regions


def test(work, bin_dir, ram, heap, mixed=False, large=False, hole=False):
    art = work / (str(ram)+('-hole' if hole else '-large' if large else ''))
    disk = work / 'disk.img'
    files = fixture_manifest(build, root / 'user/desktop-manifest.json')
    launcher = '/PROGRAMS/LAUNCHER.BIN'
    manifest = {launcher: files[launcher], '/PROGRAMS/HIGH.BIN': work / 'probe.bin',
                '/SETTINGS/AUTORUN.DAT': work / 'autorun.dat'}
    disk.write_bytes(build['build_image'](manifest=manifest, include_roms=False)[0])
    log = art / 'serial.log'
    # Force one 96 MiB request to use both pools. With a 1 GiB PCI
    # aperture boundary only 64 MiB of the 1088 MiB guest sits above 4 GiB.
    board = 'q35,max-ram-below-4g=1G' if mixed else 'q35'
    cpu = 'qemu64,+popcnt,' + ('+pdpe1gb' if large else '-pdpe1gb')
    with hw['machine'](art, bin_dir, machine=board, cpus=4, memory=ram, cpu=cpu,
                       serial=f'file:{log}', drives=(f'if=none,id=desktop,format=raw,file={disk}',),
                       devices=('virtio-blk-pci,drive=desktop',)):
        deadline = time.monotonic() + (180 if heap > 96 else 65)
        while time.monotonic() < deadline:
            time.sleep(.25)
            if not log.exists() or b'K64-FOUNDATION-OK' not in log.read_bytes():
                continue
            try:
                volume = fat['Fat32'](disk.read_bytes())
                result = volume.read('/RESULT.DAT')
                if len(result) == 48:
                    break
            except fat['Fat32Error']:
                pass
        else:
            raise RuntimeError(log.read_bytes()[-900:])
        status, total, high, before, during, after = struct.unpack('<6Q', result)
        print(ram, 'MiB, result', status, 'managed', total, 'high', high, 'free', before, during, after)
        assert not status and before == after and before <= high <= total <= ram*MIB
        assert volume.read('/MEM.DAT') == b'K64-HIGH'*1024
        if ram <= 2048 and not mixed:
            assert high == before == during == 0
        else:
            if mixed:
                assert 24*MIB <= before <= high <= 64*MIB and during == 0
            else:
                assert total > 1 << 32 and high >= (ram - 4096)*MIB
                assert before - during == heap*MIB
            # The kernel scrubs on allocation. Inspect the still-unreused
            # physical frames after the guest has returned them to the pool.
            snapshot = work / 'high.raw'
            hw['monitor'](art, f'pmemsave 0x100000000 0x1800000 "{snapshot}"')
            raw = snapshot.read_bytes()
            assert raw.count(b'K64-HIGH'*512) >= 3000
        print('PASS ring aliases, shared regions, pipe, socket, futex and clipboard allocation and release')
        print('PASS 513 shared pages across two index leaves, zeroing and full reclamation')
        print('PASS sparse 1 GiB TmpDisk, FAT32 metadata, file readback and full reclamation')
        print('PASS guest heap zeroing, cross-page file I/O, shrink, regrowth and release')
        return high_map(art, high, large)


def check(work, bin_dir, full):
    fork = Path(os.environ.get('FASM2_DIR', root.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    (work / 'autorun.dat').write_text('/PROGRAMS/HIGH.BIN "" 0\n')
    for ram in (8193 if full else 5121, 1088, 192):
        flag = ['-iHIGH_RAM = 1'] if ram != 192 else []
        if full and ram > 2048:
            flag.append('-iFULL_HEAP = 1')
        subprocess.run([assembler, "-iInclude 'fasm2.inc'", *flag, HERE / 'highmem.asm', work / 'probe.bin'],
                       env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
        heap = 1024 if full and ram > 2048 else 96
        normal = test(work, bin_dir, ram, heap, mixed=ram == 1088)
        if ram > 2048:
            large = test(work, bin_dir, ram, heap, large=True)
            assert normal == large, (normal, large)
            print('PASS same physical ranges with PDPE1GB disabled and enabled')
            if full:
                # Substitute only the high allocator's framebuffer bounds.
                # Two bytes straddling a 2 MiB boundary exclude two pages.
                boundary = (5 << 30) + 2*MIB
                marker = '        mov     [mm_high_fb_end],rdx'
                bounds = f"""        mov     rdx,{boundary-1}
        mov     [mm_high_fb],rdx
        add     rdx,2
{marker}"""
                kernel = hw['fixture_kernel'](work/'gop', bin_dir, [
                    ('mm/highmem.inc', marker, bounds)])
                clipped = test(work, kernel, ram, heap, large=True, hole=True)
                expected = []
                for start, end in normal:
                    if start <= boundary-4096 and end >= boundary+4096:
                        expected.extend([[start, boundary-4096], [boundary+4096, end]])
                    else:
                        expected.append([start, end])
                assert clipped == expected and clipped != normal, (clipped, normal)
                print('PASS only the two pages touching the simulated high GOP are excluded')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=root / 'build/fasm2')
    parser.add_argument('--full-heap', action='store_true',
                        help='exercise the complete 1 GiB heap across two PDPT entries')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-high.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.full_heap)
