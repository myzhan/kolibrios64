#!/usr/bin/env python3
"""Compile the KTCC function 73 probe and compare its entire client surface."""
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
reference = runpy.run_path(str(HERE/'check-blitter.py'))['reference']


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    apps = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or p in apps}
    manifest['/BLIT.C'] = HERE/'ktcc-blitter.c'
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    art = work/'vm'
    expected = reference()

    def correct(frame):
        if not caption(frame, 'Blitter OK', 118, 114):
            return False
        for y in range(200):
            pos = ((134+y)*1024+110)*3
            if frame[pos:pos+960] != expected[y*960:(y+1)*960]:
                return False
        return True

    with setup['machine'](art, bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](art, disk)
        run('tcc -Werror /blit.c -o /b.bin')
        line('TCC: /b.bin')
        line('[Program exited] Status 0')
        ui.key('esc')
        run('/b.bin')
        ui.wait('KTCC function 73 clipped pixels', correct)
        ui.key('q')
        ui.wait('blitter closed', lambda f: not caption(f, 'Blitter OK', 118, 114))
    print('PASS KTCC blitter BGRX, LP64 address, clipping, flags, frame/client origins and signed pitch')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktblit.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
