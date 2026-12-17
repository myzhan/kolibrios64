#!/usr/bin/env python3
"""Independently construct KPCK skins and verify native unpacking and boot copies."""
import argparse
import lzma
import os
import subprocess
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
SC = runpy.run_path(str(HERE/'check-skincfg.py'))
SETUP = SC['SETUP']
ROOT = SC['ROOT']
FAT = SC['FAT']
pixel = SC['pixel']
launch = SETUP['AC97SND']['run_command']


def pack(source, method):
    plain = transformed = source
    footer = b''
    if method != 1:
        # A trailing field after all bitmap data lets the test compare the
        # reconstructed bytes even if the preview never reads that field.
        opcode = b'\xe8' if method == 65 else b'\x0f\x85'
        tag = next(i for i in range(256) if bytes([i]) not in source)
        plain = source+opcode+struct.pack('<i', 10-len(source)-len(opcode)-4)
        transformed = source+opcode+bytes([tag,0,0,10])
        footer = struct.pack('<IB', 1, tag)
    payload = lzma.compress(transformed, format=lzma.FORMAT_RAW,
                            filters=[dict(id=lzma.FILTER_LZMA1, dict_size=1<<20)])
    return (b'KPCK'+struct.pack('<II',len(plain),method)+payload[1:5][::-1]
            +payload[5:]+footer), plain


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    src = (ROOT/'kernel/desktop/assets/areasq.skn').read_bytes()
    packed, expected = pack(src, 129)
    for name, data in [('PACK', packed), ('PLAIN', pack(src,1)[0]),
                       ('SHORT', packed[:28]), ('BIG', packed[:4]+struct.pack('<I',65537)+packed[8:]),
                       ('CALL', pack((ROOT/'kernel/desktop/assets/default.skn').read_bytes(),65)[0])]:
        f = work/(name+'.SKN')
        f.write_bytes(data)
        manifest['/'+f.name] = f
    disk = work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    with SETUP['machine'](work/'install', bin_dir, disk) as ui:
        launch(ui, '/sys/skincfg /pack.skn')
        ui.wait('KPCK 129 preview', lambda f: pixel(f, 728, 262) == bytes.fromhex('231f1e'))
        ui.key('f2')
        SC['status'](ui, 'Skin saved for next boot.')
        launch(ui, '/programs/skin.bin /call.skn')
        ui.wait('KPCK 65', lambda f: pixel(f, 390, 148) == bytes.fromhex('646464'))
        launch(ui, '/programs/skin.bin /plain.skn')
        ui.wait('KPCK 1', lambda f: pixel(f, 390, 148) == bytes.fromhex('3e3635'))
        notice = runpy.run_path(str(HERE/'check-widgets.py'))['notice']
        for name in ('short','big'):
            launch(ui, '/programs/skin.bin /'+name+'.skn')
            ui.wait('bad KPCK '+name, lambda f: notice(f, 'Cannot load skin')
                    and pixel(f, 390, 148) == bytes.fromhex('3e3635'))
            ui.click(990,24)
            ui.move(900,670)
            ui.wait('dismiss', lambda f: not notice(f, 'Cannot load skin'))
    volume = FAT(disk.read_bytes(), long_names=True)
    assert volume.read('/PACK.SKN') == packed
    assert volume.read(SC['CUSTOM']) == expected
    assert b'skin=/SETTINGS/CUSTOM.SKN' in volume.read('/SETTINGS/SYSTEM.INI')
    with SETUP['machine'](work/'reboot', bin_dir, disk) as ui:
        SC['open_config'](ui)
        ui.wait('restored unpacked copy', lambda f: pixel(f,390,148) == bytes.fromhex('3e3635'))
    # Boot directly from a compressed path, without ESkin in AUTORUN.
    # Exercise raw SKIN, explicit Unicode, malformed paths and failed
    # installs. No failure may publish a partially read margin table.
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    probe = work/'skin-path.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE/'skin-path-probe.asm', probe],
                   env=dict(os.environ, INCLUDE=str(fork/'include')), check=True)
    ini = work/'system.ini'
    ini.write_text('[style]\nskin=/PACK.SKN\n')
    invalid = work/'invalid.skn'
    stock = ROOT/'kernel/desktop/assets/default.skn'
    invalid.write_bytes(stock.read_bytes()[:-1])
    fixtures = {key: manifest[key] for key in ('/PACK.SKN', '/SHORT.SKN', '/BIG.SKN')}
    fixtures.update({'/PROGRAMS/RUN.BIN': probe, '/SETTINGS/SYSTEM.INI': ini,
                     '/SYS/DEFAULT.SKN': stock, '/INVALID.SKN': invalid})
    disk.write_bytes(builder['build_image'](manifest=fixtures)[0])

    model = runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))
    def margins():
        try:
            return model['Fat32'](disk.read_bytes()).read('/MARGINS.BIN')
        except model['Fat32Error']:
            return None

    with SETUP['machine'](work/'paths', bin_dir, disk) as ui:
        ui.key('meta_l-r')
        ui.wait('skin margins', lambda _: margins())
    values = list(struct.iter_unpack('<iII', margins()))
    def fields(data):
        return struct.unpack_from('<II', data, struct.unpack_from('<I', data, 8)[0]+4)
    area, default = fields(src), fields(stock.read_bytes())
    assert [row[1:] for row in values] == [area]+[default]*4+[area]*4, values
    assert [row[0] for row in values[:6]] == [0, 0, -3, -1, -11, 0], values
    assert all(row[0] < 0 for row in values[6:]), values
    print('PASS 48.7/8/13 margins, path encoding, rollback and compressed boot')
    print('PASS KPCK 1/65/129, damaged and oversized input, exact boot copy and cold restore')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-packed.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve())
