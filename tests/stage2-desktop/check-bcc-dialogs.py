#!/usr/bin/env python3
"""Drive the original BCC32 file_open, open_dlg and color_dlg samples."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
setup = runpy.run_path(str(HERE / 'check-setup.py'))
root = setup['ROOT']
font = (root / 'kernel/desktop/assets/classic-font.raw').read_bytes()
pixels = setup['DESKTOP']['pixels']


def text(x, y, value, bg=255):
    def match(frame):
        for i, ch in enumerate(value.encode()):
            for row in range(9):
                p = 3*((64+y+row)*1024+10+x+6*i)
                bits = font[ch*9+row]
                for col in range(6):
                    if frame[p+3*col] != (0 if bits & (1 << col) else bg):
                        return False
        return True
    return match


def check(work, bin_dir):
    builder = runpy.run_path(str(root / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, root / 'user/desktop-manifest.json')
    names = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/FILE_OPEN.BIN', '/PROGRAMS/OPEN_DLG.BIN',
             '/PROGRAMS/COLOR_DLG.BIN', '/SYS/BCC32/FILE_OPEN/1.TXT', '/SYS/BCC32/FILE_OPEN/2.TXT',
             '/SYS/File Managers/OPENDIAL', '/SYS/COLRDIAL', '/LIB/PROC_LIB.K64', '/LIB/SORT.K64')
    manifest = {path: files[path] for path in names}
    sample = work / 'sample.txt'
    sample.write_bytes(b'example')
    manifest.update({'/SYS/Example File.txt': sample, '/SYS/ZZZ.BIN': sample})
    disk = work / 'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    with setup['machine'](work/'guest', bin_dir, disk) as ui:
        def launch(name, button):
            setup['AC97SND']['run_command'](ui, name)
            ui.wait(name, text(20,16,button,240))

        def click(x):
            ui.click(10+x, 84)
            ui.move(740, 550)

        def picker(x, title):
            click(x)
            ui.wait(title, lambda f: any(setup['RUNTIME']['caption_at'](f,title,a,b)
                                         for a,b in ((200,204),(328,324),(328,320))))

        launch('file_open', '1.txt')
        for n in (1,2,1):
            click(32 if n==1 else 92)
            lines = [s for s in (root/f'user/bcc_examples/{n}.txt').read_text().splitlines() if s]
            tests = [text(10,45+9*i,line) for i,line in enumerate(lines)]
            if n==1:
                tests.append(text(10,207,' '*45))
            ui.wait(f'{n}.txt artwork', lambda f: all(test(f) for test in tests))
        ui.key('esc')
        print('PASS FILE_OPEN switches between both original ASCII pictures')

        launch('open_dlg', 'Open')
        picker(30,'Open file')
        ui.key('end')
        ui.key('ret')
        ui.wait('TXT filter and full path', text(10,40,'/sys/Example File.txt'))
        ui.wait('folder', text(10,55,'/sys/'))
        ui.wait('filename', text(10,70,'Example File.txt'))
        picker(90,'Save file')
        for key in ('n','e','w','dot','t','x','t','ret'):
            ui.key(key)
        ui.wait('save name',text(10,40,'/sys/new.txt'))
        picker(165,'Choose folder')
        ui.key('f4')
        ui.wait('folder only',text(10,40,'/sys       '))
        picker(30,'Open file')
        ui.key('esc')
        ui.wait('cancel keeps folder',text(10,40,'/sys       '))
        ui.key('esc')
        print('PASS OPEN_DLG filtered open, save name, folder selection and cancellation')

        launch('color_dlg', 'Color 1')
        points = [(48+70*i,130) for i in range(3)]
        expected = [(255,255,255)]*3
        def select(index, rgb):
            click(38+70*index)
            ui.wait('color picker', lambda f: pixels(f,[(215,204)]) == ((255,0,0),))
            ui.key('tab')
            for key in rgb:
                ui.key(key)
            ui.key('ret')
            expected[index] = tuple(bytes.fromhex(rgb))
            ui.wait('independent swatches', lambda f:
                    pixels(f,[(215,204)]) != ((255,0,0),) and pixels(f,points)==tuple(expected))
        for index,rgb in enumerate(('ea1527','02bd69','091acd')):
            select(index,rgb)
        click(38)
        ui.wait('reopen palette',lambda f: pixels(f,[(215,204)]) == ((255,0,0),))
        ui.click(215,204)
        ui.key('esc')
        ui.wait('cancel keeps swatches',lambda f:
                pixels(f,[(215,204)]) != ((255,0,0),) and pixels(f,points)==tuple(expected))
        ui.key('esc')
        print('PASS COLOR_DLG three independently selected colors and cancellation')
    volume = setup['FAT'](disk.read_bytes(),long_names=True)
    assert not any(e.name.lower()=='new.txt' for e in volume.readdir('/SYS'))


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-bcc.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
