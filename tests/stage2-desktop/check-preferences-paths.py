#!/usr/bin/env python3
"""Drive original settings clients on a volume containing two different INIs."""
import argparse
import configparser
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
skin = runpy.run_path(str(HERE/'check-eskin.py'))
setup = skin['SETUP']
ROOT, pixel = skin['ROOT'], skin['pixel']
INI = '/SYS/SETTINGS/SYSTEM.INI'
FALLBACK = '/SETTINGS/SYSTEM.INI'
APP = '/SETTINGS/APP.INI'
EOLITE = '/SYS/FILE MANAGERS/EOLITE'
APPEAR = '/KOLIBRIOS/UTILS/APPEARANCE'
MOUSE = '/SYS/MOUSECFG'
KIV = '/SYS/MEDIA/KIV'


def launch(ui, command):
    ui.key('meta_l-r')
    ui.wait('Run', lambda f: setup['MATCH'](f,214,252,'Open a program',
                                            bytes.fromhex('ade8f4'),bytes.fromhex('182532')))
    keys = {' ': 'spc', '"':'shift-apostrophe', '/':'slash', '.':'dot', chr(92):'backslash'}
    for char in command.lower():
        ui.key(keys.get(char, char))
    ui.key('ret')
    ui.move(900, 640)


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    files = {name.upper(): path for name, path in
             fixture_manifest(builder,ROOT/'user/desktop-manifest.json').items()}
    manifest = {k: files[k] for k in (EOLITE, APPEAR, MOUSE, KIV, '/PROGRAMS/RUN.BIN',
                                     '/SYS/DEFAULT.SKN', '/SYS/DEMOS/SPIRAL')}
    prefix = b'; Preserve comments and unknown keys.\r\n'*540
    original = prefix + (b'[screensaver]\r\ntimeout=10\r\nprogram=/sys/demos/spiral\r\n'
                         b'available=demos/spiral\r\n[mouse]\r\nspeed=4\r\nacceleration=3\r\n'
                         b'double_click_delay=64\r\n[style]\r\ndefault_skin=/sys/default.skn\r\n'
                         b'[system]\r\nfont smoothing=off\r\n[custom]\r\nuntouched=1\r\n')
    fallback = b'[mouse]\r\ndouble_click_delay=31\r\n[screensaver]\r\ntimeout=42\r\n'
    for name, data in [(INI,original),(FALLBACK,fallback),('/SYS/HOME.PNG',skin['png']()),
                       (APP,b'[Eolite]\r\nWinX=64\r\nWinY=30\r\nUnknown=yes\r\n')]:
        manifest[name] = work/name.replace('/','-')
        manifest[name].write_bytes(data)
    disk = work/'prefs.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False,
                                            data_reserve_bytes=5<<20)[0])

    def volume():
        return setup['FAT'](disk.read_bytes(),long_names=True)

    def label(x,y,text,ink='121212',paper='f0f0f0'):
        ui.wait(text, lambda f: setup['MATCH'](f,x,y,text,bytes.fromhex(ink),bytes.fromhex(paper)))

    def colors(f):
        return tuple(pixel(f,x,600) for x in (300,301,700))

    with setup['machine'](work/'configure',bin_dir,disk) as ui:
        launch(ui, MOUSE)
        ui.wait('mouse artwork',lambda f: pixel(f,504,208)==bytes((45,53,61)))
        ui.click(490,405)
        ui.wait('mouse setting on disk',lambda _: b'double_click_delay=72' in volume().read(INI))
        ui.key('esc')
        print('PASS original MouseCfg persisted the live double-click delay')
        launch(ui, APPEAR)
        label(524,160,'Components Preview')
        ui.key('f3')
        label(718,160,'10')
        ui.drag((763,199),(524,199))
        ui.move(900,400)
        label(718,160,'01')
        ui.click(690,244)
        label(244,520,'Settings saved.')
        ui.key('esc')
        print('PASS original Appearance read and applied the primary timeout')
        launch(ui, KIV+r' \t /sys/home.png')
        ui.wait('tiled wallpaper',lambda f: colors(f)==(skin['red'],skin['green'],skin['red']))
        ui.wait('tile recipe',lambda _: br'bg_param=\T__/sys/home.png' in volume().read(INI))
        print('PASS original KIV tile pixels and launch recipe')
        launch(ui, '"'+EOLITE+'"')
        ui.wait('Eolite',lambda f: pixel(f,72,100)==bytes.fromhex('00699c'))
        ui.key('f10')
        label(487,210,'[ ]','ffd68c','365672')
        ui.key('spc')
        label(487,210,'[x]','ffd68c','365672')
        for _ in range(4):
            ui.key('down')
        ui.key('right')
        label(487,298,'14','ade8f4','365672')
        ui.key('ret')
        ui.wait('Eolite settings closed',lambda f: pixel(f,487,210)!=bytes.fromhex('365672'))
        ui.key('esc')
    fs = volume()
    assert fs.read(FALLBACK)==fallback
    primary = fs.read(INI)
    assert primary.startswith(prefix)
    cfg = configparser.ConfigParser()
    cfg.read_string(primary.decode())
    assert cfg['mouse']['double_click_delay']=='72' and cfg['screensaver']['timeout']=='1'
    assert cfg['style']['bg_program']=='/sys/media/kiv' and cfg['style']['bg_param']==r'\T__/sys/home.png'
    assert cfg['custom']['untouched']=='1'
    cfg.read_string(fs.read(APP).decode())
    assert cfg['Eolite']['BigIcons']=='1' and cfg['Eolite']['FontSize']=='14' and cfg['Eolite']['Unknown']=='yes'
    with setup['machine'](work/'restore',bin_dir,disk) as ui:
        launch(ui, '"'+EOLITE+'"')
        ui.wait('Eolite restored',lambda f: pixel(f,72,100)==bytes.fromhex('00699c'))
        ui.key('f10')
        label(487,210,'[x]','ffd68c','365672')
        ui.key('esc')
        ui.key('esc')
        launch(ui, APPEAR)
        label(524,160,'Components Preview')
        ui.key('f3')
        label(718,160,'01')
    print('PASS Eolite F10 settings, cold restore, preserved comments, unrelated keys and fallback file')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-prefs-',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
