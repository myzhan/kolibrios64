#!/usr/bin/env python3
"""Capture native SDL callbacks, resampling, pause, gain and PCM WAV output."""
import argparse
from pathlib import Path
import math
import os
import runpy
import subprocess
import tempfile
import time

from fixture_manifest import fixture_manifest

here = Path(__file__).resolve().parent
wave = runpy.run_path(str(here/'check-sb.py'))['wave']
pcm = runpy.run_path(str(here/'check-ac97snd.py'))
root = pcm['volume']['root']


def analyze(recording):
    rate, data = pcm['recorded_samples'](recording)
    assert rate == 48000
    n = rate//20
    chord = []
    mono = []
    for pos in range(0,len(data)-2*n,2*n):
        left, right = data[pos:pos+2*n:2], data[pos+1:pos+2*n:2]
        if max(left)-min(left)<400:
            continue
        a,b = [sum(x<=0<y for x,y in zip(ch,ch[1:])) for ch in (left,right)]
        if abs(a-22)<=1 and abs(b-33)<=1:
            chord.append(max(left)-min(left))
        if left==right and abs(a-20)<=1:
            mono.append(pos)
    assert len(chord)>=6 and len(mono)>=4, (len(chord),len(mono))
    print('PASS 44.1 kHz stereo 440/660 Hz and 8 kHz mono 400 Hz',len(chord),len(mono))


def check(work,bin_dir):
    host = work/'sdl-host'
    subprocess.run([os.environ.get('CLANG','clang'),'-O2','-I',root/'user/lib/sdl',
                    here/'sdl-audio-host.c','-o',host],check=True)
    subprocess.run([host],check=True)
    print('PASS software blits and 108 SDL audio format/channel/rate combinations')
    builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder,root/'user/desktop-manifest.json')
    manifest = {p:files[p] for p in ('/PROGRAMS/RUN.BIN','/PROGRAMS/SDLTEST.BIN')}
    signal = bytes(128+round(88*math.sin(i*math.pi/10)) for i in range(800))
    wav = wave(1,8,8000,signal)
    for name,data in [('A.WAV',wav),('BAD.WAV',wav[:-2])]:
        path = work/name
        path.write_bytes(data)
        manifest['/'+name]=path
    disk = work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest,include_roms=False)[0])
    recording = work/'pcm.wav'
    with pcm['volume']['machine'](work/'vm',bin_dir,disk,recording) as ui:
        def bar(frame):
            i=3*(1024*409+192)
            return frame[i:i+960]
        blue = bytes.fromhex('62aaff')
        grey = bytes.fromhex('bcbcbc')
        def playing(f):
            if bar(f)!=blue*320:
                return False
            # Each channel crosses its axis in both directions. Check both
            # lobes independently of the sample rate and callback phase.
            for y,color in ((288,'4cd8be'),(368,'f4b44c')):
                for row in (y-6,y+6):
                    i=3*(1024*row+192)
                    if bytes.fromhex(color) not in f[i:i+960]:
                        return False
            return True
        def launch(arg):
            pcm['run_command'](ui,'sdltest '+arg)
            ui.move(890,670)
        launch('audio')
        ui.wait('callback trace',playing)
        time.sleep(.65)
        ui.key('spc')
        ui.wait('paused',lambda f:bar(f)==grey*320)
        ui.key('down')
        ui.wait('locked gain',lambda f:bar(f).count(grey)==280)
        ui.key('spc')
        ui.wait('resumed',lambda f:bar(f).count(blue)==280)
        time.sleep(.55)
        ui.key('esc')
        ui.wait('close callback',lambda f:bar(f).count(blue)<10)
        launch('wav /bad.wav')
        ui.wait('truncated RIFF',lambda f:bar(f)==bytes.fromhex('801010')*320)
        ui.key('esc')
        launch('wav /a.wav')
        ui.wait('loop WAV',playing)
        time.sleep(.8)
        ui.key('esc')
        ui.wait('release PCM',lambda f:bar(f).count(blue)<10)
    analyze(recording)


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-sdl-sound.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
