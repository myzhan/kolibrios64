#!/usr/bin/env python3
"""Exercise file decoding and sample seeks through LIBMPG123.K64 in QEMU."""
import argparse
import os
from pathlib import Path
import runpy
import shutil
import subprocess
import sys
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
setup = runpy.run_path(str(HERE/'check-setup.py'))
ROOT = setup['ROOT']
sys.path.insert(0, str(ROOT/'tools'))
from native_fasm import app_imports, compile_c, fasm_source


def build_probe(work):
    source = Path(shutil.copy(HERE/'mpg123-probe.c', work))
    asm = compile_c(source, os.getenv('CLANG', 'clang'),
                    extra_flags=('-I', str(ROOT/'user/libmpg123')))
    (work/'mpg-code.inc').write_text(fasm_source(asm, 'probe', '0x100600000'))
    symbols = 'init new open read getformat tell length seek close delete exit'
    imports = ' '.join('mpg123_'+s for s in symbols.split())
    (work/'mpg-imports.inc').write_text(app_imports([('LIBMPG123', imports)]))
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    assembler = os.getenv('FASMG', str(fork/'build/fasm2-bootstrap/fasmg-macos-x64'))
    probe = work/'probe.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", str(HERE/'mpg123-probe.asm'), str(probe)],
                   env=dict(os.environ, INCLUDE=f"{fork/'include'};{work}"), check=True)
    return probe


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    names = ('/LIB/LIBMPG123.K64', '/LIB/MINIMP3.K64')
    manifest = {path: files[path] for path in names}
    manifest['/PROGRAMS/RUN.BIN'] = build_probe(work)
    manifest['/MONO.MP3'] = ROOT/'user/minimp3/mono.mp3'
    disk = work/'desktop.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    fat = runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))

    def result(_):
        try:
            status = fat['Fat32'](disk.read_bytes()).read('/RESULT.TXT')
        except fat['Fat32Error']:
            return False
        assert status == bytes(1), f'mpg123-probe.c failed at stage {status.hex()}'
        return True

    with setup['machine'](work/'guest', bin_dir, disk) as ui:
        ui.key('meta_l-r')
        ui.wait('mpg123 file API', result, timeout=15)
    print('PASS LIBMPG123.K64 mono format, PCM, length, partial reads and sample seeks')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-mpg123-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
