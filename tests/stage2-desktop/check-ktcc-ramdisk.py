#!/usr/bin/env python3
"""Compile with guest KTCC, boot that binary from a firmware RAM disk and export it."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
hw = runpy.run_path(str(HERE/'check-hardware-boot.py'))
ROOT = suite['ROOT']
build_image = suite['builder']['build_image']
Fat32 = suite['fat']['Fat32']
caption = suite['setup']['RUNTIME']['caption_at']
pixels = suite['setup']['DESKTOP']['pixels']


def compile_probe(work, bin_dir):
    extra = {
        '/SAVE.C': HERE/'ktcc-ramdisk.c',
    }
    commands = ['-Werror /save.c -o /save.bin', '!/save.bin nodisk']
    results = suite['run_batch'](work, bin_dir, extra, commands)
    for command, (status, output) in zip(commands, results, strict=True):
        assert status == 0, (command, status, output)
    volume = Fat32((work/'disk.img').read_bytes())
    executable = volume.read('/SAVE.BIN')
    assert executable.startswith(b'K64APP01')
    assert not any(e.name.upper() == 'RD.IMG' for e in volume.readdir('/'))
    print('PASS KTCC ramdisk export without a firmware image returns 11')
    return executable


def check(work, bin_dir):
    probe = work/'save.bin'
    with tempfile.TemporaryDirectory(dir=work) as tmp:
        probe.write_bytes(compile_probe(Path(tmp), bin_dir))

    # Boot directly into the probe via Win+R. Compiling on this disk or
    # writing a result file to it would change the snapshot under test.
    source = work/'source.img'
    source.write_bytes(build_image(manifest={'/PROGRAMS/RUN.BIN': probe}, include_roms=False)[0])
    with source.open('r+b') as image:
        # Mark a free trailing sector to catch a zero-filled or skipped tail.
        image.seek(-512, 2)
        image.write(bytes(range(256))*2)

    original = work/'original'
    original.write_bytes(b'old-img')
    target = work/'external.img'
    target.write_bytes(build_image(manifest={'/RD.IMG': original}, include_roms=False,
                                   writable_paths=('/RD.IMG',),
                                   data_reserve_bytes=source.stat().st_size+(1 << 20))[0])
    drive = f'if=none,id=target,format=raw,file={target}'
    guest = work/'export'
    serial = guest/'serial.log'

    def done(frame):
        if not caption(frame, 'RAM disk checked', 188, 144):
            return False
        stage, statuses = pixels(frame, [(190, 185), (220, 185)])
        if stage[:2] != (49, 84):
            return False
        assert stage[2] == 0 and statuses == (10, 5, 0), (
            f'ktcc-ramdisk.c:{stage[2]}', 'self, missing parent, overwrite', statuses)
        return True

    with hw['machine'](guest, bin_dir, source, serial=f'file:{serial}', cpus=2,
                       drives=(drive,), devices=('virtio-blk-pci,drive=target',)):
        ui = suite['setup']['DESKTOP']['Desktop'](guest)
        ui.wait('firmware boot', lambda _: serial.is_file() and
                'K64-FOUNDATION-OK' in serial.read_text(), timeout=60)
        ui.key('meta_l-r')
        ui.wait('KTCC live RAM disk export', done, timeout=420, interval=1)

    volume = Fat32(target.read_bytes())
    actual = volume.read('/RD.IMG')
    expected = source.read_bytes()
    if actual != expected:
        index = next((i for i, (a, b) in enumerate(zip(actual, expected)) if a != b),
                     min(len(actual), len(expected)))
        raise AssertionError(f'export differs at {index:#x}, lengths {len(actual)} / {len(expected)}')
    assert Fat32(actual).read('/PROGRAMS/RUN.BIN') == probe.read_bytes()
    print(f'PASS self-save 10, missing directory 5, overwrite 0, native 13.44 and {len(actual)} exact bytes')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-rd.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
