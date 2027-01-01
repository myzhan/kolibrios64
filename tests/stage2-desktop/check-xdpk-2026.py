#!/usr/bin/env python3
"""Guest-compile the unmodified 2026 XD Pascal projects and exercise their windows."""
import argparse
import os
from pathlib import Path
import runpy
import shutil
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
runtime = setup['RUNTIME']
PROJECTS = '/KOLIBRIOS/DEVELOP/XDPASCAL/PROJECTS2026/'
TINYGL = '/LIB/TINYGL.K64'

# File stem, caption, client width, GL clear color, minimum number of colored
# samples and distinct foreground colors on a four-pixel grid. XDRUSH has a
# time-dependent sky and its own HUD checks. Its original caption is XDRASH.
CASES = (
    ('Bublick_TinyGL', 'TinyGL Torus Demo', 682, '0a0a0a', 600, 30),
    ('CircleParticles_TinyGL', 'Circle Particles TinyGL', 512, '000000', 60, 6),
    ('DNAHelix3D_TinyGL', '3D DNA Helix Wave', 682, '26264c', 300, 20),
    ('FractalStormForest_TinyGL', 'TinyGL Autumn Storm', 682, '0a0a14', 2000, 8),
    ('GravityShardBalls_TinyGL', 'TinyGL Light 3D Balls', 682, '05060b', 150, 30),
    ('MengerSponge_TinyGL', 'Menger Sponge 3D Fractal', 682, '070a0f', 1000, 3),
    ('ParticleCubeFountain_TinyGL', 'TinyGL 3D Cube Fountain', 682, '0c0c19', 1000, 8),
    ('RubikRotate3D', '3D Rubik Rotate', 682, '07070f', 700, 8),
    ('Sierpinski3D_TinyGL', 'Sierpinski 3D', 682, '000000', 500, 15),
    ('WaveMesh_TinyGL', 'Wave Mesh (TinyGL 3D)', 512, '000000', 400, 30),
    ('XDRUSH', 'XDRASH', 683, None, 0, 20),
)


def rgb(frame, x, y):
    i = (y*1024+x)*3
    return frame[i:i+3]


def drive(ui, x, y):
    # DrawGameUI places the two pause bars at +/-0.09 under a scale of
    # 1.2071 on the 512-pixel-high client. Only P toggles this overlay.
    def paused(frame):
        return all(min(rgb(frame, x+341+dx, y+256+dy)) > 225
                   for dx in (-33, -23, 23, 33) for dy in (-40, 0, 40))

    def bar(frame):
        return rgb(frame, x+25, y+27)

    def cruising(frame):
        r, g, b = bar(frame)
        return r > 210 and g > 190 and b < 90

    def accelerating(frame):
        r, g, b = bar(frame)
        return g > 220 and r < 90 and b < 120

    ui.wait('XDRUSH yellow speed bar', cruising)
    ui.key('p')
    ui.wait('XDRUSH pause bars', paused)
    # XDRUSH plays 80 Hz on the Up make code, including while paused.
    # Let the 15-tick tone finish with collision and coin sounds frozen.
    # Holding Up longer during play alone cannot retrigger the tone.
    runtime['monitor'](ui.art, 'sendkey up 200')
    time.sleep(.4)
    ui.wait('XDRUSH stays paused after Up', paused)
    ui.key('p')
    ui.wait('XDRUSH resume', lambda f: not paused(f) and cruising(f))
    runtime['monitor'](ui.art, 'sendkey up 900')
    ui.wait('XDRUSH held Up turns speed bar green', accelerating)
    ui.wait('XDRUSH released Up restores cruising speed', cruising)


