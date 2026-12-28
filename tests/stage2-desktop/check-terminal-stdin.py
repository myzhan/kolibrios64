#!/usr/bin/env python3
"""Pass a physical Ctrl+D through TERM and a foreground Shell to KTCC."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest, seed_dock

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']


def check(work, bin_dir):
    files = fixture_manifest(suite['builder'], ROOT/'user/desktop-manifest.json')
    apps = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/SHELL.BIN', '/PROGRAMS/TCC.BIN')
    manifest = {k: files[k] for k in apps}
    seed_dock(manifest, work)
    disk = work/'disk.img'
    disk.write_bytes(suite['builder']['build_image'](manifest=manifest, include_roms=False)[0])
    with suite['setup']['machine'](work/'vm', bin_dir, disk, pcie=True):
        ui, run, line, _ = suite['ktcc']['compiler_session'](work/'vm', disk)
        run('term run -c /programs/tcc.bin -v -run -')
        line('tcc version')
        keys = {' ': 'spc', '(': 'shift-9', ')': 'shift-0', '{': 'shift-bracket_left',
                '}': 'shift-bracket_right', ';': 'semicolon'}
        for c in 'int main(){return 42;}':
            ui.key(keys.get(c, c))
        ui.key('ret')
        ui.key('ctrl-d')
        line('Exit status: 42')
        for c in 'echo resumed':
            ui.key(keys.get(c, c))
        ui.key('ret')
        line('resumed')
    print('PASS Ctrl+D completed compile and run, foreground status 42, Shell input restored')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ttyin.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
