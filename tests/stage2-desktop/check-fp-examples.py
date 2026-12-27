#!/usr/bin/env python3
"""Compile both Free Pascal example ports using only the guest XD Pascal toolchain."""
import argparse
from pathlib import Path
import re
import runpy
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
runtime = setup['RUNTIME']
EXAMPLES = '/KOLIBRIOS/DEVELOP/FP/EXAMPLES/'
NATIVE = '/KOLIBRIOS/DEVELOP/XDPASCAL/NATIVE/'
FONTS = ROOT / 'user/charsets/fonts'


def pixel(frame, x, y):
    i = (1024*y + x)*3
    return frame[i:i+3]


def text_mask(x, y, message, small=False):
    # These two DrawText modes use different encodings and glyph dimensions.
    if small:
        font = (FONTS / 'cp866-6x9.raw').read_bytes()
        codes, w, h = message.encode('cp866'), 6, 9
    else:
        font = (FONTS / 'Unicode-8x16.raw').read_bytes()
        codes, w, h = map(ord, message), 8, 16
    return [(x+i*w+dx, y+dy) for i, c in enumerate(codes)
            for dy in range(h) for dx in range(w) if font[c*h+dy] & (1 << dx)]


def example(ui):
    prompt = text_mask(203, 232, 'Нажмите любую клавишу...')
    background = bytes.fromhex('aabbcc')
    title = 'ПРИМЕР ПРОГРАММЫ'.encode('cp866')
    font = (FONTS / 'cp866-8x16.raw').read_bytes()

    def painted(frame):
        return (pixel(frame, 201, 225) == pixel(frame, 414, 272) == background
                and all((pixel(frame, 208+i*8+x, 204+y) == b'333') ==
                        bool(font[c*16+y] & (128 >> x))
                        for i, c in enumerate(title) for y in range(16) for x in range(8))
                and all(pixel(frame, x, y) == bytes(3) for x, y in prompt))

    ui.wait('Example Russian title, prompt and background', painted)
    for key in ('1', '7'):
        ui.key(key)
        time.sleep(.25)
    ui.wait('Example remains open after note events', painted)
    ui.click(404, 212)
    ui.move(930, 710)
    ui.wait('Example close button', lambda f: pixel(f, 201, 225) != background)


def ray(ui, source):
    # Verify actual RGB expansion of the 6-bit VGA palette. The map seed
    # varies, so use the same camera position as a reference for inverse keys.
    table = re.search(rb'FlatPalette:.*?=\s*\(([\d,\s]+)\);', source, re.S)
    channels = bytes(round(int(n)*255/63) for n in table[1].split(b','))
    assert len(channels) == 128*3
    palette = {channels[i:i+3] for i in range(0, len(channels), 3)}
    press = text_mask(112, 303, 'Нажми на кнопку...', small=True)
    usage = text_mask(112, 303, 'Для перемешения и врашения используй стрелки', small=True)
    green = bytes.fromhex('00ff00')

    def labeled(frame, mask):
        return (runtime['caption_at'](frame, 'Ray', 108, 104)
                and all(pixel(frame, x, y) == green for x, y in mask))

    def preview(frame):
        if not labeled(frame, press):
            return False
        if any(pixel(frame, 100+x, 124+y) != bytes(3)
               for x in (0, 31, 288, 319) for y in range(0, 170, 8)):
            return False
        colors = {pixel(frame, 100+x, 124+y)
                  for x in range(32, 288, 3) for y in range(0, 178, 3)}
        return len(colors) >= 20 and colors <= palette

    def terrain(frame):
        if not labeled(frame, usage):
            return None
        if any(pixel(frame, 100+x, 124+y) != bytes(3)
               for x in range(0, 320, 8) for y in range(0, 100, 8)):
            return None
        samples = [pixel(frame, 100+x, 124+y) for y in range(104, 178, 2)
                   for x in range(2, 318, 2)]
        colors = set(samples) - {bytes(3)}
        if (len(colors) >= 5 and colors <= palette
                and samples.count(bytes(3)) < len(samples)*.75):
            return samples

    ui.wait('Ray centered plasma preview, palette and key prompt', preview)
    ui.key('spc')
    initial = ui.wait('Ray projected terrain and navigation prompt', terrain)

    def changed(frame):
        view = terrain(frame)
        return view and sum(a != b for a, b in zip(initial, view)) > 300

    for step, undo in [('right', 'left'), ('up', 'down')]:
        ui.key(step)
        ui.wait('Ray '+step+' changes the terrain', changed)
        ui.key(undo)
        ui.wait('Ray '+undo+' restores the original view', lambda f: terrain(f) == initial)
    ui.key('esc')
    ui.wait('Ray Escape closes the window', lambda f: all(
        not runtime['caption_at'](f, 'Ray', 108, 104, active) for active in (True, False)))
    print('PASS Ray plasma, VGA palette, projection, rotation, movement and Escape')


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN')}
    manifest['/X.KEX'] = files[NATIVE+'X64.KEX']
    for name in ('SYSTEM.PAS', 'KOLIBRIOS.PAS', 'STARTUP.BIN'):
        manifest['/UNITS/'+name] = files[NATIVE+'UNITS/'+name]
    for name in ('EXAMPLE.PAS', 'RAY.PAS'):
        manifest['/'+name] = files[EXAMPLES+name]
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    capture = work / 'speaker.wav'
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, capture, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)

        def launch(name):
            run(f'term --exec /x.kex /{name}.pas')
            line('Complete. Code size:')
            line('[Program exited] Status 0')
            ui.key('esc')
            volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)
            source = volume.read(f'/{name.upper()}.PAS')
            assert source == (ROOT / 'user/fp/examples' / (name+'.pas')).read_bytes()
            image = volume.read(f'/{name.upper()}.KEX')
            stub = volume.read('/UNITS/STARTUP.BIN')
            assert image[:24] == stub[:24] and image[40:2048] == stub[40:]
            # Keep packaged programs out of the compiler volume. A successful
            # comparison must come from a fresh guest build of the source.
            shipped = (ROOT / files[EXAMPLES+name.upper()+'.KEX']).read_bytes()
            assert image == shipped, f'{name}.kex differs from the packaged binary'
            print(f'PASS {name}.kex guest rebuild matches all {len(image)} bytes')
            run(f'/{name}.kex')
            return source

        launch('example')
        example(ui)
        ray(ui, launch('ray'))

    pitches = setup['PIANO']['measure_tones'](capture, .075)
    # ASCII 1 and 7 select notes 1 and 7 in octave 3.
    for divisor in (0x4742, 0x3264):
        expected = 1193182 / (divisor >> 3)
        assert any(abs(hz / expected - 1) < .025 for hz in pitches), expected
    print('PASS Example Russian caption and prompt, two key-selected notes and close')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-fp-examples.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