def exercise(ui, case):
    stem, title, width, clear, minimum, colors = case
    height = 384 if width == 512 else 512
    left, top = (1024-width)//2, (768-height)//2
    background = bytes.fromhex(clear) if clear else None

    def visible(frame):
        return runtime['caption_at'](frame, title, left+8, top+4)

    def drawn(frame):
        if not visible(frame):
            return None
        samples = [rgb(frame, left+dx, top+24+dy)
                   for dy in range(2, height, 4) for dx in range(2, width, 4)]
        palette = set(samples)
        if background is not None:
            count = samples.count(background)
            if count < 20 or len(samples)-count < minimum:
                return None
            palette.discard(background)
        if len(palette) >= colors:
            return samples

    first = ui.wait(stem+' rendered scene', drawn)

    def animated(frame):
        next_frame = drawn(frame)
        if next_frame:
            return sum(a != b for a, b in zip(first, next_frame)) >= 16

    ui.wait(stem+' animation', animated)
    if stem == 'XDRUSH':
        drive(ui, left, top+24)
    ui.click(left+width-12, top+12)
    ui.wait(stem+' close', lambda f: not visible(f) and
            not runtime['caption_at'](f, title, left+8, top+4, active=False))
    print(f'PASS {stem} guest compile, rendered animation and close', flush=True)


def check_beep(capture):
    try:
        pitches = setup['PIANO']['measure_tones'](capture, .075)
        if not any(abs(hz-80) < 3 for hz in pitches):
            measured = sorted({round(hz, 1) for hz in pitches})
            raise AssertionError(f'missing XDRUSH acceleration beep, measured Hz {measured}')
    except Exception:
        failure_dir = os.environ.get('K64_TEST_FAILURE_DIR')
        if failure_dir and capture.is_file():
            dest = Path(failure_dir)
            dest.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(capture, dest/'speaker.wav')
        raise
    print('PASS XDRUSH pause/resume, Up make and break codes, 80 Hz PC speaker')


def check(work, bin_dir, group, native=False):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/XDPKC.BIN', TINYGL)
    manifest = {p: files[p] for p in paths}
    if native:
        del manifest['/PROGRAMS/XDPKC.BIN']
        home = '/KOLIBRIOS/DEVELOP/XDPASCAL/NATIVE/'
        manifest['/X.KEX'] = files[home+'X64.KEX']
        for name in ('SYSTEM.PAS', 'KOLIBRIOS.PAS', 'TINYGL.PAS', 'STARTUP.BIN'):
            manifest['/UNITS/'+name] = files[home+'UNITS/'+name]
    cases = CASES[:5] if group == 1 else CASES[5:] if group == 2 else CASES
    # Short aliases keep typing time down while preserving the image payloads.
    sources = {}
    for letter, case in zip('abcdefghijk', cases):
        name = case[0]+'.pas'
        source = files[PROJECTS+name.upper()]
        sources[letter] = (ROOT / 'user/xdpk/projects2026' / name).read_bytes()
        assert (ROOT / source).read_bytes() == sources[letter], name
        manifest[f'/{letter.upper()}.PAS'] = source

    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work / 'vm'
    capture = work / 'speaker.wav' if group != 1 else None
    with setup['machine'](art, bin_dir, disk, capture, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)
        for letter, case in zip(sources, cases):
            if native:
                run(f'term --exec /x.kex /{letter}.pas')
                line('Complete. Code size:')
            else:
                run(f'xdpkc /{letter}.pas')
                line(f'XDPK: /{letter}.kex')
            line('[Program exited] Status 0')
            ui.key('esc')
            volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)
            assert volume.read(f'/{letter.upper()}.PAS') == sources[letter]
            image = volume.read(f'/{letter.upper()}.KEX')
            assert image[:8] == b'K64APP01' and TINYGL.encode()+b'\0' in image
            run(f'/{letter}.kex')
            exercise(ui, case)

    if capture:
        check_beep(capture)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--group', type=int, choices=(1, 2), help='run one half of the suite')
    parser.add_argument('--native', action='store_true', help='use the Pascal x86-64 backend')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-xp26.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.group, args.native)
