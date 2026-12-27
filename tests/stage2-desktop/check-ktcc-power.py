#!/usr/bin/env python3
"""Compile a KTCC foreground client and test both UEFI transitions in QEMU."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, builder, setup = (suite[name] for name in ('ROOT', 'builder', 'setup'))
wait_power = runpy.run_path(str(HERE/'check-power.py'))['wait_power']


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or p in paths}
    manifest['/P.C'] = HERE/'ktcc-power.c'
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work/'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True, pause_shutdown=True):
        for key, mode in (('r', 'reboot'), ('p', 'poweroff')):
            ui, run, line, _ = suite['ktcc']['compiler_session'](art, disk)
            if key == 'r':
                run('tcc -Werror -o /p.bin /p.c')
                line('TCC: /p.bin')
                line('[Program exited] Status 0')
                ui.key('esc')
            run('/p.bin')
            ui.wait('power client', lambda f: setup['RUNTIME']['caption_at'](
                f, 'Power ready', 108, 104, True))
            ui.key(key)
            wait_power(art, mode, 'KTCC')
        assert (art/'serial.log').read_bytes().count(b'K64-POWER-EFI-RESET') == 2


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktpower.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
