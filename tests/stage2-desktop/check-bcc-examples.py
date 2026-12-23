#!/usr/bin/env python3
"""BCC32 callbacks, native BoxLib, PNG import, RasterWorks and TinyGL."""
import argparse
from hashlib import sha256
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
setup = runpy.run_path(str(HERE/'check-setup.py'))
root = setup['ROOT']
caption = setup['RUNTIME']['caption_at']
run = setup['AC97SND']['run_command']
text = runpy.run_path(str(HERE/'check-bcc-dialogs.py'))['text']
apps = ('bcc_win', 'bcc_tpl', 'boxlib_1', 'libimg_1', 'bcc_font', 'tinygl_1')


def area(frame, x, y, w=1, h=1):
    start = 3*((y+64)*1024+x+10)
    return b''.join(frame[i:i+3*w] for i in range(start, start+3072*h, 3072))


def check(work, bin_dir, cases):
    builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, root/'user/desktop-manifest.json')
    names = ['/PROGRAMS/'+app.upper()+'.BIN' for app in apps]
    names += ['/PROGRAMS/RUN.BIN', '/SYS/BCC32/LIBIMG_1/1.PNG', '/LIB/BOXLIB.K64',
              '/LIB/TINYGL.K64', '/LIB/RASTERWORKS.K64', '/LIB/CNV_PNG.K64']
    disk = work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest={p: files[p] for p in names},
                                             include_roms=False)[0])
    with setup['machine'](work/'guest', bin_dir, disk) as ui:
        def click(x, y):
            ui.click(10+x, 64+y)
            ui.move(930, 710)

        def wait(label, predicate):
            return ui.wait(label, predicate, timeout=8)

        for app in cases:
            run(ui, app)
            ui.move(930, 710)
            if app == 'bcc_win':
                for x, y, name, rgb in [(20, 15, 'Yellow', 'fffe00'), (80, 15, 'Green', '00ff00'),
                                        (80, 45, 'Blue', '0000ff'), (20, 45, 'Red', 'ff0000')]:
                    wait(name, lambda f: area(f,x,y) == bytes.fromhex(rgb))
                    click(x,y)
                    wait('caption '+name, lambda f: caption(f,name,18,44))
            elif app == 'bcc_tpl':
                wait(app, lambda f: caption(f,'bcc32 program template',18,44)
                     and area(f,0,0,500,500) == b'\xff'*750000)
            elif app == 'boxlib_1':
                wait('phone',text(64,52,'+380'))
                for c in 'abc':
                    ui.key(c)
                # Move the caret off the last glyph before checking all six columns.
                click(105,35)
                wait('active field',text(64,12,'abc'))
                ui.key('x')
                click(105,15)
                wait('next field',text(64,32,'x'))
                ink = bytes.fromhex('000080')
                white = bytes.fromhex('ffffff')
                wait('initial checks',lambda f: area(f,15,85)==ink and area(f,15,107)==white)
                click(43,85)
                click(15,110)
                wait('label and box',lambda f: area(f,15,85)==white and area(f,15,107)==ink)
            elif app == 'libimg_1':
                wait('Open',text(20,16,'Open',240))
                click(30,20)
                # SHA-256 of all RGB pixels decoded independently from the upstream PNG.
                wait('PNG pixels',lambda f: sha256(area(f,10,40,233,152)).hexdigest()
                     == '771c4609a86e8f9523c432cb8d11f980b0fb222eb7d1b3e6ca1d15c912a9920e')
            elif app == 'bcc_font':
                def fonts(f):
                    rows = [area(f,5,25+32*i,156,24) for i in range(5)]
                    return (all(50<row.count(0)<len(row)//2 for row in rows)
                            and len(set(rows))==5 and area(f,5,185,260,40).count(0)>150)
                wait('Cyrillic font styles',fonts)
            elif app == 'tinygl_1':
                def triangles(f):
                    rgb = area(f,0,0,328,275)
                    return rgb if all(rgb.count(bytes.fromhex(c))>1000
                                      for c in ('fc0204','04fe04','0402fc')) else None
                before = wait('TinyGL triangles',triangles)
                ui.key('left')
                wait('rotation',lambda f: triangles(f) and triangles(f)!=before)
                ui.key('right')
                wait('undo rotation',lambda f: triangles(f)==before)
            ui.key('esc')
            print('PASS', app)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=root/'build/fasm2')
    parser.add_argument('--case', action='append', choices=apps)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-bcc-',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve(),args.case or apps)
