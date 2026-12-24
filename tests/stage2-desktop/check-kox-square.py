"""Exercise both native boards and their reset buttons under QEMU."""
import argparse
from pathlib import Path
import runpy
import tempfile
from fixture_manifest import fixture_manifest

here = Path(__file__).resolve().parent
setup = runpy.run_path(str(here/'check-setup.py'))
root = setup['ROOT']


def pixel(f,x,y):
    i=(1024*y+x)*3
    return f[i:i+3]


def check(work,bin_dir):
    builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder,root/'user/desktop-manifest.json')
    names = ('/PROGRAMS/RUN.BIN','/PROGRAMS/KOX.BIN','/PROGRAMS/SQ_GAME.BIN')
    disk = work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest={n:files[n] for n in names},include_roms=False)[0])
    with setup['machine'](work/'guest',bin_dir,disk) as ui:
        def click(x,y):
            ui.click(x,y)
            ui.move(810,620)

        def board(f):
            if pixel(f,192,180)!=bytes(3):
                return None
            result=''
            for i in range(9):
                x,y=150+i%3*50,174+i//3*50
                middle=pixel(f,x+17,y+17)
                edge=pixel(f,x+17,y)
                result+='X' if middle==bytes(3) else 'O' if edge==bytes(3) else '.'
            return result

        setup['AC97SND']['run_command'](ui,'kox')
        ui.move(810,620)
        ui.wait('empty board',lambda f:board(f)=='.........')
        for cell,expected in [(0,'X...O....'),(0,'X...O....'),(1,'XXO.O....'),(3,'XXOXO.O..')]:
            click(167+50*(cell%3),191+50*(cell//3))
            ui.wait('center, block and win '+expected,lambda f:board(f)==expected)
        click(317,148)
        ui.wait('restart',lambda f:board(f)=='.........')
        ui.key('esc')
        ui.wait('KOX closed',lambda f:board(f) is None)

        setup['AC97SND']['run_command'](ui,'sq_game')
        ui.move(810,620)
        def lamps(f):
            colors=(bytes.fromhex('cc0000'),bytes.fromhex('00cc00'))
            values=[pixel(f,237+36*(i%4),281+36*(i//4)) for i in range(16)]
            if all(v in colors for v in values):
                return [colors.index(v) for v in values]

        initial=ui.wait('sixteen lamps',lamps)
        expected=initial.copy()
        for step,i in enumerate((0,5,15,0),1):
            click(237+36*(i%4),281+36*(i//4))
            for j in range(16):
                expected[j]^=int(i%4==j%4 or i//4==j//4)
            ui.wait('row and column '+str(i),lambda f:lamps(f)==expected and
                    setup['MATCH'](f,300,241,str(step),bytes(3),bytes.fromhex('ddd7cf')))
        click(260,429)
        ui.wait('reset moves',lambda f:lamps(f) and
                setup['MATCH'](f,300,241,'0',bytes(3),bytes.fromhex('ddd7cf')))
        ui.key('esc')
        ui.wait('Lights closed',lambda f:lamps(f) is None)
    print('PASS KOX center, block, win and restart, SQ_GAME row/column flips and move counter')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-kox.') as tmp:
        check(Path(tmp),parser.parse_args().bin_dir.resolve())
