#!/usr/bin/env python3
"""Exchange a stock 2048 save between fasm2 and guest KTCC C builds."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE/'check-setup.py'))
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
ktcc = runpy.run_path(str(HERE/'check-ktcc.py'))
game = runpy.run_path(str(HERE/'check-2048.py'))
SAVE = game['SAVE']
SOURCE = '/KOLIBRIOS/DEVELOP/TCC/2048'
APP = '/KOLIBRIOS/GAMES/2048'
COLORS = {tuple(v.to_bytes(3, 'big')): (1 << i if i else 0) for i, v in enumerate(game['COLORS'])}
POINTS = [(368+76*x, 252+76*y) for y in range(4) for x in range(4)]


def cells(frame):
    return tuple(COLORS.get(c, -1) for c in setup['DESKTOP']['pixels'](frame, POINTS))


def check(work, bin_dir, scenario='compile'):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    entries = {k: files[k] for k in (APP, '/PROGRAMS/RUN.BIN')}
    if scenario == 'compile':
        entries.update({k: v for k, v in files.items()
                        if k in ('/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN')
                        or '/TCC/INCLUDE/' in k or k.startswith(SOURCE+'/')})
        initial = (14, 39, *game['START'])
    elif scenario == 'no_moves':
        initial = (78, 93, *((2, 4, 2, 4, 4, 2, 4, 2)*2))
    else:
        initial = (78, 93, *((3,)*16))  # invalid tile values
    assert '/PROGRAMS/2048.BIN' not in entries
    data = work/'2048.dat'
    data.write_bytes(struct.pack('<18I', *initial))
    entries[SAVE] = data
    disk = work/'disk.img'
    writable = () if scenario == 'readonly' else (SAVE,)
    disk.write_bytes(builder['build_image'](
        manifest=entries, include_roms=False, writable_paths=writable)[0])

    def read(path):
        return setup['FAT'](disk.read_bytes(), long_names=True).read(path)

    def saved():
        return struct.unpack('<18I', read(SAVE))

    def restarted(frame, best):
        board = cells(frame)
        return (board.count(0) == 14 and all(v in (0, 2, 4) for v in board)
                and saved() == (0, best, *board))

    with setup['machine'](work/'vm', bin_dir, disk, pcie=True, memory=256):
        ui, run, line, _ = ktcc['compiler_session'](work/'vm', disk)

        if scenario != 'compile':
            run(APP.lower())
            if scenario == 'no_moves':
                def blocked(frame):
                    # The game-over panel covers the four central cells.
                    return cells(frame) == tuple(-1 if i in (5, 6, 9, 10) else v
                                                 for i, v in enumerate(initial[2:]))
                ui.wait('game over on loading full board', blocked)
                ui.key('left')
                ui.wait('full board unchanged', blocked)
                assert saved() == initial
                ui.key('r')
                ui.wait('reset retains best', lambda f: restarted(f, initial[1]))
            elif scenario == 'readonly':
                message = [(x, y) for y in range(560, 569) for x in range(377, 570)]
                ui.wait('save error below board', lambda f: cells(f).count(0) == 14
                        and (119, 110, 101) in setup['DESKTOP']['pixels'](f, message))
                assert saved() == initial
            else:
                ui.wait('invalid save replaced', lambda f: restarted(f, 0))
            print('PASS 2048', scenario)
            return

        def play(path, state, direction):
            run(path.lower())
            ui.wait('loaded '+path, lambda f: cells(f) == state[2:])
            expect, delta = game['transformed'](state[2:], direction)
            score = state[0]+delta
            ui.key(direction)

            def complete(frame):
                after = cells(frame)
                diff = [i for i in range(16) if after[i] != expect[i]]
                if len(diff) != 1 or expect[diff[0]] or after[diff[0]] not in (2, 4):
                    return None
                record = (score, max(score, state[1]), *after)
                return record if saved() == record else None

            updated = ui.wait('merge and save '+path, complete)
            print('PASS', path, direction, 'score', score, 'best', updated[1])
            return updated

        current = play(APP, initial, 'left')
        ui.key('esc')
        run(f'tcc -I{SOURCE.lower()} {SOURCE.lower()}/k64.c -o /g')
        line('TCC: /g')
        line('[Program exited] Status 0')
        assert read('/G').startswith(b'K64APP01')
        ui.key('esc')
        direction = next(d for d in ('right', 'down', 'up')
                         if game['transformed'](current[2:], d)[0] != current[2:])
        current = play('/g', current, direction)
        ui.click(402, 223)
        ui.move(940, 690)
        ui.wait('guest KTCC restart preserves best score', lambda f: restarted(f, current[1]))
        ui.key('esc')
        run(APP.lower())
        ui.wait('installed version reads guest save', lambda f: restarted(f, current[1]))
        print('PASS 2048 original C sources compiled by guest KTCC, two-way FAT32 save and restart')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--edge', action='store_true', help='also boot full, invalid and read-only saves')
    args = parser.parse_args()
    scenarios = ['compile']
    if args.edge:
        scenarios.extend(['no_moves', 'invalid', 'readonly'])
    for scenario in scenarios:
        with tempfile.TemporaryDirectory(prefix='k64-2048.', dir='/tmp') as d:
            check(Path(d), args.bin_dir.resolve(), scenario)
