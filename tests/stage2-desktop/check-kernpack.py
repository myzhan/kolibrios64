#!/usr/bin/env python3
"""Run K64 KPACKL in one VM and boot the resulting classic image in another."""
import argparse
import os
from pathlib import Path
import runpy
import shutil
import subprocess
import time
import tempfile

HERE = Path(__file__).resolve().parent
kpack = runpy.run_path(str(HERE/'check-kpackl.py'))
ROOT = kpack['ROOT']


def assemble(work, name, *options):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    asm = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    out = work/(name+'.bin')
    subprocess.run([asm, "-iInclude 'fasm2.inc'", *options, HERE/(name+'.asm'), out],
                   cwd=work, env=dict(os.environ, INCLUDE=str(fork/'include')), check=True)
    return out.read_bytes()


def boot(work, sector, raw, packed):
    assert len(sector) == 512 and len(packed) <= 64*512
    assert packed[:19] == raw[:19] and packed.endswith(b'KERNPACK') and len(packed) < len(raw)
    drive, dump = work/'boot.img', work/'dump.dat'
    drive.write_bytes((sector+packed).ljust(2*1024*1024, b'\0'))
    result = subprocess.run([os.environ.get('QEMU', 'qemu-system-x86_64'), '-accel', 'tcg',
                             '-m', '16', '-display', 'none', '-serial', 'none', '-monitor', 'none',
                             '-no-reboot', '-drive', f'file={drive},if=ide,format=raw,readonly=off',
                             '-boot', 'c', '-debugcon', 'file:'+str(dump),
                             '-device', 'isa-debug-exit,iobase=0xf4,iosize=4'], timeout=15)
    assert result.returncode == (42 << 1 | 1), result.returncode
    assert dump.read_bytes() == raw, 'restored bytes differ from the original'
    print('PASS BIOS self-extraction, exact memory dump', len(raw), '->', len(packed))


def boot_classic(work, image, packed):
    # Use mtools on a private copy. No host mount, no writes to the input.
    test_disk, replacement = work/'kolibri.img', work/'new.mnt'
    assert packed.endswith(b'KERNPACK')
    replacement.write_bytes(packed)
    shutil.copyfile(image, test_disk)
    subprocess.run(['mcopy', '-o', '-i', test_disk, replacement, '::KERNEL.MNT'], check=True)
    log = work/'debug.log'
    with subprocess.Popen([os.environ.get('QEMU', 'qemu-system-x86_64'), '-accel', 'tcg',
                           '-m', '128', '-vga', 'std', '-boot', 'a', '-no-reboot',
                           '-drive', f'file={test_disk},format=raw,if=floppy',
                           '-display', 'none', '-serial', 'none', '-debugcon', 'file:'+str(log),
                           '-monitor', 'stdio'], stdin=subprocess.PIPE,
                          stdout=subprocess.DEVNULL) as proc:
        try:
            for i in range(120):
                time.sleep(.5)
                if proc.poll() is not None:
                    break
                if log.exists() and b'AUTORUN.DAT processed' in log.read_bytes():
                    break
                if i in (5, 12):
                    proc.stdin.write(b'sendkey ret\n')
                    proc.stdin.flush()
            data = log.read_bytes()
            for marker in (b'/SYS/@PANEL ', b'/SYS/@ICON ', b'AUTORUN.DAT processed'):
                assert marker in data, (marker, data[-400:])
        finally:
            if proc.poll() is None:
                proc.terminate()
    print('PASS packed classic BIOS kernel, panel, desktop icons and autorun', len(packed))


def check(work, bin_dir, classic):
    sector = assemble(work, 'kernpack-boot')
    raw = assemble(work, 'kernpack-entry', '-iBRANCHES = 1')
    plain = assemble(work, 'kernpack-entry', '-iBRANCHES = 0')
    inputs = {'/kernel.mnt': raw, '/plain/kernel.mnt': plain,
              '/short/kernel.mnt': raw[:18], '/done/kernel.mnt': raw+b'KERNPACK',
              '/large/kernel.mnt': raw.ljust(300*1024+1, b'\0')}
    rejected = list(inputs)[2:]
    if classic:
        original = work/'stock.mnt'
        subprocess.run(['mcopy', '-i', classic, '::KERNEL.MNT', original], check=True)
        inputs['/stock/kernel.mnt'] = original.read_bytes()
        assert not inputs['/stock/kernel.mnt'].endswith(b'KERNPACK')
    commands = [kpack['PACK']+name.replace('kernel.mnt', 'KeRnEl.MnT') for name in inputs]
    commands.append(commands[0])
    read = kpack['run'](work, bin_dir, inputs, commands, [0]*len(commands))
    boot(work, sector, raw, read('/kernel.mnt'))
    boot(work, sector, plain, read('/plain/kernel.mnt'))
    if classic:
        boot_classic(work, classic, read('/stock/kernel.mnt'))
    for name in rejected:
        assert read(name) == inputs[name]
    print('PASS empty branch set, repeated packing, truncated entry and oversized kernel')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--classic-image', type=Path,
                        help='boot a copy of an unpacked KolibriOS debug floppy with mtools')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-kernpack.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.classic_image)
