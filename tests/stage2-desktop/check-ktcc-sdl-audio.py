#!/usr/bin/env python3
"""Compile SDL audio with and without -l flags, then inspect the guest's AC97 output."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
pcm = runpy.run_path(str(HERE / 'check-ac97snd.py'))
wave = runpy.run_path(str(HERE / 'check-sb.py'))['wave']


def analyze(path):
    rate, data = pcm['recorded_samples'](path)
    assert rate == 48000
    left, right = data[::2], data[1::2]
    # One input sample spans two host frames in the stereo case, six in
    # the mono case. Match the complete linear interpolation on both sides
    # of each peak, allowing mixer rounding and arbitrary recording offset.
    def matches(i, scale):
        peak = left[i]
        tolerance = max(4, abs(peak) // 100)
        for step in range(-scale, scale + 1):
            expected = peak * (scale - abs(step)) / scale
            other = expected if scale == 6 else -expected / 2
            if (abs(left[i+step] - expected) > tolerance or
                    abs(right[i+step] - other) > tolerance):
                return False
        return True

    found = {(scale, sign): set() for scale in (2, 6) for sign in (-1, 1)}
    for i in range(6, len(left)-6):
        peak = abs(left[i])
        if peak < 400 or max(abs(left[i-1]), abs(left[i+1])) >= peak:
            continue
        for scale in (2, 6):
            if matches(i, scale):
                found[scale, 1 if left[i] > 0 else -1].add(i)
    for (scale, sign), positions in found.items():
        # The callback is only 127 frames. Each pair crosses at least
        # one callback boundary. Pauses may discard an entire mixer block.
        period = scale * (512 if scale == 2 else 128)
        pairs = sum(i + period in positions for i in positions)
        assert pairs >= 4, (scale, sign, len(positions), pairs)
    print('PASS AC97 stereo S16MSB 24 kHz and mono U8 WAV 8 kHz impulse shapes and spacing')


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or
                p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN',
                      '/KOLIBRIOS/DEVELOP/TCC/LIB/LIBSDL.A',
                      '/KOLIBRIOS/DEVELOP/TCC/LIB/LIBSOUND.A')}
    manifest['/A.C'] = HERE / 'ktcc-sdl-audio.c'
    signal = bytearray([128] * 128)
    signal[17] = 224
    data = wave(1, 8, 8000, bytes(signal))
    for name, content in (('PULSE.WAV', data), ('BAD.WAV', data[:-1])):
        path = work / name
        path.write_bytes(content)
        manifest['/' + name] = path
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    recording = work / 'pcm.wav'
    art = work / 'vm'
    with pcm['volume']['machine'](art, bin_dir, disk, recording):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)
        for stem, flags in (('archive', ' -lSDL -lsound'), ('auto', '')):
            run(f'tcc -Werror -o /{stem}.bin /a.c{flags}')
            line(f'TCC: /{stem}.bin')
            line('[Program exited] Status 0')
            ui.key('esc')
            run(f'term --exec /{stem}.bin {stem}')
            line('SDL archive audio OK' if flags else 'SDL automatic audio OK')
            line('[Program exited] Status 0')
            ui.key('esc')
            print('PASS guest SDL', stem, 'WAV, callback, format, saturation, lock, pause and resume')
    analyze(recording)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-pcm.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
