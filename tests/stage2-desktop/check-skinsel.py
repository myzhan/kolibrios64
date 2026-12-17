#!/usr/bin/env python3
"""Exercise SkinSel with the original Grey and Opus skins on a throwaway desktop."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

here = Path(__file__).resolve().parent
packed = runpy.run_path(str(here / 'check-packed-skin.py'))
setup = packed['SETUP']
root = setup['ROOT']
launch = packed['launch']
notice = runpy.run_path(str(here / 'check-widgets.py'))['notice']


def title_strip(data):
    # SkinCfg starts at (256,148). Read a column far enough past its caption.
    table, = struct.unpack_from('<I', data, 16)
    offsets = {}
    for offset in range(table, table+48, 8):
        kind, active, pos = struct.unpack_from('<HHI', data, offset)
        if active:
            offsets[kind] = pos
    left, = struct.unpack_from('<I', data, offsets[1])
    base = offsets[3]
    width, height = struct.unpack_from('<II', data, base)
    column = (224-left) % width
    return tuple(data[pos:pos+3][::-1] for row in range(24)
                 for pos in [base + 8 + 3 * (width * (row * height // 24) + column)])


def check(work, bin_dir):
    builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    entries = fixture_manifest(builder, root/'user/desktop-manifest.json')
    manifest = {name: Path(path) for name, path in entries.items()}
    defaults = manifest['/SYS/SKINSEL.DAT'].read_text().upper().splitlines()
    assert set(defaults) == {'/SYS/DEFAULT.SKN','/SYS/GREY.SKN','/SYS/OPUS_B.SKN','/SYS/OPUS_D.SKN'}
    strips = {name: title_strip(manifest[name].read_bytes()) for name in defaults}
    area = manifest[packed['SC']['AREA']].read_bytes()
    area_strip = title_strip(area)
    assert len(set(strips.values()) | {area_strip}) == 5
    for name, body in {
        'A': b'\r\n\n/sys/grey.skn\r\n\r\n',
        'B': b'/sys/opus_b.skn',
        'D': b'/missing.skn\r\n\r/broken.skn\r/sys/opus_d.skn\n',
        'P': b'/pack.skn\n',
        'BAD': b'/sys/default.skn\0\n',
        'BIG': b'\n' * 4097 + b'/sys/default.skn',
    }.items():
        f = work / (name+'.DAT')
        f.write_bytes(body)
        manifest['/'+f.name] = f
    for name, source in [('PACK', packed['pack'](area, 1)[0]), ('BROKEN', b'SKIN' + bytes(16))]:
        f = work / (name+'.SKN')
        f.write_bytes(source)
        manifest['/'+f.name] = f
    disk = work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    boot = manifest['/SETTINGS/SYSTEM.INI'].read_bytes()

    def current(rgb):
        return tuple(packed['pixel'](rgb,480,148+y) for y in range(24))

    with setup['machine'](work/'guest', bin_dir, disk) as ui:
        launch(ui, 'skincfg')
        ui.wait('initial title', lambda f: current(f) == strips['/SYS/DEFAULT.SKN'])
        for name, expected in [('a', strips['/SYS/GREY.SKN']), ('b', strips['/SYS/OPUS_B.SKN']),
                               ('d', strips['/SYS/OPUS_D.SKN']), ('p', area_strip)]:
            launch(ui, 'skinsel /' + name + '.dat')
            ui.wait('list ' + name, lambda f: current(f) == expected, timeout=10)
        for name in ('bad', 'big'):
            launch(ui, 'skinsel /' + name + '.dat')
            ui.wait('invalid list ' + name, lambda f: notice(f, 'No usable skin') and current(f) == area_strip,
                    timeout=8)
            ui.click(990,24)
            ui.move(900,670)
            ui.wait('dismiss', lambda f: not notice(f, 'No usable skin'))
        launch(ui, 'skinsel')
        ui.wait('stock rotation', lambda f: current(f) in strips.values(), timeout=10)
    assert setup['FAT'](disk.read_bytes(), long_names=True).read('/SETTINGS/SYSTEM.INI') == boot
    print('PASS SkinSel original skin artwork, list separators, stale paths, KPCK and boot-skin preservation')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=root/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-skinsel-', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
