"""Check Infinity Mixer meters and the actual stereo output of PCM devices."""
import argparse
import array
from pathlib import Path
import runpy
import struct

HERE = Path(__file__).resolve().parent
volume = runpy.run_path(str(HERE / 'check-volume.py'))
run_command = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
pixels = volume['desktop']['pixels']


def meters(ui, left, right):
    points, expected = [], []
    for x, level in ((85, left), (155, right)):
        green = 110 if level == 31 else 3 * level
        points.extend((388 + x, 324 + y) for y in range(110))
        expected.extend([(208, 16, 16)] * (110 - green) + [(112, 208, 16)] * green)
    ui.wait(f'Sound Mixer {left}/{right}', lambda frame: pixels(frame, points) == tuple(expected))


def check(art, bin_dir, device):
    art.mkdir(parents=True, exist_ok=True)
    disk = volume['fixtures'](art)
    recording = art / 'stereo.wav'
    linked = device == 'ac97'
    with volume['machine'](art / 'vm', bin_dir, disk, recording, pcm_device=device) as ui:
        run_command(ui, 'infinity_mixer')
        meters(ui, 31, 31)
        ui.key('pgdn')
        meters(ui, 30 if linked else 31, 30)
        ui.key('pgup')
        ui.key('home')
        meters(ui, 31, 31)
        ui.click(568, 404)  # right channel down
        meters(ui, 30 if linked else 31, 30)
        ui.click(568, 344)
        meters(ui, 31, 31)
        for _ in range(6):
            ui.key('end')
        meters(ui, 25, 25 if linked else 31)
        ui.key('esc')
        volume['play'](ui, 0)
    # QEMU may leave RIFF lengths unpatched when terminated by the harness.
    raw = recording.read_bytes()
    assert raw[:4] == b'RIFF' and raw[36:40] == b'data'
    assert struct.unpack_from('<HHI', raw, 20) == (1, 2, 48000)
    samples = array.array('h', raw[44:])
    peaks = [max(map(abs, samples[i::2]), default=0) for i in (0, 1)]
    assert 180 < peaks[0] < 310, peaks
    assert abs(peaks[0] / peaks[1] - (1 if linked else 10 ** (-9 / 20))) < .025, peaks
    print(f'PASS: {device} mixer controls and captured left/right peaks {peaks}')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('art', type=Path)
    parser.add_argument('--bin-dir', type=Path, required=True)
    parser.add_argument('--device', choices=('hda', 'ac97'))
    args = parser.parse_args()
    for backend in ([args.device] if args.device else ['hda', 'ac97']):
        check(args.art.resolve() / backend, args.bin_dir.resolve(), backend)
