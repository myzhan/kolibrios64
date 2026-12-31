#!/usr/bin/env python3
"""Build the upstream IL interpreter unmodified with the guest TinyCC."""
from argparse import ArgumentParser
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE/'check-setup.py'))
ktcc = runpy.run_path(str(HERE/'check-ktcc.py'))
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))


def check(work, bin_dir, original):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p
                or p in ('/PROGRAMS/RUN.BIN','/PROGRAMS/TERM.BIN','/PROGRAMS/TCC.BIN')}
    path = '/KOLIBRIOS/DEVELOP/TCC/TINYBASIC.C'
    manifest[path] = files[path]
    if original:
        assert Path(files[path]).read_bytes() == original.read_bytes()
    script = work/'in.bas'
    script.write_text('10 LET A=6*7\n20 PRINT "NATIVE BASIC ",A\n30 END\nRUN\n')
    manifest['/IN.BAS'] = script
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest,include_roms=False)[0])
    with setup['machine'](work/'vm',bin_dir,disk):
        ui,run,line,_ = ktcc['compiler_session'](work/'vm',disk)
        run('tcc -o /basic.bin '+path.lower())
        line('TCC: /basic.bin')
        line('[Program exited] Status 0')
        ui.key('esc')
        run('term --exec /basic.bin -i /in.bas')
        # A comma advances PRINT to the next tab stop at column 16.
        line('NATIVE BASIC    42')
        for key in ('p','r','i','n','t','spc','8','shift-8','9','ret'):
            ui.key(key)
        line('72')
        ui.key('esc')
    print('PASS unmodified TinyBasic.c compiled in the guest, script and interactive PRINT')


if __name__ == '__main__':
    parser = ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    parser.add_argument('--original',type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='ktbasic.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve(),args.original)
