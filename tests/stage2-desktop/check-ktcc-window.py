#!/usr/bin/env python3
"""Compile a KTCC app and drive two overlapping native thread windows."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE/'check-setup.py'))
ktcc = runpy.run_path(str(HERE/'check-ktcc.py'))
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
caption = setup['RUNTIME']['caption_at']
pixels = setup['DESKTOP']['pixels']
OWNER = (20, 125, 195)
WORKER = (238, 154, 18)


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or p in paths}
    manifest['/W.C'] = HERE/'ktcc-window.c'
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work/'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)
        run('tcc -Werror -o /w.bin /w.c')
        line('TCC: /w.bin')
        line('[Program exited] Status 0')
        ui.key('esc')
        run('/w.bin')

        def state(title, overlap, *, active=True, worker=None, hidden=False):
            def visible(frame):
                # Exclusive owner, overlap and exclusive worker client pixels.
                a, b, c = pixels(frame, [(144, 240), (322, 247), (540, 315)])
                return (a == OWNER and b == overlap and (c == WORKER) != hidden and
                        caption(frame, title, 108, 104, active) and
                        (not worker or caption(frame, worker, 268, 169, not active)))
            ui.wait(title + (' active' if active else ' inactive'), visible)

        state('Ready', OWNER)
        ui.key('a')
        state('Ready', WORKER, active=False, worker='Worker')
        ui.key('b')
        state('Ready', OWNER)
        ui.key('c')
        state('Top', WORKER, worker='Worker')
        # A keystroke still reaches the owner behind the always-on-top worker.
        ui.key('d')
        state('Minimized', OWNER, hidden=True)
        ui.key('e')
        state('Back', OWNER)
        print('PASS KTCC slot focus, unfocus, signed layers and active-window minimization')
        ui.key('f')
        state('Raised', WORKER, active=False, worker='Worker')
        ui.key('g')
        ui.wait('owner hidden by PID', lambda f: caption(f, 'Hidden owner', 268, 169) and
                pixels(f, [(144, 240)])[0] != OWNER)
        ui.key('h')
        state('Raised', WORKER, active=False, worker='Restored owner')
        ui.key('u')
        state('Raised', OWNER)
        ui.key('i')
        state('Both', OWNER)
        ui.key('j')
        state('Passed', OWNER, hidden=True)
        ui.click(438, 110)
        ui.wait('window closed', lambda f: not caption(f, 'Passed', 108, 104))
        print('PASS KTCC remote PID, TID and slot control, restore without focus, minimize all and stale IDs')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktwindow.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
