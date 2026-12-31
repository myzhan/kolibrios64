#!/usr/bin/env python3
"""Run KMatrix from its original path and recompile its unmodified C on K64."""
import argparse
from pathlib import Path
import runpy
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE/'check-setup.py'))
ktcc = runpy.run_path(str(HERE/'check-ktcc.py'))
demo = runpy.run_path(str(HERE/'check-kmatrix.py'))
SDK = '/KOLIBRIOS/DEVELOP/TCC/KMATRIX'
APP = '/KOLIBRIOS/DEMOS/KMATRIX'


def type_command(ui,text):
    keys = {'/':'slash','.':'dot',' ':'spc','-':'minus','@':'shift-2'}
    for c in text:
        ui.key('shift-'+c.lower() if c.isupper() else keys.get(c,c))
    ui.key('ret')


def check(work,bin_dir,original):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder,ROOT/'user/desktop-manifest.json')
    entries = {p:files[p] for p in (APP,'/PROGRAMS/RUN.BIN','/PROGRAMS/TCC.BIN','/PROGRAMS/TERM.BIN')}
    entries.update({p:v for p,v in files.items() if '/TCC/INCLUDE/' in p})
    for name in ('main.c','conio.h','sys/ksys.h','font.h'):
        path = SDK+'/'+name.upper()
        source = Path(files[path])
        assert source.read_bytes()==(ROOT/'user/kmatrix'/name).read_bytes(),path
        if original and name=='main.c':
            assert source.read_bytes()==(original/name).read_bytes(),path
        entries[path] = source
    assert '/PROGRAMS/KMATRIX.BIN' not in entries
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=entries,include_roms=False)[0])
    with setup['machine'](work/'vm',bin_dir,disk,memory=256):
        ui,run,line,_ = ktcc['compiler_session'](work/'vm',disk)
        ui.move(930,710)
        desktop = ui.wait('desktop',lambda f:f[:3072*50])

        def restored():
            ui.wait('restore desktop',lambda f:f[:len(desktop)]==desktop)

        def rain(background,foreground):
            return ui.wait('rain '+background+' '+foreground,
                           lambda f:demo['rain'](f,background,foreground))

        run(APP.lower()+' --version')
        line('KMatrix 1.2')
        line('[Program exited] Status 0')
        ui.key('esc')
        run(APP.lower()+' --ccopt -F red')
        rain('000000','800000')
        ui.key('3')
        rain('000000','008000')
        ui.key('esc')
        restored()
        run('tcc -I'+SDK.lower()+' -o /k.bin '+SDK.lower()+'/main.c')
        line('TCC: /k.bin')
        line('[Program exited] Status 0')
        ui.key('esc')
        binary = setup['FAT'](disk.read_bytes(),long_names=True).read('/K.BIN')
        assert binary.startswith(b'K64APP01') and binary!=Path(files[APP]).read_bytes()

        run('/k.bin -S 0')
        line("/k.bin: invalid speed: '0'")
        line('[Program exited] Status 1')
        ui.key('esc')
        run('/k.bin --highlight red -S 25')
        first = rain('000000','008000')
        ui.wait('advancing red heads',lambda f:f!=first and f.count(bytes.fromhex('800000'))>25)
        ui.key('grave_accent')
        ui.key('5')
        rain('000080','008000')
        ui.key('grave_accent')
        ui.key('6')
        rain('000080','800080')
        ui.key('esc')
        restored()

        run('/k.bin --shell -F turquoise -B blue')
        ui.wait('80x25 palette',lambda f:f.count(bytes.fromhex('000080'))>200000
                and f.count(bytes.fromhex('008080'))>20 and f[:len(desktop)]==desktop)
        ui.key('esc')
        ui.wait('close console',lambda f:f.count(bytes.fromhex('000080'))<200000)
        # The compiler helper parks the pointer after Enter. A saver
        # would interpret that movement as an immediate dismissal.
        ui.open_run()
        type_command(ui,'/k.bin @ss -F purple')
        rain('000000','800080')
        ui.move(670,555)
        restored()
    print('PASS KMatrix original path, version, KTCC main.c, options, palette, console and saver')


def check_uhd(work,bin_dir):
    # The GOP fixture supplies a 4K EDID. VMODE F6 then makes the logical
    # desktop match that output instead of scaling a 1024x768 surface.
    native = runpy.run_path(str(HERE/'check-native-desktop.py'))
    hw = native['HW']
    size = 3840,2160
    work.mkdir()
    loader = native['GOP']['build_loader'](work,bin_dir,size)
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder,ROOT/'user/desktop-manifest.json')
    entries = {p:files[p] for p in (APP,'/PROGRAMS/RUN.BIN','/PROGRAMS/VMODE.BIN')}
    disk = work/'demo.img'
    disk.write_bytes(builder['build_image'](manifest=entries,include_roms=False)[0])
    serial = work/'serial.log'
    with hw['machine'](work,loader,disk,serial=f'file:{serial}',memory=512,
                       devices=('VGA,vgamem_mb=64,xres=3840,yres=2160',),vga='none'):
        ui = native['Desktop'](work)
        def command(text):
            ui.key('meta_l-r')
            time.sleep(.6)
            type_command(ui,text)
        hw['wait_frame'](work,'boot',lambda _:serial.exists() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        command('vmode')
        time.sleep(.8)
        ui.key('f6')
        hw['wait_frame'](work,'mode',lambda p:native['label'](
            p,size,556,430,'F5 Desktop: 3840 x 2160','121212','e2e4e8'))
        ui.key('esc')
        command(APP.lower()+' -B blue')
        def edge(ppm):
            w,h,rgb = hw['runtime']['parse_ppm'](ppm,qemu_row_padding=True)
            if (w,h)!=size or rgb[-w*3:]!=bytes.fromhex('000080')*w:
                return False
            right = b''.join(rgb[(y*w+3520)*3:(y+1)*w*3] for y in range(10*14))
            return right.count(bytes.fromhex('008000'))>15
        hw['wait_frame'](work,'native-rain',edge)
        ui.key('esc')
        hw['wait_frame'](work,'restore',lambda p:not edge(p))
    print('PASS KMatrix native 3840x2160 GOP, right-edge glyphs and last scanline')


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    parser.add_argument('--original',type=Path,help='compare with original programs/demos/kmatrix')
    parser.add_argument('--uhd',action='store_true',help='also exercise native 4K GOP with a temporary fasm2 loader')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-kmatrix-c.',dir='/tmp') as folder:
        check(Path(folder),args.bin_dir.resolve(),args.original)
        if args.uhd:
            check_uhd(Path(folder)/'gop',args.bin_dir.resolve())
