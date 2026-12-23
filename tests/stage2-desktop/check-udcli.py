#!/usr/bin/env python3
"""Run the original udis86 decoder on small byte sequences in the guest."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
setup = runpy.run_path(str(HERE/'check-cmm-tools.py'))['setup']
launch = runpy.run_path(str(HERE/'check-ac97snd.py'))['run_command']
root = setup['ROOT']
Fat32 = runpy.run_path(str(root/'tests/stage2-fs/fat32_model.py'))['Fat32']


def check(work, bin_dir):
    builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, root/'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/UDCLI.BIN')}
    binary = work/'sample'
    binary.write_bytes(bytes.fromhex('904889d8c3'))
    text = work/'text'
    text.write_bytes(b'89 d8\r\nc3\n')
    manifest.update({'/A.BIN': binary, '/HEX.TXT': text})
    disk = work/'desktop.img'
    disk.write_bytes(builder['build_image'](40, manifest, include_roms=False)[0])

    def listing():
        volume = Fat32(disk.read_bytes(), long_names=True)
        if any(e.name.upper() == 'DISASM.OUT' for e in volume.readdir('/')):
            return volume.read('/DISASM.OUT')
        return b''

    with setup['machine'](work/'guest', bin_dir, disk) as ui:
        launch(ui, 'udcli -64 -s 1 -o 1000 -c 3 /a.bin')
        ui.wait('x64 slice', lambda f: b'mov rax, rbx' in listing())
        assert listing().split() == [b'0000000000001000', b'4889d8', b'mov', b'rax,', b'rbx']
        launch(ui, 'udcli -x -att -nohex -noff /hex.txt')
        ui.wait('AT&T operands', lambda f: b'%ebx' in listing() and b'%eax' in listing())
        assert b'ret' in listing() and b'89d8' not in listing()
        launch(ui, 'udcli -16 -x /hex.txt')
        ui.wait('16-bit operands', lambda f: b'mov ax, bx' in listing())
    print('PASS UDCLI x64, 32-bit AT&T, 16-bit, hex input and file output')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-udcli.') as work:
        check(Path(work), args.bin_dir.resolve())
