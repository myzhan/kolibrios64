#!/usr/bin/env python3
"""Check native Services export and binary font conversion in QEMU."""
import argparse
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile
from types import SimpleNamespace

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
DESKTOP = runpy.run_path(str(HERE / 'demo-session.py'))
AC97SND = runpy.run_path(str(HERE / 'check-ac97snd.py'))
CAPTION = runpy.run_path(str(HERE / 'check-hardware-boot.py'))['runtime']['caption_at']
TERMINAL_TEXT = runpy.run_path(str(HERE / 'check-whois.py'))['terminal_text']
ROOT = DESKTOP['ROOT']
RUNNER = DESKTOP['runtime']['runner']
FAT = runpy.run_path(str(ROOT / 'tests/stage2-fs/fat32_model.py'))['Fat32']


def sheet(width, newline, final_newline):
    lines, expected = [], bytearray()
    for glyph in range(256):
        header = bytearray(str(glyph).encode().ljust(width))
        if width == 7:
            if glyph % 2:
                header[6] = ord('5')
            expected.append(6 if glyph % 2 else 8)
        lines.append(header + b'I')
        for row in range(9):
            bits = (glyph * 17 + row * 23) & ((1 << width) - 1)
            lines.append(bytes(ord('*') if bits >> bit & 1 else ord(' ')
                               for bit in range(width)) + b'I')
            expected.append(bits)
    return newline.join(lines) + (newline if final_newline else b''), bytes(expected)


def check(art, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest['/FONTS/FONTCONV.BIN'] = manifest['/PROGRAMS/FONTCONV.BIN']
    manifest['/BROKEN/FONTCONV.BIN'] = manifest['/PROGRAMS/FONTCONV.BIN']
    inputs = []
    for name, args in (('CHAR', (5, b'\r\n', True)), ('CHAR2', (7, b'\n', False))):
        source, expected = sheet(*args)
        host = art / (name + '.txt')
        host.write_bytes(source)
        manifest['/FONTS/' + name + '.TXT'] = host
        inputs.append((name, host, expected))
    manifest['/BROKEN/CHAR.TXT'] = inputs[0][1]
    bad = art / 'bad.txt'
    bad.write_bytes(b'broken\n')
    manifest['/BROKEN/CHAR2.TXT'] = bad
    disk = art / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])

    esp = RUNNER['make_esp'](str(art), str(bin_dir))
    opts = SimpleNamespace(qemu='qemu-system-x86_64', mem=128, cpu='qemu64,+popcnt',
                           disk=str(disk), desktop=True, display='none')
    argv = RUNNER['qemu_argv'](opts, str(art), esp)
    with (art / 'qemu.log').open('w') as log:
        vm = subprocess.Popen(argv, cwd=art, stdout=log, stderr=subprocess.STDOUT)
        try:
            ui = DESKTOP['Desktop'](art)
            serial = art / 'serial.log'
            ui.wait('desktop', lambda _: serial.is_file() and 'K64-FOUNDATION-OK' in serial.read_text())
            font = (ROOT/'kernel/desktop/assets/classic-font.raw').read_bytes()

            def label(text, x, y, ink=0, paper=0xddd7cf):
                points = [(255+x+i*6+col,45+y+row) for i in range(len(text))
                          for row in range(9) for col in range(6)]
                colors = tuple(tuple((ink if font[ord(ch)*9+row]&(1<<col) else paper).to_bytes(3,'big'))
                               for ch in text for row in range(9) for col in range(6))
                return lambda f: DESKTOP['pixels'](f,points)==colors

            def picker():
                ui.move(885, 665)
                ui.wait('Services Save', lambda f: any(CAPTION(f,'Save file',x,y)
                        for x,y in ((200,204),(328,324))), timeout=8)

            AC97SND['run_command'](ui, 'services /drivers.bin')
            ui.move(885, 665)
            ui.wait('Services command-line export', label('Driver snapshot saved.',21,404))
            ui.wait('original heading',label('Service_name',21,11))
            ui.wait('save button',label('Save... F2',288,404,0xfefefe,0x7887a6))
            raw = FAT(disk.read_bytes(), long_names=True).read('/DRIVERS.BIN')
            table = list(struct.iter_unpack('<II32s', raw))
            classes = ('Platform','Display','Input','Storage','Network','Audio','USB','Serial')
            rows = []
            for i,(kind,count,name) in enumerate(table[:24]):
                y=39+i*15
                rows.extend((label(name.rstrip(b'\0').decode('ascii'),21,y),
                             label(classes[kind],222,y),label(str(count),304,y)))
            ui.wait('rendered drivers match exported records',lambda f: all(test(f) for test in rows),timeout=8)
            ui.key('f5')
            ui.wait('refresh driver count',label(str(len(table)),85,404))
            ui.key('f2')
            picker()
            ui.key('esc')
            ui.wait('cancel export',label('Services:',21,404))
            ui.click(567,451)
            picker()
            ui.key('f4')
            for char in 'manual.bin':
                ui.key('dot' if char=='.' else char)
            ui.key('ret')
            ui.wait('Services dialog export',label('Driver snapshot saved.',21,404),timeout=8)
            assert FAT(disk.read_bytes(),long_names=True).read('/MANUAL.BIN')==raw
            ui.key('esc')
            AC97SND['run_command'](ui, '/fonts/fontconv.bin')

            def read_outputs(frame):
                volume = FAT(disk.read_bytes(), long_names=True)
                names = {entry.name.upper() for entry in volume.readdir('/FONTS')}
                return {'CHAR.MT', 'CHAR2.MT'} <= names

            ui.wait('both font outputs', read_outputs)
            for index, (name, _, pixels) in enumerate(inputs):
                target = '/out%d.mt' % index
                AC97SND['run_command'](ui, f'fontconv /fonts/{name.lower()}.txt {target} -{index}')

                def converted(frame):
                    volume = FAT(disk.read_bytes(), long_names=True)
                    if not any(e.name.upper() == target[1:].upper() for e in volume.readdir('/')):
                        return False
                    return volume.read(target.upper()) == pixels

                ui.wait('single sheet ' + name, converted)
            AC97SND['run_command'](ui, 'term --exec /broken/fontconv.bin')
            ui.wait('malformed sheet rejected', TERMINAL_TEXT('[Program exited] Status 1'))
        finally:
            if vm.poll() is None:
                vm.terminate()
            vm.wait(timeout=10)

    volume = FAT(disk.read_bytes(), long_names=True)
    records = volume.read('/DRIVERS.BIN')
    expected = list(struct.iter_unpack('<II32s', records))
    assert expected and all(kind <= 7 and count > 0 and name.strip(b'\x00')
                            for kind, count, name in expected), expected
    assert {0, 1, 2, 3} <= {kind for kind, _, _ in expected}, expected
    for name, _, pixels in inputs:
        assert volume.read('/FONTS/' + name + '.MT') == pixels, name
    assert not any(entry.name.upper().endswith('.MT') for entry in volume.readdir('/BROKEN'))
    print('PASS: Services snapshot export and exact 5x9 and variable-width font output')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-services-fontconv.', dir='/tmp') as work:
        check(Path(work), options.bin_dir.resolve())
