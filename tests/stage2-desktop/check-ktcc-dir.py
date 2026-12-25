#!/usr/bin/env python3
"""Compile and exercise the original directory sample and native DIR snapshots."""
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


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p
                or p in ('/PROGRAMS/RUN.BIN','/PROGRAMS/TERM.BIN','/PROGRAMS/TCC.BIN')}
    manifest['/D.C'] = files['/KOLIBRIOS/DEVELOP/TCC/DIR_EXAMPLE.C']
    manifest['/T.C'] = HERE/'ktcc-dir.c'
    manifest['/SYS/DEVELOP/README'] = manifest['/D.C']
    for name in ['A.TXT','B.TXT','C.TXT','D.TXT','E.TXT','Long mixed name.txt']:
        manifest['/WORK/'+name] = manifest['/D.C']
    for letter,sample in [('F','STRFTIME'),('S','STRING'),('A','ABORT')]:
        manifest[f'/{letter}.C'] = files[f'/KOLIBRIOS/DEVELOP/TCC/{sample}_TEST.C']
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest,include_roms=False)[0])
    art = work/'vm'
    with setup['machine'](art,bin_dir,disk,pcie=True):
        ui,run,line,_ = ktcc['compiler_session'](art,disk)
        for stem,expected,status in [('t','directory OK',0),('d','Move to the directory:',0),
                                     ('f','strftime failures 0',0),('s','memcpy: Successfully!',0),
                                     ('a',None,1)]:
            run(f'tcc -o /{stem}.bin /{stem}.c')
            line(f'TCC: /{stem}.bin')
            line('[Program exited] Status 0')
            ui.key('esc')
            run(f'term --exec /{stem}.bin')
            if expected:
                line(expected)
            line(f'[Program exited] Status {status}')
            ui.key('esc')
            print('PASS',expected or 'abort',status)


if __name__ == '__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktdir.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
