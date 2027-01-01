#!/usr/bin/env python3
"""Build the original XD Pascal GUI samples in KolibriOS64 and exercise both windows."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
runtime = setup['RUNTIME']
EXAMPLES = '/KOLIBRIOS/DEVELOP/XDPASCAL/PROJECTS2025/'
NATIVE = '/KOLIBRIOS/DEVELOP/XDPASCAL/NATIVE/'
LEFT, TOP = 300, 224
BACKGROUND = bytes.fromhex('d5e3f1')


def check(work, bin_dir, native=False):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/XDPKC.BIN',
             EXAMPLES+'JUST_WINDOW.PAS', EXAMPLES+'MOUSE_TEST.PAS')
    manifest = {p: files[p] for p in paths}
    if native:
        del manifest['/PROGRAMS/XDPKC.BIN']
        for name in ('X64.KEX', 'UNITS/SYSTEM.PAS', 'UNITS/KOLIBRIOS.PAS', 'UNITS/STARTUP.BIN'):
            manifest[NATIVE+name] = files[NATIVE+name]
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)

        def caption(frame, title):
            return runtime['caption_at'](frame, title, LEFT+8, TOP-20)

        def pixel(frame, x, y):
            pos = 3*((TOP+y)*1024+LEFT+x)
            return frame[pos:pos+3]

        def launch(sample, dest, title, *flags):
            source = EXAMPLES + sample
            if native:
                run('term --exec '+NATIVE.lower()+'x64.kex '+source.lower()+' '+dest)
                line('Complete. Code size:')
            else:
                run(' '.join(('xdpkc', source.lower(), *flags, '-o', dest)))
                line('XDPK: '+dest)
            line('[Program exited] Status 0')
            ui.key('esc')
            volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)
            assert volume.read(source) == (ROOT / files[source]).read_bytes()
            image = volume.read(dest.upper())
            if native:
                magic, hdr, start, attrs, main, copied, total, code = struct.unpack_from('<8sIIQ4I', image)
                assert (magic, hdr, start, attrs) == (b'K64APP01', 24, 119, 1)
                assert main < code and 0 < copied <= total and 2048+code+copied == len(image)
            else:
                magic, hdr, start, attrs, entry, data, copied = struct.unpack_from('<8sIIQQII', image)
                assert (magic, hdr, start, attrs) == (b'K64APP01', 24, 40, 1)
                assert 0x100400000+224 <= entry < 0x100400000+data
                assert data+copied == len(image) and copied > 0
                if '-g' in flags:
                    symbols = volume.read(Path(dest).with_suffix('.dbg').as_posix().upper())
                    assert b' main\r\n' in symbols
            run(dest)
            ui.wait(title, lambda f: caption(f, title) and pixel(f, 320, 160) == BACKGROUND)

        def close(title):
            ui.click(LEFT+338, TOP-12)
            ui.wait('close '+title, lambda f: not caption(f, title)
                    and pixel(f, 320, 160) != BACKGROUND)

        window = 'Hello from XDPascal!'
        launch('JUST_WINDOW.PAS', '/win.kex', window)
        ui.key('a')
        ui.wait('GetKey', lambda f: caption(f, window))
        close(window)
        print('PASS XD Pascal Just_Window native build, redraw, key and title-bar close')

        mouse = 'Mouse test.'
        launch('MOUSE_TEST.PAS', '/mouse.kex', mouse, '-nosmart', '-g')

        def text(frame, x, y, label, rgb):
            return setup['MATCH'](frame, LEFT+x, TOP+y, label, bytes.fromhex(rgb), BACKGROUND)

        def result(label):
            ui.wait(label, lambda f: text(f, 15, 90, label, '1f7f1f'))

        def press(x, y, button, label):
            ui.move(LEFT+x, TOP+y)
            runtime['monitor'](art, f'mouse_button {button}')
            try:
                time.sleep(.15)
            finally:
                runtime['monitor'](art, 'mouse_button 0')
            time.sleep(.15)
            result(label)

        ui.wait('DrawButton and DrawText', lambda f:
                pixel(f, 35, 35) == bytes.fromhex('75d3f1')
                and text(f, 20, 55, 'Click on window', 'af4f3f')
                and text(f, 20, 70, 'or click on button', '3f4faf'))
        result('Yet not clicked.')
        press(85, 155, 1, 'Left mouse button down(X <= 100).')
        press(160, 155, 1, 'Left mouse button down(X > 100).')
        press(160, 155, 2, 'Right mouse button down.')
        press(160, 155, 4, 'Middle mouse button down.')
        for button, which in ((1, 'left'), (2, 'right'), (4, 'middle')):
            press(35, 35, button, f'Button clicked by {which} mouse button.')
        close(mouse)
        print('PASS XD Pascal Mouse_Test text, client coordinates and three-button input')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--native', action='store_true', help='use the Pascal x86-64 backend')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-xdpk-gui.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.native)
