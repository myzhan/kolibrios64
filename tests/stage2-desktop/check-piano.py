#!/usr/bin/env python3
"""Check native piano keys and Help; optionally verify QEMU's recorded audio."""
import argparse
import array
import io
import struct
from pathlib import Path
import runpy
import time
import wave

helpers = runpy.run_path(str(Path(__file__).with_name('demo-session.py')))


def check(art):
    d = helpers['Desktop'](art)
    points = [(43, 140), (100, 240), (75, 90), (430, 223)]
    colors = ((255, 122, 116), (104, 54, 56), (34, 17, 0), (144, 98, 43))
    asset = (helpers['ROOT'] / 'kernel/desktop/assets/classic-base.bgrx').read_bytes()
    base = tuple(tuple(asset[i:i+3][::-1]) for x, y in points for i in [(1024*y+x)*4])

    def keyboard(rgb):
        return helpers['pixels'](rgb, points) == colors

    d.wait('desktop', lambda rgb: helpers['pixels'](rgb, points) == base)
    d.menu(4, 2)
    d.wait('two rows of original keys', keyboard)
    d.key('a')                      # lower row C
    time.sleep(.6)
    d.key('shift-a')                # four octaves higher
    time.sleep(.6)
    d.click(74, 183)                # lower row C sharp
    time.sleep(.6)
    d.key('esc')
    d.wait('piano help text', lambda rgb: (22, 22, 22) in
           helpers['pixels'](rgb, [(x, y) for x in range(55, 335) for y in range(101, 117)]))
    d.key('esc')
    d.wait('help closed', keyboard)
    d.click(740, 44)
    d.wait('piano closed', lambda rgb: helpers['pixels'](rgb, points) == base)
    print('PASS: 720-pixel keyboard, white and black keys, Help and both title bars')


def measure_tones(path, seconds):
    recording = bytearray(path.read_bytes())
    # QEMU's WAV backend can leave zero placeholder lengths on shutdown.
    if (recording[:8] == b'RIFF\0\0\0\0' and recording[8:16] == b'WAVEfmt '
            and recording[36:44] == b'data\0\0\0\0' and len(recording) > 44):
        struct.pack_into('<I', recording, 4, len(recording)-8)
        struct.pack_into('<I', recording, 40, len(recording)-44)
    with wave.open(io.BytesIO(recording), 'rb') as wav:
        assert wav.getsampwidth() == 2
        hz = wav.getframerate()
        samples = array.array('h', wav.readframes(wav.getnframes()))[::wav.getnchannels()]
    # Count rising edges over 95 ms. The original 15-tick tones last 150 ms.
    # Consecutive edge spacing separates the neighbouring C and C sharp notes.
    width = int(hz * seconds)
    pitches = []
    for offset in range(0, len(samples)-width, max(1, hz//100)):
        piece = samples[offset:offset+width]
        if max(piece)-min(piece) < 100:
            continue
        threshold = (max(piece)+min(piece))//2
        edges = [i for i in range(1, width) if piece[i-1] <= threshold < piece[i]]
        if len(edges) < 5:
            continue
        periods = [b-a for a, b in zip(edges, edges[1:])]
        if max(periods) - min(periods) > 3:
            continue
        pitches.append(hz*len(periods)/sum(periods))
    return pitches


def audio(path):
    pitches = measure_tones(path, .095)
    for divisor in (0x4742, 0x4742 >> 4, 0x4342):
        freq = 1193182/divisor
        if not any(abs(pitch/freq-1) < .025 for pitch in pitches):
            raise ValueError(f'missing {freq:.1f} Hz in measured tones {sorted(set(round(p) for p in pitches))}')
    print('PASS: QEMU PC speaker audio contains C, Shift-C and clicked C sharp')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('path', type=Path)
    parser.add_argument('--audio', action='store_true')
    args = parser.parse_args()
    (audio if args.audio else check)(args.path.resolve())
