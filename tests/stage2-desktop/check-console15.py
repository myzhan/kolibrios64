"""Verify Console15's random board, tile moves and exit using the native terminal."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
setup = runpy.run_path(str(HERE/'check-setup.py'))
root = setup['ROOT']
terminal_text = runpy.run_path(str(HERE/'check-whois.py'))['terminal_text']
tiles = {setup['RUNTIME']['glyph_line'](f'{v:3d}' if v else '  _',
                                        bytes.fromhex('e9edf2'), bytes.fromhex('10171f')): v
         for v in range(16)}


def board(frame):
    # Each printed board occupies ten lines. After scrolling, the last
    # complete board begins six lines from the top of the 17-line viewport.
    for x,top in ((204,234),(332,354)):
        for row in range(6,-1,-1):
            values = []
            for i in range(16):
                x0, y0 = x+24*(i%4), top+16*(row+2*(i//4))
                start = (y0*1024+x0)*3
                cell = b''.join(frame[p:p+72] for p in range(start,start+16*3072,3072))
                if cell not in tiles:
                    break
                values.append(tiles[cell])
            if sorted(values)==list(range(16)):
                return values


def check(work,bin_dir):
    builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder,root/'user/desktop-manifest.json')
    names = ('/PROGRAMS/RUN.BIN','/PROGRAMS/CONSOLE15.BIN','/PROGRAMS/TERM.BIN')
    disk = work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest={n:files[n] for n in names},include_roms=False)[0])
    with setup['machine'](work/'guest',bin_dir,disk) as ui:
        setup['AC97SND']['run_command'](ui,'console15')
        ui.move(940,700)
        ui.wait('Console15 title',terminal_text('Console15 by O.Bogomaz'))
        ui.wait('arrow prompt',terminal_text('Arrows to move left, up, right or down, or'))
        values = ui.wait('all fifteen numbers and blank',board)
        i = values.index(0)
        horizontal = ('left',1) if i%4<3 else ('right',-1)
        vertical = ('up',4) if i<12 else ('down',-4)

        def step(key,delta):
            i = values.index(0)
            values[i],values[i+delta] = values[i+delta],values[i]
            ui.key(key)
            ui.wait('tile moved '+key,lambda f: board(f)==values)

        for key,delta in (horizontal,vertical):
            step(key,delta)
            step({'left':'right','right':'left','up':'down','down':'up'}[key],-delta)
        while values.index(0)%4:
            step('right',-1)
        ui.key('right')
        ui.wait('blocked move',terminal_text('Not valid move.'))
        ui.key('a')
        help_text = terminal_text('Arrows to move left, up, right or down, or')
        ui.wait('unrecognized key',help_text)
        ui.key('esc')
        ui.wait('terminal closed on Esc',lambda f:not help_text(f))
    print('PASS Console15 all 16 cells, four arrows, blocked move, help and Esc')


if __name__=='__main__':
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    args = ap.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-console15.') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
