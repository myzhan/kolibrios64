"""Verify the stock Lights, Millioneer and StarTrek71 launch targets."""
import argparse
from configparser import ConfigParser
from pathlib import Path
import re
import runpy
import tempfile
from fixture_manifest import fixture_manifest

here=Path(__file__).resolve().parent
setup=runpy.run_path(str(here/'check-setup.py'))
root=setup['ROOT']
terminal_text=runpy.run_path(str(here/'check-whois.py'))['terminal_text']
font=(root/'user/charsets/fonts/cp866-6x9.raw').read_bytes()


def label(x,y,s,bg,ink='000000'):
    fg,back=bytes.fromhex(ink),bytes.fromhex(bg)
    expected=b''.join(fg if font[9*c+j]&(1<<i) else back
                      for j in range(9) for c in s.encode('cp866') for i in range(6))
    start=3*((34+y)*1024+10+x)
    width=18*len(s)
    return lambda f: all(f[start+i*3072:start+i*3072+width]==expected[i*width:(i+1)*width]
                         for i in range(9))


def first_answer(bank):
    # Identify the drawn question and shuffled answer by their rendered glyphs.
    probes=[]
    for record in bank.split(b'\x14')[0].split(b'\x10')[1:]:
        if record[0]!=5:
            continue
        fields=re.split(rb'[\x01-\x04\x08]',record[1:-1])
        question=label(10,10,fields[0].decode('cp866'),'eeeeff')
        answer=fields[record[-1]].decode('cp866')
        probes.append((question,[label(30,40+i*20,answer,'eeeeff') for i in range(4)]))
    return lambda f: next((str(i+1) for q,rows in probes if q(f)
                           for i,row in enumerate(rows) if row(f)),None)


def check(work,bin_dir):
    builder=runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files=fixture_manifest(builder,root/'user/desktop-manifest.json')
    names=('/PROGRAMS/SYSPANEL.BIN','/SYSTEM/GAMEICO.RAW','/SETTINGS/GAMES.INI',
           '/PROGRAMS/SQ_GAME.BIN','/PROGRAMS/WHOWTBAM.BIN','/PROGRAMS/SSTARTREK.BIN',
           '/PROGRAMS/TERM.BIN','/KOLIBRIOS/GAMES/WHOWTBAM/APPDATA.DAT')
    ini=ConfigParser(interpolation=None)
    ini.read(files['/SETTINGS/GAMES.INI'])
    games=[key for section in ini if section!='Config' for key in ini[section]]
    disk=work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest={n:files[n] for n in names},include_roms=False)[0])
    with setup['machine'](work/'guest',bin_dir,disk) as ui:
        ui.click(32,754)
        ui.click(100,596)
        ui.move(940,700)
        ui.wait('Game Center',lambda f:f[3*(285*1024+145):3*(285*1024+146)]==bytes.fromhex('f0f0f0'))
        ui.key('end')
        selected=len(games)-1
        def launch(name):
            nonlocal selected
            index=games.index(name)
            for _ in range(abs(index-selected)):
                ui.key('left' if index<selected else 'right')
            ui.key('ret')
            selected=index
        launch('lights')
        lights=lambda f:setup['MATCH'](f,260,241,'MOVE',bytes(3),bytes.fromhex('ddd7cf'))
        ui.wait('Lights 4x4',lights)
        ui.key('esc')
        ui.wait('Lights closed',lambda f:not lights(f))
        launch('millioneer')
        ui.wait('quiz title',label(10,10,'Кто хочет быть миллионером?','ffffbb'))
        ui.key('ret')
        question=label(430,130,'Вопрос на','eeeeff')
        ui.wait('question',question)
        answers=[label(10,40+i*20,c+'.','eeeeff') for i,c in enumerate('ABCD')]
        ui.wait('four answers',lambda f:all(a(f) for a in answers))
        ui.key('7')
        ui.wait('50/50',lambda f:sum(a(f) for a in answers)==2)
        ui.key('8')
        ui.wait('friend',label(10,10,'Друг советует вам ответ','aaffff'))
        ui.key('ret')
        ui.wait('back to question',question)
        ui.key('9')
        ui.wait('audience',label(10,10,'Мнение аудитории','aaffff'))
        ui.key('ret')
        ui.wait('all lifelines spent',label(30,150,'<BACKSPACE>','eeeeff'))
        bank=Path(files['/KOLIBRIOS/GAMES/WHOWTBAM/APPDATA.DAT']).read_bytes()
        ui.key(ui.wait('correct choice still visible',first_answer(bank)))
        ui.wait('correct',label(10,10,'Да, это правильный ответ!','ddffdd'))
        ui.key('ret')
        ui.wait('second question',label(500,130,'200','eeeeff'))
        ui.key('backspace')
        ui.wait('cash out',label(10,10,'Вы забрали деньги','bbffbb'))
        ui.wait('100 payout',label(10,20,'100','bbffbb'))
        ui.key('esc')
        launch('startrek71')
        ui.wait('StarTrek71',terminal_text('Would you like a regular'))
        ui.key('esc')
    print('PASS stock Game Center launches SQ_GAME, Russian quiz with all lifelines and Star Trek')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-stock-games.') as tmp:
        check(Path(tmp),parser.parse_args().bin_dir.resolve())
