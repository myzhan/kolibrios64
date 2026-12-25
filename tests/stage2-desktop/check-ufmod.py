#!/usr/bin/env python3
"""Run the two original uFMOD XM tracks and exercise the native PCM API."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile
import time

from fixture_manifest import fixture_manifest

here=Path(__file__).resolve().parent
audio=runpy.run_path(str(here/'check-ac97snd.py'))
volume=audio['volume']
root=volume['root']
app=root/'user/ufmod'
match=audio['mp3info']['matches']
pixels=volume['desktop']['pixels']


def host(work):
    clang=os.environ.get('CLANG','clang')
    base=root/'user/ac97snd'
    header=(base/'libxm/xm.h.in').read_text().replace('@XM_SAMPLE_TYPE@','int16_t')
    (work/'xm.h').write_text(header)
    # Older Clang versions on Linux lack these C23 headers.
    (work/'stdckdint.h').write_text(''.join(
        f'#define ckd_{op}(p,a,b) __builtin_{op}_overflow(a,b,p)\n' for op in ('add','sub','mul')))
    (work/'stdbit.h').write_text('#define stdc_count_ones(n) __builtin_popcount(n)\n')
    subprocess.run([clang,'-std=c2x','-Dconstexpr=const','-O2','-I',work,'-I',base,'-I',base/'freestanding',
                    '-c',app/'library.c','-o',work/'library.o'],check=True)
    subprocess.run([clang,'-O2',app/'check-api.c',work/'library.o','-lm','-o',work/'check-api'],check=True)
    subprocess.run([work/'check-api'],cwd=app,check=True)


def fixture(work):
    builder=runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files=fixture_manifest(builder,root/'user/desktop-manifest.json')
    names=('/PROGRAMS/RUN.BIN','/PROGRAMS/UFMOD.BIN','/PROGRAMS/UFMINI.BIN','/LIB/UFMOD.K64')
    manifest={path:files[path] for path in names}
    track=work/'track.xm'
    track.write_bytes(audio['xm_tones'](strong_square=True))
    bad=work/'bad.xm'
    bad.write_bytes((app/'BLITZXMK.XM').read_bytes()[:105])
    manifest.update({'/TRACK.XM':track,'/BAD.XM':bad})
    disk=work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest,include_roms=False)[0])
    return disk


def controls(ui,wav):
    def run(name): audio['run_command'](ui,name)
    def label(s,x,y):
        return lambda f:match(f,424+x,y,s,bytes(3),bytes.fromhex('c0c0c0'))
    def wait(s,x,y): ui.wait(s,label(s,x,y))
    def click(x,y):
        ui.click(424+x,y)
        ui.move(800,600)
    def segment():
        a=wav.stat().st_size
        time.sleep(.85)
        return a,wav.stat().st_size
    run('ufmini')
    wait('uFMOD ruleZ!',10,375)
    mini=segment()
    click(85,403)
    ui.wait('mini closed',lambda f:not label('uFMOD ruleZ!',10,375)(f))
    run('ufmod')
    wait('Pause',112,388)
    jump=segment()
    ui.key('p')
    wait('Resume',108,388)
    ui.key('tab')
    wait("Norki's NES Trax",8,372)
    ui.key('2')
    wait('Order 008  Row 000',8,390)
    click(79,356)
    wait('Order 011  Row 000',8,390)
    ui.key('1')
    wait('Order 000  Row 000',8,390)
    ui.key('down')
    wait('Vol 24',104,408)
    ui.key('r')
    wait('Pause',112,348)
    ui.wait('stereo RMS',lambda f:(0,238,0) in pixels(f,[(432,430),(432,439)]))
    click(138,356)
    wait('Resume',108,348)
    ui.wait('RMS silence',lambda f:pixels(f,[(432,430),(432,439)])==((64,64,64),)*2)
    ui.key('esc')
    run('ufmod --paused /track.xm')
    wait('Two tones',8,372)
    wait('Resume',108,348)
    baseline = audio['matching_audio_blocks'](wav)
    ui.key('spc')
    wait('Pause',112,348)
    # QEMU's WAV output can lag the UI on a busy TCG worker. Require
    # five actual 50 ms blocks of each tone before seeking or stopping.
    def tone(index):
        deadline = time.monotonic()+10
        while True:
            time.sleep(.2)
            counts = audio['matching_audio_blocks'](wav)
            if counts[index] >= baseline[index]+5:
                return
            if time.monotonic() >= deadline:
                raise AssertionError((index, baseline, counts))

    tone(2)
    baseline = audio['matching_audio_blocks'](wav)
    ui.key('right')
    wait('Order 001',8,390)
    tone(3)
    ui.key('esc')
    run('ufmod /bad.xm')
    wait('Error',10,375)
    ui.key('ret')
    print('PASS uFMOD message box, Jump2Pattern, pause, RMS, volume, file input and malformed XM')
    return mini,jump


def recording(wav,spans):
    rate,pcm=audio['recorded_samples'](wav)
    assert rate==48000
    for name,(begin,end) in zip(('mini.xm','BLITZXMK.XM'),spans):
        clip=pcm[max(0,(begin-44)//2):max(0,(end-44)//2)]
        assert sum(abs(v)>80 for v in clip)>rate//8,(name,len(clip))
    counts=audio['matching_audio_blocks'](wav)
    assert min(counts[2:])>=5,counts
    print('PASS uFMOD native PCM for both original modules and two external XM tones')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ufmod.',dir='/tmp') as tmp:
        work=Path(tmp)
        host(work)
        wav=work/'audio.wav'
        with volume['machine'](work/'guest',args.bin_dir.resolve(),fixture(work),wav) as ui:
            spans=controls(ui,wav)
        recording(wav,spans)
