#!/usr/bin/env python3
"""Compile the original FoxHunt C unit in K64 and play both outcomes."""

import argparse
from pathlib import Path
import runpy
import tempfile
from types import SimpleNamespace

from fixture_manifest import fixture_manifest
from qemu_boot import booted_qemu

HERE = Path(__file__).resolve().parent
ktcc = runpy.run_path(str(HERE/'check-ktcc.py'))
games = runpy.run_path(str(HERE/'check-grid-games.py'))
ROOT = games['h']['ROOT']
runner = games['h']['runtime']['runner']
SDK = '/KOLIBRIOS/DEVELOP/TCC/FOXHUNT/'


def check(work, bin_dir, original):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/TCC.BIN','/PROGRAMS/TERM.BIN','/PROGRAMS/RUN.BIN')}
    for file in ('foxhunt.c','globals.h','all.h'):
        path = SDK+file.upper()
        source = Path(files[path])
        assert source.read_bytes()==(ROOT/'user/foxhunt'/file).read_bytes(), path
        if original and file!='all.h':
            assert source.read_bytes()==(original/file).read_bytes(), path
        manifest[path] = source

    # Deliberately omit the packaged executable. -snapshot lets the existing
    # board check use savevm/loadvm to compare two guesses on the same board.
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest,include_roms=False)[0])
    esp = runner['make_esp'](str(work),str(bin_dir))
    opts = SimpleNamespace(qemu='qemu-system-x86_64',mem=128,cpu='qemu64,+popcnt',
                           disk=str(disk),desktop=True,display='none',smp=1)
    argv = runner['qemu_argv'](opts,str(work),esp)+['-snapshot']
    with booted_qemu(work,argv):
        ui,run,line,_ = ktcc['compiler_session'](work,disk)
        run('tcc -o /fox.bin '+SDK.lower()+'foxhunt.c')
        line('TCC: /fox.bin')
        line('[Program exited] Status 0')
        ui.key('esc')
        run('/fox.bin')
        games['foxhunt'](ui)
        ui.click(111,160)
        ui.move(340,340)
        blue = bytes.fromhex('2222ff')
        ui.wait('move counted',lambda f:games['glyphs'](f,215,134,'M:1',blue))
        ui.key('f2')
        ui.wait('keyboard reset',lambda f:games['glyphs'](f,215,134,'M:0',blue))
        ui.key('esc')
        ui.wait('FoxHunt closed',lambda f:not games['glyphs'](f,160,134,'F:4/4',blue))
    print('PASS guest KTCC built and ran FoxHunt from the original C source, F2 and Escape')


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    parser.add_argument('--original',type=Path,help='compare guest inputs with a 32-bit FoxHunt source directory')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='ktcc-foxhunt.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve(),args.original)
