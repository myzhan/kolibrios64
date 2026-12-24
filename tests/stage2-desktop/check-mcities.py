"""Play a Russian city chain through the actual TERM keyboard and console."""
import argparse
from pathlib import Path
import runpy
import tempfile
from fixture_manifest import fixture_manifest

here = Path(__file__).resolve().parent
setup = runpy.run_path(str(here/'check-setup.py'))
root = setup['ROOT']
terminal_text = runpy.run_path(str(here/'check-whois.py'))['terminal_text']


def prompt(row,player):
    # Skip the Cyrillic word Игрок and compare the player number and prompt.
    def visible(frame):
        return any(setup['MATCH'](frame,x+48,top+16*row,f'{player} >',
                                  bytes.fromhex('e9edf2'),bytes.fromhex('10171f'))
                   for x,top in ((204,234),(332,354)))
    return visible


def check(work,bin_dir):
    builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder,root/'user/desktop-manifest.json')
    names = ('/PROGRAMS/RUN.BIN','/PROGRAMS/MCITIES.BIN','/PROGRAMS/TERM.BIN')
    disk = work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest={n:files[n] for n in names},include_roms=False)[0])
    with setup['machine'](work/'guest',bin_dir,disk) as ui:
        setup['AC97SND']['run_command'](ui,'mcities')
        ui.move(940,700)
        title = terminal_text('mCities - ')
        ui.wait('mCities title',title)
        first = ui.wait('first prompt',lambda f: next((i for i in range(1,13) if prompt(i,1)(f)),None))
        ui.key('alt-2')
        # Clear a draft, replace я with с in the middle, then fix the last letter.
        for key in ('z','esc','v','j','z','r','d','z','home','right','right',
                    'delete','c','end','backspace','f','left','ret'):
            ui.key(key)
        ui.wait('Москва after correction',prompt(first+1,2))
        for key in 'f,frfy':
            ui.key('comma' if key==',' else key)
        ui.key('ret')
        ui.wait('Абакан accepted',prompt(first+2,1))
        ui.key('alt-1')
        ui.key('ret')
        ui.wait('empty line exits',lambda f:not title(f))
    print('PASS mCities Russian keyboard, correction, player rotation and exit')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-mcities.') as tmp:
        check(Path(tmp),parser.parse_args().bin_dir.resolve())
