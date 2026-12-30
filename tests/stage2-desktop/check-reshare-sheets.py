#!/usr/bin/env python3
"""Check straight alpha, live recoloring and fallback after partially decoding bad PNGs."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile
import zlib

from fixture_manifest import fixture_manifest

here = Path(__file__).resolve().parent
tools = runpy.run_path(str(here/'check-service-tools-paths.py'))
root, setup, builder = (tools[k] for k in ('ROOT', 'setup', 'builder'))


def png(width, height, row):
    def chunk(kind, data):
        return (struct.pack('>I', len(data)) + kind + data +
                struct.pack('>I', zlib.crc32(kind+data)))

    header = struct.pack('>2I5B', width, height, 8, 6, 0, 0, 0)
    return (bytes.fromhex('89504e470d0a1a0a') + chunk(b'IHDR', header) +
            chunk(b'IDAT', zlib.compress((b'\0'+row)*height)) + chunk(b'IEND', b''))


def check(work, bin_dir, corrupt):
    files = fixture_manifest(builder, root/'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/SYS/@RESHARE', '/PROGRAMS/RUN.BIN')}
    expected = []
    for width, count in ((32, 131), (18, 75)):
        height = width*count
        row = bytes.fromhex('ffffffff cacbd6ff 11223300 34567880 556677ff 01020301')
        row = (row*6)[:width*4]
        payload = png(width, height, row)
        if corrupt:
            # Invalid final CRC after all pixels were consumed, or a valid
            # alternate geometry with identical decoded byte length.
            payload = (payload[:-1]+bytes([payload[-1]^1]) if width==32 else
                       png(width*2, height//2, row*2))
        else:
            expected.append(b''.join(bytes((b,g,r,a)) for r,g,b,a in
                                     struct.iter_unpack('4B',row))*height)
        sheet = work/f'icons{width}.png'
        sheet.write_bytes(payload)
        manifest['/SYS/'+sheet.name.upper()] = sheet
    manifest['/reader'] = tools['shared_client'](work, *expected)
    disk = work/'sheets.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    with setup['machine'](work/'vm', bin_dir, disk, pcie=True, memory=256) as ui:
        for name in ('sys/@reshare', 'reader'):
            ui.open_run()
            for char in '/'+name:
                ui.key({'/':'slash', '@':'shift-2'}.get(char, char))
            ui.key('ret')

        def result(_):
            volume = tools['Fat32'](disk.read_bytes())
            if any(e.name=='CHECK.TXT' for e in volume.root()):
                return volume.read('/CHECK.TXT').rstrip(bytes(1))

        assert (actual := ui.wait('shared image reader',result)) == b'complete', actual
    print('PASS', 'CRC and shape fallback' if corrupt else 'external RGBA sheets',
          'and live work/dark recoloring')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=root/'build/fasm2')
    args = parser.parse_args()
    for corrupt in (False, True):
        with tempfile.TemporaryDirectory(prefix='k64-icons.', dir='/tmp') as d:
            check(Path(d), args.bin_dir.resolve(), corrupt)
