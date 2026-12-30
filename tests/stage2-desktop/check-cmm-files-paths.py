#!/usr/bin/env python3
"""Run the C-- two-pane manager and recursive Search by their stock paths."""

import argparse
from pathlib import Path
import runpy
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
setup = runpy.run_path(str(HERE/'check-setup.py'))
ROOT = setup['ROOT']
KFM2 = '/SYS/File Managers/KFM2'
EOLITE = '/SYS/File Managers/Eolite'
SEARCH = '/SYS/SEARCH'
FOLDER = '/work space'
SOURCE = '/Work Space/DEEP/Target file.txt'
DATA = bytes(range(256))*12+b'abc'
OUTSIDE = '/ELSE/Target file.txt'


def enter(ui, command):
    for c in command:
        ui.key({'/':'slash', '"':'shift-apostrophe', ' ':'spc', '.':'dot',
                '-':'minus', '\\':'backslash', ':':'shift-semicolon'}.get(c, c))
    ui.key('ret')


def launch(ui, command):
    ui.key('meta_l-r')
    ui.wait('Run dialog', lambda f: any(
        setup['MATCH'](f,x,y,'Open a program',bytes.fromhex('ade8f4'),bytes.fromhex('182532'))
        for x,y in ((214,252),(342,372),(342,368))))
    enter(ui, command.lower())
    ui.move(936,680)


def label(ui, value, x, y, fg='e9edf2', bg='263b4c'):
    ui.wait(value, lambda f: setup['MATCH'](f,x,y,value,bytes.fromhex(fg),bytes.fromhex(bg)))


def result(ui, root):
    label(ui,'Search',216,238,'ade8f4','182532')
    enter(ui,'target')
    label(ui,'F9 shows the result in its folder.',361,518,'acbccd','182532')
    label(ui,'1',216,518,'ade8f4','182532')
    label(ui,root+'/DEEP/Target file.txt',222,327,'e9edf2','365672')


def check(work, bin_dir, tools):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest = {p: files[p] for p in (KFM2, SEARCH, '/PROGRAMS/RUN.BIN',
                                      '/LIB/BOXLIB.K64', '/LIB/PROC_LIB.K64')}
    if tools:
        manifest[KFM2] = tools/'kfm2.bin'
        manifest[SEARCH] = tools/'search.bin'
    payloads = {SOURCE: DATA, OUTSIDE: b'unrelated match',
                '/Work Space/SEED.TXT': b'seed', '/TO/KEEP.TXT': b'keep'}
    # Put the match outside the first screenful. Opening just its parent or
    # selecting the first row must not pass the file action checks below.
    for i in range(23):
        payloads[f'/Work Space/DEEP/OTHER{i:02d}.TXT'] = b'other'
    for i, (path,data) in enumerate(payloads.items()):
        local = work/f'payload{i}'
        local.write_bytes(data)
        manifest[path] = local
    disk = work/'desktop.img'

    def volume():
        return setup['FAT'](disk.read_bytes(),long_names=True)

    def build():
        disk.write_bytes(builder['build_image'](manifest=manifest,writable_paths=payloads)[0])

    # Neither a .BIN alias nor Eolite/Files is available in this run.
    build()
    with setup['machine'](work/'edit',bin_dir,disk,memory=256) as ui:
        launch(ui,f'"{KFM2}" -p {FOLDER}/seed.txt')
        label(ui,'File information',240,294,'ade8f4')
        label(ui,FOLDER+'/SEED.TXT',240,319)
        label(ui,'4',372,391)
        ui.key('esc')
        ui.key('ctrl-f')
        result(ui,FOLDER)
        ui.move(256,333)
        monitor = setup['RUNTIME']['monitor']
        monitor(ui.art,'mouse_button 2')
        time.sleep(.15)
        monitor(ui.art,'mouse_button 0')
        ui.move(928,664)
        # The previous KFM2 is still visible behind Search. Require the
        # scrolled selection in the new window before sending F1.
        row = 3*(517*1024+275)
        ui.wait('KFM2 opened from Search',lambda f:
                f[row:row+90]==bytes.fromhex('01699c')*30 and setup['DESKTOP']['kfm2_visible'](f))
        ui.key('f1')
        label(ui,FOLDER+'/DEEP/Target file.txt',240,319)
        label(ui,str(len(DATA)),372,391)
        ui.key('esc')
        ui.key('f2')
        label(ui,'Rename selected item',240,294,'ade8f4')
        enter(ui,'located.txt')
        ui.wait('renamed search result',lambda _: any(
            e.name.upper()=='LOCATED.TXT' for e in volume().readdir('/Work Space/DEEP')))
    fs = volume()
    assert fs.read('/Work Space/DEEP/LOCATED.TXT')==DATA
    assert not any(e.name=='Target file.txt' for e in fs.readdir('/Work Space/DEEP'))
    assert fs.read(OUTSIDE)==payloads[OUTSIDE]
    print('PASS KFM2 -p, active directory Ctrl+F, recursive Search, right-click reveal and FAT rename')

    # The stock wrapper restores the Eolite name before launching a result.
    manifest[EOLITE] = files[EOLITE]
    build()
    with setup['machine'](work/'stock',bin_dir,disk,memory=256) as ui:
        launch(ui,f'"{KFM2}" \\s {FOLDER}')
        result(ui,FOLDER)
        ui.key('f9')
        ui.wait('Eolite selection',lambda f: f.count(bytes.fromhex('92b1d9'))>1000)
        ui.key('f1')
        label(ui,FOLDER+'/DEEP/Target file.txt',119,255)
        ui.key('esc')
        ui.key('ctrl-c')
        launch(ui,f'"{KFM2}" -v0 /to')
        def pasted(_):
            fs = volume()
            return any(e.name=='Target file.txt' for e in fs.readdir('/TO')) and (
                fs.read('/TO/Target file.txt')==DATA)

        ui.wait('KFM2 -v0 clipboard paste',pasted)
    fs = volume()
    assert fs.read('/TO/Target file.txt')==fs.read(SOURCE)==DATA
    assert fs.read('/TO/KEEP.TXT')==b'keep'
    print('PASS KFM2 \\s, stock SEARCH -> Eolite F9, selected file Ctrl+C and -v0 clipboard copy')


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    parser.add_argument('--tools',type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-cmm-files.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve(),args.tools)
