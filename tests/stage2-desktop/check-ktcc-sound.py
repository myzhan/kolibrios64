#!/usr/bin/env python3
"""Link the sound SDK in KTCC and measure AC97 or HDA output pulses in QEMU."""
import argparse
import os
from pathlib import Path
import runpy
import statistics
import struct
import subprocess
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
pcm = runpy.run_path(str(HERE / 'check-ac97snd.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))


def analyze(recording, device):
    rate, data = pcm['recorded_samples'](recording)
    assert rate == 48000 and data
    left, right = data[::2], data[1::2]
    peak = max(right)
    assert peak > 8000, peak
    # Compare with the full-gain mono reference captured by the same codec.
    # A small threshold ignores rounding around silence and pulse edges.
    def sign(value):
        return 1 if value > peak // 8 else -1 if value < -peak // 8 else 0

    groups = {}
    for i, (l, r) in enumerate(zip(left, right)):
        pair = sign(l), sign(r)
        if pair != (0, 0):
            groups.setdefault(pair, []).append(i)
    # 512 and 384 source samples at 8 kHz must produce 3072 and 2304
    # frames on the PCM output. Count frames independently of idle gaps.
    pulses = (
        ((1, 0), 3072, .5, 0),
        ((0, -1), 3072, 0, -.25),
        ((1, -1), 2048, .5, -.25),
        ((1, 1), 3072, 1, 1),
        ((-1, -1), 2304, -1, -1),
    )
    counts = {key: len(points) for key, points in groups.items()}
    assert counts.get((-1, 0), 0) < 16, ('unexpected pre-seek audio', counts)
    end = -1
    for key, width, gain_l, gain_r in pulses:
        points = groups.get(key, [])
        assert abs(len(points) - width) <= 32, (key, width, counts)
        assert points[0] > end, ('pulse order', key, counts)
        end = points[-1]
        for channel, gain in ((left, gain_l), (right, gain_r)):
            actual = statistics.median(channel[i] for i in points) / peak
            assert abs(actual - gain) < .025, (key, actual, gain)
    print('PASS', device, 'static seek, stereo volume and pan, unsigned 8 kHz mono to 48 kHz', counts)
    both = groups.get((-1, 1), [])
    assert both and both[0] > end and abs(len(both) - 61440) <= 32, counts
    def near(i, l, r):
        return abs(left[i]/peak - l) < .025 and abs(right[i]/peak - r) < .025
    overlap = [i for i in both if near(i, -.5, .75)]
    assert abs(len(overlap) - 16384) <= 32, len(overlap)
    # The final source frame interpolates into silence over four frames.
    assert all(near(i, -1, 1) for i in both[-4100:-4])
    for i, gain in zip(both[-4:], (1, .75, .5, .25)):
        assert near(i, -gain, gain), (i, gain, left[i], right[i])
    print('PASS simultaneous 12 and 48 kHz processes, summed frames and independent end of playback')


def check(work, bin_dir, device):
    host = work / 'infinity-host'
    subprocess.run([os.environ.get('CLANG', 'clang'), '-O2', '-iquote', ROOT / 'user/ktcc/include',
                    HERE / 'infinity-host.c', '-o', host], check=True)
    subprocess.run([host], check=True)
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN',
             '/KOLIBRIOS/DEVELOP/TCC/LIB/LIBSOUND.A', '/SYS/DRIVERS/SOUND.SYS',
             '/SYS/DRIVERS/INFINITY.SYS')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or p in paths}
    manifest['/S.C'] = HERE / 'ktcc-sound.c'
    # Master volume updates are persisted by the kernel on the guest volume.
    initial = work / 'volume.dat'
    initial.write_bytes(struct.pack('<II', 7, 0))
    manifest['/SETTINGS/VOLUME.DAT'] = initial
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False,
                                           writable_paths=('/SETTINGS/VOLUME.DAT',))[0])
    art = work / 'vm'
    recording = work / 'pcm.wav'
    # QEMU's HDA codec can overrun its staging buffer between WAV timer
    # callbacks. Keep the sink serviced while retaining exact pulse widths.
    with pcm['volume']['machine'](art, bin_dir, disk, recording, pcm_device=device,
                                  pcm_timer_us=1000 if device=='hda' else None):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)
        run('tcc -Werror -o /s.bin /s.c -lsound')
        line('TCC: /s.bin')
        line('[Program exited] Status 0')
        ui.key('esc')
        run('term --exec /s.bin')
        # HMP screendump stalls QEMU's audio timer on large displays.
        # Let the guest finish its pulse sequence before reading pixels.
        if device=='hda':
            time.sleep(4.5)
        line('Sound ownership OK')
        line('Ring PCM OK')
        line('Static PCM OK')
        line('Stream PCM OK')
        line('Concurrent PCM OK')
        line('libsound OK')
        line('[Program exited] Status 0')
    volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)
    assert volume.read('/SETTINGS/VOLUME.DAT') == initial.read_bytes()
    print('PASS guest KTCC -lsound, 36 WAV formats, buffer modes, timing and master controls')
    analyze(recording, device)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--device', choices=('ac97', 'hda'), default='ac97')
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktsound.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.device)
