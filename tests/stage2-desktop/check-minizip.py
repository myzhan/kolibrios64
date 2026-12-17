#!/usr/bin/env python3
"""Exercise MiniZip and MiniUnz in QEMU and verify ZIPs and extracted files independently."""
import argparse
from io import BytesIO
from pathlib import Path
import random
import runpy
import subprocess
import tempfile
import time
from types import SimpleNamespace
from zipfile import ZIP_DEFLATED, ZIP_STORED, ZipFile

from fixture_manifest import snapshot_manifest


here = Path(__file__).resolve().parent
desktop = runpy.run_path(str(here / 'demo-session.py'))
runtime = desktop['runtime']
launcher = runtime['runner']
root = desktop['ROOT']
builder = runpy.run_path(str(root / 'tools/build-fat32-image.py'))
Fat32 = runpy.run_path(str(root / 'tests/stage2-fs/fat32_model.py'))['Fat32']
random_bytes = random.Random(64).randbytes(35723)
repeated = (b'KolibriOS 64 native ZIP and DEFLATE\n' * 4000) + bytes(range(256))
commands = (
    ('-o9 /packed "/ZIPINPUT/Long name.bin" /ZIPINPUT/RANDOM.BIN /ZIPINPUT/EMPTY.TXT', True),
    ('-a0 /packed /ZIPINPUT/STORED.TXT', True),
    ('-a /packed /ZIPINPUT/MISSING.TXT', False),
    ('-o -p pass /secret /ZIPINPUT/STORED.TXT /ZIPINPUT/RANDOM.BIN', True),
)


def make_disk(work, source):
    mapping = builder['load_manifest'](snapshot_manifest(source, work / 'payloads', root))
    base = BytesIO()
    with ZipFile(base, 'w') as archive:
        archive.comment = b'Original archive comment'
        archive.writestr('prior.txt', b'Preserve this entry')
    trap = BytesIO()
    with ZipFile(trap, 'w') as archive:
        archive.writestr('../outside.txt', b'unsafe')
    corrupt = BytesIO()
    with ZipFile(corrupt, 'w') as archive:
        archive.writestr('stored.txt', b'expected')
    files = {
        '/TRAP.ZIP': trap.getvalue(), '/CORRUPT.ZIP': corrupt.getvalue().replace(b'expected', b'modified'),
        '/OUT/KEEP.TXT': b'', '/FLAT/STORED.TXT': b'Original',
        '/BASE.ZIP': base.getvalue(),
        '/ZIPINPUT/Long name.bin': repeated, '/ZIPINPUT/RANDOM.BIN': random_bytes,
        '/ZIPINPUT/STORED.TXT': b'Store me as-is.', '/ZIPINPUT/EMPTY.TXT': b'',
    }
    for i, (name, content) in enumerate(files.items()):
        payload = work / f'fixture-{i}'
        payload.write_bytes(content)
        mapping[name] = payload
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=mapping, writable_paths=('/BASE.ZIP','/FLAT/STORED.TXT'))[0])
    return disk


def inspect(disk):
    volume = Fat32(disk.read_bytes(), long_names=True)
    with ZipFile(BytesIO(volume.read('/PACKED.ZIP'))) as archive:
        entries = {
            'ZIPINPUT/Long name.bin': (repeated, ZIP_DEFLATED),
            'ZIPINPUT/RANDOM.BIN': (random_bytes, ZIP_DEFLATED),
            'ZIPINPUT/EMPTY.TXT': (b'', ZIP_DEFLATED),
            'ZIPINPUT/STORED.TXT': (b'Store me as-is.', ZIP_STORED),
        }
        assert archive.namelist() == list(entries)
        for name, (payload, method) in entries.items():
            assert archive.getinfo(name).compress_type == method
            assert archive.read(name) == payload
        assert archive.getinfo('ZIPINPUT/Long name.bin').compress_size < len(repeated) // 10
    with ZipFile(BytesIO(volume.read('/SECRET.ZIP'))) as archive:
        info = archive.getinfo('ZIPINPUT/STORED.TXT')
        assert info.flag_bits & 1
        assert archive.read(info, pwd=b'pass') == b'Store me as-is.'
        assert archive.read('ZIPINPUT/RANDOM.BIN', pwd=b'pass') == random_bytes
    assert volume.read('/OUT/ZIPINPUT/Long name.bin') == repeated
    assert volume.read('/OUT/ZIPINPUT/RANDOM.BIN') == random_bytes
    assert volume.read('/OUT/ZIPINPUT/EMPTY.TXT') == b''
    assert volume.read('/OUT/ZIPINPUT/STORED.TXT') == b'Store me as-is.'
    assert volume.read('/FLAT/Long name.bin') == repeated
    assert volume.read('/FLAT/STORED.TXT') == b'Store me as-is.'
    assert volume.read('/FLAT/RANDOM.BIN') == random_bytes
    assert not any(entry.name.lower() == 'outside.txt' for parent in ('/', '/flat')
                   for entry in volume.readdir(parent))
    with ZipFile(BytesIO(volume.read('/BASE.ZIP'))) as archive:
        assert archive.comment == b'Original archive comment'
        assert archive.read('prior.txt') == b'Preserve this entry'
        assert archive.read('ZIPINPUT/EMPTY.TXT') == b''


