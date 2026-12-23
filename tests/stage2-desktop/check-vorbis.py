#!/usr/bin/env python3
"""Check the dynamic stb_vorbis decoder and record its native PCM playback."""
import argparse
from pathlib import Path
import runpy
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE=Path(__file__).resolve().parent
audio=runpy.run_path(str(HERE/'check-ac97snd.py'))
volume=audio['volume']
root=volume['root']
app=root/'user/stb_vorbis'
match=audio['mp3info']['matches']
pixels=volume['desktop']['pixels']


def fixture(work):
    builder=runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files=fixture_manifest(builder,root/'user/desktop-manifest.json')
    names=('/PROGRAMS/RUN.BIN','/PROGRAMS/VORBIS.BIN','/PROGRAMS/FILES.BIN',
           '/LIB/STB_VORBIS.K64','/PROGRAMS/OPEN.BIN','/SETTINGS/ASSOC.INI',
           '/LIB/SORT.K64','/LIB/DR_FLAC.K64')
    manifest={path:files[path] for path in names}
    bad=work/'bad.bin'
    bad.write_bytes(b'OggS\0\x02')
    unsupported=work/'other.bin'
    unsupported.write_bytes(b'OggS\0\x02'+bytes(20)+b'\x01\x08OpusHead')
    manifest.update({'/STEREO.OGG':app/'stereo.ogg',
                     '/Z.OGA':root/'user/dr_flac/mono.oga','/ZZ.BIN':bad,'/OTHER.BIN':unsupported})
    disk=work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest,include_roms=False)[0])
    return disk


def controls(ui):
    def line(s,x=16,y=38,panel=False):
        return lambda f:match(f,180+x,204+y,s,bytes.fromhex('e9edf2'),
                              bytes.fromhex('263b4c' if panel else '182532'))
    def wait(*args):
        ui.wait(args[0],line(*args))
    def click(x,y):
        ui.click(180+x,204+y)
        ui.move(720,470)
    def progress(frame):
        return sum(c==(81,194,189) for c in pixels(frame,[(196+i,276) for i in range(432)]))
    audio['run_command'](ui,'open /stereo.ogg')
    wait('Playing')
    wait('44100',202,38)
    wait('Vorbis',290,38)
    wait('2',349,38)
    wait('00:00:04',376,86)
    ui.wait('PCM streaming',lambda f:progress(f)>30)
    ui.key('spc')
    wait('Paused')
    click(232,73)
    wait('00:00:02',16,86)
    ui.wait('seek to middle',lambda f:progress(f)==216)
    ui.key('left')
    ui.wait('rewind',lambda f:progress(f)==0)
    ui.key('spc')
    wait('Playing')
    ui.wait('resumed',lambda f:progress(f)>40)
    click(183,126)
    wait('Stopped')
    ui.key('up')
    wait('6',384,120)
    ui.key('down')
    wait('5',384,120)
    ui.key('f3')
    time.sleep(.45)
    ui.key('esc')
    wait('Stopped')
    ui.key('r')
    wait('Repeat on',232,120,True)
    click(34,126)
    time.sleep(.45)
    ui.key('end')
    ui.key('ret')
    wait('24000',202,38)
    wait('24',290,38)
    wait('1',349,38)
    time.sleep(1.6)
    wait('Playing')
    ui.key('r')
    wait('Finished')
    ui.key('esc')
    audio['run_command'](ui,'vorbis /zz.bin')
    wait('Invalid Ogg')
    ui.key('esc')
    audio['run_command'](ui,'vorbis /other.bin')
    wait('Unsupported Ogg')
    ui.key('esc')
    print('PASS Ogg BOS, format, progress, pause, seek, volume, repeat and picker')


def recording(wav):
    rate,pcm=audio['recorded_samples'](wav)
    assert rate==48000
    mono=stereo=0
    size=rate//20
    for i in range(0,len(pcm)-2*size,2*size):
        left=pcm[i:i+2*size:2]
        right=pcm[i+1:i+2*size:2]
        if max(left)-min(left)<1100: continue
        cycles=sum(a<=0<b for a,b in zip(left,left[1:]))
        right_cycles=sum(a<=0<b for a,b in zip(right,right[1:]))
        if abs(cycles-22)<=1 and abs(right_cycles-33)<=1:
            stereo+=1
        if abs(cycles-30)<=1 and left==right:
            mono+=1
    assert mono>=15 and stereo>=5,(mono,stereo)
    print(f'PASS STB_VORBIS.K64 recorded {stereo} stereo 440/660 Hz and {mono} Ogg FLAC 600 Hz blocks')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-vorbis.',dir='/tmp') as tmp:
        work=Path(tmp)
        capture=work/'audio.wav'
        with volume['machine'](work/'guest',args.bin_dir.resolve(),fixture(work),capture) as ui:
            controls(ui)
        recording(capture)
