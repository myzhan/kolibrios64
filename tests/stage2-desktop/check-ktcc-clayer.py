#!/usr/bin/env python3
"""Compile the upstream clayer examples in the guest and compare their output."""
import argparse
from pathlib import Path
import runpy
import tempfile
from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE/'check-setup.py'))
ktcc = runpy.run_path(str(HERE/'check-ktcc.py'))
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
caption = ktcc['session']['runtime']['caption_at']


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or p in (
        '/PROGRAMS/RUN.BIN','/PROGRAMS/TERM.BIN','/PROGRAMS/TCC.BIN',
        '/PROGRAMS/RASTERWORKS.BIN','/LIB/MSGBOX.K64','/LIB/RASTERWORKS.K64')}
    samples = '/KOLIBRIOS/DEVELOP/TCC/SAMPLES/CLAYER/'
    manifest['/M.C'] = files[samples+'MSGBOX.C']
    manifest['/R.C'] = files[samples+'RASTERWORKS.C']
    manifest['/B.C'] = HERE/'ktcc-msgbox.c'
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest,include_roms=False)[0])
    art = work/'vm'
    with setup['machine'](art,bin_dir,disk,pcie=True):
        ui,run,line,_ = ktcc['compiler_session'](art,disk)
        for app in 'mbr':
            run(f'tcc -o /{app}.bin /{app}.c')
            line(f'TCC: /{app}.bin')
            line('[Program exited] Status 0')
            ui.key('esc')
        def dialog(f, title):
            return caption(f,title,370,351)
        run('/m.bin')
        ui.wait('original message box',lambda f: dialog(f,'Title'))
        ui.click(512,401)
        ui.wait('OK closes message',lambda f: not dialog(f,'Title'))
        run('/b.bin')
        ui.wait('callback dialog',lambda f: dialog(f,'Choose'))
        ui.key('right')
        ui.key('ret')
        ui.wait('dialog reopened',lambda f: dialog(f,'Reopen'))
        ui.key('esc')
        def palette(f):
            def pair(x,y):
                i=(1024*y+x)*3
                return f[i:i+6]
            a,b=bytes.fromhex('112233336699'),bytes.fromhex('336699112233')
            return (caption(f,'Callback OK',58,54) and pair(60,84)==pair(64,85)==a
                    and pair(60,85)==pair(64,84)==b)
        ui.wait('callback and indexed bitmaps with both row directions',palette)
        ui.click(238,60)
        ui.wait('callback client closed',lambda f: not palette(f))
        print('PASS MsgBox, callback, reuse, Escape and palette row offsets')

        def raster(f):
            if not caption(f,'Rasterworks Example',58,54):
                return None
            rows=[f[i:i+768*3] for i in range((84*1024+60)*3,(340*1024+60)*3,3072)]
            if rows[235]==b'\xff'*(768*3) and rows[199].count(0)>=168*3:
                return b''.join(rows)
        run('rasterworks')
        reference=ui.wait('native RasterWorks canvas',raster)
        ui.key('esc')
        ui.wait('native client closed',lambda f: not raster(f))
        run('/r.bin')
        ui.wait('all 768x256 BGR pixels match',lambda f: raster(f)==reference)
        ui.click(838,60)
        ui.wait('guest client closed',lambda f: not raster(f))
        print('PASS guest RasterWorks UTF-8, six styles and 24-bit image transfer')


if __name__ == '__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-clayer.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
