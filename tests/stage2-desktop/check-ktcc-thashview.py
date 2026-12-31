#!/usr/bin/env python3
"""Build TinyHashView with guest KTCC and exchange checksums with the installed app."""
import argparse
import hashlib
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE/'check-setup.py'))
ktcc = runpy.run_path(str(HERE/'check-ktcc.py'))
installed = runpy.run_path(str(HERE/'check-thashview.py'))
runtime = setup['RUNTIME']
APP = '/KOLIBRIOS/UTILS/THASHVIEW'
TCC = '/KOLIBRIOS/DEVELOP/TCC/'
SOURCE = TCC+'THASHVIEW/THASHVIEW.C'
X,Y = 58,244
TOP = Y+24
GREEN,RED = 0x067d06,0xff0000


def guest_text(frame,x,y,value,color,paper,edit=False):
    pixels = runtime['glyph_line'](value,color.to_bytes(3,'big'),paper.to_bytes(3,'big'))
    width = len(value)*24
    # The focused BoxLib caret shares its column with the final glyph.
    visible = width-3 if edit else width
    for row in range(16):
        start = ((TOP+y+row)*1024+X+x)*3
        if frame[start:start+visible]!=pixels[row*width:row*width+visible]:
            return False
    return True


def check(work,bin_dir,require):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder,ROOT/'user/desktop-manifest.json')
    manifest = {p:v for p,v in files.items() if p.startswith(TCC+'INCLUDE/')}
    paths = (APP,SOURCE,TCC+'LIB/LIBCRYPTAL.A','/PROGRAMS/RUN.BIN','/PROGRAMS/TCC.BIN',
             '/PROGRAMS/TERM.BIN','/SYS/@NOTIFY','/LIB/BOXLIB.K64','/LIB/PROC_LIB.K64',
             '/LIB/SORT.K64','/SYS/File Managers/OPENDIAL')
    manifest.update({p:files[p] for p in paths})
    assert '/PROGRAMS/THASHVIEW.BIN' not in manifest
    source = Path(files[SOURCE]).read_bytes()
    assert source==(ROOT/'user/thashview/upstream/thashview.c').read_bytes()
    upstream = ROOT.parent/'kolibrios/programs/other/TinyHashView/thashview.c'
    if require or upstream.is_file():
        assert source==upstream.read_bytes()
    # Exercise binary reads, multiple 1024/4096-byte chunks and a short tail.
    data = bytes(range(256))*35+b'\0TinyHashView\r\n'
    path = work/'z.txt'
    path.write_bytes(data)
    manifest['/SYS/Z.TXT'] = path
    digests = [func(data).hexdigest() for func in (hashlib.md5,hashlib.sha1,hashlib.sha256)]
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest,include_roms=False)[0])
    with setup['machine'](work/'vm',bin_dir,disk,pcie=True,memory=256):
        ui,run,line,_ = ktcc['compiler_session'](work/'vm',disk)
        run('tcc -o /hv.bin '+SOURCE.lower()+' -lcryptal')
        line('TCC: /hv.bin')
        line('[Program exited] Status 0')
        ui.key('esc')
        volume = setup['FAT'](disk.read_bytes(),long_names=True)
        image = volume.read('/HV.BIN')
        assert image.startswith(b'K64APP01') and image!=volume.read(APP)
        assert volume.read(SOURCE)==source and volume.read('/SYS/Z.TXT')==data

        def launch(command):
            ui.open_run()
            for c in command:
                ui.key({'/':'slash','.':'dot',' ':'spc'}.get(c,c))
            # Both versions take their initial position from the pointer.
            ui.move(X,Y)
            ui.key('ret')

        def stock(frame,row,value):
            return installed['rendered'](frame,(X,TOP),80,10+30*row,value,0,0xf0f0f0)

        def stock_open():
            launch(APP.lower()+' /sys/z.txt')
            ui.wait('installed TinyHashView',lambda f:stock(f,0,"Click the 'MD5:'"))

        stock_open()
        for i,digest in enumerate(digests):
            ui.click(X+35,TOP+16+30*i)
            ui.wait('installed digest '+str(i),lambda f:stock(f,i,digest))
        ui.click(X+630,TOP+76)
        ui.key('esc')
        ui.wait('installed viewer closed',lambda f:not stock(f,0,digests[0]))
        print('PASS installed TinyHashView original path and three binary file checksums')

        launch('/hv.bin')
        ui.wait('original OpenDialog',lambda f:any(runtime['caption_at'](f,'Open file',x,y)
                for x,y in ((200,204),(328,324),(328,320))))
        ui.key('end')
        ui.key('ret')

        def original(frame,row,value):
            return guest_text(frame,80,34+30*row,value,0,0xddd7cf)

        def edit(frame,value,ink):
            return guest_text(frame,12,123,value,ink,0xffffff,edit=True)

        def button(x,y):
            # Original KTCC buttons dispatch on release. Wait for the
            # inverted frame so a slow repaint cannot drop a short click.
            ui.move(X+x,TOP+y)
            edge = ((TOP+y-9)*1024+X+x)*3
            up = 0xbcc3d3 if x in (560,630) else 0x83be83
            ui.wait('button ready',lambda f:f[edge:edge+3]==up.to_bytes(3,'big'))
            runtime['monitor'](ui.art,'mouse_button 1')
            try:
                ui.wait('button press',lambda f:f[edge:edge+3]==(up^0xffffff).to_bytes(3,'big'))
            finally:
                runtime['monitor'](ui.art,'mouse_button 0')
            ui.wait('button release',lambda f:f[edge:edge+3]==up.to_bytes(3,'big'))

        ui.wait('guest TinyHashView',lambda f:original(f,0,"Click the 'MD5:'"))
        button(560,130)
        ui.wait('paste installed SHA256',lambda f:edit(f,digests[2],0))
        button(620,130)
        ui.wait('guest calculates on Compare',lambda f:original(f,2,digests[2])
                and edit(f,digests[2],GREEN))
        for i,digest in enumerate(digests[:2]):
            button(35,40+30*i)
            ui.wait('guest digest '+str(i),lambda f:original(f,i,digest))

        # Round-trip a different algorithm before closing the guest app.
        # This distinguishes a new clipboard entry from the prior SHA256.
        button(630,40)
        button(560,130)
        ui.wait('guest copied MD5',lambda f:edit(f,digests[0],0))
        ui.click(X+530,TOP+130)
        ui.key('end')
        ui.key('backspace')
        digit = '0' if digests[0][-1]!='0' else '1'
        ui.key(digit)
        button(620,130)
        ui.wait('different checksum',lambda f:edit(f,digests[0][:-1]+digit,RED))
        ui.click(X+650,Y+12)
        ui.wait('guest viewer closed',lambda f:not original(f,0,digests[0]))

        stock_open()
        ui.click(X+560,TOP+106)
        ui.click(X+620,TOP+106)
        ui.wait('installed compares guest MD5',lambda f:stock(f,0,digests[0])
                and installed['rendered'](f,(X,TOP),14,98,digests[0],GREEN,0xffffff))
        ui.key('esc')
        ui.wait('installed viewer closed',lambda f:not stock(f,0,digests[0]))
    print('PASS KTCC original source, OpenDialog, libcryptal, two-way clipboard, match and mismatch')


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    parser.add_argument('--require-upstream',action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-thashview-c.',dir='/tmp') as folder:
        check(Path(folder),args.bin_dir.resolve(),args.require_upstream)
