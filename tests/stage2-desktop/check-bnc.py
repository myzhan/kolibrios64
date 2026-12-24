"""Read the game's own feedback and solve a randomly generated BNC puzzle."""
import argparse
import itertools
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

here = Path(__file__).resolve().parent
setup = runpy.run_path(str(here / 'check-setup.py'))
root = setup['ROOT']
black, white = bytes(3), bytes.fromhex('ffffff')


def row(frame, index, text):
    return setup['MATCH'](frame, 125, 145 + index * 16, text, black, white)


def score(secret, guess):
    bulls = sum(a == b for a, b in zip(secret, guess))
    return bulls, len(set(secret).intersection(guess)) - bulls


def check(work, bin_dir):
    builder = runpy.run_path(str(root / 'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, root / 'user/desktop-manifest.json')
    names = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/BNC.BIN')
    disk = work / 'desktop.img'
    disk.write_bytes(builder['build_image'](
        manifest={n: files[n] for n in names}, include_roms=False)[0])
    with setup['machine'](work / 'guest', bin_dir, disk) as ui:
        setup['AC97SND']['run_command'](ui, 'bnc')
        ui.move(450, 400)

        def button(frame):
            return setup['MATCH'](frame, 303, 125, 'New', white, bytes.fromhex('aa66cc'))

        ui.wait('New button', button)
        for key in ('0', '1', 'ret', '1', '3', 'ret'):
            ui.key(key)
        ui.wait('short and repeated guesses rejected', lambda f: row(f, 0, '   0113         '))
        for key in ('backspace', 'backspace', '2', '3', '4'):
            ui.key(key)
        ui.wait('four digits after editing', lambda f: row(f, 0, '   0123         '))
        candidates = [''.join(p) for p in itertools.permutations('0123456789', 4)]
        for attempt in range(9):
            guess = candidates[0]
            if attempt:
                for digit in guess:
                    ui.key(digit)
            ui.key('ret')
            possible = {score(code, guess) for code in candidates}

            def read_score(frame):
                for bulls, cows in possible:
                    if row(frame, attempt, f'{attempt+1}: {guess}  B:{bulls} C:{cows}'):
                        return bulls, cows

            result = ui.wait('valid feedback for ' + guess, read_score)
            if result == (4, 0):
                break
            candidates = [c for c in candidates if score(c, guess) == result]
        else:
            raise AssertionError('could not solve in nine guesses')
        ui.wait('four bulls', lambda f: setup['MATCH'](
            f, 125, 299, 'Won!', bytes.fromhex('224422'), white))
        ui.click(318, 132)
        ui.move(450, 400)
        ui.wait('new game clears all rows',
                lambda f: button(f) and all(row(f, i, ' ' * 16) for i in range(9)))
        ui.key('esc')
        ui.wait('window closed', lambda f: not button(f))
    print('PASS BNC editing, validation, bull/cow feedback, victory, New and Esc')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=root / 'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-bnc.') as tmp:
        check(Path(tmp), parser.parse_args().bin_dir.resolve())
