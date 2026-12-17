#!/usr/bin/env python3
"""Record guest PCM output from a long raw file and a stock KPCK note."""
import argparse
import array
from collections import deque
import io
import lzma
import math
from pathlib import Path
import runpy
import struct
import tempfile
import time
import wave

from fixture_manifest import fixture_manifest

h=runpy.run_path(str(Path(__file__).with_name('demo-session.py')))
root=h['ROOT']
rates=(220,330,440,550,660,770,880,990)
tone_samples=12000
source_rate=48000

def prepare(disk):
    b=runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files=fixture_manifest(b,root/'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as tmp:
        raw=Path(tmp)/'sweep'
        with raw.open('wb') as stream:
            for rate in rates:
                stream.write(b''.join(struct.pack('<h',round(12000*math.sin(2*math.pi*rate*i/source_rate)))
                                      for i in range(tone_samples)))
        files['/SWEEP.RAW']=str(raw)
        files['/SHORT.RAW']=str(root/'user/beat/beep1.raw')
        ini=Path(tmp)/'games'
        ini.write_text('[Config]\ntitle=PCM playback\ndefault_icon=35\n[Samples]\n'
                       'Sweep=/PROGRAMS/PLAYNOTE.BIN|/SWEEP.RAW,35\n'
                       'Packed=/PROGRAMS/PLAYNOTE.BIN|/SHORT.RAW,35\n')
        files['/SETTINGS/GAMES.INI']=str(ini)
        disk.write_bytes(b['build_image'](manifest=files)[0])

def check(art, capture=None):
    d=h['Desktop'](art)
    d.click(32,754);d.click(100,596)
    d.wait('sample launcher',lambda f:h['pixels'](f,[(145,285)])==((240,240,240),))
    d.key('home');d.key('ret')
    if capture is None:
        time.sleep(3.4)
    else:
        wait_for_sweep(capture)
    d.key('right');d.key('ret')
    time.sleep(.8)

def resample(samples, source_rate, target_rate):
    result = []
    for pos in range(0, (len(samples) - 1) * target_rate, source_rate):
        index, remainder = divmod(pos, target_rate)
        left = samples[index] * (target_rate - remainder)
        right = samples[index + 1] * remainder
        result.append((left + right) / target_rate)
    return result


def read_audio(path):
    payload=bytearray(path.read_bytes())
    if payload[:8]==b'RIFF\0\0\0\0' and payload[36:44]==b'data\0\0\0\0':
        struct.pack_into('<I',payload,4,len(payload)-8)
        struct.pack_into('<I',payload,40,len(payload)-44)
    with wave.open(io.BytesIO(payload),'rb') as w:
        assert w.getsampwidth()==2
        sr=w.getframerate()
        raw=array.array('h',w.readframes(w.getnframes()))
        channels=w.getnchannels()
        if channels==2: assert raw[::2]==raw[1::2]
        return sr, raw[::channels]


def pitches(data, sample_rate):
    width = sample_rate // 25
    step = sample_rate // 100
    for start in range(0, len(data) - width, step):
        piece = data[start:start + width]
        if max(piece) - min(piece) < 600:
            continue
        crossings = [index for index in range(1, width) if piece[index - 1] <= 0 < piece[index]]
        if len(crossings) >= 4:
            yield start, sample_rate * (len(crossings) - 1) / (crossings[-1] - crossings[0])


def find_tone(windows, rate, sample_rate, after=-1):
    # Find the first sustained tone. Later matches during a transition
    # must not advance the next search past a tone already recorded.
    span = tone_samples * sample_rate // source_rate
    matches = deque()
    for position, pitch in windows:
        if position <= after or abs(pitch / rate - 1) >= .012:
            continue
        matches.append(position)
        while position - matches[0] >= span:
            matches.popleft()
        if len(matches) >= 12:
            return matches[0]
    return None


def wait_for_sweep(path):
    deadline = time.monotonic() + 15
    while time.monotonic() < deadline:
        try:
            sample_rate, samples = read_audio(path)
        except (OSError, EOFError, wave.Error, ValueError):
            time.sleep(.25)
            continue
        tone = find_tone(pitches(samples[-sample_rate:], sample_rate), rates[-1], sample_rate)
        if tone is not None:
            return
        time.sleep(.25)
    raise ValueError(f'PCM sweep did not reach its final {rates[-1]} Hz tone')


def audio(path, resampled=False):
    sr, data = read_audio(path)
    windows = list(pitches(data, sr))
    previous = -1
    for rate in rates:
        position = find_tone(windows, rate, sr, after=previous)
        assert position is not None, f'missing sustained {rate} Hz tone'
        previous = position + sr // 10
    packed=(root/'user/beat/beep1.raw').read_bytes()
    n=int.from_bytes(packed[4:8],'little')
    data_in=b'\0'+packed[12:16][::-1]+packed[16:]
    dec=lzma.LZMADecompressor(format=lzma.FORMAT_RAW,filters=[{'id':lzma.FILTER_LZMA1,'dict_size':max(4096,n)}])
    ref=array.array('h',dec.decompress(data_in,max_length=n))
    tolerance = 0
    phases = (0,)
    if resampled:
        # The guest sends 44.1 kHz to the device and the QEMU WAV backend
        # converts it again. Adjacent extrema can trade places, and the
        # host resampler can begin between two capture samples.
        ref = resample(resample(ref, 48000, 44100), 44100, sr)
        tolerance = 64
        phases = (0, .25, .5, .75)
    # This percussion sample has a short aperiodic attack and a quiet tail.
    # Align its strongest extremum, then compare the actual decoded waveform.
    peak=max(range(len(ref)),key=lambda i:abs(ref[i]))
    candidates=range(previous+sr//10,len(data))
    at=max(candidates,key=lambda i:abs(data[i]))-peak
    assert at>=0 and at+1024<=len(data)
    x = ref[:1024]
    energy_x = sum(v*v for v in x)
    similarities = []
    for offset in range(max(0, at - tolerance), min(at + tolerance, len(data) - 1024) + 1):
        y = data[offset:offset+1024]
        following = data[offset+1:offset+1025]
        for phase in phases:
            if phase and len(following) != len(y):
                continue
            aligned = [(1 - phase) * a + phase * b for a, b in zip(y, following)] if phase else y
            energy = math.sqrt(energy_x * sum(v*v for v in aligned))
            similarities.append(sum(a*b for a,b in zip(x,aligned)) / energy if energy else 0)
    similarity = max(similarities)
    assert similarity > .98, f'packed PCM differs from stock waveform ({similarity:.3f})'
    print('PASS: stereo PCM capture, eight tones through repeated DMA refills, and KPCK PlayNote sample')

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('path',type=Path)
    p.add_argument('--prepare',action='store_true');p.add_argument('--audio',action='store_true')
    p.add_argument('--capture', type=Path, help='wait for the sweep to finish in the live WAV recording')
    p.add_argument('--resampled', '--sb16', action='store_true', help='account for 44.1 kHz guest playback')
    args=p.parse_args()
    if args.audio:
        audio(args.path, args.resampled)
    elif args.prepare:
        prepare(args.path)
    else:
        check(args.path, args.capture)
