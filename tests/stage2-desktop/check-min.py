#!/usr/bin/env python3
"""Check the standalone Hot Angles MIN helper against two live windows."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

setup = runpy.run_path(str(Path(__file__).with_name('check-setup.py')))
root = setup['ROOT']
run = setup['AC97SND']['run_command']


def check(work, bin_dir):
    builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, root/'user/desktop-manifest.json')
    paths = ['/PROGRAMS/'+name+'.BIN' for name in ('RUN','MIN','CALC','CALCPLUS')]
    disk = work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest={p:files[p] for p in paths},
                                            include_roms=False)[0])
    with setup['machine'](work/'guest', bin_dir, disk) as ui:
        def desktop(frame):
            # Exclude the taskbar, clock and parked pointer.
            return frame[100*3072:710*3072]

        def field(frame, x, y, value, background='182532'):
            # The two slot positions differ by 128 pixels horizontally and 120 vertically.
            return any(setup['MATCH'](frame, x+dx, y+dy, value, bytes.fromhex('ade8f4'),
                                      bytes.fromhex(background)) for dx,dy in ((0,0),(128,120)))

        def calculator(frame):
            return field(frame, 226, 281, '37', '263b4c')

        def plus(frame):
            return field(frame, 220, 306, '82')

        ui.move(900,730)
        background = ui.wait('empty desktop', desktop)
        run(ui, 'calc')
        ui.move(900,730)
        ui.wait('calculator', lambda f: field(f, 216, 239, 'Calculator'))
        ui.key('3')
        ui.key('7')
        ui.wait('calculator 37', calculator)
        run(ui, 'calcplus')
        ui.move(900,730)
        ui.wait('calculator+', lambda f: field(f, 212, 238, 'Calculator+'))
        for key in ('8','2','ret'):
            ui.key(key)
        ui.wait('calculator+ 82', plus)
        run(ui, 'min')
        ui.move(900,730)
        ui.wait('all clients minimized', lambda f: desktop(f)==background)
        # Task buttons use window slot order. Closing the first restored
        # window leaves the other at the start of the strip.
        ui.click(105,754)
        first = ui.wait('first restored value', lambda f:
                        'calc' if calculator(f) else 'plus' if plus(f) else None)
        ui.key('esc')
        ui.wait('other client still minimized', lambda f: desktop(f)==background)
        ui.click(105,754)
        ui.wait('second restored value', plus if first=='calc' else calculator)
    print('PASS MIN hides both windows and preserves their state for taskbar restore')


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-min-') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
