#!/usr/bin/env python3
"""Exercise the original CP866 dictionaries and Slovarik's first-prefix search."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

here = Path(__file__).resolve().parent
helpers = runpy.run_path(str(here/'check-skincfg.py'))
setup = helpers['SETUP']
root = helpers['ROOT']
font = (root/'kernel/desktop/assets/classic-font.raw').read_bytes()


def check(work, bin_dir):
    builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder,root/'user/desktop-manifest.json')
    english = Path(manifest['/SYS/DICT_ENG.TXT']).read_bytes().decode('cp866')
    assert len(english.splitlines()) == 1666
    assert Path(manifest['/SYS/SLOVARIK.INI']).read_bytes() == b'/SYS/DICT_ENG.TXT'
    # An original configuration can name its dictionary in CP866.
    # The dialog and F3/F4 selections below still persist native UTF-8.
    original = work/'SLOVARIK.INI'
    original.write_bytes('/SYS/Словарь.txt'.encode('cp866'))
    manifest['/SYS/SLOVARIK.INI'] = original
    manifest['/SYS/Словарь.txt'] = manifest['/SYS/DICT_ENG.TXT']
    for filename, contents in [('BAD.TXT', 'Not a dictionary.\nfirst||bad\n'),
                               ('VOC.TXT', 'DICT\nno separator\nfirst||' + 'y'*70 + '\nsecond|two')]:
        path = work/filename
        path.write_bytes(contents.encode('cp866'))
        manifest['/'+filename] = path
    disk = work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    volume = helpers['FAT'](disk.read_bytes(),long_names=True)
    picker = [e.name for e in volume.root() if e.is_dir or e.name.lower().endswith('.txt')]
    with setup['machine'](work/'guest',bin_dir,disk) as ui:
        def label(value, x, y, paper=0xeeeeee):
            encoded = value.encode('cp866')
            points = [(30+x+6*i+col,54+y+row) for i in range(len(encoded))
                      for row in range(9) for col in range(6)]
            colors = tuple(tuple((0 if font[9*c+row]&(1<<col) else paper).to_bytes(3,'big'))
                           for c in encoded for row in range(9) for col in range(6))
            ui.wait(value,lambda f: setup['DESKTOP']['pixels'](f,points)==colors,timeout=8)

        def result(variant, translation, transcription=' '):
            label(variant,70,43)
            label(translation,70,67)
            label(transcription,70,91)

        def launch():
            setup['AC97SND']['run_command'](ui,'slovarik')
            label('Перевести',168,118,0xdddddd)
            ui.move(800,610)

        def keys(*names):
            for name in names:
                ui.key(name)

        def select(filename):
            ui.wait('Open file',lambda f: any(helpers['HW']['runtime']['caption_at'](f,'Open file',x,y)
                                             for x,y in ((200,204),(328,324))),timeout=8)
            index = picker.index(filename)
            keys(*(['right']*(index//11)+['down']*(index%11)+['ret']))
            label('Перевести',168,118,0xdddddd)

        launch()
        keys('ret')
        label('Введите слово!',70,67)
        keys('shift-w','i','n','x','backspace','ret')
        result('winding','обмотка','виндин')
        ui.click(185,74)
        keys('d','o','w')
        ui.click(229,175)
        result('window','окно, проем','виндоу')
        keys('esc','q','q','q','ret')
        result(' ','ПЕРЕВОД НЕ НАЙДЕН!')
        ui.click(66,174)
        ui.move(800,610)
        select('BAD.TXT')
        label('Этот файл не является словарем!',70,67)
        keys('b','o','o','k','ret')
        result('book','сборник, покупать билет','бук')
        keys('f2')
        select('VOC.TXT')
        keys('f','ret')
        result('first','y'*52)
        keys('esc','s','ret')
        result('second','two')
        keys('f4','alt-2','f','p','ret')
        result('АЗБУКА','ABC')
        keys('alt-1')
        ui.click(415,42)
        ui.move(800,610)
        ui.wait('close dictionary',lambda f: helpers['pixel'](f,110,100)!=b'\xee'*3,timeout=8)
        assert helpers['FAT'](disk.read_bytes(),long_names=True).read('/SETTINGS/SLOVARIK.INI')==b'/SYS/DICT_RUS.TXT'
        launch()
        keys('alt-2','z','ret')
        result('я',' I, me','ya')
        keys('alt-1','f3','w','i','n','ret')
        result('winding','обмотка','виндин')
    print('PASS Slovarik CP866 prefix search, transcription, dialog, error handling and dictionary persistence')


if __name__ == '__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-slovarik-',dir='/tmp') as directory:
        check(Path(directory),args.bin_dir.resolve())
