#!/usr/bin/env python3
"""Check CNC Control preview, ports, command editing and file reload in QEMU."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

here = Path(__file__).resolve().parent
setup = runpy.run_path(str(here/'check-setup.py'))
root = setup['ROOT']
monitor = setup['RUNTIME']['monitor']
font = (root/'user/charsets/fonts/cp866-6x9.raw').read_bytes()


def crop(frame,x,y,w,h):
    start = 3*((44+y)*1024+20+x)
    return b''.join(frame[i:i+3*w] for i in range(start,start+3072*h,3072))


def label(x,y,text,bg='c8d0d4',ink='000000'):
    fg,background = bytes.fromhex(ink),bytes.fromhex(bg)
    expected = b''.join(fg if font[ch*9+j] & (1<<bit) else background
                        for j in range(9) for ch in text.encode() for bit in range(6))
    return lambda frame: crop(frame,x,y,6*len(text),9)==expected


def check(work,bin_dir):
    builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder,root/'user/desktop-manifest.json')
    names = ['/PROGRAMS/RUN.BIN','/PROGRAMS/CNC_CONTROL.BIN','/PROGRAMS/FILES.BIN']
    manifest = {n:files[n] for n in names}
    manifest['/S.NC'] = files['/KOLIBRIOS/UTILS/CNC_CONTROL/KOLIBRI.NC']
    box = work/'box.nc'
    box.write_bytes(b'G1\r\nX0 Y0\r\nX10 Y0\r\nX10 Y10\r\nX0 Y10\r\nX0 Y0\r\n')
    manifest['/B.NC'] = box
    disk = work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest,include_roms=False)[0])
    with setup['machine'](work/'guest',bin_dir,disk) as ui:
        def click(x,y):
            ui.click(20+x,44+y)
            ui.move(930,670)

        def plot(frame):
            return crop(frame,15,50,384,350)

        def keys(*sequence):
            for key in sequence:
                ui.key(key)

        setup['AC97SND']['run_command'](ui,'cnc_control /s.nc')
        ui.move(930,670)
        navy,red = bytes.fromhex('000080'),bytes.fromhex('ff0000')
        ui.wait('sample toolpath',lambda f: plot(f).count(navy)>1000 and plot(f).count(red)>100)
        ui.wait('initial port',label(437,33,'COM 12'))
        click(460,37)
        ui.wait('port dropdown',label(438,71,'USB port','ffffff'))
        keys('down','esc')
        ui.wait('Esc cancels port change',label(437,33,'COM 12'))
        click(460,37)
        click(466,75)
        ui.wait('USB selection',label(437,33,'USB port'))
        click(460,37)
        keys('up','ret')
        ui.wait('keyboard port selection',label(437,33,'COM 12'))
        keys('tab','g','1','x','2','left','delete','3')
        command = label(454,126,'g1x3','ffffff')
        ui.wait('command field edit',command)
        keys('ctrl-a')
        ui.wait('command selection',label(454,126,'g1x3','b3d3ff'))
        keys('ctrl-x')
        ui.wait('cut command',lambda f: not command(f))
        keys('ctrl-v')
        ui.wait('paste command',command)
        keys('tab','ctrl-a','slash','b','dot','n','c','ret')
        # A square fitted to a 384x350 viewport has side length 326.
        def square(f):
            image = plot(f)
            return image if 1290<image.count(navy)<1310 else None
        original = ui.wait('reload path and fit square',square)
        keys('ctrl-o')
        ui.wait('Files picker',lambda f: any(setup['RUNTIME']['caption_at'](f,'Open file',x,y)
                                            for x,y in ((200,204),(328,324),(328,320))))
        keys('esc')
        ui.wait('cancel picker keeps drawing',lambda f: plot(f)==original)
        keys('end','x','ret')
        ui.wait('missing file keeps last drawing',lambda f:
                label(433,354,'Cannot read NC file','eaeaea','406175')(f) and plot(f)==original)
        ui.drag((225,220),(247,235))
        ui.move(930,670)
        ui.wait('pan 22 right, 15 down',lambda f: crop(f,63,100,1,1)==navy and crop(f,175,76,1,1)==navy)
        click(25,36)
        ui.wait('restore fitted view',lambda f: plot(f)==original)
        ui.move(224,268)
        monitor(ui.art,'mouse_move 0 0 1')
        ui.move(930,670)
        ui.wait('zoom clips all four edges',lambda f: plot(f).count(navy)==0)
        click(25,36)
        ui.wait('restore after zoom',lambda f: plot(f)==original)
        click(662,386)
        ui.wait('run is preview only',label(433,354,'Preview only. No machine connected.','eaeaea','406175'))
        click(472,386)
        ui.wait('cancel clears status',lambda f: crop(f,433,354,210,9)==bytes.fromhex('eaeaea')*1890)
        ui.key('esc')
        ui.wait('close',lambda f: plot(f)!=original)
    print('PASS CNC Control toolpath, ports, fields, clipboard, reload, pan, zoom and preview mode')


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-cnc-') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
