#!/usr/bin/env python3
"""Exercise Piton 0.3.1 through USB HID input and QEMU framebuffer captures."""
import argparse
from pathlib import Path
import runpy
import time
from fixture_manifest import fixture_manifest

here = Path(__file__).resolve().parent
demo = runpy.run_path(str(here/'demo-session.py'))
root = demo['ROOT']
machine = runpy.run_path(str(here/'check-volume.py'))['machine']
run_command = runpy.run_path(str(here/'check-ac97snd.py'))['run_command']


def prepare(disk):
    builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, root/'user/desktop-manifest.json')
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])


def check(ui):
    run_command(ui, 'piton')
    ui.move(690, 420)
    def origin(rgb):
        i = rgb.find(bytes.fromhex('0000bb')*256)
        if i>=0 and i%3==0:
            y,x=divmod(i//3,1024)
            return x,y
    x,y = ui.wait('Piton blue title',origin,timeout=8)
    assert (x,y)==(280,54), (x,y)
    def screen(f, color):
        return demo['pixels'](f, [(x+2,y+2),(x+250,y+266)])==(color,)*2
    def board(f):
        cells=demo['pixels'](f, [(x+4+i*8,y+20+j*8) for j in range(32) for i in range(32)])
        if cells.count((170,34,34))!=124 or cells.count((119,136,170))!=1:
            return set()
        return {(i%32,i//32) for i,c in enumerate(cells) if c==(0,68,187)}
    def wait(label, predicate):
        return ui.wait(label,predicate,timeout=6,interval=.02)
    ui.key('spc')
    wait('initial two cells',lambda f: board(f)=={(15,16),(16,16)})
    ui.key('up')
    wait('turned up',lambda f: any(j<16 for i,j in board(f)))
    for key,axis,sign in [('left',0,-1),('down',1,1),('right',0,1)]:
        before=wait('snake before '+key,board)
        boundary=max(sign*point[axis] for point in before)
        ui.key(key)
        wait('turn '+key,lambda f: any(sign*point[axis]>boundary for point in board(f)))
    ui.key('spc')
    wait('pause',lambda f: screen(f,(187,0,0)))
    time.sleep(.35)
    wait('paused across five move intervals',lambda f: screen(f,(187,0,0)))
    ui.key('spc')
    wait('resume',board)
    ui.key('esc')
    wait('escape to menu',origin)
    t=time.monotonic()
    ui.key('spc')
    wait('restart',lambda f: board(f)=={(15,16),(16,16)})
    wait('wall collision',lambda f: screen(f,(238,0,0)))
    loss=time.monotonic()
    wait('automatic menu',origin)
    end=time.monotonic()
    print(f'Piton straight round {loss-t:.2f}s, loss screen {end-loss:.2f}s')
    # First move after 30+7 ticks, then fourteen more moves to x=31.
    # Allow for capture latency and QEMU scheduling around a 100 Hz clock.
    assert 1.05 < loss-t < 4.5 and 1.25 < end-loss < 4.5
    print('PASS PITON start, turn, pause, resume, escape, collision and reset')


if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('art',type=Path)
    ap.add_argument('--prepare',action='store_true')
    ap.add_argument('--bin-dir',type=Path)
    args=ap.parse_args()
    art=args.art.resolve()
    if args.prepare:
        prepare(art)
    elif args.bin_dir:
        art.mkdir(parents=True,exist_ok=True)
        prepare(art/'disk.img')
        with machine(art/'vm',args.bin_dir.resolve(),art/'disk.img') as ui:
            check(ui)
    else:
        check(demo['Desktop'](art))
