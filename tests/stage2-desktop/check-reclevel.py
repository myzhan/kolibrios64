#!/usr/bin/env python3
"""Test the packaged C input meter and recompile it with the installed KTCC SDK."""
from argparse import ArgumentParser
from pathlib import Path
import runpy
import subprocess
import tempfile
from types import SimpleNamespace

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
runner = runpy.run_path(str(ROOT / 'tools/run-qemu-debug.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))


def check(work, bin_dir, codec, source):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN', '/PROGRAMS/RECLEVEL.BIN')
    manifest = {p: f for p, f in files.items() if p in paths or '/TCC/INCLUDE/' in p}
    manifest['/R.C'] = files['/KOLIBRIOS/DEVELOP/TCC/RECLEVEL.C']
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    esp = runner['make_esp'](str(work), str(bin_dir))
    opts = SimpleNamespace(qemu='qemu-system-x86_64', mem=128, cpu='qemu64,+popcnt',
                           disk=str(disk), desktop=True, display='none', pcm_device='hda',
                           pcm_audio='none,in.frequency=48000')
    command = runner['qemu_argv'](opts, str(work), esp)
    assert any(s.startswith('hda-output,') for s in command)
    command = [s.replace('hda-output,', codec+',') for s in command]
    with (work/'qemu.log').open('w') as log:
        vm = subprocess.Popen(command, cwd=work, stdout=log, stderr=subprocess.STDOUT)
        try:
            ktcc['session']['runtime']['wait_foundation'](work)
            ui, run, line, _ = ktcc['compiler_session'](work, disk)

            def execute(cmd, *messages, status=0):
                run(cmd)
                for message in messages:
                    line(message)
                line(f'[Program exited] Status {status}')
                ui.key('esc')

            if not source:
                execute('reclevel mic', 'Cannot open mic input', status=1)
                print('PASS output-only codec reports no microphone')
                return
            silent = ('49152 frames, peak L=0 R=0', 'Full scale samples L=0 R=0')
            execute('reclevel '+source+' 0 1', 'ADC gain L=0 R=1', *silent)
            if source == 'mic':
                execute('reclevel mic 999 1', 'Usage: reclevel', status=2)
                execute('tcc -Werror /r.c -o /r.bin', 'TCC: /r.bin')
                execute('term --exec /r.bin mic 1 0', 'ADC gain L=1 R=0', *silent)
            print('PASS', codec, source, 'gain readback and silent stereo peak measurement')
        finally:
            if vm.poll() is None:
                vm.terminate()
            vm.wait(timeout=10)


if __name__ == '__main__':
    parser = ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    for codec, source in (('hda-micro','mic'), ('hda-duplex','line'), ('hda-output',None)):
        with tempfile.TemporaryDirectory(prefix='k64-input.', dir='/tmp') as tmp:
            check(Path(tmp), args.bin_dir.resolve(), codec, source)
