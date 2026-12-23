#!/usr/bin/env python3
"""Check MIXER I/II presets, CD availability and actual stereo PCM gain."""
import argparse
import array
import math
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile
import time
from types import SimpleNamespace

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
mixer = runpy.run_path(str(HERE / 'check-mixer.py'))
volume = mixer['volume']
runner = volume['runner']
root = volume['root']
pixels = mixer['pixels']
run = mixer['run_command']
selected = (146, 196, 255)
disabled = (51, 57, 71)
normal = (85, 119, 200)


def fixture(work):
    builder = runpy.run_path(str(root / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, root / 'user/desktop-manifest.json')
    programs = ('RUN', 'MIXER', 'INFINITY_MIXER', 'PLAYNOTE')
    paths = [f'/PROGRAMS/{name}.BIN' for name in programs]
    manifest = {p: files[p] for p in paths}
    tone = work / 'tone.raw'
    tone.write_bytes(b''.join(struct.pack('<h', round(12000 * math.sin(2 * math.pi * 440 * i / 48000)))
                              for i in range(24000)))
    manifest['/T.RAW'] = str(tone)
    disk = work / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    return disk


def controls(ui, device):
    def column(bank, row):
        points = [(120 + bank*30, 139 + i*10) for i in range(5)]
        expected = tuple(disabled if row is None else selected if i == row else normal for i in range(5))
        ui.wait(f'MIXER bank {bank} row {row}', lambda f: pixels(f, points) == expected)

    def choose(bank, row):
        ui.click(120 + bank*30, 139 + row*10)
        ui.move(350, 300)

    run(ui, 'mixer')
    column(0, 2)  # saved volume defaults to 5/10
    column(2, 0)
    for bank in (3, 4, 5):
        column(bank, None)
    choose(0, 4)
    column(0, 4)
    choose(0, 2)
    column(0, 2)
    choose(2, 1)
    column(2, 1)
    # QEMU has a writable analog CD input register on SB16 only. The
    # AC97 path with a writable codec is exercised by ac97-link.asm.
    for row in (0, 4, 2):
        choose(1, row)
        column(1, row if device == 'sb16' else None)
        column(2, 1)
    # Changing the quantization scale must not change the current gain.
    ui.click(205, 227)
    ui.move(350, 300)
    column(0, -1)
    column(2, -1)
    choose(0, 2)  # 150/255 -> 6/10
    column(0, 2)
    choose(2, 1)  # 200/255 -> 24/31
    column(2, 1)
    choose(1, 1)
    column(1, 1 if device == 'sb16' else None)
    ui.key('esc')
    run(ui, 'infinity_mixer')
    mixer['meters'](ui, 24, 24)
    ui.key('esc')
    run(ui, 'playnote /t.raw')
    time.sleep(1.2)


def check(work, bin_dir, device):
    disk = fixture(work)
    esp = runner['make_esp'](str(work), str(bin_dir))
    opts = SimpleNamespace(qemu='qemu-system-x86_64', mem=128, cpu='qemu64,+popcnt',
                           disk=str(disk), desktop=True, display='none')
    argv = runner['qemu_argv'](opts, str(work), esp)
    recording = work / 'mixer.wav'
    argv += ['-audiodev', f'wav,path={recording},id=pcm,out.frequency=48000']
    if device == 'hda':
        argv += ['-device', 'intel-hda,id=hda', '-device', 'hda-output,bus=hda.0,audiodev=pcm']
    else:
        argv += ['-device', ('AC97' if device == 'ac97' else 'sb16') + ',audiodev=pcm']
    with subprocess.Popen(argv, cwd=work) as proc:
        try:
            ui = volume['desktop']['Desktop'](work)
            ui.wait('boot', lambda _: 'K64-FOUNDATION-OK' in (work / 'serial.log').read_text())
            controls(ui, device)
        finally:
            proc.terminate()
            proc.wait(timeout=10)
    raw = recording.read_bytes()
    assert raw[:4] == b'RIFF' and raw[36:40] == b'data'
    assert struct.unpack_from('<HHI', raw, 20) == (1, 2, 48000)
    samples = array.array('h', raw[44:])
    peaks = [max(map(abs, samples[i::2]), default=0) for i in (0, 1)]
    # System volume 6 and mixer 24 apply two gains of 7219/65536 and 19565/65536.
    assert all(315 < p < 465 for p in peaks) and abs(peaks[0]-peaks[1]) < 4, peaks
    print(f'PASS MIXER {device} presets I/II, CD control availability and stereo peaks {peaks}')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=root / 'build/fasm2')
    parser.add_argument('--device', choices=('ac97', 'sb16', 'hda'), default='ac97')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-sbmix.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.device)