def check(work, bin_dir, source):
    disk = make_disk(work, source)
    esp = launcher['make_esp'](str(work), str(bin_dir))
    args = SimpleNamespace(qemu='qemu-system-x86_64', mem=128, cpu='qemu64,+popcnt',
                           disk=str(disk), desktop=True, display='none')
    argv = launcher['qemu_argv'](args, str(work), esp)
    keys = {'.': 'dot', '/': 'slash', ' ': 'spc', '-': 'minus', '"': 'shift-apostrophe'}

    def console_text(label):
        pattern = runtime['glyph_line'](label, bytes.fromhex('e9edf2'), bytes.fromhex('10171f'))
        width = len(label) * 24

        def visible(rgb):
            for x, y in ((204, 234), (332, 354)):
                for row in range(17):
                    start = ((y + row * 16) * 1024 + x) * 3
                    if all(rgb[start + i * 3072:start + i * 3072 + width] ==
                           pattern[i * width:(i + 1) * width] for i in range(16)):
                        return True
            return False

        return visible

    with (work / 'qemu.log').open('w') as log:
        vm = subprocess.Popen(argv, cwd=work, stdout=log, stderr=subprocess.STDOUT)
        try:
            ui = desktop['Desktop'](work)
            ui.wait('desktop', lambda _: 'K64-FOUNDATION-OK' in
                    (work / 'serial.log').read_text())

            def type_line(line):
                for char in line:
                    key = keys.get(char, 'shift-' + char.lower() if char.isupper() else char)
                    runtime['monitor'](work, f'sendkey {key} 24')
                    time.sleep(.06)
                ui.key('ret')

            for command, success in commands:
                ui.click(32, 754)
                ui.click(100, 699)
                type_line('minizip ' + command)
                status = console_text(f'[Program exited] Status {0 if success else 1}')
                ui.wait(f'MiniZip {command}', status)
                ui.key('esc')
                ui.wait('MiniZip window closed', lambda rgb: not status(rgb))
            def miniunz(command, success=True, prompt=False, listing=False):
                ui.click(32, 754)
                ui.click(100, 699)
                type_line('miniunz ' + command)
                status = console_text(f'[Program exited] Status {0 if success else 1}')
                if prompt:
                    ui.wait('MiniUnz overwrite question', console_text('Replace /flat/STORED.TXT'))
                    ui.key('n')
                ui.wait(f'MiniUnz {command}', status)
                if listing:
                    ui.wait('MiniUnz list columns', console_text(' Length  Method   Size  Ratio'))
                ui.key('esc')
                ui.wait('MiniUnz window closed', lambda rgb: not status(rgb))

            miniunz('-l /packed', listing=True)
            miniunz('-x /packed -d /out')
            miniunz('-e /packed "ZIPINPUT/Long name.bin" -d /flat')
            miniunz('-eo /trap -d /flat', success=False)
            miniunz('-eo /corrupt -d /flat', success=False)
            miniunz('-eo -p wrong /secret -d /flat', success=False)
            miniunz('-e -p pass /secret ZIPINPUT/STORED.TXT -d /flat', prompt=True)
            volume = Fat32(disk.read_bytes(), long_names=True)
            assert volume.read('/FLAT/STORED.TXT') == b'Original'
            assert {entry.name.lower() for entry in volume.readdir('/flat')} == {'stored.txt', 'long name.bin'}
            miniunz('-eo -p pass /secret -d /flat')
            ui.click(854, 160)
            ui.click(854, 160)
            ui.wait('Shell ready for MiniZip', console_text('0:/> '))
            type_line('run -c /programs/minizip.bin -a /base /ZIPINPUT/EMPTY.TXT')
            ui.wait('foreground MiniZip exit status', console_text('Exit status: 0'))
            inspect(disk)
        finally:
            if vm.poll() is None:
                vm.terminate()
                vm.wait(timeout=10)
    print('PASS MiniZip/MiniUnz creation, listing, selection, flattening, overwrite, staged rollback and ZipCrypto')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    parser.add_argument('--disk', type=Path, default=root / 'build/fs-v1/disk-desktop.img')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-minizip-test-', dir='/tmp') as directory:
        check(Path(directory), args.bin_dir.resolve(), args.disk.resolve())
