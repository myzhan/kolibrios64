"""Match Hunter's original menu, counters and pause sprites in the guest."""
import argparse
from pathlib import Path
import re
import runpy
import tempfile
from fixture_manifest import fixture_manifest

here = Path(__file__).resolve().parent
setup = runpy.run_path(str(here/'check-setup.py'))
root = setup['ROOT']
assets = root/'user/hunter'
sprites = (assets/'sprites.dat').read_bytes()
offsets = dict(re.findall(r'IMG_(\w+)=(\d+)',(assets/'sprites.h').read_text()))


def sprite(name,x,y):
    offset = int(offsets[name])
    w,h = sprites[offset],sprites[offset+2]
    samples = []
    for i in range(w*h):
        p = offset+4+3*i
        color = sprites[p:p+3][::-1]
        if color!=b'\xff'*3:
            samples.append((3*((124+2*(y+i//w))*1024+100+2*(x+i%w)),color))
    assert samples
    samples = samples[::max(1,len(samples)//128)]
    return lambda f: all(f[i:i+3]==c for i,c in samples)


def check(work,bin_dir):
    builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder,root/'user/desktop-manifest.json')
    names = ('/PROGRAMS/RUN.BIN','/PROGRAMS/HUNTER.BIN')
    disk = work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest={n:files[n] for n in names},include_roms=False)[0])
    with setup['machine'](work/'guest',bin_dir,disk) as ui:
        setup['AC97SND']['run_command'](ui,'hunter')
        ui.move(130,160)
        ui.wait('Hunter menu',sprite('exit',86,120))
        ui.click(400,250)
        ui.wait('third heart',sprite('heart',88,3))
        ui.wait('zero shots',sprite('num0',260,180))
        ui.click(270,500)
        one = sprite('num1',260,180)
        ui.wait('first shot',one)
        pause = sprite('pause',90,80)
        ui.key('spc')
        ui.wait('paused',pause)
        ui.click(280,500)
        ui.key('spc')
        ui.wait('paused shot ignored',lambda f: not pause(f) and one(f))
        for i in range(2,6):
            ui.click(270+i*6,500)
            ui.wait('shot '+str(i),sprite('num'+str(i),260,180))
        heart = sprite('heart',72,3)
        third = sprite('heart',88,3)
        ui.wait('lost a life',lambda f: heart(f) and not third(f))
        ui.key('esc')
        ui.wait('closed',lambda f:not heart(f))
    print('PASS Hunter menu, mouse fire, pause, shot counter, life loss and exit')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-hunter.') as tmp:
        check(Path(tmp),parser.parse_args().bin_dir.resolve())
